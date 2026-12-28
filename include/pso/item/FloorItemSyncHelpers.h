#ifndef PSO_ITEM_FLOORITEMSYNCHELPERS_H
#define PSO_ITEM_FLOORITEMSYNCHELPERS_H

// FloorItemSync.cpp's header inlines, for that file only.

void bswap_sync_item_state_header(G_SyncItemState_6x6D_Decompressed *header) {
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

SHARED_INLINE void bswap_item(FloorItem *item) {
    bswap_16(reinterpret_cast<u16 *>(&item->entity_index));
    bswap_32(reinterpret_cast<u32 *>(&item->x));
    bswap_32(reinterpret_cast<u32 *>(&item->z));
    bswap_16(reinterpret_cast<u16 *>(&item->room_id));
    bswap_16(&item->drop_number);
    item->item.bswap();
}

SHARED_INLINE void set_floor_items_synced_flag(void) {
    floor_items_synced_flag.set(1);
}

SHARED_INLINE void build_6x63_packet(G_DestroyFloorItem_6x63 *destroy) {
    destroy->item_id = -1;
    destroy->header.subcommand = SUBCMD_6x63_DESTROY_FLOOR_ITEM;
    destroy->header.size = sizeof(G_DestroyFloorItem_6x63) / 4;
}

SHARED_INLINE void G_DestroyFloorItem_6x63::send() {
    bswap();
    send_subcommand(this);
}

SHARED_INLINE void G_DestroyFloorItem_6x63::bswap() {
    header.bswap();
    bswap_32(&item_id);
    bswap_32(&floor);
}

SHARED_INLINE int TLobby::get_lobby_flag() {
    return entity_table_count;
}

#endif
