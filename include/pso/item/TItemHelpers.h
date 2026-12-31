#ifndef PSO_ITEM_TITEMHELPERS_H
#define PSO_ITEM_TITEMHELPERS_H

#ifndef TITEM_CPP
#error "TItemHelpers.h holds definitions of TItem.cpp; include it only there"
#endif

#include "pso/network/TGameProtocol.h"
#include "pso/network/client_id.h"
#include "pso/player/TObjPlayer.h"
#include "pso/item/armor/TItemProUnit.h"

// Accessors of items, players and floor items and the item packets' constructors, byte swaps and senders, defined
// here and compiled only by TItem.cpp, which includes this after init_item_system.

void CursorAction::set_pick_up() {
    kind = CURSOR_ACTION_PICK_UP;
}

s32 TObjColli::has_interactor() {
    return interactor != NO_ENTITY_ID;
}

void FloorItem::clear() {
    source_type = 0;
    floor = -1;
    entity_index = -1;
    x = 0.0f;
    z = 0.0f;
    room_id = -1;
    drop_number = 0;
    item.init();
}

FloorItem::FloorItem() {
    clear();
}

void TObjBase::set_entity_id(u16 id) {
    entity_id = id;
}

G_PickUpItemRequest_6x5A::G_PickUpItemRequest_6x5A() {
    item_id = -1;
    floor = 0;
    unused = 0;
    subcommand = SUBCMD_6x5A_PICK_UP_ITEM_REQUEST;
    size = 3;
}

void G_PickUpItemRequest_6x5A::bswap() {
    bswap_header();
    bswap_32(&item_id);
    bswap_16((u16 *)&floor);
    bswap_16(&unused);
}

void G_PickUpItemRequest_6x5A::send() {
    bswap();
    send_subcommand_to_leader(this);
}

G_PickUpItem_6x59::G_PickUpItem_6x59() {
    client_id2 = NO_ENTITY_ID;
    floor = 0;
    item_id = -1;
    subcommand = SUBCMD_6x59_PICK_UP_ITEM;
    size = 3;
}

void G_PickUpItem_6x59::send() {
    bswap();
    send_subcommand(this);
}

void G_PickUpItem_6x59::bswap() {
    bswap_header();
    bswap_16((u16 *)&client_id2);
    bswap_16((u16 *)&floor);
    bswap_32(&item_id);
}

G_DropStackedItem_DC_6x5D::G_DropStackedItem_DC_6x5D() {
    floor = 0;
    room_id = 0;
    pos.z = 0.0f;
    pos.x = 0.0f;
    subcommand = SUBCMD_6x5D_DROP_STACKED_ITEM;
    size = 9;
}

G_DropStackedItem_PC_V3_BB_6x5D::G_DropStackedItem_PC_V3_BB_6x5D() {
    item_version = 2;
    unused3[0] = 0;
    unused3[1] = 0;
    unused3[2] = 0;
    size = 10;
}

void G_DropStackedItem_PC_V3_BB_6x5D::send() {
    bswap();
    send_subcommand(this);
}

void G_DropStackedItem_PC_V3_BB_6x5D::bswap() {
    bswap_header();
    bswap_16((u16 *)&floor);
    bswap_16((u16 *)&room_id);
    pos.bswap();
    item_data.bswap();
}

G_BuyShopItem_6x5E::G_BuyShopItem_6x5E() {
    subcommand = SUBCMD_6x5E_BUY_SHOP_ITEM;
    size = 6;
}

void TItemData::copy_from(TItemData *src) {
    data1.data_u8[0] = src->data1.data_u8[0];
    data1.data_u8[1] = src->data1.data_u8[1];
    data1.data_u8[2] = src->data1.data_u8[2];
    data1.data_u8[3] = src->data1.data_u8[3];
    data1.data_u8[4] = src->data1.data_u8[4];
    data1.data_u8[5] = src->data1.data_u8[5];
    __memcpy(data1.weapon.attributes, src->data1.weapon.attributes, sizeof(data1.weapon.attributes));
    id = src->id;
    data2.data_u32 = src->data2.data_u32;
}

void G_BuyShopItem_6x5E::send() {
    bswap();
    send_subcommand(this);
}

void G_BuyShopItem_6x5E::bswap() {
    bswap_header();
    item_data.bswap();
}

s32 G_ClientIDHeader::is_local(u16 client) {
    return dispatching_own_subcommand == 0 && client == local_client_id;
}

s32 G_ClientIDHeader::is_remote() {
    return !is_local(entity_id);
}

G_ActivateMagEffect_6x61::G_ActivateMagEffect_6x61() {
    mag_item_id = -1;
    subcommand = SUBCMD_6x61_ACTIVATE_MAG_EFFECT;
    effect_number = 0;
    size = 3;
}

void G_ActivateMagEffect_6x61::bswap() {
    bswap_header();
    bswap_32(&mag_item_id);
    bswap_32(&effect_number);
}

void G_ActivateMagEffect_6x61::send() {
    bswap();
    send_subcommand(this);
}

#endif
