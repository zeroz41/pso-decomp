/* The network stack's modem session (a C library, built with GC/1.2.5n): the session record, the dial-script
 * expansion and its quoted-string parser, timed waits on the modem, and the buffer pool's bounds. */
#include "pso/network/NetworkRuntimeSlots.h"
#include "pso/network/NetworkTransport.h"
#include "pso/network/ModemSession.h"
#include "pso/network/ModemRuntime.h"
#include "pso/network/NetworkMessageTransport.h"

#include "types.h"
#include "pso/network/NetConfig.h"
#include "pso/network/PppApi.h"
#include "pso/network/PppChap.h"
#include "pso/network/NetStackTypes.h"
#include "pso/network/NetworkRuntime.h"
#include "pso/network/NetStack.h"
#include "pso/math/IntLimits.h"

/* The script strings are read-only: the short ones are in .sdata2. */
#pragma readonly_strings on


#pragma inline_depth(1)
#pragma auto_inline off
#pragma dont_inline off

ModemSessionState lobby_net_session_state;
/* The session's small state and the two modem buffers layout_buffers carves from the work area: the buffer pool
 * (two halves of lobby_buffer_pool_size bytes) and the modem ring. This compiler lays .sbss out in reverse
 * definition order, so the last address comes first. */
s32 lobby_modem_ring_state;
s32 lobby_modem_ring_pending;
u32 lobby_modem_ring_free;
u8 *lobby_modem_ring_end;
u8 *lobby_modem_ring_start;
u8 *lobby_modem_ring_tail;
u8 *lobby_modem_ring_head;
s32 lobby_modem_ring_count;
u32 lobby_modem_ring_size;
u8 *lobby_modem_ring_base;
NetMutexHandle lobby_buffer_pool_mutex;
u32 lobby_buffer_pool_free;
u8 *lobby_buffer_pool_end;
u8 *lobby_buffer_pool_start;
u8 *lobby_buffer_pool_tail;
u8 *lobby_buffer_pool_head;
u32 lobby_buffer_pool_size;
u8 *lobby_second_buffer_pool_base;
u8 *lobby_buffer_pool_base;
s32 lobby_modem_reply_value;
s32 modem_connect_rate;
u32 lobby_modem_wait_timeout_ms;
u32 lobby_modem_wait_start_ms;

s16 WaitNstrRecv(u8 *buf, s16 len);


void reset_boot_state(void) {
    term_modem_session_config(&lobby_net_session_state);
}

s32 init_modem_session_config(void) {
    init_modem_buffer_config(&lobby_net_session_state);
    return 0;
}

/* Per script command: its field count, then each field's kind (0 a string, 1 a decimal number). */
typedef struct ModemFieldLayout {
    s32 count;
    s32 kind[4];
} ModemFieldLayout;
const ModemFieldLayout modem_command_layouts[5] = {
    {1, {0, 0, 0, 0}},
    {1, {0, 0, 0, 0}},
    {2, {0, 1, 0, 0}},
    {1, {1, 0, 0, 0}},
    {0, {0, 0, 0, 0}},
};
static const char modem_cmd_TERMINAL[] = "TERMINAL";
static const char modem_cmd_terminal[] = "terminal";
/* Script command names, upper and lower case per command. */
static const char *const modem_command_names[] = {
    "DIAL", "dial", "SEND", "send", "WAIT", "wait", "DELAY", "delay", modem_cmd_TERMINAL, modem_cmd_terminal, NULL,
};
/* The dial script's substitutions: %t phone number, %u user, %p password, %i, and %% for a percent sign. */
const char *const modem_subst_keys[] = {
    "%t", "%u", "%p", "%i", "%%", NULL,
};

static inline void modem_flush_input(void) {
    u16 avail;
    u8 discard[2];
    while (network_input_available(&avail) == 0 && avail != 0 && recv_network_bytes(discard, 1) == 0) {
    }
}

static inline s16 modem_find_command(u8 *word) {
    s16 k;
    for (k = 0; modem_command_names[k] != NULL; k++) {
        if (NetCompareStrings((const char *)word, modem_command_names[k]) == 0) {
            break;
        }
    }
    if (modem_command_names[k] == NULL) {
        return -1;
    }
    return k / 2;
}

static inline s16 modem_read_line(u8 **src, u8 *dst) {
    u8 *q = *src;
    u8 c;
    if (*q == 0) {
        return 0;
    }
    while ((c = *q++) != 0) {
        if (c == '\n') {
            q++;
            break;
        }
        *dst++ = c;
    }
    *dst = 0;
    *src = q - 1;
    return 1;
}

static inline s16 modem_wait_connect(void) {
    s16 ret = 0;
    lobby_modem_connect_state = 9;
    for (;;) {
        if (lobby_modem_connect_state == 2) {
            break;
        }
        if (lobby_modem_abort_flag != 0 || lobby_modem_connect_state != 9) {
            ret = 4;
            break;
        }
        unlock_mutex(net_thread_state.mutex);
        net_sleep_ms(100);
        lock_mutex(net_thread_state.mutex);
    }
    return ret;
}

/* Runs a modem script line by line (DIAL, SEND, WAIT, DELAY, TERMINAL). */
s16 modem_run_script(u8 *script, NetSession *sess) {
    u8 *p;
    s16 nstr;
    s16 nint;
    s16 got;
    u8 *next;
    s16 ret;
    s16 cmd;
    s16 i;

    lobby_net_session_state.subst[0] = sess->phone_number;
    lobby_net_session_state.subst[1] = sess->user;
    lobby_net_session_state.subst[2] = sess->password;
    lobby_net_session_state.subst[4] = "%";
    modem_flush_input();
    p = script;
    for (;;) {
        lobby_net_session_state.fields[3].text = NULL;
        lobby_net_session_state.fields[2].text = NULL;
        lobby_net_session_state.fields[1].text = NULL;
        lobby_net_session_state.fields[0].text = NULL;
        got = modem_read_line(&p, lobby_net_session_state.line);
        if (got == 0) {
            break;
        }
        next = lobby_net_session_state.line;
        if (modem_script_next_token(next, lobby_net_session_state.token, &next) == 0) {
            continue;
        }
        if ((cmd = modem_find_command(lobby_net_session_state.token)) == -1) {
            modem_flush_input();
            return 4;
        }
        nstr = 0;
        nint = 0;
        for (i = 0; i < modem_command_layouts[cmd].count; i++) {
            if (modem_script_next_token(next, lobby_net_session_state.token, &next) == 0) {
                break;
            }
            modem_script_store_field(cmd, i, lobby_net_session_state.token, &nstr, &nint);
        }
        switch (cmd) {
        case 0:
            ret = go_dial(&sess->req);
            break;
        case 1:
            ret = go_send();
            break;
        case 2:
            ret = go_wait(&sess->req);
            break;
        case 3:
            ret = wait_timeout_loop(&sess->req);
            break;
        case 4:
            ret = modem_wait_connect();
            break;
        default:
            ret = 4;
            break;
        }
        if (ret != 0) {
            modem_flush_input();
            return ret;
        }
    }
    modem_flush_input();
    return 0;
}
s16 wait_timeout_loop(ModemRequest *request) {
    s32 start;
    s32 now;
    s16 *p;
    u32 limit;
    s16 ret;
    ret = 0;
    get_time_ms(&start);
    p = lobby_net_session_state.fields[0].number;
    if (p == NULL) {
        limit = request->timeout * 1000;
    } else {
        limit = *p * 1000;
    }
    for (;;) {
        if (lobby_modem_abort_flag != 0) {
            ret = 4;
            break;
        }
        get_time_ms(&now);
        if ((u32)(now - start) > limit) {
            break;
        }
        unlock_mutex(net_thread_state.mutex);
        net_sleep_ms(100);
        lock_mutex(net_thread_state.mutex);
    }
    return ret;
}


static inline s16 modem_wait_for_string(u8 *s, s16 n, s16 timeout) {
    get_time_ms((s32 *)&lobby_modem_wait_start_ms);
    lobby_modem_wait_timeout_ms = timeout * 1000;
    if (n > lobby_net_session_state.window_len) {
        n = lobby_net_session_state.window_len;
    }
    if (WaitNstrRecv(lobby_net_session_state.window, n) != 0) {
        return -1;
    }
    while (NetCompareStringsCaseInsensitiveN(lobby_net_session_state.window, s, n) != 0) {
        NetMemmove(lobby_net_session_state.window, lobby_net_session_state.window + 1, n - 1);
        if (WaitNstrRecv(lobby_net_session_state.window + n - 1, 1) != 0) {
            return -1;
        }
    }
    return 0;
}

/* The script's "wait" command (index 2 of the command names). */
s16 go_wait(ModemRequest *req) {
    s32 len;
    s32 pos;
    s32 k;
    s16 timeout;

    len = 0;
    pos = 0;
    lobby_net_session_state.expect[0] = 0;
    while (lobby_net_session_state.fields[0].text[pos] != 0) {
        for (k = 0; modem_subst_keys[k] != NULL; k++) {
            if (NetCompareStringsN(modem_subst_keys[k], (const char *)lobby_net_session_state.fields[0].text + pos,
                                   NetStringLength(modem_subst_keys[k])) == 0) {
                break;
            }
        }
        if (modem_subst_keys[k] == NULL) {
            lobby_net_session_state.expect[len] = lobby_net_session_state.fields[0].text[pos];
            pos++;
            len++;
        } else {
            NetAppendString((char *)lobby_net_session_state.expect + len, lobby_net_session_state.subst[k]);
            len += NetStringLength(lobby_net_session_state.subst[k]);
            pos += NetStringLength(modem_subst_keys[k]);
        }
    }
    lobby_net_session_state.expect[len] = 0;
    if (lobby_net_session_state.fields[1].number == NULL) {
        timeout = req->timeout;
    } else {
        timeout = *lobby_net_session_state.fields[1].number;
    }
    if (modem_wait_for_string(lobby_net_session_state.expect, NetStringLength((char *)lobby_net_session_state.expect), timeout) != 0) {
        return 4;
    }
    return 0;
}
s16 go_send(void) {
    const char *const *keys;
    s32 di;
    s32 si;
    s32 j;
    s32 len;
    s16 r;
    u8 c[4];
    u16 avail;

    *lobby_net_session_state.out = 0;
    keys = modem_subst_keys;
    di = 0;
    si = 0;
    while (lobby_net_session_state.fields[0].text[si] != 0) {
        for (j = 0; keys[j] != NULL; j++) {
            len = NetStringLength(keys[j]);
            if (NetCompareStringsN(keys[j], (const char *)lobby_net_session_state.fields[0].text + si, len) == 0) {
                break;
            }
        }
        if (keys[j] == NULL) {
            lobby_net_session_state.out[di] = lobby_net_session_state.fields[0].text[si];
            si++;
            di++;
        } else {
            NetAppendString((char *)(lobby_net_session_state.out + di), lobby_net_session_state.subst[j]);
            di += NetStringLength(lobby_net_session_state.subst[j]);
            si += NetStringLength(keys[j]);
        }
    }
    lobby_net_session_state.out[di] = 0;
    do {
        r = network_input_available(&avail);
        if (r != 0 || avail == 0) {
            break;
        }
        r = recv_network_bytes(c, 1);
    } while (r == 0);
    if (send_network_bytes(lobby_net_session_state.out, (u16)NetStringLength((char *)lobby_net_session_state.out)) != 0) {
        return 4;
    }
    return 0;
}

/* Builds the dial string from the configured prefix, optional suffix, and script text. */
s16 go_dial(ModemRequest *request) {
    ModemConfig *config;
    ModemSessionState *state;
    u8 **out;
    const char *const *keys;
    ModemFieldSlot **pp;
    s32 dlen;
    s32 k;
    s32 j;
    s32 len;
    s16 r;
    u8 c[4];
    u16 avail;

    state = &lobby_net_session_state;
    config = ppp_get_modem_property();
    if (config == NULL) {
        return -3;
    }
    /* The byte offset preserves the retail instruction order when clearing the first byte. */
    out = (u8 **)((u8 *)state + offsetof(ModemSessionState, cmd));
    **out = 0;
    if (request->type == 0) {
        if (config->tone_dial_command != NULL) {
            NetCopyString((char *)*out, config->tone_dial_command);
        }
    } else {
        if (config->pulse_dial_command != NULL) {
            NetCopyString((char *)*out, config->pulse_dial_command);
        }
    }
    if (request->has_arg != 0) {
        NetAppendString((char *)*out, request->arg);
    }
    dlen = NetStringLength((const char *)*out);
    keys = modem_subst_keys;
    pp = &state->fields;
    k = 0;
    while ((*pp)[0].text[k] != 0) {
        for (j = 0; keys[j] != NULL; j++) {
            len = NetStringLength((const char *)keys[j]);
            if (NetCompareStringsN(keys[j], (const char *)(*pp)[0].text + k, len) == 0) {
                break;
            }
        }
        if (keys[j] == NULL) {
            (*out)[dlen] = (*pp)[0].text[k];
            k++;
            dlen++;
        } else {
            NetAppendString((char *)*out + dlen, state->subst[j]);
            dlen += NetStringLength(state->subst[j]);
            k += NetStringLength((const char *)keys[j]);
        }
    }
    if (dlen > 0 && config->terminator != (u8)(*out)[dlen - 1]) {
        (*out)[dlen++] = config->terminator;
    }
    (*out)[dlen] = 0;
    do {
        r = network_input_available(&avail);
        if (r != 0 || avail == 0) {
            break;
        }
        r = recv_network_bytes(c, 1);
    } while (r == 0);
    if (send_network_bytes(*out, (u16)NetStringLength((const char *)*out)) != 0) {
        return 4;
    }
    return WaitStringConnect(request->timeout);
}

#pragma push
#pragma cplusplus off
#pragma inline_depth(1)
#pragma auto_inline off
#pragma dont_inline off
#pragma dont_inline off
void modem_script_store_field(s16 type, s16 index, u8 *src, s16 *nstr, s16 *nint) {
    s32 n;
    char *dst;
    s16 i;
    s16 value;
    u8 c;

    if (modem_command_layouts[type].kind[index] == 0) {
        n = *nstr;
        dst = lobby_net_session_state.strbuf + n * lobby_net_session_state.strstride;
        NetCopyString(dst, (const char *)src);
        lobby_net_session_state.fields[index].text = (u8 *)dst;
        *nstr = n + 1;
    }
    if (modem_command_layouts[type].kind[index] == 1) {
        n = *nint;
        i = 0;
        value = 0;
        while ((c = src[i]) != 0) {
            value *= 10;
            value += c - '0';
            i++;
        }
        lobby_net_session_state.ints[n] = value;
        lobby_net_session_state.fields[index].number = &lobby_net_session_state.ints[n];
        *nint = n + 1;
    }
}
#pragma pop

s16 modem_script_next_token(u8 *src, u8 *dst, u8 **next) {
    s16 n;
    u8 *p;
    u8 c;
    s32 escape;
    s32 hex;
    s32 value; /* computed but never used: only the second digit of a \x escape is written to dst */

    p = src;
    n = 0;
    while (*p++ == ' ') {
        n++;
    }
    src += n;
    if (*src == 0) {
        return 0;
    }
    if (*src == '"') {
        escape = 0;
        hex = 0;
        value = 0;
        src++;
        while ((c = *src++) != 0 && c != '\n') {
            if (hex != 0) {
                if (c >= '0' && c <= '9') {
                    value = value * 16 + (c - '0');
                    if (--hex == 0) {
                        *dst++ = c;
                    }
                } else if (c >= 'a' && c <= 'f') {
                    value = value * 16 + (c - '0' + 10);
                    if (--hex == 0) {
                        *dst++ = c;
                    }
                } else {
                    hex = 0;
                }
            } else if (escape != 0) {
                if (c == 'r') {
                    *dst++ = '\r';
                } else if (c == 'n') {
                    *dst++ = '\n';
                } else if (c == '\\') {
                    *dst++ = '\\';
                } else if (c == '"') {
                    *dst++ = '"';
                } else if (c == 'x') {
                    hex = 2;
                    value = 0;
                }
                escape = 0;
            } else if (c == '\\') {
                escape = 1;
            } else if (c == '"') {
                src++;
                break;
            } else {
                *dst++ = c;
            }
        }
    } else {
        while ((c = *src++) != 0 && c != '\n') {
            if (c == ' ' || c == ',' || c == '"') {
                break;
            }
            *dst++ = c;
        }
    }
    n = 0;
    *dst = 0;
    src--;
    p = src;
    while (*p++ == ' ') {
        n++;
    }
    src += n;
    if (*src == ',') {
        src++;
    }
    *next = src;
    return 1;
}

// idx is the timeout in seconds (S16_MAX: wait forever); the original reuses it as the reply scan index.
s16 WaitStringConnect(s32 idx) {
    s16 *lenp;
    u8 **bufp;
    ModemConfig *config;
    ModemSessionState *state;
    s32 c;
    u8 *q;
    u8 *p;
    u8 *buf;
    s32 n;
    u8 ch;

    config = ppp_get_modem_property();
    if (config == NULL) {
        return 1;
    }
    get_time_ms((s32 *)&lobby_modem_wait_start_ms);
    if ((s16)idx == S16_MAX) {
        lobby_modem_wait_timeout_ms = -1;
    } else {
        lobby_modem_wait_timeout_ms = (s16)idx * 1000;
    }
    state = &lobby_net_session_state;
    bufp = &state->rxbuf;
    lenp = &state->rxlen;
    NetMemset(*bufp, 0, *lenp);
    for (;;) {
        NetMemmove(*bufp, *bufp + 1, *lenp - 1);
        if (WaitNstrRecv(*bufp + *lenp - 1, 1) != 0) {
            return 4;
        }
        n = NetStringLength(config->connect_response);
        if (NetCompareStringsCaseInsensitiveN(*bufp + *lenp - n, (u8 *)config->connect_response, n) == 0) {
            break;
        }
        n = NetStringLength(config->busy_response);
        if (NetCompareStringsCaseInsensitiveN(*bufp + *lenp - n, (u8 *)config->busy_response, n) == 0) {
            return 2;
        }
        n = NetStringLength(config->error_response);
        if (NetCompareStringsCaseInsensitiveN(*bufp + *lenp - n, (u8 *)config->error_response, n) == 0) {
            return 2;
        }
        n = NetStringLength(config->delayed_response);
        if (NetCompareStringsCaseInsensitiveN(*bufp + *lenp - n, (u8 *)config->delayed_response, n) == 0) {
            return 2;
        }
        n = NetStringLength(config->no_carrier_response);
        if (NetCompareStringsCaseInsensitiveN(*bufp + *lenp - n, (u8 *)config->no_carrier_response, n) == 0) {
            return 3;
        }
        n = NetStringLength(config->no_dialtone_response);
        if (NetCompareStringsCaseInsensitiveN(*bufp + *lenp - n, (u8 *)config->no_dialtone_response, n) == 0) {
            return 3;
        }
    }

    if (config->numeric_result == 0) {
        goto done;
    }
    lobby_modem_reply_value = 0;
    for (idx = 0; idx < *lenp - 1; idx++) {
        if (WaitNstrRecv(*bufp + idx, 1) != 0) {
            return 4;
        }
        if ((*bufp)[idx] == config->terminator) {
            break;
        }
    }

    (*bufp)[idx] = 0;
    p = buf = *bufp;
    n = 0;
    while ((ch = *p++) == (u8)' ') {
        n++;
    }
    q = buf + (s16)n;
    for (;;) {
        c = *q++;
        if (c < '0' || c > '9') {
            break;
        }
        lobby_modem_reply_value = c - '0' + lobby_modem_reply_value * 10;
    }

done:
    modem_connect_rate = lobby_modem_reply_value;
    return 0;
}

s16 WaitNstrRecv(u8 *buf, s16 len) {
    u16 avail;
    s32 now;
    s32 start;
    s32 n;
    s32 remaining;

    remaining = len;
    while (remaining > 0) {
        network_input_available(&avail);
        if ((n = avail) != 0U) {
            if (remaining < n) {
                n = remaining;
            }
            if (recv_network_bytes(buf, n) == 0) {
                buf += n;
                remaining -= n;
                continue;
            }
        }
        get_time_ms(&now);
        if (lobby_modem_abort_flag != 0 || lobby_modem_wait_timeout_ms == 0) {
            lobby_modem_wait_timeout_ms = 0;
            return -1;
        }
        if (lobby_modem_wait_timeout_ms != 0xFFFFFFFF && (u32)(now - lobby_modem_wait_start_ms) > lobby_modem_wait_timeout_ms) {
            lobby_modem_wait_timeout_ms = 0;
            return -1;
        }
        unlock_mutex(net_thread_state.mutex);
        net_sleep_ms(100);
        lock_mutex(net_thread_state.mutex);
    }
    return 0;
}

void term_buffer_pool(void) {
    NetReleaseMutex(lobby_buffer_pool_mutex);
}

s16 init_buffer_pool(void) {
    lobby_buffer_pool_head = lobby_buffer_pool_base;
    lobby_buffer_pool_tail = lobby_buffer_pool_base;
    lobby_buffer_pool_start = lobby_buffer_pool_base;
    lobby_buffer_pool_end = lobby_buffer_pool_base + lobby_buffer_pool_size;
    lobby_buffer_pool_free = lobby_buffer_pool_size;
    if (create_mutex(&lobby_buffer_pool_mutex) < 0) {
        return -1;
    }
    reset_buffer_pool();
    return 0;
}

void reset_buffer_pool(void) {
    lobby_modem_ring_count = 0;
    lobby_modem_ring_pending = 0;
    lobby_modem_ring_state = 0;
    if (lobby_modem_ring_base != NULL) {
        lobby_modem_ring_head = lobby_modem_ring_base;
        lobby_modem_ring_tail = lobby_modem_ring_base;
        lobby_modem_ring_start = lobby_modem_ring_base;
        lobby_modem_ring_end = lobby_modem_ring_base + lobby_modem_ring_size;
        lobby_modem_ring_free = lobby_modem_ring_size;
        return;
    }
    lobby_modem_ring_head = NULL;
    lobby_modem_ring_tail = NULL;
    lobby_modem_ring_start = NULL;
    lobby_modem_ring_end = NULL;
    lobby_modem_ring_free = 0;
}
