/* What the two TCP files, NetTcp.c and NetTcpInput.c, call in each other. */
#ifndef AVETCP_NETTCP_H
#define AVETCP_NETTCP_H
#include "types.h"
#include <avetcp/NetTcpState.h>

#ifdef __cplusplus
extern "C" {
#endif

/* NetTcp.c: timers, output, and opening and closing connections. */
void tcp_drop(TcpTcb *tcp_tcb, s16 error);
void clear_position(TcpTcb *tcb);
s16 tcp_respond(NetworkAddress *dst, NetworkAddress *src_addr, u16 sport, u16 dport, s32 seq, s32 ack, u8 flags);
TcpTcb *tcp_close(TcpTcb *tcb);
s16 AT_TCP_Mss(TcpTcb *tp);
TcpTcb *tcp_newconn(TcpTcb *self, TcpHdr *th, NetworkAddress *a, NetworkAddress *b);

/* NetTcpInput.c: the retransmit scoreboard and the socket buffers. */
void reset_slot_index(TcpTcb *tcb);
s32 tcp_sack_next_hole(TcpTcb *tcb, s32 *start, s32 *end);
s32 tcp_free_rcv_buf(TcpTcb *tcb);
s32 close_if_open(TcpTcb *tcb);
s16 tcp_alloc_rcv_buf(TcpTcb *tcb);
s16 tcp_alloc_snd_buf(TcpTcb *tcb);
s32 get_rcv_bufsize(TcpTcb *tcb);
s32 get_snd_queued(TcpTcb *tcb);
s32 get_rcv_space(TcpTcb *tcb);
s32 get_snd_space(TcpTcb *tcb);

#ifdef __cplusplus
}
#endif

#endif
