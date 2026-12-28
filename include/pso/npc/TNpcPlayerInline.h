#ifndef PSO_NPC_TNPCPLAYERINLINE_H
#define PSO_NPC_TNPCPLAYERINLINE_H

#include "pso/npc/TNpcPlayer.h"
#include "ArrayCount.h"

// The partner's player view and counters, defined inline for TNpcPlayer.cpp.

inline void PartnerCounters::clear() {
    s32 i;
    for (i = 0; i < ARRAY_COUNT(count); i++) {
        count[i] = 0;
    }
}

inline PartnerCounters::PartnerCounters() {
    clear();
}

inline void NpcPlayerView::set_target(u32 id, s32 collider) {
    prev_target_id = target_id;
    target_id = id;
    target_collider = collider;
}

inline NpcPlayerView *NpcPlayerView::target_list() {
    return this;
}

inline s32 PartnerCounters::clamp(s32 index, s32 limit) {
    if (is_reached(index, limit)) {
        count[index] = limit;
        return 1;
    }
    return 0;
}

inline void NpcPlayerView::clear_flags() {
    status = 0;
    condition = 0;
}

inline u32 NpcPlayerView::get_status() {
    return status;
}

inline void NpcPlayerViewTarget::copy(NpcPlayerViewTarget *src) {
    entity_id = src->entity_id;
    collider = src->collider;
    distance_sq = src->distance_sq;
}

inline void NpcPlayerView::copy_target(NpcPlayerViewTarget *src, NpcPlayerViewTarget *dst) {
    dst->copy(src);
}

inline u32 NpcPlayerView::get_condition() {
    return condition;
}

inline u32 NpcPlayerView::get_prev_target_id() {
    return prev_target_id;
}

inline void PartnerCounters::set(s32 index, s16 value) {
    count[index] = value;
}

inline s32 PartnerCounters::is_reached(s32 index, s32 value) {
    return value <= count[index] ? 1 : 0;
}

inline s32 PartnerCounters::reset_if_reached(s32 index, s32 limit) {
    if (is_reached(index, limit)) {
        count[index] = 0;
        return 1;
    }
    return 0;
}

inline s16 PartnerCounters::get(s32 index) {
    return count[index];
}

inline s32 NpcPlayerView::get_client_id() {
    return client_id;
}

inline u32 NpcPlayerView::get_target_id() {
    return target_id;
}

inline s32 NpcPlayerView::get_target_collider() {
    return target_collider;
}

inline void PartnerCounters::increment(s32 index) {
    count[index]++;
}

inline void PartnerCounters::reset(s32 index) {
    count[index] = 0;
}

#endif
