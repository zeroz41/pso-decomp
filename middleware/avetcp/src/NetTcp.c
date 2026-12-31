#include <avetcp/UdpRuntime.h>
#include <avetcp/SocketEvents.h>
#include <avetcp/NetworkDispatch.h>
#include <avetcp/NetworkRuntime.h>
#include <avetcp/PppChap.h>
#include <avetcp/NetworkPacketPool.h>
#include <avetcp/netcfg.h>
#include <avetcp/BufferRef.h>
#include <avetcp/IPv6.h>

#include "types.h"
#include <avetcp/Ppp.h>
#include <avetcp/NetStack.h>
#include <avetcp/NetIpv6Route.h>

#include <stddef.h>

#include <avetcp/IPv6Send.h>
#include <avetcp/NetStackTypes.h>
#include <avetcp/NetTcpState.h>
#include <avetcp/NetTcp.h>
#include <avetcp/NetApi.h>
#include "ArrayCount.h"

/* This file's functions. */
void tcp_fasttimo(void);
void tcp_slowtimo(void);
s32 tcp_timers(TcpTcb *tcb, s16 timer);

TcpState tcp_protocol_state;


s32 tcp_term(void) {
    NetUnregisterTimer(tcp_slowtimo);
    NetUnregisterTimer(tcp_fasttimo);
    term_tcp_config(&tcp_protocol_state);
    tcp_protocol_state.count = 0;
    return 0;
}

s16 NetTCPInit(void) {
    s16 n;
    s16 i;
    TcpTcb *e;
    init_params(&tcp_protocol_state);
    e = tcp_protocol_state.tcbs;
    for (i = 0; i < (n = tcp_protocol_state.count); i++) {
        e->listener = -1;
        e->state = 0;
        e->tag[0] = 'T';
        e->tag[1] = 'C';
        e->tag[2] = 'B';
        e->index = i;
        e++;
    }
    tcp_protocol_state.freed = n;
    tcp_protocol_state.port = 0;
    NetStoreTick((s32 *)&tcp_protocol_state.iss);
    tcp_protocol_state.port_max = 0x7FF;
    tcp_protocol_state.port_min = 1024;
    tcp_protocol_state.keepidle = 0x3840;
    tcp_protocol_state.keepintvl = 150;
    tcp_protocol_state.rexmtthresh = 3;
    tcp_protocol_state.sack_flags = 0;
    tcp_protocol_state.sack_flags |= 1;
    tcp_protocol_state.initial_window = 2;
    tcp_protocol_state.outflags[0] = 0x14;
    tcp_protocol_state.outflags[1] = 0;
    tcp_protocol_state.outflags[2] = 2;
    tcp_protocol_state.outflags[3] = 0x12;
    tcp_protocol_state.outflags[4] = 0x10;
    tcp_protocol_state.outflags[5] = 0x10;
    tcp_protocol_state.outflags[6] = 0x11;
    tcp_protocol_state.outflags[7] = 0x11;
    tcp_protocol_state.outflags[8] = 0x11;
    tcp_protocol_state.outflags[9] = 0x10;
    tcp_protocol_state.outflags[10] = 0x10;
    tcp_protocol_state.backoff[0] = 1;
    tcp_protocol_state.backoff[1] = 2;
    tcp_protocol_state.backoff[2] = 4;
    tcp_protocol_state.backoff[3] = 8;
    tcp_protocol_state.backoff[4] = 16;
    tcp_protocol_state.backoff[5] = 32;
    tcp_protocol_state.backoff[6] = 64;
    tcp_protocol_state.backoff[7] = 64;
    tcp_protocol_state.backoff[8] = 64;
    tcp_protocol_state.backoff[9] = 64;
    tcp_protocol_state.backoff[10] = 64;
    tcp_protocol_state.backoff[11] = 64;
    tcp_protocol_state.backoff[12] = 64;
    NetRegisterTimer(500, 1, tcp_slowtimo);
    NetRegisterTimer(100, 1, tcp_fasttimo);
    return 0;
}

extern void tcp_fasttimo(void) {
    TcpState *g = &tcp_protocol_state;
    s16 i;
    TcpTcb *e;

    e = g->tcbs;
    for (i = 0; i < g->count; e++, i++) {
        if (e->state != 0 && e->ack_delay != 0) {
            e->ack_delay--;
            if (e->ack_delay == 0) {
                e->ack_delay = g->ack_ticks / 100;
                e->flags |= 1;
                AT_TCP_Rawsend(e);
            }
        }
    }
}

void tcp_drop(TcpTcb *tcp_tcb, s16 error) {
    s16 idx = tcp_tcb - tcp_protocol_state.tcbs;

    if (tcp_tcb->t_state >= 3) {
        tcp_tcb->t_state = 0;
        AT_TCP_Rawsend(tcp_tcb);
    }
    tcp_tcb->error = error;
    switch (error) {
    case 4:
        set_thread_state_and_resume(idx, tcp_tcb->send_done, -8);
        set_slot_state_and_resume(idx, tcp_tcb->recv_done, -8);
        NetDispatchSocketEvent(idx, tcp_tcb->event_ctx, 3, 0xB);
        break;
    default:
        set_thread_state_and_resume(idx, tcp_tcb->send_done, -5);
        set_slot_state_and_resume(idx, tcp_tcb->recv_done, -5);
        NetDispatchSocketEvent(idx, tcp_tcb->event_ctx, 3, 0xA);
        break;
    }
    if (tcp_close(tcp_tcb) != 0) {
        tcp_tcb->t_state = -1;
    }
}

extern void tcp_slowtimo(void) {
    TcpState *g = &tcp_protocol_state;
    TcpTcb *tcb;
    s16 i;
    s16 j;

    g->maxidle = g->keepintvl << 3;
    tcb = g->tcbs;
    for (i = 0; i < g->count; tcb++, i++) {
        if (tcb->state != 0 && tcb->state == 1) {
            for (j = 0; j < ARRAY_COUNT(tcb->timers); j++) {
                if (tcb->timers[j] > 0) {
                    tcb->timers[j]--;
                    if (tcb->timers[j] == 0) {
                        tcp_timers(tcb, j);
                    }
                }
            }
            tcb->idle++;
            if (tcb->rtt != 0) {
                tcb->rtt++;
            }
        }
    }
    g->iss += 0x10000 - 0x600;
}

extern s32 tcp_timers(TcpTcb *tcb, s16 timer) {
    TcpState *g = &tcp_protocol_state;
    s16 keep;
    s32 win;
    s32 rexmt;
    s32 t;

    switch (timer) {
    case 3:
        if (tcb->t_state != 10 && tcb->idle <= g->maxidle) {
            tcb->timers[3] = g->keepintvl;
        } else {
            tcp_close(tcb);
        }
        break;
    case 0:
        tcb->rxtshift++;
        if (tcb->rxtshift > 12) {
            tcb->rxtshift = 12;
            tcp_drop(tcb, 4);
            break;
        }
        rexmt = (tcb->srtt >> 3) + tcb->rttvar;
        rexmt *= g->backoff[tcb->rxtshift];
        tcb->rxtcur = rexmt;
        if (tcb->rxtcur < 2) {
            tcb->rxtcur = 2;
        } else if (tcb->rxtcur > 128) {
            tcb->rxtcur = 128;
        }
        tcb->timers[0] = tcb->rxtcur;
        if (tcb->rxtshift > 3) {
            tcb->rttvar += tcb->srtt >> 3;
            tcb->srtt = 0;
        }
        reset_slot_index(tcb);
        tcb->rexmit_bytes = 0;
        tcb->pipe = 0;
        tcb->recover = tcb->snd_una;
        tcb->snd_nxt = tcb->snd_una;
        tcb->rtt = 0;
        win = ((tcb->snd_wnd < tcb->snd_cwnd) ? tcb->snd_wnd : tcb->snd_cwnd) / 2 / tcb->maxseg;
        if (win < 2) {
            win = 2;
        }
        tcb->snd_cwnd = tcb->maxseg;
        tcb->snd_ssthresh = win * tcb->maxseg;
        AT_TCP_Rawsend(tcb);
        break;
    case 1:
        t = ((tcb->srtt >> 2) + tcb->rttvar) >> 1;
        tcb->timers[1] = t * g->backoff[tcb->rxtshift];
        if (tcb->timers[1] < 10) {
            tcb->timers[1] = 10;
        } else if (tcb->timers[1] > 120) {
            tcb->timers[1] = 120;
        }
        if (tcb->rxtshift < 12) {
            tcb->rxtshift++;
        }
        tcb->force = 1;
        AT_TCP_Rawsend(tcb);
        tcb->force = 0;
        break;
    case 2:
        if (tcb->t_state < 4) {
            goto drop;
        }
        keep = tcb->keepidle;
        if (keep != 0 && tcb->t_state <= 5) {
            if (tcb->idle >= keep + ((g->maxidle < keep * 8) ? g->maxidle : keep * 8)) {
                goto drop;
            }
            tcp_respond(&tcb->remote, &tcb->local, net_to_cpu16(tcb->hdr.sport), net_to_cpu16(tcb->hdr.dport), tcb->snd_una - 1, tcb->rcv_nxt, 0x10);
            tcb->timers[2] = (g->keepintvl < tcb->keepidle) ? g->keepintvl : tcb->keepidle;
        } else if (keep != 0) {
            tcb->timers[2] = keep;
        } else {
            tcb->timers[2] = g->keepidle;
        }
        break;
    drop:
        tcp_drop(tcb, 4);
        break;
    }
    return 0;
}

void clear_position(TcpTcb *tcb) {
    tcb->timers[0] = 0;
    tcb->timers[1] = 0;
    tcb->timers[2] = 0;
    tcb->timers[3] = 0;
}

#pragma push
#pragma opt_propagation off
#pragma opt_loop_invariants off
s16 AT_TCP_Rawsend(TcpTcb *tp)
{
    TcpTcb *q;
    u16 header_bytes;
    s32 lim;
    s32 sendalot;
    s32 avail;
    int win;
    s32 fin;
    s32 t;
    u8 *optp;
    int b;
    s32 retransmit_length;
    u8 *opt;
    TcpHdr *th = &tp->hdr;
    int len;
    s16 mss;
    u16 optlen;
    NetPacket *m;
    s32 idle;
    u16 sackoff;
    TcpState *ts = &tcp_protocol_state;
    int off;
    s32 flags;
    s32 recwin;
    u16 i;
    int sack_length;
    u32 pad0[4];
    s32 sack_start;
    s32 sack_end;
    u16 tmp;
    s32 tmp4;
    s32 tmp4b;
    u32 pad1[2];

    if (tp->t_state < 0) {
        return -1;
    }
    if (AT_IP_IsReachable(&tp->remote, &tp->local) == 0) {
        NetDispatchSocketEvent((s16)(tp - ts->tcbs), tp->event_ctx, 3, 0xc);
        return -6;
    }
    mss = AT_IP_GetMssFromDstSrc(&tp->remote, &tp->local);
    b = tp->maxseg;
    mss = b < mss ? b : mss;
    if (mss < 0) {
        return mss;
    }
    idle = tp->snd_max == tp->snd_una;
    if (tp->snd_max == tp->snd_una && tp->idle >= tp->rxtcur) {
        switch (tp->initial_window) {
        case 1:
            tp->snd_cwnd = b;
            break;
        case 2:
            tp->snd_cwnd = b * 2;
            break;
        case 3:
            // RFC 3390 initial window: min(4 * mss, max(2 * mss, 4380))
            tp->snd_cwnd = (b * 4 < (b * 2 > 4380 ? b * 2 : 4380)) ? b * 4 : (b * 2 > 4380 ? b * 2 : 4380);
            break;
        default:
            tp->snd_cwnd = get_snd_space(tp);
            break;
        }
    }
    for (;;) {
        opt = ts->opts;
        sendalot = 0;
        len = 0;
        if (tp->recover != tp->snd_una) {
            retransmit_length = tcp_sack_next_hole(tp, &sack_start, &sack_end);
            len = retransmit_length;
            if (len != 0) {
                sendalot = 1;
                off = sack_start - tp->snd_una;
            } else {
                off = tp->snd_nxt - tp->snd_una;
            }
        } else {
            off = tp->snd_nxt - tp->snd_una;
        }
        flags = ts->outflags[tp->t_state];
        win = tp->snd_wnd;
        if (tp->force != 0) {
            if (win == 0) {
                win = 1;
            } else {
                tp->timers[1] = 0;
                tp->rxtshift = 0;
            }
        }
        if (len == 0) {
            len = ((u32)get_snd_queued(tp) < (u32)win ? get_snd_queued(tp) : win) - off;
        }
        t = tp->snd_cwnd - tp->pipe;
        if (tp->recover == tp->snd_una) {
            t -= tp->snd_nxt - tp->snd_una;
        }
        if (t < 0) {
            t = 0;
        }
        if (len > t) {
            len = t;
            sendalot = 0;
        }
        if (off + len < get_snd_queued(tp)) {
            flags &= ~1;
        }
        if (len < 0) {
            len = 0;
            if (win == 0) {
                tp->timers[0] = 0;
                tp->snd_nxt = tp->snd_una;
            }
        }
        if ((u32)len > tp->maxseg) {
            len = tp->maxseg;
            sendalot = 1;
        }
        if ((s32)((tp->snd_nxt + len) - (tp->snd_una + get_snd_queued(tp))) < 0) {
            flags &= ~1;
        }
        recwin = get_rcv_space(tp);
        fin = flags & 1;

        if (fin != 0) {
            if ((tp->flags & 0x10) == 0) {
                goto send;
            }
            if (tp->snd_nxt == tp->snd_una) {
                goto send;
            }
        }
        if (tp->flags & 1) {
            goto send;
        }
        if (flags & 6) {
            goto send;
        }
        if ((s32)(tp->snd_up - tp->snd_una) > 0) {
            goto send;
        }
        if (len != 0) {
            if ((u32)len == tp->maxseg) {
                goto send;
            }
            if (sendalot != 0) {
                goto send;
            }
            if ((u32)tp->f204_b7 == 1) {
                t = get_snd_queued(tp);
            } else {
                t = ((u32)get_snd_queued(tp) < tp->snd_bufsize) ? get_snd_queued(tp) : tp->snd_bufsize;
            }
            if ((idle != 0 || (tp->flags & 4)) && len + off >= t) {
                goto send;
            }
            if (tp->force != 0) {
                goto send;
            }
            if ((u32)len >= tp->max_sndwnd >> 1) {
                goto send;
            }
            if ((s32)(tp->snd_nxt - tp->snd_max) < 0) {
                goto send;
            }
        }
        if (recwin > 0) {
            win = recwin - (s32)(tp->rcv_adv - tp->rcv_nxt);
            if (win < 0) {
                win = -win;
            }
            lim = ((tp->maxseg > 40) ? (tp->maxseg - 40) : 1) << 1;
            if ((u32)win >= (u32)lim) {
                goto send;
            }
            if (win * 2 >= get_rcv_bufsize(tp)) {
                goto send;
            }
        }
        if ((u32)get_snd_queued(tp) != 0 && tp->timers[0] == 0 && tp->timers[1] == 0) {
            tp->rxtshift = 0;
            t = ((tp->srtt >> 2) + tp->rttvar) >> 1;
            tp->timers[1] = t * ts->backoff[tp->rxtshift];
            if (tp->timers[1] < 10) {
                tp->timers[1] = 10;
            } else if (tp->timers[1] > 120) {
                tp->timers[1] = 120;
            }
            if (tp->rxtshift < 12) {
                tp->rxtshift++;
            }
        }
        return 0;

send:
        if (fin != 0 && (tp->flags & 0x10) && tp->snd_nxt == tp->snd_max) {
            tp->snd_nxt = tp->snd_nxt - 1;
            off -= 1;
        }
        th->seq = cpu_to_net32(tp->snd_una + off);
        optp = 0;
        optlen = 0;
        th->ack = cpu_to_net32(tp->rcv_nxt);
        if (flags & 2) {
            tp->rexmit_bytes = 0;
            reset_slot_index(tp);
            opt[0] = 2;
            optp = opt;
            opt[1] = 4;
            tmp = cpu_to_net16((tp->rcv_bufsize < (u32)mss) ? tp->rcv_bufsize : mss);
            NetMemcpy(optp + 2, &tmp, 2);
            optlen = 4;
            if (tp->sack_flags & 1) {
                opt[4] = 4;
                opt[5] = 2;
                opt[6] = 1;
                opt[7] = 1;
                optlen = 8;
            }
        }
        if ((tp->sack_flags & 2) && tp->sack[0].start != tp->sack[0].end) {
            opt[optlen++] = 1;
            opt[optlen++] = 1;
            opt[optlen] = 5;
            sackoff = optlen + 1;
            optp = opt;
            q = tp;
            sack_length = 2;
            i = 0;
            optlen += 2;
            while (i < 5 && q->sack[0].start != q->sack[0].end && (s32)optlen + 8 <= 40) {
                tmp4 = cpu_to_net32(q->sack[0].start);
                tmp4b = cpu_to_net32(q->sack[0].end);
                NetMemcpy(optp + optlen, &tmp4, 4);
                NetMemcpy(optp + (u16)(optlen + 4), &tmp4b, 4);
                optlen += 8;
                sack_length += 8;
                q = (TcpTcb *)((u8 *)q + sizeof(TcpSeqRange));
                i++;
            }
            opt[sackoff] = (u8)sack_length;
        }
        while ((optlen % 4) != 0) {
            optp[optlen] = 1;
            optlen++;
        }
        i = optlen;
        avail = tp->maxseg - i;
        if (len > avail) {
            len = avail;
            flags &= ~1;
            sendalot = 1;
        }
        th->flags = flags;
        if ((u32)recwin < ((u32)get_rcv_bufsize(tp) >> 2) && (u32)recwin < tp->maxseg) {
            recwin = 0;
        }
        if (recwin < (s32)(tp->rcv_adv - tp->rcv_nxt)) {
            recwin = tp->rcv_adv - tp->rcv_nxt;
        }
        if ((u32)recwin > tp->rcv_bufsize) {
            recwin = tp->rcv_bufsize;
        }
        th->win = cpu_to_net16(recwin);
        if ((s32)(tp->snd_up - tp->snd_nxt) > 0) {
            th->urp = cpu_to_net16(tp->snd_up - tp->snd_nxt);
            flags |= 0x20;
        } else {
            tp->snd_up = tp->snd_una;
        }
        if (len != 0 && off + len == get_snd_queued(tp)) {
            flags |= 8;
        }
        win = 0;
        th->sum = win;
        th->flags = flags;
        th->off = (((i + (s32)sizeof(TcpHdr)) >> 2) << 4) & 0xf0;
        m = alloc_free_entry();
        if (m == 0) {
            return -0x101;
        }
        m->fragment_count = 0;
        m->total_bytes = 0;
        if (tcp_gather_send_data(off, len, m, tp) < 0) {
            m->fragment_count = 0;
            m->total_bytes = 0;
        }
        if (optlen != 0) {
            m->total_bytes += optlen;
            m->fragments[m->fragment_count].length = optlen;
            set_value_and_enable(&m->fragments[m->fragment_count].buffer, optp);
            m->fragment_count++;
        }
        header_bytes = sizeof(TcpHdr);
        m->total_bytes += header_bytes;
        m->fragments[m->fragment_count].length = header_bytes;
        set_value_and_enable(&m->fragments[m->fragment_count].buffer, th);
        m->fragment_count++;
        th->sum = calc_transport_checksum(&tp->local, &tp->remote, 6, m, 1);
        if (tp->force == 0 || tp->timers[1] == 0) {
            win = tp->snd_nxt;
            if (flags & 2) {
                tp->snd_nxt = win + 1;
            }
            if (flags & 1) {
                tp->snd_nxt += 1;
                tp->flags |= 0x10;
            }
            if (tp->snd_una != tp->recover) {
                tp->pipe += len;
            }
            if (len > 0) {
                s32 first = tp->snd_una + off;
                s32 last = len + first;
                if ((s32)(last - tp->snd_nxt) > 0) {
                    tp->snd_nxt += len;
                } else {
                    tcp_sack_mark_rexmit(tp, first, last);
                }
            }
            if ((s32)(tp->snd_nxt - tp->snd_max) > 0) {
                tp->snd_max = tp->snd_nxt;
                if (tp->rtt == 0) {
                    tp->rtt = 1;
                    tp->rtseq = win;
                }
            }
            if (tp->timers[0] == 0 && tp->snd_nxt != tp->snd_una) {
                tp->timers[0] = tp->rxtcur;
                if (tp->timers[1] != 0) {
                    tp->timers[1] = 0;
                    tp->rxtshift = 0;
                }
            }
        } else if ((s32)(tp->snd_nxt + len - tp->snd_max) > 0) {
            tp->snd_max = tp->snd_nxt + len;
        }
        {
            s16 rc = dispatch_by_addr_family(m, &tp->remote, &tp->local, tp->ip4_opts, &tp->ip6_opts, 6);
            release_entry(m);
            if (rc < 0) {
                return rc;
            }
        }
        if (recwin > 0) {
            if ((s32)(tp->rcv_nxt + recwin - tp->rcv_adv) > 0) {
                tp->rcv_adv = tp->rcv_nxt + recwin;
            }
        }
        tp->flags &= ~1;
        tp->ack_delay = 0;
        if (sendalot == 0) {
            break;
        }
        NetYieldOutsideDispatcherThread();
    }
    return 0;
}
#pragma pop
s16 tcp_respond(NetworkAddress *dst, NetworkAddress *src_addr, u16 sport, u16 dport, s32 seq, s32 ack, u8 flags) {
    TcpHdr src;
    TcpHdr hdr;
    NetPacket *pkt;
    UdpSendOptions opts;

    NetMemset(&opts, 0, 16);
    if (!AT_IP_IsReachable(dst, src_addr)) {
        return -1;
    }
    src.sport = cpu_to_net16(sport);
    src.dport = cpu_to_net16(dport);
    src.seq = cpu_to_net32(seq);
    src.ack = cpu_to_net32(ack);
    src.off = 0x50;
    src.flags = flags;
    src.urp = 0;
    src.sum = 0;
    src.win = 0;
    pkt = alloc_free_entry();
    if (pkt == NULL) {
        return -0x101;
    }
    pkt->fragment_count = 1;
    pkt->total_bytes = 20;
    pkt->fragments[0].length = 20;
    NetMemcpy(&hdr.sport, &src.sport, 2);
    NetMemcpy(&hdr.dport, &src.dport, 2);
    NetMemcpy(&hdr.seq, &src.seq, 4);
    NetMemcpy(&hdr.ack, &src.ack, 4);
    NetMemcpy(&hdr.off, &src.off, 1);
    NetMemcpy(&hdr.flags, &src.flags, 1);
    NetMemcpy(&hdr.win, &src.win, 2);
    NetMemcpy(&hdr.sum, &src.sum, 2);
    NetMemcpy(&hdr.urp, &src.urp, 2);
    set_value_and_enable(&pkt->fragments[0].buffer, &hdr);
    src.sum = calc_transport_checksum(src_addr, dst, 6, pkt, 1);
    NetMemcpy(&hdr.sum, &src.sum, 2);
    if (dispatch_by_addr_family(pkt, dst, src_addr, opts.ipv4, &opts.ipv6, 6) < 0) {
        release_entry(pkt);
        return -1;
    }
    release_entry(pkt);
    return 0;
}

extern TcpTcb *tcp_close(TcpTcb *self) {
    TcpState *g = &tcp_protocol_state;
    s16 idx;
    s32 tmp;
    s32 pad[2];

    (void)pad;
    if (self == NULL) {
        return NULL;
    }
    if (self->flags & 0x80) {
        if (!(self->flags & 0x20)) {
            idx = (s16)(self - g->tcbs);
            NetDispatchSocketEvent(idx, self->event_ctx, 3, 3);
            self->flags |= 0x20;
        }
        close_if_open(self);
        tcp_free_rcv_buf(self);
        idx = self->listener;
        tmp = (u32)idx;
        if (tmp != 0xffff) {
            TcpTcb *e = g->tcbs;
            e += idx;
            if (e->state == 1) {
                e->pending -= 1;
            }
        }
        NetDispatchSocketEvent((s16)(self - g->tcbs), self->event_ctx, 3, 0xff);
        self->state = 0;
        g->freed = (s16)(self - g->tcbs);
        return NULL;
    }
    self->t_state = 0;
    self->timers[0] = 0;
    self->timers[1] = 0;
    self->timers[2] = 0;
    self->timers[3] = 0;
    return self;
}

extern s16 AT_TCP_Mss(TcpTcb *tp) {
    s32 mss = AT_IP_GetMssFromDstSrc(&tp->remote, &tp->local);

    return tp->maxseg < mss ? tp->maxseg : mss;
}

extern TcpTcb *tcp_newconn(TcpTcb *self, TcpHdr *th, NetworkAddress *a, NetworkAddress *b) {
    u16 v;
    TcpTcb *dst;
    s32 w;
    s32 n;
    s16 idx;
    u8 *sp;

    if (self->backlog <= self->pending) return NULL;
    idx = tcp_alloc_tcb();
    if (idx < 0) return NULL;

    dst = tcp_protocol_state.tcbs;
    dst += idx;
    dst->hdr.sport = self->hdr.sport;
    v = net_to_cpu16(self->hdr.dport);
    if (v == 0) {
        v = th->sport;
        dst->hdr.dport = cpu_to_net16(v);
    } else {
        dst->hdr.dport = cpu_to_net16(v);
    }

    if (is_addr_unspecified(&self->remote)) {
        NetMemcpy(&dst->remote, a, sizeof(dst->remote));
    } else {
        NetMemcpy(&dst->remote, &self->remote, sizeof(dst->remote));
    }
    NetMemcpy(&dst->local, b, sizeof(dst->local));
    NetMemcpy(dst->ip4_opts, self->ip4_opts, 3);
    NetMemcpy(&dst->ip6_opts, &self->ip6_opts, 12);

    n = AT_IP_GetMssFromDstSrc(&dst->remote, &dst->local);
    w = dst->maxseg;
    w = (w < n) ? w : n;
    if ((s16)w < 0) {
        dst->state = 0;
        return NULL;
    }

    dst->snd_bufsize = self->snd_bufsize;
    dst->rcv_bufsize = self->rcv_bufsize;
    if (tcp_alloc_snd_buf(dst) < 0) {
        dst->state = 0;
        return NULL;
    }
    if (tcp_alloc_rcv_buf(dst) < 0) {
        close_if_open(dst);
        dst->state = 0;
        return NULL;
    }

    dst->event_ctx = self->event_ctx;
    dst->listener = (s16)(self - tcp_protocol_state.tcbs);
    self->pending += 1;
    dst->sack_flags = self->sack_flags;
    dst->ack_now = self->ack_now;
    dst->initial_window = self->initial_window;
    dst->flags = self->flags;
    dst->maxseg = self->maxseg;
    return dst;
}
