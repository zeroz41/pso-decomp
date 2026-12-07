#ifndef NTINF_NETWORKINFOCODEC_H
#define NTINF_NETWORKINFOCODEC_H

#include "types.h"
#include <stddef.h>

// One record per GAMECUBE_NETINFO section; each field's comment names its key (NAM0=, PN_0=, SA_0=, ...).
typedef struct NetworkInfoNamedConfig {
    char name[32];
    s16 pan, man, sgn, urn;
} NetworkInfoNamedConfig;

typedef struct NetworkInfoConnectionConfig {
    char provider_name[32];          // PN
    char login_user[128];            // LI
    char login_password[32];         // LP
    s32 dns_server1;                 // D1
    s32 dns_server2;                 // D2
    s32 it;                          // IT
    char proxy_server[64];           // PXS
    u16 proxy_port;                  // PXP
    s16 device_type;                 // AT: 1 modem, 4 broadband
    u8 dial_type;                    // DT: 0 tone, 1 pulse
    u8 pa;                           // PA
    u8 pad112[2];
    char outside_line_number[16];    // OL
    char od[16];                     // OD
    char phone_numbers[3][32];       // T1, T2, T3
    s16 rc;                          // RC
    s16 ri;                          // RI
    char modem_command[32];          // MI
    u8 ip_set_type;                  // DY: 0 DHCP, 1 PPPoE, otherwise a fixed address
    u8 py;                           // PY
    u8 pad1BA[2];
    s32 ip_address;                  // IP
    s32 subnet_mask;                 // SNM
    s32 default_gateway;             // G1
    char pc_name[64];                // HN
    s32 mt;                          // MT
    s32 mr;                          // MR
} NetworkInfoConnectionConfig;

typedef struct NetworkInfoMailConfig {
    u8 sa;                           // SA
    u8 sd;                           // SD
    s16 iv;                          // IV
    char mail_address[64];           // MA
    char mail_server[64];            // MS
    char pop_server[64];             // PS
    char pop_id[32];                 // PI
    char pop_password[32];           // PP
    char mail_name[32];              // MN
} NetworkInfoMailConfig;

typedef struct NetworkInfoCredentialConfig {
    u8 nm;
    u8 pad01[3];
    char cni[32];
    char cnp[32];
    char cmi[32];
    char cmp[32];
} NetworkInfoCredentialConfig;

typedef struct NetworkInfoConfigText400 {
    char s[400];
} NetworkInfoConfigText400;

typedef struct NetworkInfoConfigText256 {
    char s[256];
} NetworkInfoConfigText256;

typedef struct NetworkInfoConfig {
    u16 iver;
    s16 cnum;
    s16 mnum;
    s16 bnum;
    NetworkInfoNamedConfig a[6];
    NetworkInfoConnectionConfig b[6];
    NetworkInfoMailConfig c[6];
    NetworkInfoCredentialConfig d[1];
    NetworkInfoConfigText400 e[2];
    NetworkInfoConfigText256 f[2];
} NetworkInfoConfig;

struct NetworkInfoCipherBlock { u8 b[16]; };

struct NetworkInfoCipherKey { u32 bit; u32 keys[4][4]; };

struct NetworkInfoCipherPoolView { u32 mask; NetworkInfoCipherKey slots[16]; };

struct NetworkInfoCipherWorkspace {
    u32 capacity_and_used_mask;
    NetworkInfoCipherKey first_key;
    u8 pad_48[0xD8];
};
struct NetworkInfoCipherPoolBinding {
    u32 *pool;
    u32 pad_04;
};
LAYOUT_ASSERT(NetworkInfoCipherBlockExtent, sizeof(NetworkInfoCipherBlock) == 0x10);
LAYOUT_ASSERT(NetworkInfoCipherKeyExtent, sizeof(NetworkInfoCipherKey) == 0x44);
LAYOUT_ASSERT(NetworkInfoCipherWorkspaceExtent, sizeof(NetworkInfoCipherWorkspace) == 0x120);
LAYOUT_ASSERT(NetworkInfoCipherPoolBindingExtent, sizeof(NetworkInfoCipherPoolBinding) == 8);

LAYOUT_ASSERT(NetworkInfoNamedConfigExtent, sizeof(NetworkInfoNamedConfig) == 0x28);
LAYOUT_ASSERT(NetworkInfoConnectionConfigExtent, sizeof(NetworkInfoConnectionConfig) == 0x210);
LAYOUT_ASSERT(NetworkInfoMailConfigExtent, sizeof(NetworkInfoMailConfig) == 0x124);
LAYOUT_ASSERT(NetworkInfoCredentialConfigExtent, sizeof(NetworkInfoCredentialConfig) == 0x84);
LAYOUT_ASSERT(NetworkInfoConfigExtent, sizeof(NetworkInfoConfig) == 0x19D4);
LAYOUT_ASSERT(NetworkInfoConfigConnectionOffset, offsetof(NetworkInfoConfig, b) == 0xF8);
LAYOUT_ASSERT(NetworkInfoConfigMailOffset, offsetof(NetworkInfoConfig, c) == 0xD58);
LAYOUT_ASSERT(NetworkInfoConfigCredentialOffset, offsetof(NetworkInfoConfig, d) == 0x1430);
LAYOUT_ASSERT(NetworkInfoConfigText400Offset, offsetof(NetworkInfoConfig, e) == 0x14B4);
LAYOUT_ASSERT(NetworkInfoConfigText256Offset, offsetof(NetworkInfoConfig, f) == 0x17D4);

// A config line is a key, '=' and the value. Every key is four characters; a slot key is a
// three-character name (padded with '_') followed by the slot digit.
enum network_info_config_key_length {
    NETWORK_INFO_CONFIG_NAME_LENGTH = 3,
    NETWORK_INFO_CONFIG_KEY_LENGTH = 4,
};

s32 parse_netinfo(char *text, u32 size, NetworkInfoConfig *config);
s32 parse_network_info_config_line(char *s, u32 n, NetworkInfoConfig *q);
s32 decode_network_info_payload(u8 *key_data, u8 *payload, u32 size, NetworkInfoConfig *config);

u32 *allocate_network_info_cipher_key(u8 *key_data);
void bind_network_info_cipher_pool(u32 *p, s32 n);
void clear_network_info_cipher_pool(void);
void copy_network_info_cipher_block(u32 *dst, u32 *src);
s32 copy_network_info_config_string(char *dest, char *line, u32 num, u32 size);
void decrypt_network_info_cipher_block(u32 *key, NetworkInfoCipherBlock *src, NetworkInfoCipherBlock *dst);
s32 decrypt_network_info_cipher_blocks(u32 *key, NetworkInfoCipherBlock *src, s32 len, NetworkInfoCipherBlock *dst);
void decrypt_network_info_cipher_round(u32 *key, u32 *block);
s32 parse_hex_string(char *s);
s32 parse_network_info_config_decimal(char *s, u32 n);
s32 parse_network_info_config_hex(char *s, u32 n);
void release_network_info_cipher_key(u32 *mask);

#endif
