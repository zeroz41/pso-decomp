#include <avetcp/NetworkRuntime.h>
#include <avetcp/UdpRuntime.h>
#include <avetcp/NetApi.h>
#include "pso/network/NetworkConnect.h"
#include <avetcp/NetStack.h>
#include "types.h"
#include "ByteOrder.h"
#include "pso/system/byteswap.h"
#include <string.h>
#include "pso/macros.h"
#include "pso/system/task/TObject.h"
#include "pso/network/TSocket.h"
#include "pso/network/TTcpSocket.h"
#include "pso/network/TUdpSocket.h"
#include "pso/network/TLobby.h"
#include "pso/network/TSocketInlines.h"
#include "pso/system/ControllerInput.h"
#include "pso/system/main_loop.h"
#include "pso/network/TProtocol.h"
#include <stdio.h>
#include <stdlib.h>
#include "pso/system/task/TMainTask.h"
#include "pso/network/NetworkWaitIcon.h"
#include <ginja/gjSystem.h>
#include "libc/ctype.h"
#include "ArrayCount.h"

// The socket class names: TTcpSocket's and TUdpSocket's constructors store them in m_name. Both strings open this
// file's .rodata and both pointers sit in its .sdata; the TCP socket table and the status names are in its .data
// too, ahead of the UDP vtable.
OBJECT_NAME(TTcpSocket)
OBJECT_NAME(TUdpSocket)

TTcpSocket *tcp_socket_table[16] = { 0 };
TUdpSocket *udp_socket_slots[16] = { 0 };
const char *sock_status_names[17] = {
    "SUCCESS",       "API_PENDING",     "API_PORTFULL", "API_DUPSOCK",     "API_INVALIDHANDLE", "API_SENDPENDING",
    "API_CONNRESET", "API_UNREACHABLE", "API_RECVFIN",  "API_RECVPENDING", "API_PORTCLOSED",    "API_TIMEOUT",
    "API_NOBUF",     "API_BADOPT",      "API_dummy1",   "API_dummy2",      "API_GENERAL",
};

char *get_sock_status_name(short code);

// The number itself.
u16 to_le_uint16_t(u16 val) {
    u8 *ptr = reinterpret_cast<u8 *>(&val);
    return ptr[pso_be_byte_index(sizeof(val), 1)] + (ptr[pso_be_byte_index(sizeof(val), 0)] << 8);
}

// The number whose little-endian bytes val holds.
u16 to_be_uint16_t(u16 val) {
    u8 *ptr = reinterpret_cast<u8 *>(&val);
    return ptr[0] + (ptr[1] << 8);
}

char *get_sock_status_name(s16 status) {
    return (char *)sock_status_names[(u8)-status & 0xF];
}

TSocket::TSocket(TObject *parent) : TObject(parent) {
    m_dst_addr.addr_bytes[0] = 0;
    m_dst_addr.addr_bytes[1] = 0;
    m_dst_addr.addr_bytes[2] = 0;
    m_dst_addr.addr_bytes[3] = 0;
    m_dst_port = 0;
    m_src_port = 0;
    m_sock_fd = -1;
    m_is_invalid_packet = false;
    m_size = 0;
    m_buffer_offset = 0;
    m_buffer_cleared = true;
    m_callback = nullptr;
}

int TSocket::resolve_domain(const char *domain) {
    s32 ret;
    s16 result;
    s32 i;
    s32 n;
    char *start;
    s16 count;
    s16 handle;
    char buf[32];
    NetworkAddress addr;
    s16 addr_count;
    s16 cname_length;

    start = buf;
    memset(start, 0, sizeof(buf));
    strncpy(start, domain, sizeof(buf) - 1);
    if (is_alpha(buf[0])) {
        handle = dns_open_addr(start, (s8)NetStringLength(start), 4);
        if (handle >= 0) {
            addr.family = 4;
            count = 0;
            addr_count = 1;
            cname_length = 0;
            do {
                result = dns_get_addr(handle, &addr, &addr_count, nullptr, &cname_length, DNS_LOOKUP_POLL);
                count++;
                if (count > 0x1518) {
                    break;
                }
                begin_gx_frame();
                update_controller_input();
                if (static_cast<s8>(poll_reset_request()) != 0) {
                    break;
                }
                main_task.begin_frame();
                main_task.run_tl_camera_tasks();
                main_task.render();
                main_task.render_screen_overlay();
                update_network_wait_icon();
                render_tick();
            } while (result == -1);
            switch (result) {
            case 0:
                bswap_32(&addr.ipv4);
                set_ip_address(addr.ipv4);
                ret = 0;
                break;
            case -66:
            case -68:
            case -70:
            case -2:
                set_ip_address(0);
                ret = 3;
                break;
            case -71:
                set_ip_address(0);
                ret = 5;
                break;
            case -1:
            case -69:
                set_ip_address(0);
                ret = 2;
                break;
            default:
                set_ip_address(0);
                ret = 6;
                break;
            }
            dns_close(handle);
        } else {
            set_ip_address(0);
            ret = 4;
        }
        return ret;
    }
    i = 0;
    n = 0;
    while (n < ARRAY_COUNT(m_dst_addr.addr_bytes)) {
        if (buf[i] == '.' || buf[i] == 0) {
            buf[i] = 0;
            m_dst_addr.addr_bytes[n] = atoi(start);
            start = &buf[i + 1];
            n++;
        }
        i++;
    }
    return 0;
}

// Stores addr's bytes from the least significant up: a number read from little-endian data gives the address's
// network order.
void TSocket::set_ip_address(u32 addr) {
    u8 *ptr = reinterpret_cast<u8 *>(&addr);
    m_dst_addr.addr_bytes[3] = ptr[pso_be_byte_index(sizeof(addr), 0)];
    m_dst_addr.addr_bytes[2] = ptr[pso_be_byte_index(sizeof(addr), 1)];
    m_dst_addr.addr_bytes[1] = ptr[pso_be_byte_index(sizeof(addr), 2)];
    m_dst_addr.addr_bytes[0] = ptr[pso_be_byte_index(sizeof(addr), 3)];
}

void TSocket::set_port(short port) {
    m_dst_port = to_le_uint16_t(port);
}

const u8 TProtocol::next() {
    const u8 val = m_packet_buffer[m_buffer_offset++];
    if (m_buffer_offset >= m_size) {
        m_buffer_offset = 0;
        m_size = 0;
    }
    return val;
}

int TSocket::is_empty() {
    if (all_parents_unqueued_for_destruction()) {
        return !m_size;
    } else {
        return true;
    }
}

int TTcpSocket::open() {
    m_sock_fd = -1;
    m_is_encrypted = 0;
    m_size = 0;
    m_buffer_offset = 0;
    m_buffer_cleared = true;
    m_unused = 0;
    m_sock_fd = tcp_create();

    if (m_sock_fd < 0) {
        log(get_sock_status_name(m_sock_fd));
        return -1;
    } else {
        NetIpOption connect_option;
        NetworkAddress connect_addr;
        NetworkAddress bind_addr;

        u32 opt = 1;

        tcp_get_opt(m_sock_fd, 0x2001, &opt);

        bind_addr.family = 4;
        bind_addr.ipv4 = 0;

        tcp_bind(m_sock_fd, &bind_addr, m_src_port);

        connect_addr.family = 4;
        connect_addr.ipv4 = m_dst_addr.addr;

        connect_option.family = 4;
        connect_option.opts.ip4.ttl = 120;
        connect_option.opts.ip4.tos = 0;
        connect_option.opts.ip4.df_flag = 0;

        if (tcp_connect(m_sock_fd, &connect_addr, m_dst_port, &connect_option)) {
            log(get_sock_status_name(m_sock_fd));
            return -1;
        } else {
            for (;;) {
                begin_gx_frame();
                update_controller_input();
                if (short status = stat()) {
                    log(get_sock_status_name(status));
                    return -2;
                } else if (m_stat_val < 0) {
                    return -2;
                } else {
                    some_stub();
                    if (m_stat_val < 4) {
                        if (!CableConnectCheck()) {
                            return -3;
                        } else if (static_cast<s8>(poll_reset_request())) {
                            return -2;
                        } else {
                            main_task.begin_frame();
                            main_task.run_tl_camera_tasks();
                            main_task.render();
                            main_task.render_screen_overlay();
                            update_network_wait_icon();
                            render_tick();
                        }
                    } else {
                        tcp_socket_table[m_sock_fd] = this;
                        return m_sock_fd;
                    }
                }
            }
        }
    }
}

void TTcpSocket::close() {
    if (m_sock_fd != -1) {
        (short)tcp_abort(m_sock_fd);
        (short)tcp_delete(m_sock_fd);
        tcp_socket_table[m_sock_fd] = nullptr;
        m_sock_fd = -1;
        m_is_encrypted = 0;
        m_size = 0;
        m_buffer_offset = 0;
        m_buffer_cleared = true;
    }
}

short TTcpSocket::stat() {
    if (m_sock_fd != -1) {
        return tcp_stat(m_sock_fd, &m_stat_val, nullptr, &m_send_window, &m_recv_window);
    } else {
        return 0;
    }
}

void TTcpSocket::some_stub() {}

int TTcpSocket::test_connection() {
    for (int i = 0; i < 1800; ++i) {
        if (int status = stat()) {
            log(get_sock_status_name(status));
            m_is_invalid_packet |= 1;
            return 1;
        } else if (m_send_window <= 128) {
            m_is_invalid_packet |= 1;
            return 1;
        } else if (m_stat_val < 0) {
            m_is_invalid_packet |= 1;
            return 1;
        } else if (!CableConnectCheck()) {
            m_is_invalid_packet |= 1;
            return 1;
        } else if (m_send_window > 4095) {
            return 0;
        } else {
            main_task.begin_frame();
            main_task.run_tl_camera_tasks();
            main_task.render();
            main_task.render_screen_overlay();
            update_network_wait_icon();
            render_tick();
        }
    }

    m_is_invalid_packet |= 1;
    return 1;
}

short TTcpSocket::send(u8 *data) {
    if (m_sock_fd != -1) {
        if (m_is_invalid_packet || !CableConnectCheck()) {
            return -1;
        } else {
            if (short status = stat()) {
                log(get_sock_status_name(status));
                m_is_invalid_packet |= 1;
                return 1;
            } else {
                if (m_stat_val < 0) {
                    m_is_invalid_packet |= 1;
                    return 1;
                } else {
                    s8 len = strlen(reinterpret_cast<const char *>(data));
                    struct send_buffs sb;
                    sb.buff = data;
                    sb.len = len;
                    if (m_send_window <= len) {
                        m_is_invalid_packet |= 1;
                        return 1;
                    } else {
                        short ret = tcp_send(m_sock_fd, nullptr, 1, &sb);
                        if (ret) {
                            close();
                        }
                        return ret;
                    }
                }
            }
        }
    } else {
        return -1;
    }
}

short TTcpSocket::send(void *data, size_t size) {
    if (m_sock_fd != -1) {
        if (m_is_encrypted) {
            m_send_crypt.encrypt(data, size);
        }

        if (m_is_invalid_packet || !CableConnectCheck()) {
            return -1;
        } else {
            if (int status = stat()) {
                log(get_sock_status_name(status));
                m_is_invalid_packet |= 1;
                return 1;
            } else {
                if (m_send_window <= size) {
                    m_is_invalid_packet |= 1;
                    return 1;
                } else {
                    if (m_stat_val < 0) {
                        m_is_invalid_packet |= 1;
                        return 1;
                    } else {
                        struct send_buffs sb;
                        sb.buff = data;
                        sb.len = size;
                        m_unused = 0;
                        int ret = tcp_send(m_sock_fd, nullptr, 1, &sb);
                        if (ret >= 1 || ret < -1) {
                            m_is_invalid_packet |= 1;
                            log(get_sock_status_name(ret));
                            close();
                        }
                        return ret;
                    }
                }
            }
        }
    }
    return -1;
}

void TTcpSocket::notify(short size, short sock_fd) {
    char tmp_str[64];
    TTcpSocket *socket = tcp_socket_table[sock_fd];

    if (socket != nullptr) {
        if (size > 0) {
            socket->m_buffer_cleared = false;
            socket->m_size = size;
            socket->m_buffer_offset = 0;
            sprintf(tmp_str, "Rcv:%d byte", size);
            socket->log(tmp_str);
            if (socket->m_callback != nullptr) {
                socket->m_callback(socket);
            }
        } else {
            socket->m_is_invalid_packet |= 1;
        }
    }
}

void TTcpSocket::recv() {
    if (m_sock_fd != -1) {
        memset(m_packet_buffer, 0, sizeof(m_packet_buffer));
        m_buffer_cleared = true;
        (int)tcp_receive(m_sock_fd, notify, sizeof(m_packet_buffer), m_packet_buffer);
    }
}

TTcpSocket::~TTcpSocket() {
    close();
}

s16 TUdpSocket::handle_socket_event(s16 received, NetworkReceivePrefix *event) {
    int slot = event->socket - 1024;
    TUdpSocket *socket = udp_socket_slots[slot];
    if (socket == NULL) {
        return 1;
    }
    if (received == 0) {
        event->buf = socket->m_packet_buffer;
        socket->m_event = *(UdpDatagram *)event;
        event->len = 2048;
    } else {
        socket->m_buffer_cleared = false;
        socket->m_buffer_offset = 0;
        socket->m_size = event->len;
        if (socket->m_callback != NULL) {
            socket->m_callback(socket);
        }
    }
    return 0;
}

int TUdpSocket::open() {
    NetworkAddress src;
    NetworkAddress dst;
    u16 pb;
    u16 pa;
    s32 i;
    src.family = 4;
    src.ipv4 = 0;
    dst.family = 4;
    dst.ipv4 = m_dst_addr.addr;
    for (i = 0; i < 30001; i++) {
    }
    pa = m_src_port;
    pb = m_dst_port;
    swap_bytes_16(&pa);
    swap_bytes_16(&pb);
    m_sock_fd = udp_open(&src, pa, &dst, pb, 0, handle_socket_event);
    if (m_sock_fd < 0) {
        return -1;
    }
    udp_socket_slots[m_sock_fd - 1024] = this;
    return m_sock_fd;
}

void TUdpSocket::close() {
    if (m_sock_fd >= 1024) {
        udp_close(m_sock_fd);
        udp_socket_slots[m_sock_fd - 1024] = NULL;
    }
}

short TUdpSocket::send(u8 *data) {
    NetworkAddress src;
    NetworkAddress dst;
    UdpSendOptions options;
    send_buffs buffer;
    u16 port;
    dst.family = 4;
    dst.ipv4 = m_dst_addr.addr;
    get_local_ip_address((s32 *)&m_src_addr);
    src.family = 4;
    src.ipv4 = m_src_addr.addr;
    options.family = 4;
    options.ipv4[0] = 120;
    options.ipv4[1] = 0;
    options.ipv4[2] = 0;
    buffer.buff = data;
    buffer.len = strlen((const char *)data);
    port = m_dst_port;
    swap_bytes_16(&port);
    return udp_send(m_sock_fd, &src, &dst, port, &options, 1, &buffer);
}

short TUdpSocket::send(void *data, size_t size) {
    NetworkAddress src;
    NetworkAddress dst;
    UdpSendOptions options;
    send_buffs buffer;
    u16 port;
    dst.family = 4;
    dst.ipv4 = m_dst_addr.addr;
    get_local_ip_address((s32 *)&m_src_addr);
    src.family = 4;
    src.ipv4 = m_src_addr.addr;
    options.family = 4;
    options.ipv4[0] = 120;
    options.ipv4[1] = 0;
    options.ipv4[2] = 0;
    buffer.buff = data;
    buffer.len = size;
    port = m_dst_port;
    swap_bytes_16(&port);
    return udp_send(m_sock_fd, &src, &dst, port, &options, 1, &buffer);
}

void TUdpSocket::recv() {
    memset(m_packet_buffer, 0, sizeof(m_packet_buffer));
    m_buffer_cleared = true;
}

TUdpSocket::~TUdpSocket() {
    close();
}
