#ifndef PSO_NETWORK_FLOOREVENTCOMMAND_H
#define PSO_NETWORK_FLOOREVENTCOMMAND_H

#include "pso/network/protocol/protocol_types.h"
#include <stddef.h>

// 6x67: Triggers a set event on a floor. Sent by send_6x67_wave_trigger_event, TObjEvtCollision::run_task,
// the enemy containers' receive_physical_attack and the quest opcodes setevt and start_setevt; received
// by handle_6x67_trigger_set_event, which runs the event on the current floor or flags it on another.
struct G_FloorEvent_6x67 : G_ClientIDHeader {
    // entity_id is the event source entity or 0/NO_ENTITY_ID.
    s32 floor;
    s32 event_id;
    s32 sender_client_id;

    void init() {
        subcommand = SUBCMD_6x67_FLOOR_EVENT;
        size = 4;
    }

    void bswap() {
        bswap_header();
        bswap_32(reinterpret_cast<u32 *>(&floor));
        bswap_32(reinterpret_cast<u32 *>(&event_id));
        bswap_32(reinterpret_cast<u32 *>(&sender_client_id));
    }

    void send() {
        bswap();
        send_subcommand(this);
    }
};

LAYOUT_ASSERT(FloorEventCommandSize, sizeof(G_FloorEvent_6x67) == 0x10);
LAYOUT_ASSERT(FloorEventSenderOffset, offsetof(G_FloorEvent_6x67, sender_client_id) == 0xC);

void handle_6x67_trigger_set_event(game_subcommand *subcommand);

#endif
