#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <modem/ModemRuntime.h>

#include "types.h"
#include <stddef.h>
#include <dolphin/exi.h>
#include <dolphin/os.h>
#include <dolphin/os/OSReset.h>
#include "ArrayCount.h"

// Transmit side of the modem EXI transfer (MDMInit clears it as one block).
typedef struct ModemSendState {
    s32 busy;
    u8 *data;
    s32 remaining;
    s32 length;
    u8 *head;
    s32 head_length;
    u8 *body;
    s32 body_length;
    u8 *tail;
    s32 tail_length;
    void (*callback)(s32 length);
} ModemSendState;

// Receive side of the modem EXI transfer (MDMInit clears it as one block).
typedef struct ModemRecvState {
    u8 *buffer;
    u8 *head;
    u8 *body;
    u8 *tail;
    s32 short_read;
    s32 async_busy;   /* an interrupt-driven receive is running; cleared when it completes, ModemRecv refuses with -5 */
    s32 received;
    s32 length;
    s32 head_length;
    s32 body_length;
    s32 tail_length;
    s32 available;
    s32 capacity;
    s32 poll_off;     /* 1 until ModemRecv first arms the receive interrupt (0x20) for polling */
    s32 data_ready;   /* set by the receive interrupt while polling; ModemRecv reads only then */
    void (*callback)(s32 received);
} ModemRecvState;

LAYOUT_ASSERT(ModemSendStateSize, sizeof(ModemSendState) == 0x2C);
LAYOUT_ASSERT(ModemRecvStateSize, sizeof(ModemRecvState) == 0x40);
LAYOUT_ASSERT(ModemSendCallbackOffset, offsetof(ModemSendState, callback) == 0x28);
LAYOUT_ASSERT(ModemRecvCallbackOffset, offsetof(ModemRecvState, callback) == 0x3C);

typedef struct ModemResponseState {
    void (*callback)(s32 result);
    s32 done;
    s32 result;
    s32 fifo_count;
    s32 length;
    u8 buf[128];
} ModemResponseState;

typedef struct ModemConnectModeNames {
    char *name[6];
} ModemConnectModeNames;

typedef struct ModemErrorCorrectModeNames {
    char *name[4];
} ModemErrorCorrectModeNames;

typedef struct ModemCompressModeNames {
    char *name[5];
} ModemCompressModeNames;

typedef struct ModemWaitToneModeNames {
    char *name[3];
} ModemWaitToneModeNames;

static ModemConnectionInfo modem_connection_info;
static ModemResponseState modem_command_response_state;
typedef struct ModemRegisterConfig {
    u16 recv_threshold;
    u16 send_threshold;
    u8 interrupt_mask;
    u8 reg13_value;
    u8 pad_6[2];
} ModemRegisterConfig;
OSThreadQueue modem_exi_queue;
s32 modem_in_recv_callback;
s32 modem_line_state;
ModemRegisterConfig modem_register_config;
static ModemSendState modem_send_state;
static ModemRecvState modem_recv_state;

void wake_load_thread(s32 chan, OSContext *context) {
    OSWakeupThread(&modem_exi_queue);
}

static OSResetFunctionInfo modem_reset_function_info = {
    send_modem_hangup, 127
};


// Modem register access over EXI channel 0, device 2: a read sends the register number in the
// high byte of a 16-bit command and reads one byte back; a write sets bit 0x40 of the register
// number and sends the value.
static inline s32 ModemMin(s32 a, s32 b) {
    if (a < b) {
        return a;
    }
    return b;
}

// `selected` holds EXISelect's result in the stack slot the original frames keep for it; the check that
// read it is not in this build.
static inline u8 ModemReadRegister(u8 reg) {
    BOOL selected;
    u16 cmd = reg << 8;
    u8 value;

    selected = EXISelect(0, 2, 4);
    EXIImm(0, &cmd, 2, EXI_WRITE, NULL);
    EXISync(0);
    EXIImm(0, &value, 1, EXI_READ, NULL);
    EXISync(0);
    EXIDeselect(0);
    return value;
}

// Command 0x23 reads modem FIFO data; the byte after the opcode is the byte count.
static inline u8 ModemReadFifoByte(void) {
    u32 cmd = 0x23000100;
    u8 value;

    EXISelect(0, 2, 4);
    EXIImm(0, &cmd, 4, EXI_WRITE, NULL);
    EXISync(0);
    EXIImm(0, &value, 1, EXI_READ, NULL);
    EXISync(0);
    EXIDeselect(0);
    return value;
}

static inline BOOL ModemWriteRegister(u8 reg, u8 value) {
    BOOL selected;
    u16 cmd = (reg | 0x40) << 8;

    selected = EXISelect(0, 2, 4);
    EXIImm(0, &cmd, 2, EXI_WRITE, NULL);
    EXISync(0);
    EXIImm(0, &value, 1, EXI_WRITE, NULL);
    EXISync(0);
    EXIDeselect(0);
    return selected;
}

// Takes the EXI channel 0 lock for the modem, sleeping until wake_load_thread wakes the queue.
static inline void ModemLockExi(void) {
    BOOL enabled = OSDisableInterrupts();

    for (;;) {
        if (EXILock(0, 2, wake_load_thread) == 1) {
            OSRestoreInterrupts(enabled);
            break;
        }
        OSSleepThread(&modem_exi_queue);
        OSRestoreInterrupts(enabled);
    }
}

void ModemStartRecv(s32 length) {
    BOOL selected;
    u32 cmd;
    u8 *body;
    u8 *tail;
    s32 offset;
    s32 count;

    modem_recv_state.length = length;
    modem_recv_state.tail = NULL;
    modem_recv_state.body = NULL;
    modem_recv_state.head = NULL;
    modem_recv_state.tail_length = 0;
    modem_recv_state.body_length = 0;
    modem_recv_state.head_length = 0;
    body = (u8 *)OSRoundUp32B(modem_recv_state.buffer);
    tail = (u8 *)OSRoundDown32B(modem_recv_state.buffer + modem_recv_state.length);
    if (body >= tail) {
        modem_recv_state.head = modem_recv_state.buffer;
        modem_recv_state.head_length = modem_recv_state.length;
    } else {
        if (modem_recv_state.buffer != body) {
            modem_recv_state.head = modem_recv_state.buffer;
            modem_recv_state.head_length = body - modem_recv_state.buffer;
        }
        modem_recv_state.body = body;
        modem_recv_state.body_length = tail - body;
        if (tail < modem_recv_state.buffer + modem_recv_state.length) {
            modem_recv_state.tail = tail;
            modem_recv_state.tail_length = modem_recv_state.buffer + modem_recv_state.length - tail;
        }
    }
    cmd = 0x28000000 | ((u16)modem_recv_state.length << 8);
    selected = EXISelect(0, 2, 4);
    EXIImm(0, &cmd, 4, EXI_WRITE, NULL);
    EXISync(0);
    for (offset = 0; modem_recv_state.head_length > 0; modem_recv_state.head_length -= 4) {
        count = ModemMin(modem_recv_state.head_length, 4);
        EXIImm(0, modem_recv_state.head + offset, count, EXI_READ, NULL);
        EXISync(0);
        offset += 4;
    }
    if (modem_recv_state.body_length > 0) {
        EXIDma(0, modem_recv_state.body, modem_recv_state.body_length, EXI_READ,
               ModemRecvCallback);
    } else {
        ModemRecvCallback(0, NULL);
    }
}

void ModemRecvCallback(s32 chan, OSContext *context) {
    s32 offset;
    s32 count;
    void (*callback)(s32);

    for (offset = 0; modem_recv_state.tail_length > 0; modem_recv_state.tail_length -= 4) {
        count = ModemMin(modem_recv_state.tail_length, 4);
        EXIImm(0, modem_recv_state.tail + offset, count, EXI_READ, NULL);
        EXISync(0);
        offset += 4;
    }
    if (modem_recv_state.body_length > 0) {
        DCInvalidateRange(modem_recv_state.body, modem_recv_state.body_length);
        modem_recv_state.body_length = 0;
    }
    modem_recv_state.received += modem_recv_state.length;
    modem_recv_state.buffer += modem_recv_state.length;
    EXIDeselect(0);
    ModemWriteRegister(1, modem_register_config.interrupt_mask);
    EXIUnlock(0);
    if (modem_recv_state.capacity - modem_recv_state.received < modem_register_config.recv_threshold || modem_recv_state.short_read == 1) {
        modem_recv_state.short_read = 0;
        modem_recv_state.async_busy = 0;
        if (modem_recv_state.callback != NULL) {
            callback = modem_recv_state.callback;
            modem_recv_state.callback = NULL;
            modem_in_recv_callback = 1;
            callback(modem_recv_state.received);
            modem_in_recv_callback = 0;
        }
        modem_recv_state.received = 0;
    }
}

void ModemExiHandler(s32 chan, OSContext *context) {
    u8 status;
    u32 cmd;
    s32 count;

    if (EXILock(0, 2, ModemExiHandler) != 0) {
        status = ModemReadRegister(2);
        status &= modem_register_config.interrupt_mask;
        if (status == 0) {
            EXIUnlock(0);
        } else {
            ModemWriteRegister(1, 0);
            switch (__cntlzw(status)) {
            case 27:
                ModemSendChunk();
                break;
            case 26:
                if (modem_recv_state.poll_off == 0) {
                    modem_recv_state.data_ready = 1;
                    modem_register_config.interrupt_mask &= ~0x20;
                    ModemWriteRegister(1, modem_register_config.interrupt_mask);
                    EXIUnlock(0);
                } else if (modem_recv_state.async_busy != 0) {
                    ModemStartRecv(modem_register_config.recv_threshold);
                } else {
                    modem_register_config.interrupt_mask &= ~0x20;
                    ModemWriteRegister(1, modem_register_config.interrupt_mask);
                    EXIUnlock(0);
                }
                break;
            case 25:
                modem_recv_state.available = ModemReadRegister(0xB) << 8;
                modem_recv_state.available += ModemReadRegister(0xC);
                if (modem_recv_state.available == 0 || modem_recv_state.async_busy == 0) {
                    ModemWriteRegister(1, modem_register_config.interrupt_mask);
                    EXIUnlock(0);
                } else {
                    if (modem_recv_state.capacity - modem_recv_state.received < modem_recv_state.available) {
                        modem_recv_state.available = modem_recv_state.capacity - modem_recv_state.received;
                    }
                    modem_recv_state.short_read = 1;
                    ModemStartRecv(modem_recv_state.available);
                }
                break;
            case 30:
                modem_command_response_state.fifo_count = ModemReadRegister(5);
                cmd = 0x23000000 | ((u8)modem_command_response_state.fifo_count << 8);
                EXISelect(0, 2, 4);
                EXIImm(0, &cmd, 4, EXI_WRITE, NULL);
                EXISync(0);
                while (modem_command_response_state.fifo_count > 0) {
                    count = ModemMin(modem_command_response_state.fifo_count, 4);
                    EXIImm(0, modem_command_response_state.buf + modem_command_response_state.length, count,
                           EXI_READ, NULL);
                    EXISync(0);
                    modem_command_response_state.fifo_count -= count;
                    modem_command_response_state.length += count;
                }
                EXIDeselect(0);
                parse_modem_command_response();
                ModemWriteRegister(1, modem_register_config.interrupt_mask);
                EXIUnlock(0);
                if (modem_command_response_state.done == 1 && modem_command_response_state.callback != NULL) {
                    modem_command_response_state.done = 0;
                    modem_in_recv_callback = 1;
                    modem_command_response_state.callback(modem_command_response_state.result);
                    modem_in_recv_callback = 0;
                }
                break;
            }
        }
    }
}

void parse_modem_command_response(void) {
    u8 *p;
    u8 *line;
    u8 *end;
    s32 len;

    end = modem_command_response_state.buf + modem_command_response_state.length;

    for (line = modem_command_response_state.buf; *line == '\r' || *line == '\n'; line++) {
    }
    for (p = modem_command_response_state.buf; p < end; p++) {
        if (*p != '\r' || line >= p) {
            continue;
        }
        len = p - line;
        if (len != 2 || memcmp(line, "OK", 2) != 0) {
            if (len > 7 && memcmp(line, "CONNECT", 7) == 0) {
                modem_line_state = 3;
                if (modem_command_response_state.callback != NULL) {
                    modem_command_response_state.done = 1;
                    modem_command_response_state.result = MDM_DIAL_CONNECT;
                }
                modem_connection_info.value = atoi((char *)line + 8);
            } else if (len >= 9 && memcmp(line, "+MCR: ", 6) == 0) {
                memcpy(modem_connection_info.carrier, line + 6, len - 6);
                modem_connection_info.carrier[len - 6] = 0;
            } else if (len >= 8 && memcmp(line, "+DR: ", 5) == 0) {
                memcpy(modem_connection_info.compression, line + 5, len - 5);
                modem_connection_info.compression[len - 5] = 0;
            } else if (len >= 8 && memcmp(line, "+ER: ", 5) == 0) {
                memcpy(modem_connection_info.error_control, line + 5, len - 5);
                modem_connection_info.error_control[len - 5] = 0;
            } else if (len > 5 && memcmp(line, "+MRR: ", 5) == 0) {
                sscanf((char *)line + 5, "%d,%d", &modem_connection_info.transmit_rate,
                       &modem_connection_info.receive_rate);
            } else if (!((len == 4 && memcmp(line, "ATE0", 4) == 0) || (len == 5 && memcmp(line, "ERROR", 5) == 0))) {
                if (len == 10 && memcmp(line, "NO CARRIER", 10) == 0) {
                    modem_line_state = 1;
                    if (modem_command_response_state.callback != NULL) {
                        modem_command_response_state.done = 1;
                        modem_command_response_state.result = MDM_DIAL_NO_CARRIER;
                    }
                } else if (len == 11 && memcmp(line, "NO DIALTONE", 11) == 0) {
                    modem_line_state = 1;
                    if (modem_command_response_state.callback != NULL) {
                        modem_command_response_state.done = 1;
                        modem_command_response_state.result = MDM_DIAL_NO_DIALTONE;
                    }
                } else if (len == 4 && memcmp(line, "BUSY", 4) == 0) {
                    modem_line_state = 1;
                    if (modem_command_response_state.callback != NULL) {
                        modem_command_response_state.done = 1;
                        modem_command_response_state.result = MDM_DIAL_BUSY;
                    }
                } else if (len == 4 && memcmp(line, "RING", 4) == 0) {
                    if (modem_command_response_state.callback != NULL) {
                        modem_command_response_state.done = 1;
                        modem_command_response_state.result = MDM_DIAL_RING;
                    }
                } else if (len == 9 && memcmp(line, "NO ANSWER", 9) == 0) {
                    modem_line_state = 1;
                    if (modem_command_response_state.callback != NULL) {
                        modem_command_response_state.done = 1;
                        modem_command_response_state.result = MDM_DIAL_NO_ANSWER;
                    }
                } else if (len >= 7 && memcmp(line, "DELAYED", 7) == 0) {
                    modem_line_state = 1;
                    if (modem_command_response_state.callback != NULL) {
                        modem_command_response_state.done = 1;
                        modem_command_response_state.result = MDM_DIAL_DELAYED;
                    }
                } else if (len == 11 && memcmp(line, "BLACKLISTED", 11) == 0) {
                    modem_line_state = 1;
                    if (modem_command_response_state.callback != NULL) {
                        modem_command_response_state.done = 1;
                        modem_command_response_state.result = MDM_DIAL_BLACKLISTED;
                    }
                }
            }
        }
        for (line = p; *line == '\r' || *line == '\n'; line++) {
        }
        if (line >= end) {
            line = NULL;
        }
    }
    if (line != NULL && end > line) {
        if (line != modem_command_response_state.buf) {
            modem_command_response_state.length = end - line;
            memmove(modem_command_response_state.buf, line, modem_command_response_state.length);
        }
    } else {
        modem_command_response_state.length = 0;
    }
}

// Polls the modem FIFO (register 5 holds the byte count, command 0x23 reads one byte) and
// appends each byte to the response buffer until it sees "OK" (returns 1) or "ERROR" (returns -6).
s32 modem_wait_ok_or_error(void) {
    u8 count;
    s32 i;
    s32 saw_o;
    s32 error_index;
    const char *error;

    saw_o = 0;
    error_index = 0;
    error = "ERROR";
    for (;;) {
        count = ModemReadRegister(5);
        if (count == 0) {
            OSYieldThread();
            continue;
        }
        for (i = 0; i < count; i++) {
            u8 c = ModemReadFifoByte();

            modem_command_response_state.buf[modem_command_response_state.length++] = c;
            if (c == error[error_index]) {
                if (++error_index == 5) {
                    return -6;
                }
            } else {
                error_index = 0;
            }
            if (c == 'O') {
                saw_o = 1;
            } else if (saw_o == 1 && c == 'K') {
                return 1;
            } else {
                saw_o = 0;
            }
        }
    }
}

static inline s32 ModemRunCommand(char *command) {
    s32 result;
    modem_write_string(command);
    result = modem_wait_ok_or_error();
    return result;
}

static inline BOOL ModemWriteCommand(u16 command) {
    BOOL selected = EXISelect(0, 2, 4);
    EXIImm(0, &command, 2, EXI_WRITE, NULL);
    EXISync(0);
    EXIDeselect(0);
    return selected;
}

static inline char *ModemBuildCountryCommand(char *buf, const char *country) {
    char *result = strcpy(buf, "AT+GCI=");
    strcat(buf, country);
    strcat(buf, "\r");
    return result;
}

static char modem_setup_commands[][12] = {
    "ATW1\\V0\r", "ATS95=44\r"
};

static inline BOOL ModemSetupCommands(char *buf, const char *country) {
    u8 value;
    BOOL selected;
    u16 cmd;
    ModemRunCommand("ATZ\r");
    ModemBuildCountryCommand(buf, country);
    ModemRunCommand(buf);
    ModemRunCommand("ATE0\r");
    ModemRunCommand(modem_setup_commands[0]);
    ModemRunCommand(modem_setup_commands[1]);

    value = modem_register_config.interrupt_mask;
    cmd = 0x4100;
    selected = EXISelect(0, 2, 4);
    EXIImm(0, &cmd, 2, EXI_WRITE, NULL);
    EXISync(0);
    EXIImm(0, &value, 1, EXI_WRITE, NULL);
    EXISync(0);
    EXIDeselect(0);
    return selected;
}

s32 MDMInit(const char *country) {
    // Keep the command text in eight-byte-aligned storage. Its character view
    // is used by the string routines and EXI immediate transfers. The 0x88-byte
    // storage extent fits the native frame; the original text limit is unknown.
    u64 command_buffer[0x88 / sizeof(u64)];
    u16 cmd;
    u32 id;

    ModemLockExi();
    modem_line_state = 0;
    modem_register_config.recv_threshold = 0x1E0;
    modem_register_config.send_threshold = 0x21;
    modem_register_config.interrupt_mask = 0x62;
    modem_register_config.reg13_value = 5;
    memset(&modem_connection_info, 0, sizeof(modem_connection_info));
    memset(&modem_recv_state, 0, sizeof(modem_recv_state));
    memset(&modem_send_state, 0, sizeof(modem_send_state));
    OSInitThreadQueue(&modem_exi_queue);
    modem_in_recv_callback = 0;
    modem_recv_state.short_read = 0;
    modem_command_response_state.done = 0;
    modem_command_response_state.length = 0;
    modem_line_state = 1;
    modem_recv_state.async_busy = 0;
    modem_recv_state.data_ready = 0;
    modem_send_state.busy = 0;
    modem_recv_state.capacity = 0;
    modem_recv_state.poll_off = 1;

    EXISelect(0, 2, 0);
    cmd = 0;
    EXIImm(0, &cmd, 2, EXI_WRITE, NULL);
    EXISync(0);
    EXIImm(0, &id, 4, EXI_READ, NULL);
    EXISync(0);
    EXIDeselect(0);
    if (id != EXI_MODEM) {
        EXIUnlock(0);
        return -1;
    }

    ModemWriteCommand(0x8000);
    ModemWriteRegister(0x13, modem_register_config.reg13_value);
    ModemWriteRegister(0x06, 0x32);
    ModemWriteRegister(0x07, 0x40);
    ModemWriteRegister(0x10, modem_register_config.recv_threshold >> 8);
    ModemWriteRegister(0x11, modem_register_config.recv_threshold);
    ModemWriteRegister(0x0E, modem_register_config.send_threshold >> 8);
    ModemWriteRegister(0x0F, modem_register_config.send_threshold);

    ModemSetupCommands((char *)command_buffer, country);
    EXISetExiCallback(2, ModemExiHandler);
    OSRegisterResetFunction(&modem_reset_function_info);
    EXIUnlock(0);
    return 1;
}

// AT commands a caller may not send through MDMATCommand.
char *modem_exi_ptr_table[22] = {
    "Z", "+V", "+G", "&F", "&Y", "&W", "&Z", "E", "Q", "V", "W",
    "L", "M", "&V", "\\V", "*B", "*D", "+MS?", "#UD", "S24", "S95", "!",
};

s32 MDMATCommand(char *cmd) {
    u32 length;
    u32 i;
    char c;
    s32 result;

    length = strlen(cmd);
    if (length <= 1 || cmd[length - 1] != '\r') {
        return -8;
    }
    for (i = 0; i < length; i++) {
        c = cmd[i];
        if (c >= 'a' && c <= 'z') {
            c -= 'a' - 'A';
        }
        cmd[i] = c;
    }
    if (memcmp(cmd, "AT", 2) != 0) {
        return -8;
    }
    for (i = 0; i < ARRAY_COUNT(modem_exi_ptr_table); i++) {
        if (memcmp(cmd + 2, modem_exi_ptr_table[i], strlen(modem_exi_ptr_table[i])) == 0) {
            return -8;
        }
    }
    ModemLockExi();
    modem_write_string(cmd);
    result = modem_wait_ok_or_error();
    EXIUnlock(0);
    return result;
}

void MDMHangUp(void) {
    memset(&modem_connection_info, 0, sizeof(modem_connection_info));
    modem_line_state = 1;
    ModemLockExi();
    modem_write_string("ATH0\r");
    EXIUnlock(0);
}

void modem_write_string(char *str) {
    s32 length;
    u32 cmd;
    s32 count;

    length = strlen(str);
    while (ModemReadRegister(4) > 0x40 - length) {
    }
    cmd = 0x63000000 | ((u16)length << 8);
    EXISelect(0, 2, 4);
    EXIImm(0, &cmd, 4, EXI_WRITE, NULL);
    EXISync(0);
    while (length > 0) {
        count = length > 4 ? 4 : length;
        EXIImm(0, str, count, EXI_WRITE, NULL);
        EXISync(0);
        length -= 4;
        str += 4;
    }
    EXIDeselect(0);
}

s32 ModemRecv(u8 *buf) {
    u8 *head;
    u8 *body;
    u8 *tail;
    s32 head_len;
    s32 body_len;
    s32 tail_len;
    u8 *body_end;
    u8 *head_end;
    u32 cmd;
    BOOL selected;
    s32 len;
    s32 count;

    if (modem_recv_state.async_busy != 0) {
        return -5;
    }
    if (modem_recv_state.poll_off == 0) {
        if (modem_recv_state.data_ready == 0) {
            return 0;
        }
        ModemLockExi();
    } else {
        modem_recv_state.poll_off = 0;
        modem_recv_state.data_ready = 0;
        ModemLockExi();
        modem_register_config.interrupt_mask |= 0x20;
        ModemWriteRegister(0x01, modem_register_config.interrupt_mask);
        ModemWriteRegister(0x13, 0);
        ModemWriteRegister(0x10, 0);
        ModemWriteRegister(0x11, 1);
    }
    modem_recv_state.data_ready = 0;

    len = ModemReadRegister(0x0B) << 8;
    len += ModemReadRegister(0x0C);
    if (len == 0) {
        EXIUnlock(0);
        return 0;
    }

    cmd = 0x28000000 | ((len << 8) & 0xFFFF00);
    selected = EXISelect(0, 2, 4);
    EXIImm(0, &cmd, 4, EXI_WRITE, NULL);
    EXISync(0);

    head_end = (u8 *)OSRoundUp32B(buf);
    body_end = (u8 *)OSRoundDown32B(buf + len);
    tail = NULL;
    body = NULL;
    head = NULL;
    tail_len = 0;
    body_len = 0;
    head_len = 0;
    if (head_end >= body_end) {
        head = buf;
        head_len = len;
    } else {
        if (buf != head_end) {
            head = buf;
            head_len = head_end - buf;
        }
        body = head_end;
        body_len = body_end - head_end;
        if (body_end < buf + len) {
            tail = body_end;
            tail_len = (buf + len) - body_end;
        }
    }

    while (head_len > 0) {
        count = head_len > 4 ? 4 : head_len;
        EXIImm(0, head, count, EXI_READ, NULL);
        EXISync(0);
        head_len -= 4;
        head += 4;
    }
    if (body_len > 0) {
        EXIDma(0, body, body_len, EXI_READ, NULL);
        EXISync(0);
    }
    while (tail_len > 0) {
        count = tail_len > 4 ? 4 : tail_len;
        EXIImm(0, tail, count, EXI_READ, NULL);
        EXISync(0);
        tail_len -= 4;
        tail += 4;
    }
    if (body_len > 0) {
        DCInvalidateRange(body, body_len);
    }
    EXIDeselect(0);

    modem_register_config.interrupt_mask |= 0x20;
    ModemWriteRegister(0x01, modem_register_config.interrupt_mask);
    EXIUnlock(0);
    return len;
}

s32 ModemSend(u8 *data, s32 length, void (*callback)(s32 sent)) {
    if (modem_send_state.busy != 0) {
        return -4;
    }
    if (modem_line_state != 3) {
        return -7;
    }
    modem_send_state.busy = 1;
    modem_send_state.data = data;
    modem_send_state.length = length;
    modem_send_state.remaining = length;
    modem_send_state.callback = callback;
    ModemSendLockCallback(0, NULL);
    return 1;
}

void ModemSendLockCallback(s32, OSContext *) {
    if (EXILock(0, 2U, ModemSendLockCallback) != 0) {
        ModemSendChunk();
    }
}

void ModemSendChunk(void) {
    s32 length;
    u8 *data;
    u8 *body;
    u8 *tail;
    s32 max;
    u32 cmd;

    data = modem_send_state.data;
    max = 0x201 - modem_register_config.send_threshold;
    length = modem_send_state.remaining;
    if (length >= max) {
        length = max;
    }
    modem_send_state.remaining -= length;
    modem_send_state.tail = NULL;
    modem_send_state.body = NULL;
    modem_send_state.head = NULL;
    modem_send_state.tail_length = 0;
    modem_send_state.body_length = 0;
    modem_send_state.head_length = 0;
    body = (u8 *)OSRoundUp32B(data);
    tail = (u8 *)OSRoundDown32B(data + length);
    if (body >= tail) {
        modem_send_state.head = data;
        modem_send_state.head_length = length;
    } else {
        if (data != body) {
            modem_send_state.head = data;
            modem_send_state.head_length = body - data;
        }
        modem_send_state.body = body;
        modem_send_state.body_length = tail - body;
        DCStoreRange(modem_send_state.body, modem_send_state.body_length);
        if (tail < data + length) {
            modem_send_state.tail = tail;
            modem_send_state.tail_length = (data + length) - tail;
        }
    }
    EXISelect(0, 2, 4);
    cmd = 0x68000000 | ((u16)length << 8);
    EXIImm(0, &cmd, 4, EXI_WRITE, ModemSendCallback);
}

void ModemSendCallback(s32 chan, OSContext *context) {
    s32 offset;
    s32 count;
    void (*callback)(s32);

    for (offset = 0; modem_send_state.head_length > 0; modem_send_state.head_length -= 4) {
        count = ModemMin(modem_send_state.head_length, 4);
        EXIImm(0, modem_send_state.head + offset, count, EXI_WRITE, NULL);
        EXISync(0);
        offset += 4;
    }
    if (modem_send_state.body_length > 0) {
        EXIDma(0, modem_send_state.body, modem_send_state.body_length, EXI_WRITE,
               ModemSendCallback);
        modem_send_state.body_length = 0;
        return;
    }
    for (offset = 0; modem_send_state.tail_length > 0; modem_send_state.tail_length -= 4) {
        count = ModemMin(modem_send_state.tail_length, 4);
        EXIImm(0, modem_send_state.tail + offset, count, EXI_WRITE, NULL);
        EXISync(0);
        offset += 4;
    }
    EXIDeselect(0);
    if (modem_send_state.remaining > 0) {
        modem_send_state.data += 0x201 - modem_register_config.send_threshold;
        modem_register_config.interrupt_mask |= 0x10;
    } else {
        modem_send_state.busy = 0;
        modem_send_state.data = NULL;
        modem_register_config.interrupt_mask &= ~0x10;
    }
    ModemWriteRegister(1, modem_register_config.interrupt_mask);
    EXIUnlock(0);
    if (modem_send_state.remaining == 0 && modem_send_state.callback != NULL) {
        callback = modem_send_state.callback;
        modem_send_state.callback = NULL;
        modem_in_recv_callback = 1;
        callback(modem_send_state.length);
        modem_in_recv_callback = 0;
    }
}

s32 ModemCanSend(void) {
    u16 space;

    if (modem_send_state.busy == 1) {
        return 1;
    }
    if (modem_in_recv_callback == 0) {
        ModemLockExi();
    }
    space = ModemReadRegister(9) << 8;
    space += ModemReadRegister(0xA);
    if (modem_in_recv_callback == 0) {
        EXIUnlock(0);
    }
    if (space < modem_register_config.send_threshold) {
        return 0;
    }
    return 1;
}

// The two AT&P commands are edited in place by MDMATCommand.
static char modem_tone_dial_prefix[5] = "ATDT";
static char modem_pulse_ratio_default_command[7] = "AT&P0\r";
static char modem_pulse_dial_prefix[5] = "ATDP";
static char modem_pulse_ratio_alt_command[7] = "AT&P2\r";

s32 MDMDial(const char *number, s32 mode, void (*callback)(s32 result)) {
    char buf[64];
    s32 result;

    memset(&modem_connection_info, 0, sizeof(modem_connection_info));
    if (mode <= 0 || mode > 3) {
        return -2;
    }
    if (modem_line_state == 3) {
        return -3;
    }
    modem_command_response_state.callback = callback;
    switch (mode) {
    case 1:
        strcpy(buf, modem_tone_dial_prefix);
        break;
    case 2:
        result = MDMATCommand(modem_pulse_ratio_default_command);
        strcpy(buf, modem_pulse_dial_prefix);
        break;
    case 3:
        result = MDMATCommand(modem_pulse_ratio_alt_command);
        strcpy(buf, modem_pulse_dial_prefix);
        break;
    }
    strcat(buf, number);
    strcat(buf, "\r");
    modem_line_state = 2;
    ModemLockExi();
    modem_write_string(buf);
    EXIUnlock(0);
    return 1;
}

void ModemSetFwt(s32 value) {
    modem_register_config.reg13_value = value;
    ModemLockExi();
    ModemWriteRegister(0x13, modem_register_config.reg13_value);
    EXIUnlock(0);
}

s32 MDMConnectMode(s32 mode) {
    char buf[128];
    s32 result;
    ModemConnectModeNames names = {{"", "V90", "V34", "V32B", "V22B", ""}};
    if (mode <= 0 || mode >= 5) {
        return -2;
    }
    strcpy(buf, "AT+MS=");
    strcat(buf, names.name[mode]);
    strcat(buf, "\r");
    result = MDMATCommand(buf);
    return 1;
}

s32 MDMErrorCorrectMode(s32 mode) {
    char buf[128];
    s32 result;
    ModemErrorCorrectModeNames names = {{"", "3", "4", "0"}};
    if (mode <= 0 || mode > ARRAY_COUNT(names.name) - 1) {
        return -2;
    }
    strcpy(buf, "AT+ES=");
    strcat(buf, names.name[mode]);
    strcat(buf, "\r");
    result = MDMATCommand(buf);
    return 1;
}

s32 MDMCompressMode(s32 mode) {
    char buf[128];
    s32 result;
    ModemCompressModeNames names = {{"", "2", "1", "0", "3"}};
    if (mode <= 0 || mode > ARRAY_COUNT(names.name) - 1) {
        return -2;
    }
    strcpy(buf, "AT%C");
    strcat(buf, names.name[mode]);
    strcat(buf, "\r");
    result = MDMATCommand(buf);
    return 1;
}

s32 copy_default_and_get_state(ModemConnectionInfo *out) {
    if (out != NULL) {
        *out = modem_connection_info;
    }
    return modem_line_state;
}

s32 MDMWaitToneMode(s32 mode) {
    char buf[128];
    ModemWaitToneModeNames names = {{"", "3", "4"}};
    s32 result;
    if (mode <= 0 || mode > ARRAY_COUNT(names.name) - 1) {
        return -2;
    }
    strcpy(buf, "ATX");
    strcat(buf, names.name[mode]);
    strcat(buf, "\r");
    result = MDMATCommand(buf);
    return 1;
}

BOOL send_modem_hangup(BOOL final) {
    if (final == 0 && modem_line_state == 3) {
        modem_line_state = 1;
        if (EXILock(0, 2U, NULL) == 0) {
            return 1;
        }
        modem_write_string("ATH0\r");
        EXIUnlock(0);
    }
    return 1;
}

struct LaunchDolContext *get_launch_dol_context(void) {
    return (struct LaunchDolContext *)0x80003100;
}
