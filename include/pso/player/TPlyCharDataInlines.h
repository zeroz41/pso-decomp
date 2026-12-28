#ifndef PSO_PLAYER_TPLYCHARDATAINLINES_H
#define PSO_PLAYER_TPLYCHARDATAINLINES_H

#include "types.h"
#include "pso/player/TPlyCharData.h"
#include "pso/player/PlayerGuildCardTag.h"
#include "ArrayCount.h"

// The character record's constructors, destructors and small initialisers. ChallengeStagePlayers.cpp keeps the
// game's out-of-line copies: they follow its own code, in the order its code first needs them.
inline TPlyCharData::~TPlyCharData() {}

inline TPlyDispConfig::~TPlyDispConfig() {}

inline ActionPalette::~ActionPalette() {}

inline gc_tag::~gc_tag() {}

inline TPlyDispConfig::TPlyDispConfig() {}

inline ActionPalette::ActionPalette() {
    bank = 0;
}

inline gc_tag::gc_tag() {
    init();
}

inline void gc_tag::init() {
    tag0 = 0;
    tag1 = 0;
    tag2 = 0;
}

inline TPlyCharData::TPlyCharData() {
    init_inventory_items();
}

inline void TPlyCharData::init_inventory_items() {
    int i;
    for (i = 0; i < ARRAY_COUNT(m_inventory.m_items); i++) {
        m_inventory.m_items[i].init();
    }
}

inline void TPlyInventoryItem::init() {
    m_present[0] = 0;
    m_present[1] = -1;
    m_flags = 0;
    m_present[2] = m_present[3] = 0;
    m_data.init();
}

inline PlayerGuildCardTag::PlayerGuildCardTag() {
    tag0 = 0;
    tag1 = 0;
    tag2 = 0;
    guildcard_number = 0;
}

#endif
