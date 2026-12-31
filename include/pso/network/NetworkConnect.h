#ifndef PSO_NETWORK_NETWORKCONNECT_H
#define PSO_NETWORK_NETWORKCONNECT_H

#include "types.h"

struct PhoneNumber {
    char number[32];
};

// A dial-up account (the login fields of a network settings entry); load_network_configs fills three of them, [2] is the modem account.
struct AccountEntry {
    char login_user[128];
    char login_password[32];
    PhoneNumber phone[3]; /* dial-up numbers (get_modem_phone_number, connect_modem) */
    char mail_address[64];
    char mail_server[64];
    char pop_server[64];
    u32 dns1; /* primary DNS server address (set_dns_servers) */
    u32 dns2; /* secondary DNS server address */
    s32 valid;
};

// The broadband connection settings run_connect_sequence brings the adapter up with.
struct NetworkConfig {
    s32 connection_type;
    s32 local_ip;
    s32 netmask;
    s32 fC;
    s32 dns_server1;
    s32 dns_server2;
    s32 gateway;
    char dhcp_hostname[32];
    char domain[64];
    char ppp_user[128];
    char ppp_password[32];
    u16 proxy_port;
    s32 valid; /* 1 once load_network_configs read the settings */
};

LAYOUT_ASSERT(NetworkConfig_size, sizeof(NetworkConfig) == 0x124);

// What init_network_and_connect returns and TAdDialingGC shows (set_dial_result). The quoted texts are the
// TEXT_GROUP_CONNECTION_MESSAGES lines of TAdDialingGC::update_status_display.
enum connect_result {
    CONNECT_RESULT_OK = 0,
    CONNECT_RESULT_NO_MODEM_SETTINGS = 1,      // "(No.004) ... Confirm that Web Mode setting is complete."
    CONNECT_RESULT_PPP_INIT_FAILED = 2,        // "(No.005) ... PPP open error."
    CONNECT_RESULT_NO_PHONE_NUMBER = 3,        // "(No.006) ... No Carrier. Please check your dial-up phone number."
    CONNECT_RESULT_PPP_FAILED = 4,             // "(No.008) Attempt to connect to the server has failed. ..."
    CONNECT_RESULT_NO_LINE = 5,                // link reason 3: "(No.007) ... please check your phone line ..."
    CONNECT_RESULT_NO_MODEM_ADAPTER = 6,       // "(No.009) ... If you have a modem adapter, ..."
    CONNECT_RESULT_LINE_BUSY = 7,              // link reason 2: "(No.003) The line is busy. ..."
    CONNECT_RESULT_LOGIN_REJECTED = 8,         // link reason 6: "(No.012) ... User Name and/or Password ... incorrect."
    CONNECT_RESULT_DEVICE_ERROR = 9,           // "(No.013) ... make sure everything is properly connected. ..."
    CONNECT_RESULT_DEVICE_ERROR_UNUSED = 10,   // shows the DEVICE_ERROR text
    CONNECT_RESULT_DNS_FAILED = 11,            // "(No.014) ... Failed to connect to DNS."
    CONNECT_RESULT_DHCP_FAILED = 12,           // "(No.015) ... Failed to retrieve IP address from DHCP."
    CONNECT_RESULT_BAD_IP_ADDRESS = 13,        // "(No.016) ... IP address is incorrect."
    CONNECT_RESULT_NO_BROADBAND_SETTINGS = 14, // shows the (No.004) text
    CONNECT_RESULT_LINK_TIMEOUT = 15,          // "(No.018) ... make sure that your network cable ..."
    CONNECT_RESULT_CANCELLED = 16,             // B or the cancel key: "(No.002) Disconnect."
    CONNECT_RESULT_RESET = 17,                 // a reset request
};

// --- C functions defined in NetworkConnect.cpp ---
void network_shutdown_stub(void);
int has_modem_adapter(void);
connect_result apply_static_network_config(s32 *netmask);
s32 apply_dhcp_network_config(s32 *netmask); // connect_result
s32 should_try_next_phone_number(u32 result);
int get_phone_number_count(void);
void get_local_ip_address(s32 *out_addr);
connect_result init_network_and_connect(void);
void disconnect_lan(void);
char *get_ppp_password(void);
char *get_modem_login_password(void);
char *get_account_login_password(s32 idx);
void copy_ip_address(u32 *dst, const u32 *src);
s32 TelephoneDisconnect(void);
connect_result connect_with_any_phone_number(s32 id);
// What follows the online character save: 0 asks the server for the time, 1 and 2 show
// TEXT_ONLINE_MESSAGES_BEHAVIOR_CAUTION or _WARNING (No.109 / No.110) and close the lobby (LOBBY_STATE_MESSAGE).
// Always 0 in this build.
int get_post_save_lobby_action();
connect_result connect_modem(s32 idx, s16 id);
connect_result connect_pppoe(s32 *out_value);
void set_network_lease_time(s32 seconds);
void clear_network_lease_time(void);
AccountEntry *get_account_entry(int idx);
void get_link_state(s16 *state, s16 *reason);
int CableConnectCheck();
char *get_modem_phone_number(s32 idx);
s32 poll_connect();
void remove_default_route();
void set_default_gateway(s32 gateway);
s32 query_task_active();
int get_link_status_value();
void NetworkDisconnect();
void flush_pending_flags();
connect_result run_connect_sequence();
char *get_dialing_phone_number();
void set_ppp_password(const char *src);
void load_network_configs();
void teardown_dns();
connect_result set_dns_servers();
void init_account_entries();
char *get_ppp_password_buffer(void);

// --- end of C functions

// Allocates the network configuration work buffer and loads the saved settings (NetworkSettings.cpp).
void init_network_settings();

// net_session_mode: init_account_entries picks broadband when has_broadband_adapter finds one;
// init_network_and_connect and NetworkDisconnect run the PPP dial-up or the LAN sequence by it.
enum net_session_mode_id {
    NET_SESSION_MODEM = 0,
    NET_SESSION_BROADBAND = 1,
};

extern net_session_mode_id net_session_mode;

// connect_pending_flags: what the connect sequence has started and the disconnect functions still have to undo
// (remove_default_route, ppp_term, avetcp_term, DHCP_release, loopback_shutdown, dix_term, arp_term). LINK_UP is set
// once poll_connect found the broadband link; CableConnectCheck then keeps checking it.
enum connect_pending_flag {
    CONNECT_PENDING_LINK_UP = 0x01,
    CONNECT_PENDING_DEFAULT_ROUTE = 0x02,
    CONNECT_PENDING_PPP = 0x04,
    CONNECT_PENDING_AVETCP = 0x08,
    CONNECT_PENDING_DHCP = 0x10,
    CONNECT_PENDING_LOOPBACK = 0x20,
    CONNECT_PENDING_DIX = 0x40,
    CONNECT_PENDING_ARP = 0x80,
};

extern s32 connect_pending_flags;
// The interface record run_connect_sequence and connect_modem hand if_config: IPv4, the local address,
// the netmask (0 over the modem), no broadcast address.
extern struct IfAddrRecord lobby_if_config;
extern NetworkConfig network_config;

extern s32 blocking_vsync_render_only;
#endif
