#ifndef PSO_PLAYER_TPLYCHARDATAINLINES_H
#define PSO_PLAYER_TPLYCHARDATAINLINES_H

#include "types.h"
#include "pso/player/TPlyCharData.h"
#include "pso/player/TPlyDispData.h"
#include "pso/player/TPlyInventory.h"
#include "pso/player/TObjPlayer.h"
#include "pso/network/TLobby.h"
#include "ArrayCount.h"

// The character record's constructors, destructors and small initialisers. ChallengeStagePlayers.cpp keeps the
// game's out-of-line copies: they follow its own code, in the order its code first needs them.
SHARED_INLINE TPlyCharData::~TPlyCharData() {}

SHARED_INLINE TPlyDispConfig::~TPlyDispConfig() {}

SHARED_INLINE ActionPalette::~ActionPalette() {}

SHARED_INLINE gc_tag::~gc_tag() {}

SHARED_INLINE TPlyDispConfig::TPlyDispConfig() {}

SHARED_INLINE ActionPalette::ActionPalette() {
    bank = 0;
}

SHARED_INLINE gc_tag::gc_tag() {
    init();
}

SHARED_INLINE void gc_tag::init() {
    tag0 = 0;
    tag1 = 0;
    tag2 = 0;
}

SHARED_INLINE void PlayerGuildCardTag::copy_from(PlayerGuildCardTag *src) {
    tag0 = src->tag0;
    tag1 = src->tag1;
    tag2 = src->tag2;
    guildcard_number = src->guildcard_number;
}

SHARED_INLINE TPlyCharData::TPlyCharData() {
    init_inventory_items();
}

SHARED_INLINE void TPlyCharData::init_inventory_items() {
    int i;
    for (i = 0; i < ARRAY_COUNT(m_inventory.m_items); i++) {
        m_inventory.m_items[i].init();
    }
}

SHARED_INLINE void TPlyInventoryItem::init() {
    m_present[0] = 0;
    m_present[1] = -1;
    m_flags = 0;
    m_present[2] = m_present[3] = 0;
    m_data.init();
}

SHARED_INLINE PlayerGuildCardTag::PlayerGuildCardTag() {
    tag0 = 0;
    tag1 = 0;
    tag2 = 0;
    guildcard_number = 0;
}

#endif
