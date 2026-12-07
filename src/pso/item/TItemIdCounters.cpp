#include "pso/enemy/EnemyStateRecord.h"
#include "types.h"
#include "pso/network/protocol/ItemDropPacket.h"
#include "pso/item/TItem.h"
#include "pso/item/FloorItemSync.h"
#include "pso/ui/keyboard/SystemBootInit.h"
#include <stddef.h>
#include "pso/network/TLobby.h"
#include "pso/item/TItemData.h"
#include "pso/object/base/ObjectSetData.h"
#include "pso/enemy/TObjEnemy.h"
#include "pso/player/TObjPlayer.h"
#include "pso/map/FloorArea.h"
#include "pso/map/FloorMapSelection.h"
#include "pso/network/protocol/protocol_types.h"
#include "pso/system/memory.h"
#include "pso/system/byteswap.h"
#include "pso/network/TGameProtocol.h"
#include "pso/item/TItemIdCounters.h"
#include "pso/quest/QuestFloorDesignation.h"
#include "pso/object/base/TObjCharaHelpers.h"
#include "pso/boss/darkfalz/TOBoss4Rock.h"
#include "pso/camera/TCameraCtrl.h"
#include "pso/network/protocol/subcmd_6x.h"
#include "pso/network/protocol/SubcommandHandlers.h"
#include "pso/item/item_create.h"
#include "pso/item/item_pmt.h"
#include "pso/map/TSetManager.h"
#include "pso/object/base/EntityId.h"
#include "pso/enemy/EnemyRtIndex.h"

s32 lbl_805D54E0;
s32 build_item_id_mode;
// The per-client item id tables (12 s32 each, allocated by TItemIdCounters).
s32 *item_sync_counter_table;
s32 *item_id_counter_table;

void QuestObjectEntry::copy_from(QuestObjectEntry *src) {
    flags = src->flags;
    drop_id_base = src->drop_id_base;
}

s32 set_quest_object_entry(s16 index, QuestObjectEntry *entry) {
    if (index > SET_OBJECT_ROW_COUNT - 1) {
        return 0;
    }
    quest_object_entries[index].copy_from(entry);
    return 1;
}

void G_DestroyFloorItem_6x5C::bswap() {
    header.bswap();
    bswap_32(&floor);
    bswap_32(&item_id);
}

G_DropItem_DC_6x5F::G_DropItem_DC_6x5F() {
    header.subcommand = SUBCMD_6x5F_DROP_ITEM;
    header.size = 10;
}

G_DropItem_PC_V3_BB_6x5F::G_DropItem_PC_V3_BB_6x5F() {
    __base_G_DropItem_DC_6x5F.header.subcommand = SUBCMD_6x5F_DROP_ITEM;
    version[0] = 2;
    version[1] = 0;
    version[2] = 0;
    version[3] = 0;
    __base_G_DropItem_DC_6x5F.header.size = 11;
}

void bswap_item_packet(G_DropItem_DC_6x5F *packet) {
    packet->header.bswap();
    bswap_item(&packet->item);
}

void G_DropItem_PC_V3_BB_6x5F::send() {
    bswap_item_packet(&__base_G_DropItem_DC_6x5F);
    send_subcommand(reinterpret_cast<u8 *>(this));
}

TItemIdCounters::TItemIdCounters() {
    item_id_counter_table = new s32[12];
    item_sync_counter_table = new s32[12];
    reset_item_id_counters();
    lbl_805D54E0 = 0;
    build_item_id_mode = 0;
}

TItemIdCounters::~TItemIdCounters() {
    delete[] item_sync_counter_table;
    item_sync_counter_table = NULL;
    delete[] item_id_counter_table;
    item_id_counter_table = NULL;
}

void reset_item_id_counters() {
    s32 i;
    if (item_sync_counter_table == NULL || item_id_counter_table == NULL) {
        return;
    }
    for (i = 0; i < CLIENT_SLOT_COUNT; i++) {
        item_sync_counter_table[i] = (i << 21) + 0x10000;
        item_id_counter_table[i] = (i << 21) + 0x10010000;
    }
}

u32 advance_item_id_counter(u16 client) {
    if (get_current_floor_area() == AREA_LOBBY)
        return reinterpret_cast<u32 *>(item_id_counter_table)[client]++;
    return reinterpret_cast<u32 *>(item_sync_counter_table)[client]++;
}

void handle_6x62(game_subcommand *) {}

void add_item_condition(s16 floor, f32 x, f32 z, s16 room, TItemData *item) {
    FloorItem entry;
    entry.floor = floor;
    entry.x = x;
    entry.z = z;
    entry.room_id = room;
    entry.item.copy_from(item);
    observe_item_id(item->id);
    insert_item_condition(&entry);
}

void handle_6x5F_drop_item(game_subcommand *subcommand) {
    G_DropItem_DC_6x5F *pkt = static_cast<G_DropItem_DC_6x5F *>(subcommand);
    bswap_item_packet(pkt);
    if ((u32)pkt->header.size * 4 == sizeof(G_DropItem_DC_6x5F)) {
        pkt->item.item.convert_from_version(0);
    } else {
        pkt->item.item.convert_from_version(2);
    }
    pkt->item.item.decode_from_network();
    s32 kind = pkt->item.source_type;
    if (kind == 1) {
        EnemyStateRecord row = enemy_state_records[pkt->item.entity_index];
        row.drop_id = 0xFFFF;
        TObjEnemy::apply_by_index(pkt->item.entity_index, &row);
    } else {
        QuestObjectEntry row = quest_object_entries[pkt->item.entity_index];
        row.drop_id_base = 0xFFFF;
        set_quest_object_entry(pkt->item.entity_index, &row);
    }
    spawn_dropped_item_from_msg(&pkt->item, 0);
}

void handle_6x60_standard_drop_item_request(game_subcommand *subcommand) {
    G_StandardDropItemRequest_PC_V3_BB_6x60 *req = static_cast<G_StandardDropItemRequest_PC_V3_BB_6x60 *>(subcommand);
    const G_StandardDropItemRequest_DC_6x60 &drop = req->__base_G_StandardDropItemRequest_DC_6x60;
    s32 client;
    s32 slot;
    s8 rt_index;
    req->__base_G_StandardDropItemRequest_DC_6x60.bswap();
    if ((u32)(drop.header.size * 4) == sizeof(G_StandardDropItemRequest_DC_6x60)) {
        client = drop.floor;
        slot = get_floor_area(client);
    } else {
        client = drop.floor;
        slot = req->effective_area;
    }
    rt_index = (s8)drop.rt_index;
    if (rt_index == RT_INDEX_BOX) {
        if (drop.ignore_def != 0) {
            drop_item_from_source(drop.entity_index, client, drop.room, slot, drop.pos.x, drop.pos.z);
            return;
        }
        drop_item_from_source(drop.entity_index, client, drop.room, slot, drop.pos.x, drop.pos.z);
        return;
    }
    process_enemy_drop_request(rt_index, drop.entity_index, client, drop.room, slot, drop.pos.x, drop.pos.z);
}

void handle_box_drop_directive(G_SpecializableItemDropRequest_6xA2 *request);

void handle_6xA2_specializable_item_drop_request(game_subcommand *subcommand) {
    G_SpecializableItemDropRequest_6xA2 *request = static_cast<G_SpecializableItemDropRequest_6xA2 *>(subcommand);
    const G_StandardDropItemRequest_PC_V3_BB_6x60 &extended = *request;
    const G_StandardDropItemRequest_DC_6x60 &drop = extended.__base_G_StandardDropItemRequest_DC_6x60;
    s8 rt_index;
    request->bswap();
    rt_index = static_cast<s8>(drop.rt_index);
    if (rt_index == RT_INDEX_BOX) {
        if (drop.ignore_def != 0) {
            drop_item_from_source(drop.entity_index, drop.floor, drop.room, extended.effective_area, drop.pos.x,
                                  drop.pos.z);
            return;
        }
        handle_box_drop_directive(request);
        return;
    }
    process_enemy_drop_request(rt_index, drop.entity_index, drop.floor, drop.room, extended.effective_area, drop.pos.x,
                               drop.pos.z);
}

void process_enemy_drop_request(s32 rt_index, s16 source, int client, s16 room, int slot, f32 x, f32 z) {
    u32 id;
    if (source != -1) {
        TItemData item;
        EnemyStateRecord row = enemy_state_records[source];
        if (row.drop_id != 0xFFFF) {
            id = build_item_id(row.drop_id);
            row.drop_id = 0xFFFF;
            TObjEnemy::apply_by_index(source, &row);
            item.init();
            drop_item_from_slot(rt_index, slot, &item);
            item.id = id;
            if (item.isValidGroundDrop()) {
                item.encode_for_network();
                G_DropItem_PC_V3_BB_6x5F delivery;
                FloorItem &floor_item = delivery.__base_G_DropItem_DC_6x5F.item;
                floor_item.floor = client;
                floor_item.source_type = 1;
                floor_item.entity_index = source;
                floor_item.x = x;
                floor_item.z = z;
                floor_item.item.copy_from(&item);
                floor_item.room_id = room;
                delivery.send();
            }
        }
    }
}

void drop_item_from_source(s16 source, int client, s16 room, int slot, f32 x, f32 z) {
    TItemData item;
    u32 id;
    if (source != -1) {
        QuestObjectEntry row = quest_object_entries[source];
        if (row.drop_id_base != 0xFFFF) {
            id = build_item_id(row.drop_id_base);
            row.drop_id_base = 0xFFFF;
            set_quest_object_entry(source, &row);
            item.init();
            drop_item(slot, &item);
            item.id = id;
            if (item.isValidGroundDrop()) {
                item.encode_for_network();
                G_DropItem_PC_V3_BB_6x5F delivery;
                FloorItem &floor_item = delivery.__base_G_DropItem_DC_6x5F.item;
                floor_item.floor = client;
                floor_item.source_type = 2;
                floor_item.entity_index = source;
                floor_item.x = x;
                floor_item.z = z;
                floor_item.room_id = room;
                floor_item.item.copy_from(&item);
                delivery.send();
            }
        }
    }
}

void remove_item_condition_at(s16 floor, s32 item_id) {
    remove_item_condition(floor, item_id);
}

void handle_6x5A_pick_up_item_request(game_subcommand *subcommand) {
    G_PickUpItemRequest_6x5A *command = static_cast<G_PickUpItemRequest_6x5A *>(subcommand);
    command->bswap();
    if (find_item_condition(command->floor, command->item_id) != 0) {
        G_PickUpItem_6x59 cmd;
        cmd.header.client_id = command->header.client_id;
        cmd.client_id2 = command->header.client_id;
        cmd.floor = command->floor;
        cmd.item_id = command->item_id;
        cmd.send();
    }
}

void handle_6x5C_destroy_floor_item(game_subcommand *subcommand) {
    G_DestroyFloorItem_6x5C *destroy = static_cast<G_DestroyFloorItem_6x5C *>(subcommand);
    destroy->bswap();
    remove_item_condition(destroy->floor, destroy->item_id);
}

void handle_box_drop_directive(G_SpecializableItemDropRequest_6xA2 *request) {
    const G_StandardDropItemRequest_PC_V3_BB_6x60 &extended = *request;
    const G_StandardDropItemRequest_DC_6x60 &drop = extended.__base_G_StandardDropItemRequest_DC_6x60;
    ObjectSetData set;
    TItemData item;
    u32 id;
    s32 source = drop.entity_index;
    if (source != -1) {
        QuestObjectEntry row = quest_object_entries[static_cast<s16>(source)];
        if (row.drop_id_base != 0xFFFF) {
            id = build_item_id(row.drop_id_base);
            row.drop_id_base = 0xFFFF;
            set_quest_object_entry(source, &row);
            set.scale.z = request->scale_z;
            set.set_params[0] = request->set_params[0];
            set.set_params[1] = request->set_params[1];
            set.set_params[2] = request->set_params[2];
            item.unpack_from_item(&set);
            if (0.0f == set.scale.z) {
                const u8 data0 = item.data1.data_u8[0];
                const u8 data1 = item.data1.data_u8[1];
                item.init();
                item.data1.data_u8[0] = data0;
                item.data1.data_u8[1] = data1;
                drop_meseta_from_slot(extended.effective_area, &item);
            }
            item.id = id;
            if (item.isValidGroundDrop()) {
                item.encode_for_network();
                G_DropItem_PC_V3_BB_6x5F delivery;
                FloorItem &floor_item = delivery.__base_G_DropItem_DC_6x5F.item;
                floor_item.floor = drop.floor;
                floor_item.source_type = 2;
                floor_item.entity_index = source;
                floor_item.x = drop.pos.x;
                floor_item.z = drop.pos.z;
                floor_item.room_id = drop.room;
                floor_item.item.copy_from(&item);
                delivery.send();
            }
        }
    }
}

void observe_item_id(s32 item_id) {
    int id = item_id;
    if (get_current_floor_area() != AREA_LOBBY) {
        s32 lo = 0x10000;
        if (lo < id && id < 0x2010000) {
            u16 idx = id >> 21;
            if (item_sync_counter_table[idx] <= id) {
                set_boss_buf_entry(id + 1, idx);
            }
        }
    }
}

u32 build_item_id(u16 drop_id_base) {
    u32 id;
    if (get_main_phase() == MAIN_PHASE_ONLINE) {
        if (is_quest_active()) {
            id = drop_id_base | 0x06030000;
        } else {
            id = drop_id_base | 0x06010000;
        }
    } else if (build_item_id_mode == 1) {
        id = drop_id_base | 0x06020000;
    } else {
        id = drop_id_base | 0x06010000;
    }
    return id;
}
