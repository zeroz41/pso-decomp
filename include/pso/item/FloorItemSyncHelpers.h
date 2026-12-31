#ifndef PSO_ITEM_FLOORITEMSYNCHELPERS_H
#define PSO_ITEM_FLOORITEMSYNCHELPERS_H

// Floor item helpers of FloorItemSync.cpp; TItemIdCounters.cpp byte-swaps its drop packets with bswap_item.

#include "types.h"
#include "pso/item/FloorItemSync.h"
#include "pso/network/TGameProtocol.h"
#include "pso/network/protocol/subcmd_6x.h"
#include "pso/system/byteswap.h"
#include "pso/system/data/FlagWord.h"
#include "pso/network/client_id.h"
#include "ArrayCount.h"

extern "C" {
extern FlagWord floor_items_synced_flag;
void set_floor_items_synced_flag(void);
}

static void bswap_sync_item_state_header(G_SyncItemState_6x6D_Decompressed *header) {
    for (s32 i = 0; i < ARRAY_COUNT(header->next_drop_number_per_floor); ++i) {
        bswap_16(&header->next_drop_number_per_floor[i]);
    }
    for (s32 i = 0; i < CLIENT_SLOT_COUNT; ++i) {
        bswap_32(&header->next_item_id_per_player[i]);
    }
    for (s32 i = 0; i < ARRAY_COUNT(header->floor_item_count_per_floor); ++i) {
        bswap_32(&header->floor_item_count_per_floor[i]);
    }
}

// Byte-swaps a floor item record (a 6x5F drop's or a 6x6D sync record).
inline void bswap_item(FloorItem *item) {
    bswap_16(reinterpret_cast<u16 *>(&item->entity_index));
    bswap_32(reinterpret_cast<u32 *>(&item->x));
    bswap_32(reinterpret_cast<u32 *>(&item->z));
    bswap_16(reinterpret_cast<u16 *>(&item->room_id));
    bswap_16(&item->drop_number);
    item->item.bswap();
}

inline void set_floor_items_synced_flag(void) {
    floor_items_synced_flag.set(1);
}

inline void build_6x63_packet(G_DestroyFloorItem_6x63 *destroy) {
    destroy->item_id = -1;
    destroy->subcommand = SUBCMD_6x63_DESTROY_FLOOR_ITEM;
    destroy->size = sizeof(G_DestroyFloorItem_6x63) / 4;
}

inline void G_DestroyFloorItem_6x63::send() {
    bswap();
    send_subcommand(this);
}

inline void G_DestroyFloorItem_6x63::bswap() {
    bswap_header();
    bswap_32(&item_id);
    bswap_32(&floor);
}

#endif
