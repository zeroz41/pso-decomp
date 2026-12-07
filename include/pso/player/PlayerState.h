#ifndef PSO_PLAYER_PLAYERSTATE_H
#define PSO_PLAYER_PLAYERSTATE_H

#include "types.h"
#include "dolphin/mtx/GeoTypes.h"
#include "pso/player/EquipSlot.h"

struct TItem;

// TObjPlayer::marker_position: the point above the head (calc_marker_position) where the
// lobby marker is drawn; starts at the origin.
struct PlayerMarkerPosition : Vec {
    PlayerMarkerPosition();
};

struct TItem;

// TObjPlayer::equipped_items: the item held in each equip slot (equip_slot).
struct EquippedItems {
    TItem *items[EQUIP_SLOT_COUNT];

    EquippedItems();
    // Empties the equip slots.
    void clear();
};

void set_equip_slot_entry(TItem **slots, s32 slot, TItem *item);

Vec *get_marker_position(Vec *position);
s32 is_count_positive(s32 *count);

#endif
