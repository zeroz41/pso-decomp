#include "pso/network/UdpRuntime.h"
#include "pso/network/SocketEvents.h"
#include "pso/network/NetworkDispatch.h"
#include "pso/network/NetworkRuntimeSlots.h"
#include "pso/network/PppChap.h"
#include "pso/network/NetworkPacketPool.h"
#include "pso/network/netcfg.h"
#include "pso/network/BufferRef.h"
#include "pso/network/IPv6.h"

#include "types.h"
#include "pso/network/Ppp.h"


#include <stddef.h>

#include "pso/network/IPv6Send.h"
#include "pso/network/NetStackTypes.h"
#include "pso/network/NetworkRuntime.h"
#include "pso/system/ArrayCount.h"



NetworkDispatchState network_dispatch_state;


void rtos_term(void) {
    NetMemset(&network_dispatch_state.lock_handle, 0, offsetof(NetworkDispatchState, pad_F4));
    AT_TerminateRTOS();
}
s16 rtos_init(void) {
    NetMemset(&network_dispatch_state, 0, offsetof(NetworkDispatchState, pad_F4));
    network_dispatch_state.interval = 0x1E;
    return AT_InitializeRTOS();
}

s32 dispatcher_term(void) {
    lock_mutex(network_dispatch_state.lock_handle);
    AT_TerminateTask(network_dispatch_state.thread_ids[1]);
    AT_TerminateTask(network_dispatch_state.thread_ids[0]);
    AT_DeleteTask(network_dispatch_state.thread_ids[1]);
    AT_DeleteTask(network_dispatch_state.thread_ids[0]);
    clear_slot_for_handle(network_dispatch_state.queue_handle);
    unlock_mutex(network_dispatch_state.lock_handle);
    NetReleaseMutex(network_dispatch_state.lock_handle);
    return 0;
}

s16 NetInitializeDispatcher(void) {
    NetQueueHandle *p4 = &network_dispatch_state.queue_handle;
    NetThreadHandle *p8;
    NetThreadHandle *p12;
    if (create_message_queue(p4) < 0) {
        return -0x100;
    }
    if (create_mutex(&network_dispatch_state.lock_handle) < 0) {
        clear_slot_for_handle(*p4);
        return -0x100;
    }
    p8 = &network_dispatch_state.thread_ids[0];
    if (AT_CreateTask(NetRunProtocolDispatchLoop, p8) < 0) {
        clear_slot_for_handle(*p4);
        NetReleaseMutex(network_dispatch_state.lock_handle);
        return -0x100;
    }
    p12 = &network_dispatch_state.thread_ids[1];
    if (AT_CreateTask(NetRunTimerDispatchLoop, p12) < 0) {
        AT_DeleteTask(*p8);
        clear_slot_for_handle(*p4);
        NetReleaseMutex(network_dispatch_state.lock_handle);
        return -0x100;
    }
    AT_StartTask(*p8);
    AT_StartTask(*p12);
    return 0;
}

extern void NetYieldOutsideDispatcherThread(void) {
    NetworkDispatchState *g = &network_dispatch_state;
    NetThreadHandle self;

    NetStoreCurrentThread(&self);
    if (self != g->thread_ids[0] && self != g->thread_ids[1]) {
        unlock_mutex(g->lock_handle);
        NetYieldThread();
        lock_mutex(g->lock_handle);
    }
}

extern void NetRunTimerDispatchLoop(void) {
    NetworkDispatchState *g = &network_dispatch_state;
    s32 now;
    s16 i;
    s16 j;
    s16 due;
    u32 next;

    for (;;) {
        net_sleep_ms(network_dispatch_state.interval);
        for (i = 0; i < ARRAY_COUNT(g->timers); i++) {
            if (g->timers[i].active == 0 || g->timers[i].fn == NULL) {
                continue;
            }
            get_time_ms(&now);
            due = 0;
            if (g->timers[i].last < g->timers[i].next) {
                if (g->timers[i].next <= now || now < g->timers[i].last) {
                    due = 1;
                }
            } else if (g->timers[i].next <= now && now < g->timers[i].last) {
                due = 1;
            }
            if (due == 0) {
                continue;
            }
            if (g->timers[i].lock_callback != 0) {
                lock_mutex(network_dispatch_state.lock_handle);
            }
            g->timers[i].fn();
            if (g->timers[i].lock_callback != 0) {
                unlock_mutex(network_dispatch_state.lock_handle);
            }
            next = now + g->timers[i].period;
            if (g->timers[i].period > network_dispatch_state.interval) {
                for (j = 0; j < ARRAY_COUNT(g->timers); j++) {
                    if (i != j && g->timers[j].active != 0 && g->timers[j].next == next &&
                        g->timers[j].period > network_dispatch_state.interval) {
                        next += network_dispatch_state.interval;
                    }
                }
            }
            g->timers[i].last = now;
            g->timers[i].next = next;
        }
    }
}

extern s32 NetUnregisterTimer(NetTimerCallback fn) {
    NetworkDispatchState *g = &network_dispatch_state;
    s16 i;

    if (fn == NULL) {
        return -0x100;
    }
    for (i = 0; i < ARRAY_COUNT(network_dispatch_state.timers); i++) {
        if (network_dispatch_state.timers[i].active != 0 && network_dispatch_state.timers[i].fn == fn) {
            g->timers[i].active = 0;
            g->timers[i].fn = NULL;
            g->timers[i].lock_callback = 0;
            g->timers[i].period = 0;
            g->timers[i].last = 0;
            g->timers[i].next = 0;
            return 0;
        }
    }
    return -0x100;
}

s16 NetRegisterTimer(s32 period, s16 locked, NetTimerCallback fn) {
    u32 now;
    s32 *pint;
    s16 slot;
    s16 i;
    u32 cur;
    s32 iv;
    s16 j;
    u32 nxt;
    if (fn == NULL) {
        return -0x100;
    }
    pint = &network_dispatch_state.interval;
    if (period < network_dispatch_state.interval) {
        period = network_dispatch_state.interval;
    }
    slot = -1;
    i = 0;
    while (i < ARRAY_COUNT(network_dispatch_state.timers)) {
        if (network_dispatch_state.timers[i].active != 0) {
            if (network_dispatch_state.timers[i].fn == fn) {
                return -0x100;
            }
        } else if (slot < 0) {
            slot = i;
        }
        i++;
    }
    if (slot < 0 || slot >= ARRAY_COUNT(network_dispatch_state.timers)) {
        return -0x100;
    }
    get_time_ms((s32 *)&now);
    iv = *pint;
    cur = now;
    nxt = cur + period;
    if (period > iv) {
        j = 0;
        while (j < ARRAY_COUNT(network_dispatch_state.timers)) {
            if (network_dispatch_state.timers[j].active != 0 && network_dispatch_state.timers[j].next == nxt && network_dispatch_state.timers[j].period > iv) {
                nxt += iv;
            }
            j++;
        }
    }
    network_dispatch_state.timers[slot].period = period;
    network_dispatch_state.timers[slot].last = cur;
    network_dispatch_state.timers[slot].next = nxt;
    network_dispatch_state.timers[slot].lock_callback = locked;
    network_dispatch_state.timers[slot].fn = fn;
    network_dispatch_state.timers[slot].active = 1;
    return 0;
}

void NetEnqueueProtocolMessage(u8 *payload, s16 detail, s16 first, s16 second, u16 protocol) {
    NetProtocolMessage message;
    message.first = first;
    message.second = second;
    message.protocol = protocol;
    message.detail = detail;
    message.payload = payload;
    send_message_queue(network_dispatch_state.queue_handle, &message, sizeof(message));
}

void NetRunProtocolDispatchLoop(void) {
    NetProtocolMessage msg;
    s16 i;

    while (1) {
        NetReceiveMessage(network_dispatch_state.queue_handle, &msg, sizeof(msg));
        lock_mutex(network_dispatch_state.lock_handle);
        for (i = 0; i < ARRAY_COUNT(network_dispatch_state.handlers); i++) {
            if (network_dispatch_state.handlers[i].used != 0 && network_dispatch_state.handlers[i].type == msg.protocol) {
                if (network_dispatch_state.handlers[i].fn != NULL) {
                    network_dispatch_state.handlers[i].fn(msg.payload, msg.detail, msg.first, msg.second);
                }
                break;
            }
        }
        unlock_mutex(network_dispatch_state.lock_handle);
        dispatch_handler_by_id(msg.first, msg.second, msg.payload);
        NetYieldThread();
    }
}

s32 release_slot_by_id(u16 a) {
    NetworkDispatchState *g = &network_dispatch_state;
    s16 i;
    for (i = 0; i < ARRAY_COUNT(g->handlers); i++) {
        if (g->handlers[i].used != 0 && g->handlers[i].type == a) {
            g->handlers[i].used = 0;
            g->handlers[i].type = 0;
            g->handlers[i].fn = 0;
            return 0;
        }
    }
    return -0x100;
}

s32 register_protocol_handler(u16 type, NetProtocolHandler fn) {
    NetworkDispatchState *g = &network_dispatch_state;
    s16 i;
    s16 freei;

    if (fn == NULL) {
        return -0x100;
    }
    freei = -1;
    for (i = 0; i < ARRAY_COUNT(network_dispatch_state.handlers); i++) {
        if (network_dispatch_state.handlers[i].used != 0) {
            if (network_dispatch_state.handlers[i].type == type) {
                return -0x100;
            }
        } else if (freei < 0) {
            freei = i;
        }
    }
    if (freei < 0 || freei >= ARRAY_COUNT(g->handlers)) {
        return -0x100;
    }
    g->handlers[freei].used = 1;
    g->handlers[freei].type = type;
    g->handlers[freei].fn = fn;
    return 0;
}
