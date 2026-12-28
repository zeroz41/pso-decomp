#ifndef PSO_PLAYER_MATERIALUSAGEINLINE_H
#define PSO_PLAYER_MATERIALUSAGEINLINE_H

#include "pso/player/MaterialUsage.h"

// MaterialUsage's small members and its destructor, defined inline for the player files that include this header;
// TObjPlayer.cpp holds the game's copies and the class's vtable.

SHARED_INLINE u8 MaterialUsage::get_luck_used() {
    return counts[4];
}

SHARED_INLINE u8 MaterialUsage::get_def_used() {
    return counts[3];
}

SHARED_INLINE u8 MaterialUsage::get_evade_used() {
    return counts[2];
}

SHARED_INLINE u8 MaterialUsage::get_mind_used() {
    return counts[1];
}

SHARED_INLINE u8 MaterialUsage::get_power_used() {
    return counts[0];
}

inline void MaterialUsage::set_luck_used(u8 v) {
    counts[4] = v;
}

inline void MaterialUsage::set_def_used(u8 v) {
    counts[3] = v;
}

inline void MaterialUsage::set_evade_used(u8 v) {
    counts[2] = v;
}

inline void MaterialUsage::set_mind_used(u8 v) {
    counts[1] = v;
}

inline void MaterialUsage::set_power_used(u8 v) {
    counts[0] = v;
}

inline void MaterialUsage::add_item_count_kind4(s8 class_index, u8 amount) {
    try_add_item_count(class_index, 4, amount);
}

inline void MaterialUsage::try_add_item_count_kind3(s8 class_index, u8 amount) {
    try_add_item_count(class_index, 3, amount);
}

inline void MaterialUsage::try_add_item_count_type2(s8 class_index, u8 amount) {
    try_add_item_count(class_index, 2, amount);
}

inline void MaterialUsage::add_item_count(s8 class_index, u8 amount) {
    try_add_item_count(class_index, 1, amount);
}

inline void MaterialUsage::try_add_item(s8 class_index, u8 amount) {
    try_add_item_count(class_index, 0, amount);
}

inline MaterialUsage::~MaterialUsage() {}

#endif
