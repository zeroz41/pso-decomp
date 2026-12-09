#include "types.h"
#include "pso/network/TLobby.h"
#include "pso/network/NetworkConnect.h"
#include "pso/system/scene/OnlineLobbyScene.h"
#include "pso/network/NetworkSettings.h"
#include <avetcp/PppApi.h>
#include <avetcp/NetStack.h>
#include <avetcp/NetApi.h>
#include <avetcp/NetworkRuntime.h>
#include <avetcp/NetworkTransport.h>
#include <avetcp/NetworkMessageTransport.h>
#include <avetcp/NetworkPacketPool.h>
#include <avetcp/NetDhcp.h>
#include <avetcp/NetArp.h>
#include <avetcp/NetDns.h>
#include <avetcp/NetIpv6Route.h>
#include <ntinf/NetworkInfoLoader.h>
#include <avetcp/ModemSession.h>
#include <ntinf/NetworkInfoEntry.h>
#include <string.h>
#include <string.h>
#include "pso/system/memory.h"
#include "pso/ui/keyboard/TKeyBoardControl.h"
#include "pso/system/ControllerInputState.h"
#include "pso/system/ControllerInput.h"
#include <dolphin/os/OSError.h>
#include "pso/player/LocalClientId.h"
#include "pso/ui/frontend/TAdEnterPPPPassGC.h"
#include "pso/system/KeyboardKey.h"

s32 lobby_local_ip_addr;
s32 lobby_dns_server_addr;
s32 lobby_dns_server_addr2;
s32 lobby_gateway_addr;
s32 lbl_805D56E8;
s32 lobby_dhcp_lease_time;
s32 lobby_dhcp_renew_time;
s32 lobby_dhcp_rebind_time;
s32 connect_pending_flags;
s32 lobby_default_gateway;
u8 *avetcp_work_area;
net_session_mode_id net_session_mode;
int phone_number_index;
s32 dns_initialized;
s32 lobby_connect_active_flag;
s32 lbl_805D5714;
s32 blocking_vsync_render_only;

s32 lobby_net_session_id = -1;

IfAddrRecord lobby_if_config;
u32 dhcp_work_buffer[368];
char lobby_dns_domain[256];
AccountEntry lobby_account_entries[3];
NetworkConfig network_config;
__declspec(section ".data") s32 lobby_network_info_loaded[2];
char modem_login_password[32];
char account_login_password_copy[32];
u8 lbl_8050CE54[276];

char *get_ppp_password_buffer(void) {
    return ppp_password_buffer;
}

void clear_network_lease_time(void) {
    network_lease_time = 0;
}

void set_network_lease_time(s32 seconds) {
    network_lease_time = seconds;
}

void init_account_entries() {
    memset(&lobby_account_entries[0], 0, sizeof(AccountEntry));
    memset(&lobby_account_entries[1], 0, sizeof(AccountEntry));
    memset(&lobby_account_entries[2], 0, sizeof(AccountEntry));
    lobby_account_entries[0].valid = 0;
    lobby_account_entries[1].valid = 0;
    lobby_account_entries[2].valid = 0;
    lbl_805D5714 = 0;
    net_session_mode = NET_SESSION_MODEM;
    connect_pending_flags = 0;
    if (has_broadband_adapter() != 0) {
        net_session_mode = NET_SESSION_BROADBAND;
    }
    load_network_configs();
    memset(modem_login_password, 0, sizeof(modem_login_password));
    strncpy(modem_login_password, lobby_account_entries[2].login_password, sizeof(modem_login_password) - 1);
    memset(account_login_password_copy, 0, sizeof(account_login_password_copy));
    strncpy(account_login_password_copy, lobby_account_entries[0].login_password,
            sizeof(account_login_password_copy) - 1);
}

void network_shutdown_stub(void) {}

connect_result connect_with_any_phone_number(s32 id) {
    s32 count;
    connect_result result;
    char name[129];
    result = CONNECT_RESULT_PPP_FAILED;
    count = get_phone_number_count();
    for (phone_number_index = 0; phone_number_index < count; phone_number_index++) {
        memset(name, 0, sizeof(name));
        strncpy(name, get_modem_phone_number(phone_number_index), sizeof(name));
        if (name[0] != 0) {
            result = connect_modem(phone_number_index, id);
            if (!should_try_next_phone_number(result)) {
                return result;
            }
        }
    }
    return result;
}

/* Modem dial-up connection to phone number idx of the modem account (AT+MS=V34 init command,
   or the one stored by get_network_config_modem_command). */
connect_result connect_modem(s32 idx, s16 id) {
    NetConnectCfg cfg;
    ModemConfig modem;
    NetLinkStatus status;
    NetLinkStatus final_status;
    char dial_prefix[32];
    char response[256];
    char command[256];
    s16 state;
    s16 reason;
    NetWaitParam stop;
    s32 cancel;
    connect_result result;
    s32 countdown;
    s32 len;
    s32 n;

    if (has_network_adapter(NETWORK_ADAPTER_MODE_MODEM) == 0) {
        return CONNECT_RESULT_NO_MODEM_ADAPTER;
    }
    if (lobby_account_entries[2].valid == 0) {
        return CONNECT_RESULT_NO_MODEM_SETTINGS;
    }
    if (lobby_network_info_loaded[1] == 0) {
        return CONNECT_RESULT_NO_MODEM_SETTINGS;
    }
    if (lobby_account_entries[2].phone[idx].number[0] == 0) {
        return CONNECT_RESULT_NO_PHONE_NUMBER;
    }
    lobby_net_session_id = id;
    if (id == -1) {
        return CONNECT_RESULT_PPP_INIT_FAILED;
    }
    modem.send_init = 1;
    modem.dial = 1;
    modem.wait_connect = 1;
    modem.hangup = 0;
    modem.numeric_result = 0;
    modem.tone_dial_command = 0;
    modem.pulse_dial_command = 0;
    modem.answer_command = 0;
    modem.ok_response = 0;
    modem.connect_response = 0;
    modem.busy_response = 0;
    modem.error_response = 0;
    modem.delayed_response = 0;
    modem.no_carrier_response = 0;
    modem.no_dialtone_response = 0;
    modem.ring_response = 0;
    modem.terminator = '\r';
    modem.init_script = 0;
    modem.dial_script = 0;
    modem.hangup_script = 0;
    modem.modem_name = "B5";
    len = strlen("AT+MS=V34");
    memset(command, 0, sizeof(command));
    strncpy(command, "AT+MS=V34", len);
    command[len] = '\r';
    command[len + 1] = '\0';
    modem.init_count = 1;
    modem.init_command = command;
    memset(response, 0, sizeof(response));
    switch (get_network_config_modem_command(response, sizeof(response))) {
    case 0:
        memset(command, 0, sizeof(command));
        n = strlen(response);
        if (n < 254) {
            if (n != 0) {
                strncpy(command, response, n);
                command[n] = '\r';
                command[n + 1] = '\0';
                modem.init_count = 1;
                modem.init_command = command;
            } else {
                len = strlen("AT+MS=V34");
                memset(command, 0, sizeof(command));
                strncpy(command, "AT+MS=V34", len);
                command[len] = '\r';
                command[len + 1] = '\0';
                modem.init_count = 1;
                modem.init_command = command;
            }
        }
        break;
    case -1:
    case -2:
    case -3:
    case -5:
        return CONNECT_RESULT_DEVICE_ERROR;
    case -4:
    default:
        break;
    }
    modem.ms_mode = 2;
    modem.error_correction = 0;
    modem.compression = 0;
    ppp_set_modem_property(&modem);
    cfg.flags = 1;
    cfg.wait = 0;
    cfg.user = lobby_account_entries[2].login_user;
    if (*get_modem_login_password() == 0) {
        cfg.password = get_ppp_password_buffer();
    } else {
        cfg.password = modem_login_password;
    }
    cfg.phone_number = get_modem_phone_number(idx);
    cfg.callback = 0;
    cfg.ip_mode = 4;
    cfg.transport_settings[0] = 6;
    cfg.transport_settings[1] = 0;
    cfg.transport_settings[2] = 0;
    cfg.transport_settings[3] = 3;
    cfg.transport_settings[4] = 1;
    if (is_tone_dialing()) {
        cfg.modem.type = 0;
    } else {
        cfg.modem.type = 1;
    }
    cfg.modem.timeout = 90;
    cfg.modem.pad_6 = 0;
    cfg.modem.pad_8 = 20;
    if (read_dial_prefix(dial_prefix) != 0) {
        cfg.modem.has_arg = 1;
        cfg.modem.arg = dial_prefix;
    } else {
        cfg.modem.has_arg = 0;
        cfg.modem.arg = 0;
    }
    cfg.auth_mode = 4;
    cfg.mtu = 1500;
    cfg.start_tick = 0x12345678;
    cfg.no_acfc = 0;
    cfg.no_pfc = 0;
    cfg.vj_disabled = 1;
    cfg.addr_local = 0;
    cfg.addr_peer = 0;
    cfg.dns_local_primary = 0;
    cfg.dns_local_secondary = 0;
    cfg.dns_peer_primary = 0;
    cfg.dns_peer_secondary = 0;
    ppp_start(&cfg);
    connect_pending_flags |= CONNECT_PENDING_PPP;
    state = -1;
    cancel = 0;
    result = CONNECT_RESULT_CANCELLED;
    countdown = 0;
    do {
        if (countdown == 0) {
            if (test_pressed_buttons_packed(&controller_input_state.controllers[0], BUTTON_B) ||
                keyboard_read_key_checked(KEYBOARD_KEY_ESC) != 0) {
                cancel = 1;
                result = CONNECT_RESULT_CANCELLED;
            }
            if (static_cast<s8>(poll_reset_request()) != 0) {
                cancel = 1;
                result = CONNECT_RESULT_RESET;
            }
        } else {
            countdown--;
        }
        get_link_state(&state, &reason);
        if (state == PPP_LINK_DISCONNECTED || state == PPP_LINK_FAIL || state == PPP_LINK_ESTABLISHED) {
            break;
        }
        if (cancel != 0) {
            break;
        }
        send_and_handle();
    } while (state != PPP_LINK_ESTABLISHED);
    if (state == PPP_LINK_ESTABLISHED && cancel == 0) {
        ppp_stat(&status);
        lobby_if_config.family = 4;
        lobby_if_config.ipv4.addr = status.addr_local;
        lobby_if_config.ipv4.mask = 0;
        lobby_if_config.ipv4.broadcast = 0;
        if_config((s16)lobby_net_session_id, &lobby_if_config);
        set_default_gateway(status.addr_local);
        lobby_dns_server_addr = status.dns_local_primary;
        lobby_dns_server_addr2 = status.dns_local_secondary;
        return set_dns_servers();
    }
    lobby_net_session_id = -1;
    stop.wait = 0;
    ppp_stop(&stop);
    do {
        ppp_stat(&final_status);
        send_and_handle();
    } while (final_status.state != PPP_LINK_UNUSED);
    if (cancel != 0) {
        return result;
    }
    switch (reason) {
    case PPP_ERROR_NO_DIAL_TONE:
        return CONNECT_RESULT_NO_LINE;
    case PPP_ERROR_BUSY:
        return CONNECT_RESULT_LINE_BUSY;
    case PPP_ERROR_AUTH:
        return CONNECT_RESULT_LOGIN_REJECTED;
    case PPP_ERROR_NONE:
    case PPP_ERROR_MODEM:
    case PPP_ERROR_IPCP:
    default:
        return CONNECT_RESULT_PPP_FAILED;
    }
}

void get_link_state(s16 *state, s16 *reason) {
    NetLinkStatus status;
    if (ppp_stat(&status) < 0) {
        status.state = PPP_LINK_UNUSED;
    }
    *state = status.state;
    *reason = status.error;
}

s32 TelephoneDisconnect(void) {
    NetWaitParam stop;

    if (lobby_net_session_id != -1) {
        if_down((s16)lobby_net_session_id, 0);
        stop.wait = 1;
        ppp_stop(&stop);
    }
    remove_default_route();
    if (connect_pending_flags & CONNECT_PENDING_PPP) {
        ppp_term();
        connect_pending_flags &= ~CONNECT_PENDING_PPP;
    }
    teardown_dns();
    lobby_net_session_id = -1;
    return 0;
}

connect_result set_dns_servers() {
    NetworkAddress req;
    s16 r1;
    s16 r2;
    if (dns_init() == 0) {
        dns_initialized = 1;
        req.family = 4;
        req.ipv4 = lobby_dns_server_addr;
        if (lobby_account_entries[2].dns1 != 0) {
            req.ipv4 = lobby_account_entries[2].dns1;
        }
        r1 = dns_set_server(&req);
        req.ipv4 = lobby_dns_server_addr2;
        if (lobby_account_entries[2].dns2 != 0) {
            req.ipv4 = lobby_account_entries[2].dns2;
        }
        r2 = dns_set_server(&req);
        OSReport(" pri_dns on ==> %d\n", r1);
        OSReport(" sec_dns on ==> %d\n", r2);
        if (r1 == 0 || r2 == 0) {
            return CONNECT_RESULT_OK;
        }
        return CONNECT_RESULT_DNS_FAILED;
    }
    return CONNECT_RESULT_DNS_FAILED;
}

void teardown_dns() {
    if (dns_initialized != 0) {
        dns_clear_server();
        dns_term();
        dns_initialized = 0;
    }
}

void copy_ip_address(u32 *dst, const u32 *src) {
    *dst = *src;
}

void load_network_configs() {
    AccountConfigRecord w;
    LanConfigRecord info;

    if (is_network_info_loaded() == 1) {
        lobby_network_info_loaded[1] = 1;
    } else {
        lobby_network_info_loaded[1] = 0;
    }
    if (init_work(1, &w) == 0) {
        strncpy(lobby_account_entries[0].login_user, w.login_user, sizeof(lobby_account_entries[0].login_user) - 1);
        strncpy(lobby_account_entries[0].login_password, w.login_password,
                sizeof(lobby_account_entries[0].login_password) - 1);
        strncpy(lobby_account_entries[0].phone[0].number, w.phone[0],
                sizeof(lobby_account_entries[0].phone[0].number) - 1);
        strncpy(lobby_account_entries[0].phone[1].number, w.phone[1],
                sizeof(lobby_account_entries[0].phone[1].number) - 1);
        strncpy(lobby_account_entries[0].phone[2].number, w.phone[2],
                sizeof(lobby_account_entries[0].phone[2].number) - 1);
        strncpy(lobby_account_entries[0].mail_address, w.mail_address,
                sizeof(lobby_account_entries[0].mail_address) - 1);
        strncpy(lobby_account_entries[0].mail_server, w.mail_server, sizeof(lobby_account_entries[0].mail_server) - 1);
        strncpy(lobby_account_entries[0].pop_server, w.pop_server, sizeof(lobby_account_entries[0].pop_server) - 1);
        copy_ip_address(&lobby_account_entries[0].dns1, &w.dns1);
        copy_ip_address(&lobby_account_entries[0].dns2, &w.dns2);
        lobby_account_entries[0].valid = 1;
    } else {
        lobby_account_entries[0].valid = 0;
    }
    if (init_work(2, &w) == 0) {
        strncpy(lobby_account_entries[1].login_user, w.login_user, sizeof(lobby_account_entries[1].login_user) - 1);
        strncpy(lobby_account_entries[1].login_password, w.login_password,
                sizeof(lobby_account_entries[1].login_password) - 1);
        strncpy(lobby_account_entries[1].phone[0].number, w.phone[0],
                sizeof(lobby_account_entries[1].phone[0].number) - 1);
        strncpy(lobby_account_entries[1].phone[1].number, w.phone[1],
                sizeof(lobby_account_entries[1].phone[1].number) - 1);
        strncpy(lobby_account_entries[1].phone[2].number, w.phone[2],
                sizeof(lobby_account_entries[1].phone[2].number) - 1);
        strncpy(lobby_account_entries[1].mail_address, w.mail_address,
                sizeof(lobby_account_entries[1].mail_address) - 1);
        strncpy(lobby_account_entries[1].mail_server, w.mail_server, sizeof(lobby_account_entries[1].mail_server) - 1);
        strncpy(lobby_account_entries[1].pop_server, w.pop_server, sizeof(lobby_account_entries[1].pop_server) - 1);
        copy_ip_address(&lobby_account_entries[1].dns1, &w.dns1);
        copy_ip_address(&lobby_account_entries[1].dns2, &w.dns2);
        lobby_account_entries[1].valid = 1;
    } else {
        lobby_account_entries[1].valid = 0;
    }
    if (init_work(0, &w) == 0) {
        strncpy(lobby_account_entries[2].login_user, w.login_user, sizeof(lobby_account_entries[2].login_user) - 1);
        strncpy(lobby_account_entries[2].login_password, w.login_password,
                sizeof(lobby_account_entries[2].login_password) - 1);
        strncpy(lobby_account_entries[2].phone[0].number, w.phone[0],
                sizeof(lobby_account_entries[2].phone[0].number) - 1);
        strncpy(lobby_account_entries[2].phone[1].number, w.phone[1],
                sizeof(lobby_account_entries[2].phone[1].number) - 1);
        strncpy(lobby_account_entries[2].phone[2].number, w.phone[2],
                sizeof(lobby_account_entries[2].phone[2].number) - 1);
        strncpy(lobby_account_entries[2].mail_address, w.mail_address,
                sizeof(lobby_account_entries[2].mail_address) - 1);
        strncpy(lobby_account_entries[2].mail_server, w.mail_server, sizeof(lobby_account_entries[2].mail_server) - 1);
        strncpy(lobby_account_entries[2].pop_server, w.pop_server, sizeof(lobby_account_entries[2].pop_server) - 1);
        copy_ip_address(&lobby_account_entries[2].dns1, &w.dns1);
        copy_ip_address(&lobby_account_entries[2].dns2, &w.dns2);
        lobby_account_entries[2].valid = 1;
    } else {
        lobby_account_entries[2].valid = 0;
    }
    network_config.valid = 0;
    if (net_session_mode == NET_SESSION_BROADBAND && init_struct(&info) == 0) {
        network_config.connection_type = info.connection_type;
        network_config.local_ip = info.ip_addr;
        network_config.netmask = info.netmask;
        network_config.fC = info.fB0;
        network_config.dns_server1 = info.dns1;
        network_config.dns_server2 = info.dns2;
        network_config.gateway = info.gateway;
        strncpy(network_config.ppp_user, info.ppp_user, sizeof(network_config.ppp_user) - 1);
        strncpy(network_config.ppp_password, info.ppp_password, sizeof(network_config.ppp_password) - 1);
        strncpy(network_config.dhcp_hostname, info.dhcp_hostname, sizeof(network_config.dhcp_hostname) - 1);
        strncpy(network_config.domain, info.domain, sizeof(network_config.domain) - 1);
        network_config.proxy_port = info.proxy_port;
        network_config.valid = 1;
    }
}

AccountEntry *get_account_entry(int idx) {
    return &lobby_account_entries[idx];
}

char *get_account_login_password(s32 idx) {
    return lobby_account_entries[idx].login_password;
}

char *get_modem_login_password(void) {
    return (char *)&modem_login_password;
}

char *get_ppp_password(void) {
    has_broadband_adapter();
    is_pppoe_selected();
    return network_config.ppp_password;
}

void set_ppp_password(const char *src) {
    char *password;
    has_broadband_adapter();
    is_pppoe_selected();
    password = network_config.ppp_password;
    memset(password, 0, sizeof(network_config.ppp_password));
    strncpy(password, src, sizeof(network_config.ppp_password) - 1);
}

char *get_modem_phone_number(s32 idx) {
    return lobby_account_entries[2].phone[idx].number;
}

char *get_dialing_phone_number() {
    return get_modem_phone_number(phone_number_index);
}

connect_result run_connect_sequence() {
    s32 netmask;
    s32 id;
    s32 r;
    s16 ok;
    connect_pending_flags &= ~CONNECT_PENDING_LINK_UP;
    clear_network_lease_time();
    if (network_config.valid != 0) {
        arp_start();
        connect_pending_flags |= CONNECT_PENDING_ARP;
        id = dix_init();
        connect_pending_flags |= CONNECT_PENDING_DIX;
        r = poll_connect();
        if (r == 0) {
            return CONNECT_RESULT_LINK_TIMEOUT;
        }
        if (r == 1) {
            return CONNECT_RESULT_RESET;
        }
        connect_pending_flags |= CONNECT_PENDING_LINK_UP;
        AT_SetEtherNegoMode(4);
        ok = init_loopback();
        connect_pending_flags |= CONNECT_PENDING_LOOPBACK;
        lobby_connect_active_flag = 0;
        if (ok != 0) {
            return CONNECT_RESULT_NO_BROADBAND_SETTINGS;
        }
        if (is_dhcp_selected()) {
            lobby_net_session_id = id;
            r = apply_dhcp_network_config(&netmask);
        } else if (is_pppoe_selected()) {
            r = connect_pppoe(&netmask);
        } else {
            lobby_net_session_id = id;
            r = apply_static_network_config(&netmask);
        }
        if (r == CONNECT_RESULT_OK) {
            lobby_if_config.family = 4;
            lobby_if_config.ipv4.addr = lobby_local_ip_addr;
            lobby_if_config.ipv4.mask = netmask;
            lobby_if_config.ipv4.broadcast = 0;
            if (if_config((s16)lobby_net_session_id, &lobby_if_config) == 0) {
                set_default_gateway(lobby_gateway_addr);
            } else {
                return CONNECT_RESULT_BAD_IP_ADDRESS;
            }
            return set_dns_servers();
        }
        return (connect_result)r;
    }
    return CONNECT_RESULT_NO_BROADBAND_SETTINGS;
}

void flush_pending_flags() {
    NetLinkStatus status;
    NetWaitParam stop;

    connect_pending_flags &= ~CONNECT_PENDING_LINK_UP;
    teardown_dns();
    if (is_dhcp_selected()) {
        if (connect_pending_flags & CONNECT_PENDING_DHCP) {
            DHCP_release((s16)lobby_net_session_id, lobby_local_ip_addr, 3);
            connect_pending_flags &= ~CONNECT_PENDING_DHCP;
            dhcp_stop();
        }
    } else if (is_pppoe_selected()) {
        if (lobby_net_session_id != -1) {
            if_down((s16)lobby_net_session_id, 0);
            stop.wait = 0;
            ppp_stop(&stop);
            do {
                ppp_stat(&status);
                send_and_handle();
            } while (status.state != PPP_LINK_UNUSED);
        }
        if (connect_pending_flags & CONNECT_PENDING_PPP) {
            ppp_term();
            connect_pending_flags &= ~CONNECT_PENDING_PPP;
        }
    }
    lobby_net_session_id = -1;
    if (connect_pending_flags & CONNECT_PENDING_LOOPBACK) {
        loopback_shutdown();
        connect_pending_flags &= ~CONNECT_PENDING_LOOPBACK;
    }
    if (connect_pending_flags & CONNECT_PENDING_DIX) {
        dix_term();
        connect_pending_flags &= ~CONNECT_PENDING_DIX;
    }
    if (connect_pending_flags & CONNECT_PENDING_ARP) {
        arp_term();
        connect_pending_flags &= ~CONNECT_PENDING_ARP;
    }
}

void disconnect_lan(void) {
    flush_pending_flags();
}

connect_result init_network_and_connect() {
    NetTransportParams params;
    s32 size;
    NetSetDefaultThreadPriority(16);
    size = AT_GetInitParam(&params);
    params.tcp_socket_count = 1;
    params.tcp_buffer_size = 0x1000;
    params.thread_stack_size = 0x3000;
    AT_SetInitParam(&params);
    avetcp_work_area = (u8 *)xmalloc(size);
    if (avetcp_work_area != NULL) {
        AT_SetWorkArea(avetcp_work_area, size);
    }
    avetcp_init();
    connect_pending_flags |= CONNECT_PENDING_AVETCP;
    lobby_connect_active_flag = 0;
    dns_initialized = 0;
    if (net_session_mode != NET_SESSION_MODEM) {
        return run_connect_sequence();
    }
    return connect_with_any_phone_number(ppp_init());
}

void NetworkDisconnect() {
    if (net_session_mode != NET_SESSION_MODEM) {
        disconnect_lan();
    } else {
        TelephoneDisconnect();
    }
    if (connect_pending_flags & CONNECT_PENDING_AVETCP) {
        avetcp_term();
        connect_pending_flags &= ~CONNECT_PENDING_AVETCP;
    }
    if (avetcp_work_area != NULL) {
        xfree(avetcp_work_area);
        avetcp_work_area = NULL;
    }
}

int CableConnectCheck() {
    NetLinkStatus link;
    if (net_session_mode == NET_SESSION_MODEM) {
        if (ppp_stat(&link) < 0) {
            return 0;
        }
        switch (link.state) {
        case PPP_LINK_DISCONNECTED:
        case PPP_LINK_CLOSE_STANDBY:
        case PPP_LINK_HANG_UP:
        case PPP_LINK_FAIL:
            return 0;
        }
        if (actor_frame_tick % 900 == 0 && (s16)has_modem_adapter() == 0) {
            return 0;
        }
    } else {
        if (actor_frame_tick % 900 == 0 && (s16)get_link_status_value() == 0) {
            return 0;
        }
        if ((connect_pending_flags & CONNECT_PENDING_LINK_UP) && query_link_status() == 0) {
            return 0;
        }
    }
    return 1;
}

int get_link_status_value() {
    return has_network_adapter(NETWORK_ADAPTER_MODE_BROADBAND);
}

int has_modem_adapter(void) {
    return has_network_adapter(NETWORK_ADAPTER_MODE_MODEM);
}

s32 query_task_active() {
    if (lobby_connect_active_flag != 0) {
        return get_task_count();
    }
    return 0;
}

int get_post_save_lobby_action(void) {
    return 0;
}

void get_local_ip_address(s32 *out_addr) {
    *out_addr = lobby_if_config.ipv4.addr;
}

int get_phone_number_count(void) {
    return 3;
}

s32 should_try_next_phone_number(u32 result) {
    switch (result) {
    case CONNECT_RESULT_OK:
    case CONNECT_RESULT_NO_MODEM_SETTINGS:
    case CONNECT_RESULT_PPP_INIT_FAILED:
    case CONNECT_RESULT_NO_LINE:
    case CONNECT_RESULT_NO_MODEM_ADAPTER:
    case CONNECT_RESULT_LOGIN_REJECTED:
    case CONNECT_RESULT_DNS_FAILED:
    case CONNECT_RESULT_CANCELLED:
    case CONNECT_RESULT_RESET:
        return 0;
    default:
        return 1;
    }
}

s32 apply_dhcp_network_config(s32 *netmask) {
    s32 broadcast;

    if (DHCP_init((s16)lobby_net_session_id) != 0) {
        return CONNECT_RESULT_DHCP_FAILED;
    }
    connect_pending_flags |= CONNECT_PENDING_DHCP;
    lobby_connect_active_flag = 1;
    char *name = network_config.dhcp_hostname;
    if (*name != 0 && DHCP_hostname(name) < 0) {
        return CONNECT_RESULT_DHCP_FAILED;
    }
    lobby_local_ip_addr = 0;
    lbl_805D56E8 = 0;
    if (dhcp_discover_and_request((s16)lobby_net_session_id, 0, 0, dhcp_work_buffer, &lobby_local_ip_addr, netmask,
                                  &broadcast, 3) != 0) {
        return CONNECT_RESULT_DHCP_FAILED;
    }
    if (DHCP_get_gateway(dhcp_work_buffer, &lobby_gateway_addr) != 0) {
        return CONNECT_RESULT_DHCP_FAILED;
    }
    if (dhcp_get_lease_times(&lobby_dhcp_lease_time, &lobby_dhcp_renew_time, &lobby_dhcp_rebind_time) != 0) {
        return CONNECT_RESULT_DHCP_FAILED;
    }
    set_network_lease_time(lobby_dhcp_lease_time);
    return DHCP_get_dns(dhcp_work_buffer, lobby_dns_domain, &lobby_dns_server_addr, &lobby_dns_server_addr2) != 0
               ? (s32)CONNECT_RESULT_DHCP_FAILED
               : (s32)CONNECT_RESULT_OK;
}

connect_result apply_static_network_config(s32 *netmask) {
    lobby_local_ip_addr = network_config.local_ip;
    *netmask = network_config.netmask;
    lobby_gateway_addr = network_config.gateway;
    lobby_dns_server_addr = network_config.dns_server1;
    lobby_dns_server_addr2 = network_config.dns_server2;
    return CONNECT_RESULT_OK;
}

connect_result connect_pppoe(s32 *out_value) {
    NetConnectCfg cfg;
    NetLinkStatus status;
    s16 state;
    s16 reason;
    NetWaitParam stop;
    NetWaitParam stop2;
    s16 id;
    s32 cancel;
    connect_result result;

    id = ppp_init();
    connect_pending_flags |= CONNECT_PENDING_PPP;
    lobby_net_session_id = id;
    if (id == -1) {
        return CONNECT_RESULT_DEVICE_ERROR;
    }
    cfg.flags = 5;
    cfg.wait = 0;
    cfg.user = network_config.ppp_user;
    cfg.password = network_config.ppp_password;
    cfg.callback = 0;
    cfg.ip_mode = 4;
    cfg.transport_settings[0] = 6;
    cfg.transport_settings[1] = 0;
    cfg.transport_settings[2] = 0;
    cfg.transport_settings[3] = 3;
    cfg.transport_settings[4] = 1;
    cfg.modem.timeout = 90;
    cfg.modem.pad_6 = 0;
    cfg.modem.pad_8 = 20;
    cfg.phone_number = 0;
    cfg.modem.type = 0;
    cfg.modem.has_arg = 0;
    cfg.modem.arg = 0;
    cfg.auth_mode = 4;
    cfg.mtu = 1500;
    cfg.start_tick = 0x12345678;
    cfg.no_acfc = 0;
    cfg.no_pfc = 0;
    cfg.vj_disabled = 1;
    cfg.addr_local = 0;
    cfg.addr_peer = 0;
    cfg.dns_local_primary = 0;
    cfg.dns_local_secondary = 0;
    cfg.dns_peer_primary = 0;
    cfg.dns_peer_secondary = 0;
    ppp_get_opt(1, 10);
    ppp_start(&cfg);
    state = -1;
    do {
        cancel = 0;
        if (test_pressed_buttons_packed(&controller_input_state.controllers[0], BUTTON_B) ||
            keyboard_read_key_checked(KEYBOARD_KEY_ESC) != 0) {
            cancel = 1;
            result = CONNECT_RESULT_CANCELLED;
        }
        if (static_cast<s8>(poll_reset_request()) != 0) {
            cancel = 1;
            result = CONNECT_RESULT_RESET;
        }
        if (cancel != 0) {
            stop.wait = 1;
            ppp_stop(&stop);
            lobby_net_session_id = -1;
            return result;
        }
        get_link_state(&state, &reason);
        if (state == PPP_LINK_DISCONNECTED || state == PPP_LINK_FAIL || state == PPP_LINK_ESTABLISHED) {
            break;
        }
        send_and_handle();
    } while (state != PPP_LINK_ESTABLISHED);
    if (state == PPP_LINK_ESTABLISHED) {
        ppp_stat(&status);
        lobby_local_ip_addr = status.addr_local;
        *out_value = 0;
        lobby_dns_server_addr = status.dns_local_primary;
        lobby_dns_server_addr2 = status.dns_local_secondary;
        lobby_gateway_addr = status.addr_local;
        return CONNECT_RESULT_OK;
    }
    stop2.wait = 1;
    ppp_stop(&stop2);
    switch (reason) {
    case PPP_ERROR_NO_DIAL_TONE:
        return CONNECT_RESULT_NO_LINE;
    case PPP_ERROR_BUSY:
        return CONNECT_RESULT_LINE_BUSY;
    case PPP_ERROR_AUTH:
        return CONNECT_RESULT_LOGIN_REJECTED;
    case PPP_ERROR_NONE:
    case PPP_ERROR_MODEM:
    case PPP_ERROR_IPCP:
    default:
        return CONNECT_RESULT_PPP_FAILED;
    }
}

void set_default_gateway(s32 gateway) {
    lobby_default_gateway = gateway;
    connect_pending_flags |= CONNECT_PENDING_DEFAULT_ROUTE;
    route4_add(0, 0, gateway);
}

void remove_default_route() {
    if (connect_pending_flags & CONNECT_PENDING_DEFAULT_ROUTE) {
        route4_del(0, 0, lobby_default_gateway);
        connect_pending_flags &= ~CONNECT_PENDING_DEFAULT_ROUTE;
    }
}

s32 poll_connect() {
    s32 tries;

    tries = 0;
    for (;;) {
        if (tries > 300) {
            return 0;
        }
        tries += 1;
        send_and_handle();
        if (static_cast<s8>(poll_reset_request()) != 0) {
            return 1;
        }
        if (query_link_status() == 1) {
            return 2;
        }
    }
}

void init_keyboard_buffer() {
    network_lease_time = 0;
    network_config_open = 0;
    network_info_work = NULL;
    network_info_work = xmalloc(get_network_config_buffer_size(0));
    load_network_info();
}
