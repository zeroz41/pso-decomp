#include <stdlib.h>
#include <string.h>
#include "pso/network/NetworkInfoCodec.h"
#include "pso/system/ArrayCount.h"
char network_info_file_header[19] = "GAMECUBE_NETINFO\r\n";
extern char network_info_unparsed_config_lines[1024];
extern char network_info_config_key_iver[5];
extern char network_info_config_key_cnum[5];
extern char network_info_config_key_mnum[5];
extern char network_info_config_key_bnum[5];
extern char network_info_config_key_nam[4];
extern char network_info_config_key_pan[4];
extern char network_info_config_key_man[4];
extern char network_info_config_key_sgn[4];
extern char network_info_config_key_urn[4];
extern char network_info_config_key_pn[4];
extern char network_info_config_key_li[4];
extern char network_info_config_key_lp[4];
extern char network_info_config_key_d1[4];
extern char network_info_config_key_d2[4];
extern char network_info_config_key_it[4];
extern char network_info_config_key_pxs[4];
extern char network_info_config_key_pxp[4];
extern char network_info_config_key_at[4];
extern char network_info_config_key_dt[4];
extern char network_info_config_key_pa[4];
extern char network_info_config_key_ol[4];
extern char network_info_config_key_od[4];
extern char network_info_config_key_t1[4];
extern char network_info_config_key_t2[4];
extern char network_info_config_key_t3[4];
extern char network_info_config_key_rc[4];
extern char network_info_config_key_ri[4];
extern char network_info_config_key_mi[4];
extern char network_info_config_key_dy[4];
extern char network_info_config_key_py[4];
extern char network_info_config_key_ip[4];
extern char network_info_config_key_snm[4];
extern char network_info_config_key_g1[4];
extern char network_info_config_key_hn[4];
extern char network_info_config_key_mt[4];
extern char network_info_config_key_mr[4];
extern char network_info_config_key_sa[4];
extern char network_info_config_key_sd[4];
extern char network_info_config_key_iv[4];
extern char network_info_config_key_ma[4];
extern char network_info_config_key_ms[4];
extern char network_info_config_key_ps[4];
extern char network_info_config_key_pi[4];
extern char network_info_config_key_pp[4];
extern char network_info_config_key_mn[4];
extern char network_info_config_key_nm[4];
extern char network_info_config_key_cni[4];
extern char network_info_config_key_cnp[4];
extern char network_info_config_key_cmi[4];
extern char network_info_config_key_cmp[4];
extern char network_info_config_key_sg[4];
extern char network_info_config_key_url[4];
extern s32 network_info_config_field_handled;
extern u32 network_info_unparsed_config_length;
#pragma push
#pragma use_lmw_stmw off
#pragma optimization_level 2
#pragma scheduling off
#pragma peephole off
s32 parse_netinfo(char *buf, u32 len, NetworkInfoConfig *config) {
    u32 i;
    u32 start;
    start = 0;
    network_info_unparsed_config_length = 0;
    if (strncmp(buf, network_info_file_header, strlen(network_info_file_header)) != 0) {
        return -1;
    }
    for (i = 4; i < len; i++) {
        if (buf[i] == '\r') {
            if (buf[i + 1] == '\n') {
                parse_network_info_config_line(buf + start, i - start, config);
                start = i + 2;
            }
        }
    }
    return 0;
}
#pragma pop

#pragma push
#pragma peephole off
#pragma scheduling off
s32 parse_network_info_config_line(char *s, u32 n, NetworkInfoConfig *q) {
    char buf[8];
    s32 i;
    network_info_config_field_handled = 0;
    if (n < NETWORK_INFO_CONFIG_KEY_LENGTH) {
        return 0;
    }
    if (s[NETWORK_INFO_CONFIG_KEY_LENGTH] != '=') {
        return 0;
    }
    strncpy(buf, s, NETWORK_INFO_CONFIG_KEY_LENGTH);
    buf[NETWORK_INFO_CONFIG_KEY_LENGTH] = 0;
    i = atoi(&buf[NETWORK_INFO_CONFIG_NAME_LENGTH]);
    if (strncmp(s, network_info_config_key_iver, NETWORK_INFO_CONFIG_KEY_LENGTH) == 0) {
        q->iver = parse_network_info_config_decimal(s, n);
    } else if (strncmp(s, network_info_config_key_cnum, NETWORK_INFO_CONFIG_KEY_LENGTH) == 0) {
        q->cnum = parse_network_info_config_decimal(s, n);
    } else if (strncmp(s, network_info_config_key_mnum, NETWORK_INFO_CONFIG_KEY_LENGTH) == 0) {
        q->mnum = parse_network_info_config_decimal(s, n);
    } else if (strncmp(s, network_info_config_key_bnum, NETWORK_INFO_CONFIG_KEY_LENGTH) == 0) {
        q->bnum = parse_network_info_config_decimal(s, n);
    }
    if (network_info_config_field_handled == 0 && i < ARRAY_COUNT(q->a)) {
        if (strncmp(s, network_info_config_key_nam, NETWORK_INFO_CONFIG_NAME_LENGTH) == 0) {
            copy_network_info_config_string(q->a[i].name, s, n, sizeof(q->a[i].name));
        } else if (strncmp(s, network_info_config_key_pan, NETWORK_INFO_CONFIG_NAME_LENGTH) == 0) {
            q->a[i].pan = parse_network_info_config_decimal(s, n);
        } else if (strncmp(s, network_info_config_key_man, NETWORK_INFO_CONFIG_NAME_LENGTH) == 0) {
            q->a[i].man = parse_network_info_config_decimal(s, n);
        } else if (strncmp(s, network_info_config_key_sgn, NETWORK_INFO_CONFIG_NAME_LENGTH) == 0) {
            q->a[i].sgn = parse_network_info_config_decimal(s, n);
        } else if (strncmp(s, network_info_config_key_urn, NETWORK_INFO_CONFIG_NAME_LENGTH) == 0) {
            q->a[i].urn = parse_network_info_config_decimal(s, n);
        }
    }
    if (network_info_config_field_handled == 0 && i < ARRAY_COUNT(q->b)) {
        if (strncmp(s, network_info_config_key_pn, NETWORK_INFO_CONFIG_NAME_LENGTH) == 0) {
            copy_network_info_config_string(q->b[i].provider_name, s, n, sizeof(q->b[i].provider_name));
        } else if (strncmp(s, network_info_config_key_li, NETWORK_INFO_CONFIG_NAME_LENGTH) == 0) {
            copy_network_info_config_string(q->b[i].login_user, s, n, sizeof(q->b[i].login_user));
        } else if (strncmp(s, network_info_config_key_lp, NETWORK_INFO_CONFIG_NAME_LENGTH) == 0) {
            copy_network_info_config_string(q->b[i].login_password, s, n, sizeof(q->b[i].login_password));
        } else if (strncmp(s, network_info_config_key_d1, NETWORK_INFO_CONFIG_NAME_LENGTH) == 0) {
            q->b[i].dns_server1 = parse_network_info_config_hex(s, n);
        } else if (strncmp(s, network_info_config_key_d2, NETWORK_INFO_CONFIG_NAME_LENGTH) == 0) {
            q->b[i].dns_server2 = parse_network_info_config_hex(s, n);
        } else if (strncmp(s, network_info_config_key_it, NETWORK_INFO_CONFIG_NAME_LENGTH) == 0) {
            q->b[i].it = parse_network_info_config_decimal(s, n);
        } else if (strncmp(s, network_info_config_key_pxs, NETWORK_INFO_CONFIG_NAME_LENGTH) == 0) {
            copy_network_info_config_string(q->b[i].proxy_server, s, n, sizeof(q->b[i].proxy_server));
        } else if (strncmp(s, network_info_config_key_pxp, NETWORK_INFO_CONFIG_NAME_LENGTH) == 0) {
            q->b[i].proxy_port = parse_network_info_config_hex(s, n);
        } else if (strncmp(s, network_info_config_key_at, NETWORK_INFO_CONFIG_NAME_LENGTH) == 0) {
            q->b[i].device_type = parse_network_info_config_decimal(s, n);
        } else if (strncmp(s, network_info_config_key_dt, NETWORK_INFO_CONFIG_NAME_LENGTH) == 0) {
            q->b[i].dial_type = parse_network_info_config_decimal(s, n);
        } else if (strncmp(s, network_info_config_key_pa, NETWORK_INFO_CONFIG_NAME_LENGTH) == 0) {
            q->b[i].pa = parse_network_info_config_decimal(s, n);
        } else if (strncmp(s, network_info_config_key_ol, NETWORK_INFO_CONFIG_NAME_LENGTH) == 0) {
            copy_network_info_config_string(q->b[i].outside_line_number, s, n, sizeof(q->b[i].outside_line_number));
        } else if (strncmp(s, network_info_config_key_od, NETWORK_INFO_CONFIG_NAME_LENGTH) == 0) {
            copy_network_info_config_string(q->b[i].od, s, n, sizeof(q->b[i].od));
        } else if (strncmp(s, network_info_config_key_t1, NETWORK_INFO_CONFIG_NAME_LENGTH) == 0) {
            copy_network_info_config_string(q->b[i].phone_numbers[0], s, n, sizeof(q->b[i].phone_numbers[0]));
        } else if (strncmp(s, network_info_config_key_t2, NETWORK_INFO_CONFIG_NAME_LENGTH) == 0) {
            copy_network_info_config_string(q->b[i].phone_numbers[1], s, n, sizeof(q->b[i].phone_numbers[1]));
        } else if (strncmp(s, network_info_config_key_t3, NETWORK_INFO_CONFIG_NAME_LENGTH) == 0) {
            copy_network_info_config_string(q->b[i].phone_numbers[2], s, n, sizeof(q->b[i].phone_numbers[2]));
        } else if (strncmp(s, network_info_config_key_rc, NETWORK_INFO_CONFIG_NAME_LENGTH) == 0) {
            q->b[i].rc = parse_network_info_config_decimal(s, n);
        } else if (strncmp(s, network_info_config_key_ri, NETWORK_INFO_CONFIG_NAME_LENGTH) == 0) {
            q->b[i].ri = parse_network_info_config_decimal(s, n);
        } else if (strncmp(s, network_info_config_key_mi, NETWORK_INFO_CONFIG_NAME_LENGTH) == 0) {
            copy_network_info_config_string(q->b[i].modem_command, s, n, sizeof(q->b[i].modem_command));
        } else if (strncmp(s, network_info_config_key_dy, NETWORK_INFO_CONFIG_NAME_LENGTH) == 0) {
            q->b[i].ip_set_type = parse_network_info_config_decimal(s, n);
        } else if (strncmp(s, network_info_config_key_py, NETWORK_INFO_CONFIG_NAME_LENGTH) == 0) {
            q->b[i].py = parse_network_info_config_decimal(s, n);
        } else if (strncmp(s, network_info_config_key_ip, NETWORK_INFO_CONFIG_NAME_LENGTH) == 0) {
            q->b[i].ip_address = parse_network_info_config_hex(s, n);
        } else if (strncmp(s, network_info_config_key_snm, NETWORK_INFO_CONFIG_NAME_LENGTH) == 0) {
            q->b[i].subnet_mask = parse_network_info_config_hex(s, n);
        } else if (strncmp(s, network_info_config_key_g1, NETWORK_INFO_CONFIG_NAME_LENGTH) == 0) {
            q->b[i].default_gateway = parse_network_info_config_hex(s, n);
        } else if (strncmp(s, network_info_config_key_hn, NETWORK_INFO_CONFIG_NAME_LENGTH) == 0) {
            copy_network_info_config_string(q->b[i].pc_name, s, n, sizeof(q->b[i].pc_name));
        } else if (strncmp(s, network_info_config_key_mt, NETWORK_INFO_CONFIG_NAME_LENGTH) == 0) {
            q->b[i].mt = parse_network_info_config_decimal(s, n);
        } else if (strncmp(s, network_info_config_key_mr, NETWORK_INFO_CONFIG_NAME_LENGTH) == 0) {
            q->b[i].mr = parse_network_info_config_decimal(s, n);
        }
    }
    if (network_info_config_field_handled == 0 && i < ARRAY_COUNT(q->c)) {
        if (strncmp(s, network_info_config_key_sa, NETWORK_INFO_CONFIG_NAME_LENGTH) == 0) {
            q->c[i].sa = parse_network_info_config_decimal(s, n);
        } else if (strncmp(s, network_info_config_key_sd, NETWORK_INFO_CONFIG_NAME_LENGTH) == 0) {
            q->c[i].sd = parse_network_info_config_decimal(s, n);
        } else if (strncmp(s, network_info_config_key_iv, NETWORK_INFO_CONFIG_NAME_LENGTH) == 0) {
            q->c[i].iv = parse_network_info_config_decimal(s, n);
        } else if (strncmp(s, network_info_config_key_ma, NETWORK_INFO_CONFIG_NAME_LENGTH) == 0) {
            copy_network_info_config_string(q->c[i].mail_address, s, n, sizeof(q->c[i].mail_address));
        } else if (strncmp(s, network_info_config_key_ms, NETWORK_INFO_CONFIG_NAME_LENGTH) == 0) {
            copy_network_info_config_string(q->c[i].mail_server, s, n, sizeof(q->c[i].mail_server));
        } else if (strncmp(s, network_info_config_key_ps, NETWORK_INFO_CONFIG_NAME_LENGTH) == 0) {
            copy_network_info_config_string(q->c[i].pop_server, s, n, sizeof(q->c[i].pop_server));
        } else if (strncmp(s, network_info_config_key_pi, NETWORK_INFO_CONFIG_NAME_LENGTH) == 0) {
            copy_network_info_config_string(q->c[i].pop_id, s, n, sizeof(q->c[i].pop_id));
        } else if (strncmp(s, network_info_config_key_pp, NETWORK_INFO_CONFIG_NAME_LENGTH) == 0) {
            copy_network_info_config_string(q->c[i].pop_password, s, n, sizeof(q->c[i].pop_password));
        } else if (strncmp(s, network_info_config_key_mn, NETWORK_INFO_CONFIG_NAME_LENGTH) == 0) {
            copy_network_info_config_string(q->c[i].mail_name, s, n, sizeof(q->c[i].mail_name));
        }
    }
    if (network_info_config_field_handled == 0 && i < 1) {
        if (strncmp(s, network_info_config_key_nm, NETWORK_INFO_CONFIG_NAME_LENGTH) == 0) {
            q->d[i].nm = parse_network_info_config_decimal(s, n);
        } else if (strncmp(s, network_info_config_key_cni, NETWORK_INFO_CONFIG_NAME_LENGTH) == 0) {
            copy_network_info_config_string(q->d[i].cni, s, n, sizeof(q->d[i].cni));
        } else if (strncmp(s, network_info_config_key_cnp, NETWORK_INFO_CONFIG_NAME_LENGTH) == 0) {
            copy_network_info_config_string(q->d[i].cnp, s, n, sizeof(q->d[i].cnp));
        } else if (strncmp(s, network_info_config_key_cmi, NETWORK_INFO_CONFIG_NAME_LENGTH) == 0) {
            copy_network_info_config_string(q->d[i].cmi, s, n, sizeof(q->d[i].cmi));
        } else if (strncmp(s, network_info_config_key_cmp, NETWORK_INFO_CONFIG_NAME_LENGTH) == 0) {
            copy_network_info_config_string(q->d[i].cmp, s, n, sizeof(q->d[i].cmp));
        }
    }
    if (network_info_config_field_handled == 0 && network_info_unparsed_config_length + n < sizeof(network_info_unparsed_config_lines)) {
        if (strncmp(s, network_info_config_key_sg, NETWORK_INFO_CONFIG_NAME_LENGTH) == 0) {
            copy_network_info_config_string(q->e[i].s, s, n, sizeof(q->e[i].s));
        } else if (strncmp(s, network_info_config_key_url, NETWORK_INFO_CONFIG_NAME_LENGTH) == 0) {
            copy_network_info_config_string(q->f[i].s, s, n, sizeof(q->f[i].s));
        }
    }
    if (network_info_config_field_handled == 0 && network_info_unparsed_config_length + n < sizeof(network_info_unparsed_config_lines)) {
        strncpy(network_info_unparsed_config_lines + network_info_unparsed_config_length, s, n + 2);
        network_info_unparsed_config_length += n + 2;
        network_info_unparsed_config_lines[network_info_unparsed_config_length] = 0;
    }
    return 0;
}
#pragma pop

#pragma push
#pragma peephole off
#pragma scheduling off
s32 parse_network_info_config_decimal(char *s, u32 n) {
    char buf[32];
    s32 r;
    if (n > 32) {
        return 0;
    }
    strncpy(buf, s, n);
    buf[n] = 0;
    r = atoi(&buf[5]);
    network_info_config_field_handled = 1;
    return r;
}
#pragma pop

#pragma push
#pragma peephole off
#pragma scheduling off
s32 parse_network_info_config_hex(char *s, u32 n) {
    char buf[32];
    s32 r;
    if (n > 32) {
        return 0;
    }
    strncpy(buf, s, n);
    buf[n] = 0;
    r = parse_hex_string(&buf[5]);
    network_info_config_field_handled = 1;
    return r;
}
#pragma pop

#pragma push
#pragma optimization_level 2
#pragma scheduling off
#pragma peephole off
s32 copy_network_info_config_string(char *dest, char *line, u32 num, u32 size) {
    if (num <= 4) {
        *dest = 0;
    } else {
        num -= 5;
        if (num > size) {
            strncpy(dest, line + 5, size);
            char c = dest[size - 1];
            if ((u8)c >= 0x80) {
                dest[size - 1] = 0;
            }
        } else {
            strncpy(dest, line + 5, num);
        }
    }
    network_info_config_field_handled = 1;
    return 0;
}
#pragma pop

extern NetworkInfoCipherPoolBinding network_info_cipher_pool_binding;
extern NetworkInfoCipherWorkspace network_info_cipher_workspace;

#pragma push
#pragma scheduling off
#pragma peephole off
#pragma optimization_level 2
s32 parse_hex_string(char *s) {
    char c;
    s32 i;
    s32 v;
    v = 0;
    i = 0;
    while ((c = s[i]) >= '0' && c <= 'f') {
        if (c >= '0' && c <= '9') {
            v = c + (v << 4);
            v -= '0';
        } else if (c >= 'a' && c <= 'f') {
            v = c + (v << 4);
            v -= 'a' - 10;
        } else if (c >= 'A' && c <= 'F') {
            v = c + (v << 4);
            v -= 'A' - 10;
        }
        i++;
    }
    return v;
}
#pragma pop

#pragma push
#pragma use_lmw_stmw off
#pragma scheduling off
s32 decode_network_info_payload(u8 *key_data, u8 *payload, u32 size, NetworkInfoConfig *config) {
    u32 *key;
    u32 i;
    s32 r;
    bind_network_info_cipher_pool((u32 *)&network_info_cipher_workspace, 1);
    key = allocate_network_info_cipher_key(key_data);
    for (i = 0; i < size; i += 16) {
        if (decrypt_network_info_cipher_blocks(key, payload + i, 16, payload + i) != 0) {
            return -1;
        }
    }
    r = parse_netinfo((char *)payload, size, config);
    release_network_info_cipher_key(key);
    clear_network_info_cipher_pool();
    return r;
}
#pragma pop

#pragma push
#pragma scheduling off
#pragma peephole off
#pragma optimization_level 2
void copy_network_info_cipher_block(u32 *dst, u32 *src) {
    s32 i;
    for (i = 0; i < 4; i++, dst++, src++) {
        *dst = *src;
    }
}
#pragma pop

#pragma push
#pragma scheduling off
#pragma peephole off
#pragma optimization_level 2
void decrypt_network_info_cipher_round(u32 *key, u32 *block) {
    u32 t = block[3];
    block[3] = ~(block[0] ^ ((key[1] - block[1]) >> 1));
    block[0] = key[3] ^ block[1];
    block[1] = ~(block[2] ^ ((key[2] + t) >> 1));
    block[2] = key[0] ^ t;
}
#pragma pop

#pragma push
#pragma scheduling off
#pragma peephole off
#pragma optimization_level 2
void decrypt_network_info_cipher_block(u32 *key, NetworkInfoCipherBlock *src, NetworkInfoCipherBlock *dst) {
    u32 block[4];
    s32 i;
    copy_network_info_cipher_block(block, (u32 *)src);
    for (i = 4; i > 0; i--) {
        decrypt_network_info_cipher_round(key + (i - 1) * 4 + 1, block);
    }
    copy_network_info_cipher_block((u32 *)dst, block);
}
#pragma pop

#pragma push
#pragma scheduling off
#pragma optimization_level 1
void bind_network_info_cipher_pool(u32 *p, s32 n) {
    network_info_cipher_pool_binding.pool = p;
    if (n > 16) {
        n = 16;
    }
    *network_info_cipher_pool_binding.pool = n << 16;
}
#pragma pop

#pragma push
#pragma scheduling off
#pragma peephole off
#pragma optimization_level 2
void clear_network_info_cipher_pool(void) {
    *network_info_cipher_pool_binding.pool = 0;
    network_info_cipher_pool_binding.pool = 0;
}
#pragma pop

#pragma push
#pragma use_lmw_stmw off
#pragma scheduling off
#pragma peephole off
#pragma optimization_level 2
s32 decrypt_network_info_cipher_blocks(u32 *key, u8 *src, s32 len, u8 *dst) {
    s32 i;
    NetworkInfoCipherBlock *p;
    NetworkInfoCipherBlock *q;
    if (key == NULL) {
        return -1;
    }
    if ((len & 0xF) != 0) {
        return -2;
    }
    p = (NetworkInfoCipherBlock *)src;
    q = (NetworkInfoCipherBlock *)dst;
    for (i = 0; i < (len >> 4); i++) {
        decrypt_network_info_cipher_block(key, (NetworkInfoCipherBlock *)(p++), (NetworkInfoCipherBlock *)(q++));
    }
    return 0;
}
#pragma pop

#pragma push
#pragma scheduling off
#pragma peephole off
#pragma optimization_level 2
u32 *allocate_network_info_cipher_key(u8 *key_data) {
    s32 i;
    u32 *b;
    u32 *a;
    s32 n;
    NetworkInfoCipherKey *slot;
    n = *network_info_cipher_pool_binding.pool >> 16;
    for (i = 0; i <= n; i++) {
        if (i == n) {
            return NULL;
        }
        if ((*network_info_cipher_pool_binding.pool & (1 << i)) == 0) {
            *network_info_cipher_pool_binding.pool |= 1 << i;
            break;
        }
    }
    slot = &((NetworkInfoCipherPoolView *)network_info_cipher_pool_binding.pool)->slots[i];
    slot->bit = 1 << i;
    copy_network_info_cipher_block(slot->keys[0], (u32 *)key_data);
    for (i = 0; i < 3; i++) {
        a = slot->keys[i];
        b = slot->keys[i + 1];
        b[1] = ~((a[1] + a[3]) >> 1) + ~((a[0] - a[2]) << 1);
        b[2] = ~((a[2] + a[3]) >> 1) + ~((a[0] - a[1]) << 1);
        b[3] = ~((a[1] + a[2]) >> 1) + ~((a[0] - a[3]) << 1);
        b[0] = ~((a[2] + a[0]) >> 1) + ~((a[1] - a[3]) << 1);
    }
    return &slot->bit;
}
#pragma pop

#pragma push
#pragma scheduling off
#pragma peephole off
#pragma optimization_level 2
void release_network_info_cipher_key(u32 *mask) {
    *network_info_cipher_pool_binding.pool &= ~*mask;
}
#pragma pop

NetworkInfoCipherWorkspace network_info_cipher_workspace;
char network_info_unparsed_config_lines[1024];
s32 network_info_config_field_handled;
u32 network_info_unparsed_config_length;
NetworkInfoCipherPoolBinding network_info_cipher_pool_binding;
char network_info_config_key_iver[5] = "IVER";
char network_info_config_key_cnum[5] = "CNUM";
char network_info_config_key_mnum[5] = "MNUM";
char network_info_config_key_bnum[5] = "BNUM";
char network_info_config_key_nam[4] = "NAM";
char network_info_config_key_pan[4] = "PAN";
char network_info_config_key_man[4] = "MAN";
char network_info_config_key_sgn[4] = "SGN";
char network_info_config_key_urn[4] = "URN";
char network_info_config_key_pn[4] = "PN_";
char network_info_config_key_li[4] = "LI_";
char network_info_config_key_lp[4] = "LP_";
char network_info_config_key_d1[4] = "D1_";
char network_info_config_key_d2[4] = "D2_";
char network_info_config_key_it[4] = "IT_";
char network_info_config_key_pxs[4] = "PXS";
char network_info_config_key_pxp[4] = "PXP";
char network_info_config_key_at[4] = "AT_";
char network_info_config_key_dt[4] = "DT_";
char network_info_config_key_pa[4] = "PA_";
char network_info_config_key_ol[4] = "OL_";
char network_info_config_key_od[4] = "OD_";
char network_info_config_key_t1[4] = "T1_";
char network_info_config_key_t2[4] = "T2_";
char network_info_config_key_t3[4] = "T3_";
char network_info_config_key_rc[4] = "RC_";
char network_info_config_key_ri[4] = "RI_";
char network_info_config_key_mi[4] = "MI_";
char network_info_config_key_dy[4] = "DY_";
char network_info_config_key_py[4] = "PY_";
char network_info_config_key_ip[4] = "IP_";
char network_info_config_key_snm[4] = "SNM";
char network_info_config_key_g1[4] = "G1_";
char network_info_config_key_hn[4] = "HN_";
char network_info_config_key_mt[4] = "MT_";
char network_info_config_key_mr[4] = "MR_";
char network_info_config_key_sa[4] = "SA_";
char network_info_config_key_sd[4] = "SD_";
char network_info_config_key_iv[4] = "IV_";
char network_info_config_key_ma[4] = "MA_";
char network_info_config_key_ms[4] = "MS_";
char network_info_config_key_ps[4] = "PS_";
char network_info_config_key_pi[4] = "PI_";
char network_info_config_key_pp[4] = "PP_";
char network_info_config_key_mn[4] = "MN_";
char network_info_config_key_nm[4] = "NM_";
char network_info_config_key_cni[4] = "CNI";
char network_info_config_key_cnp[4] = "CNP";
char network_info_config_key_cmi[4] = "CMI";
char network_info_config_key_cmp[4] = "CMP";
char network_info_config_key_sg[4] = "SG_";
char network_info_config_key_url[4] = "URL";
