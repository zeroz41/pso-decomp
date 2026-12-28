#include "types.h"
#include <ntinf/NetworkInfoEntry.h>
#include <string.h>
#include <ntinf/NetworkConfig.h>
#include <ntinf/NetworkInfoLoader.h>
#include <ntinf/NetworkInfoRequests.h>
#include <mcfs/McFsGc.h>
#include <mcfs/McFsGcRequests.h>
#include "pso/network/NetworkSettings.h"
#include "pso/ui/frontend/TAdTrialModemChkGC.h"
#include "pso/system/main_loop.h"
#include "pso/system/memory.h"
#include "pso/network/TLobby.h"
#include "pso/system/SwitcherLaunch.h"
#include "pso/system/save/MemCardWorkArea.h"

void *network_info_work;
u16 network_info_flags;
u16 network_config_open;
int network_lease_time;

void init_network_settings() {
    network_lease_time = 0;
    network_config_open = 0;
    network_info_work = NULL;
    network_info_work = xmalloc(get_network_config_buffer_size(0));
    load_network_info();
}

s32 has_broadband_adapter(void) {
    s32 status;

    get_network_adapter_type(&status);
    switch (status) {
    case NETWORK_ADAPTER_NONE:
    case NETWORK_ADAPTER_UNRECOGNIZED:
    case NETWORK_ADAPTER_MODEM:
        return 0;
    case NETWORK_ADAPTER_BROADBAND_CONFIG:
    case NETWORK_ADAPTER_BROADBAND:
        return 1;
    default:
        return 0;
    }
}

// Nonzero when serial port 1 holds a device the game does not recognize; TAdExNetConfirmGC picks its
// message text by it.
s32 is_network_adapter_unrecognized() {
    s32 adapter_type;

    get_network_adapter_type(&adapter_type);
    return adapter_type == NETWORK_ADAPTER_UNRECOGNIZED ? 1 : 0;
}

s32 init_work(s32 unused, AccountConfigRecord *info) {
    u8 scratch[64];
    u8 dst[32];

    memset(info, 0, sizeof(*info));
    if (!(network_info_flags & NETWORK_INFO_FLAG_LOADED)) {
        return 0;
    }
    get_network_config_login_user(info->login_user, sizeof(info->login_user));
    get_network_config_login_password(info->login_password, sizeof(info->login_password));
    get_network_config_dns_server1(&info->dns1);
    get_network_config_dns_server2(&info->dns2);
    get_network_config_mail_address(info->mail_address, sizeof(info->mail_address));
    get_network_config_mail_server(info->mail_server, sizeof(info->mail_server));
    get_network_config_pop_server(info->pop_server, sizeof(info->pop_server));
    get_network_config_pop_id(info->pop_user, sizeof(info->pop_user));
    get_network_config_pop_password(info->pop_password, sizeof(info->pop_password));
    memset(dst, 0, sizeof(dst));
    memset(scratch, 0, sizeof(scratch));
    get_network_config_outside_line_number((char *)((s32 *)dst), sizeof(dst));
    get_network_config_phone_number(0, info->phone[0], sizeof(info->phone[0]));
    get_network_config_phone_number(1, info->phone[1], sizeof(info->phone[1]));
    get_network_config_phone_number(2, info->phone[2], sizeof(info->phone[2]));
    return 0;
}

s32 init_struct(LanConfigRecord *info) {
    u8 state;

    if (!(network_info_flags & NETWORK_INFO_FLAG_LOADED)) {
        return 0;
    }
    memset(info, 0, sizeof(*info));
    if (get_network_config_ip_set_type(&state) != 0) {
        return 0;
    }
    info->connection_type = state;
    get_network_config_ip_address(&info->ip_addr);
    get_network_config_subnet_mask(&info->netmask);
    get_network_config_default_gateway(&info->gateway);
    get_network_config_pc_name(info->dhcp_hostname, sizeof(info->dhcp_hostname));
    get_network_config_mail_name(info->mail_name, sizeof(info->mail_name));
    get_network_config_mail_address(info->mail_address, sizeof(info->mail_address));
    get_network_config_pop_server(info->pop_server, sizeof(info->pop_server));
    get_network_config_pop_id(info->pop_user, sizeof(info->pop_user));
    get_network_config_pop_password(info->pop_password, sizeof(info->pop_password));
    get_network_config_pop_password(info->pop_password, sizeof(info->pop_password));
    get_network_config_proxy_port(&info->proxy_port);
    get_network_config_login_user(info->ppp_user, sizeof(info->ppp_user));
    get_network_config_login_password(info->ppp_password, sizeof(info->ppp_password));
    get_network_config_dns_server1(&info->dns1);
    get_network_config_dns_server2(&info->dns2);
    return 0;
}

s32 is_dhcp_selected(void) {
    u8 state;
    if (get_network_config_ip_set_type(&state) != 0) {
        return 0;
    }
    if (state == 0) {
        return 1;
    }
    return (state == 1) ? 0 : 0;
}

s32 is_pppoe_selected() {
    u8 state;

    if (get_network_config_ip_set_type(&state) != 0) {
        return 0;
    }
    if (state == 0) {
        return 0;
    }
    return state == 1 ? 1 : 0;
}

s32 is_tone_dialing() {
    u8 status;

    if ((get_network_config_dial_type(&status) == 0) && (status == 0)) {
        return 1;
    }
    return 0;
}

int is_network_info_loaded(void) {
    return (network_info_flags & NETWORK_INFO_FLAG_LOADED);
}

s32 has_network_adapter(s32 mode) {
    s32 adapter_type;
    get_network_adapter_type(&adapter_type);
    switch (adapter_type) {
    case NETWORK_ADAPTER_NONE:
    case NETWORK_ADAPTER_UNRECOGNIZED:
        return 0;
    case NETWORK_ADAPTER_MODEM:
        if (mode == NETWORK_ADAPTER_MODE_MODEM) {
            return 1;
        }
        break;
    case NETWORK_ADAPTER_BROADBAND_CONFIG:
    case NETWORK_ADAPTER_BROADBAND:
        if (mode != NETWORK_ADAPTER_MODE_MODEM) {
            return 1;
        }
        break;
    case 3: // no adapter type has this value
        break;
    }
    return 0;
}

// load_network_info, for one memory card slot: is there a network settings file, then read it.
enum network_info_load_state {
    NETWORK_INFO_LOAD_DONE = 0,
    NETWORK_INFO_LOAD_CHECK_EXISTS = 1,
    NETWORK_INFO_LOAD_READ = 2,
};

// Each of the two states sends its request, then waits for the result.
enum network_info_load_step {
    NETWORK_INFO_LOAD_STEP_NONE = 0,
    NETWORK_INFO_LOAD_STEP_REQUEST = 1,
    NETWORK_INFO_LOAD_STEP_WAIT = 2,
};

s32 load_network_info(void) {
    LoadNetworkInfoBuf buf;
    LoadNetworkInfoIds ids = { 0, 1 };
    s32 res;
    s32 extra;
    u32 status;
    s32 found = 0;
    void *mem;
    s32 id;
    s32 running;
    s32 state;
    s32 sub;
    s32 end;
    s32 i;
    s32 start;
    network_info_flags = 0;
    get_network_adapter_type((s32 *)&status);
    if (status == NETWORK_ADAPTER_BROADBAND) {
        status = NETWORK_ADAPTER_BROADBAND_CONFIG;
    }
    if (network_config_open != 0) {
        close_network_config();
        network_config_open = 0;
    }
    open_network_config(0, network_info_work, status);
    network_config_open = 1;
    init_card_lib(get_player_data_load_buffer());
    start = 0;
    end = 2;
    switch (disc_error_code) {
    case 0:
        start = 0;
        end = 2;
        break;
    case 1:
        start = 0;
        end = 1;
        break;
    case 2:
        start = 1;
        end = 2;
        break;
    }
    for (i = start; i < end; i++) {
        id = ids.v[i];
        running = 1;
        state = NETWORK_INFO_LOAD_CHECK_EXISTS;
        sub = NETWORK_INFO_LOAD_STEP_REQUEST;
        while (running) {
            update_card_requests();
            update_network_info_request();
            switch (state) {
            case NETWORK_INFO_LOAD_DONE:
                running = 0;
                break;
            case NETWORK_INFO_LOAD_CHECK_EXISTS:
                switch (sub) {
                case NETWORK_INFO_LOAD_STEP_REQUEST:
                    if (request_network_info_exists(id) < 0) {
                        state = NETWORK_INFO_LOAD_DONE;
                        sub = NETWORK_INFO_LOAD_STEP_NONE;
                        break;
                    }
                    sub = NETWORK_INFO_LOAD_STEP_WAIT;
                case NETWORK_INFO_LOAD_STEP_WAIT:
                    switch (take_network_info_exists_result(&res, &extra)) {
                    case 200:
                        break;
                    case 0:
                        if (res == 0) {
                            state = NETWORK_INFO_LOAD_READ;
                            sub = NETWORK_INFO_LOAD_STEP_REQUEST;
                        } else {
                            state = NETWORK_INFO_LOAD_DONE;
                            sub = NETWORK_INFO_LOAD_STEP_NONE;
                        }
                        break;
                    default:
                        state = NETWORK_INFO_LOAD_DONE;
                        sub = NETWORK_INFO_LOAD_STEP_NONE;
                        break;
                    }
                    break;
                }
                break;
            case NETWORK_INFO_LOAD_READ:
                switch (sub) {
                case NETWORK_INFO_LOAD_STEP_REQUEST:
                    mem = xmalloc(get_network_info_file_size());
                    if (mem == NULL) {
                        state = NETWORK_INFO_LOAD_DONE;
                        sub = NETWORK_INFO_LOAD_STEP_NONE;
                        break;
                    }
                    if (request_network_info_load(id, mem) < 0) {
                        xfree(mem);
                        state = NETWORK_INFO_LOAD_DONE;
                        sub = NETWORK_INFO_LOAD_STEP_NONE;
                        break;
                    }
                    sub = NETWORK_INFO_LOAD_STEP_WAIT;
                case NETWORK_INFO_LOAD_STEP_WAIT:
                    switch (take_network_info_request_result(&res, &extra)) {
                    case 200:
                        break;
                    case 0:
                        xfree(mem);
                        state = NETWORK_INFO_LOAD_DONE;
                        sub = NETWORK_INFO_LOAD_STEP_NONE;
                        found = 1;
                        network_info_flags |= NETWORK_INFO_FLAG_LOADED;
                        break;
                    default:
                        xfree(mem);
                        state = NETWORK_INFO_LOAD_DONE;
                        sub = NETWORK_INFO_LOAD_STEP_NONE;
                        break;
                    }
                    break;
                }
                break;
            }
            render_tick();
        }
        if (found != 0) {
            break;
        }
    }
    check_card_lib_ready();
    load_player_data();
    if (found != 0) {
        if (has_broadband_adapter() != 0) {
            return 1;
        }
        memset(&buf, 0, sizeof(buf));
        get_network_config_login_user(buf.name, 128);
        get_network_config_phone_number(0, (char *)buf.x, 64);
        if (buf.name[0] == 0 || buf.x[0] == 0) {
            return 0;
        }
    }
    return found;
}

BOOL read_dial_prefix(char *dst) {
    if (get_network_config_outside_line_number(dst, 32) == 0) {
        return strlen(dst) != 0 ? TRUE : FALSE;
    }
    return FALSE;
}
