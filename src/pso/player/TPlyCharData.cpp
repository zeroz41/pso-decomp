#pragma defer_codegen off
// Character record: TPlyCharData with its inventory and display config, and the
// small record copies the lobby and player code share.
#include "types.h"
#include "pso/player/TPlyCharData.h"
#include "pso/player/TPlyDispData.h"
#include "pso/player/TPlyInventory.h"
#include "pso/player/TObjPlayer.h"
#include "pso/network/TLobby.h"
#include "ArrayCount.h"

TPlyCharData::~TPlyCharData() {}

TPlyDispConfig::~TPlyDispConfig() {}

gc_tag::~gc_tag() {}

TPlyDispConfig::TPlyDispConfig() {}

TPlyDispConfigSmth::TPlyDispConfigSmth() {
    bank = 0;
}

gc_tag::gc_tag() {
    init();
}

void gc_tag::init() {
    tag0 = 0;
    tag1 = 0;
    tag2 = 0;
}

void PlayerGuildCardTag::copy_from(PlayerGuildCardTag *src) {
    tag0 = src->tag0;
    tag1 = src->tag1;
    tag2 = src->tag2;
    guildcard_number = src->guildcard_number;
}

#pragma inline_depth(1)
#pragma auto_inline off
#pragma dont_inline off

disp_data_part2 *copy_player_visual_record(disp_data_part2 *dst, disp_data_part2 *src) {
    *dst = *src;
    return dst;
}

TPlyCharData::TPlyCharData() {
    init_inventory_items();
}

void TPlyCharData::init_inventory_items() {
    int i;
    for (i = 0; i < ARRAY_COUNT(m_inventory.m_items); i++) {
        m_inventory.m_items[i].init();
    }
}

void TPlyInventoryItem::init() {
    m_present[0] = 0;
    m_present[1] = -1;
    m_flags = 0;
    m_present[3] = 0;
    m_present[2] = 0;
    m_data.init();
}

PlayerGuildCardTag::PlayerGuildCardTag() {
    tag0 = 0;
    tag1 = 0;
    tag2 = 0;
    guildcard_number = 0;
}
