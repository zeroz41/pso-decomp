#ifndef PSO_NETWORK_NETWORKSETTINGS_H
#define PSO_NETWORK_NETWORKSETTINGS_H

#include "types.h"

// The account settings init_work reads from the network configuration. init_work clears the whole record
// first.
struct AccountConfigRecord {
    s32 f0;
    char login_user[128];
    char login_password[32];
    char phone[3][64];
    u32 dns1;
    u32 dns2;
    char mail_address[32];
    char mail_server[64];
    char pop_server[64];
    char pop_user[32];
    char pop_password[32];
    u8 pad[0x270 - 0x24C];
};

LAYOUT_ASSERT(AccountConfigRecordSize, sizeof(AccountConfigRecord) == 0x270);

// The broadband adapter settings init_struct reads from the network configuration.
struct LanConfigRecord {
    s32 f0;
    s32 connection_type; /* 0 DHCP, 1 PPPoE, otherwise a fixed address */
    char ppp_user[128];
    char ppp_password[32];
    s32 ip_addr;
    s32 netmask;
    s32 fB0;
    s32 dns1;
    s32 dns2;
    s32 gateway;
    s32 fC0;
    char dhcp_hostname[64];
    char domain[64];
    char mail_name[32];
    char mail_address[64];
    char pop_server[64];
    char pop_user[32];
    char pop_password[32];
    u8 pad_224[0x20];
    u16 proxy_port;
    u8 pad[0x26C - 0x246];
};

s32 load_network_info(void);
s32 init_struct(LanConfigRecord *info);
s32 init_work(s32 unused, AccountConfigRecord *info);

extern void *network_info_work;
extern u16 network_config_open;
extern int network_lease_time; /* the DHCP lease time NetworkConnect keeps */
BOOL read_dial_prefix(char *dst);

// The adapter has_network_adapter(mode) asks for: 1 when a modem (NETWORK_ADAPTER_MODEM) or, for any other mode, a
// broadband adapter (NETWORK_ADAPTER_BROADBAND; NETWORK_ADAPTER_BROADBAND_CONFIG too, though it is never reported)
// is connected.
enum network_adapter_mode {
    NETWORK_ADAPTER_MODE_MODEM = 1,
    NETWORK_ADAPTER_MODE_BROADBAND = 4,
};

s32 has_network_adapter(s32 mode);

// network_info_flags: set once load_network_info has read a network settings file (is_network_info_loaded).
enum network_info_flag { NETWORK_INFO_FLAG_LOADED = 0x1 };

int is_network_info_loaded(void);

// 1 when the broadband configuration's connection type is 1 (PPPoE).
s32 is_pppoe_selected();
s32 is_dhcp_selected(void);

s32 is_network_adapter_unrecognized();
s32 has_broadband_adapter(void);

struct LoadNetworkInfoIds {
    s32 v[2];
};

struct LoadNetworkInfoBuf {
    s32 hdr;
    char name[160];
    s8 x[0x270 - 0xA4];
};

s32 is_tone_dialing();

#endif
