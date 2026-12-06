#ifndef PSO_NPC_TNPCPLAYERHELPERS_H
#define PSO_NPC_TNPCPLAYERHELPERS_H

#ifndef TNPCPLAYER_CPP
#error "TNpcPlayerHelpers.h holds definitions of TNpcPlayer.cpp; include it only there"
#endif

#include "pso/network/TGameProtocol.h"
#include "pso/npc/TNpcPlayer.h"
#include "pso/player/TObjPlayer.h"
#include "pso/object/base/ActorCollision.h"
#include "ArrayCount.h"

// Accessors of the NPC partner, its player view and counters, defined here and compiled only by TNpcPlayer.cpp,
// which includes this after TNpcPlayer::ensure_rock_singleton.

u16 TObjPlayer::get_npc_controller() {
    return npc_control.controller_client_id;
}

int get_registered_object_count(void) {
    return registered_object_count;
}

void PhotonBlastTarget::reset() {
    entity_id = NO_ENTITY_ID;
    index = 0;
}

PhotonBlastTarget::PhotonBlastTarget() {
    reset();
}

void PhotonBlastTarget::set_entity_id(u16 id) {
    entity_id = id;
}

void PhotonBlastTarget::set_index(s16 part) {
    index = part;
}

void PhotonBlastTarget::bswap() {
    bswap_16(&entity_id);
    bswap_16((u16 *)&index);
}

void CapturedTargetList::set_count(s32 n) {
    count = n;
}

void CapturedTarget::set_uid(u16 id) {
    uid = id;
}

void CapturedTarget::set_collider_index(s16 index) {
    collider_index = index;
}

void G_WalkToPosition_6x40::init() {
    pos.z = 0.0f;
    pos.x = 0.0f;
    flags = 0;
    header.subcommand = SUBCMD_6x40_WALK_TO_POSITION;
    header.size = 4;
}

void G_WalkToPosition_6x40::bswap() {
    header.bswap();
    pos.bswap();
    bswap_32(&flags);
}

void G_WalkToPosition_6x40::send() {
    bswap();
    broadcast_subcommand(this);
}

void G_MoveToPosition_6x41_6x42::init() {
    pos.z = 0.0f;
    pos.x = 0.0f;
    header.subcommand = SUBCMD_6x42_RUN_TO_POSITION;
    header.size = 3;
}

void G_MoveToPosition_6x41_6x42::bswap() {
    header.bswap();
    pos.bswap();
}

void G_MoveToPosition_6x41_6x42::send() {
    bswap();
    broadcast_subcommand(this);
}

G_CastTechniqueParams_6x47::G_CastTechniqueParams_6x47() {
    target_count = 0;
    level = 0;
    unused = 0;
    technique_number = 0;
}

G_CastTechnique_6x47::G_CastTechnique_6x47() {
    header.subcommand = SUBCMD_6x47_CAST_TECHNIQUE;
    header.size = sizeof(G_CastTechnique_6x47) / 4;
}

u8 G_CastTechnique_6x47::get_size() {
    return sizeof(G_CastTechnique_6x47) - (10 - params.target_count) * sizeof(PhotonBlastTarget);
}

void G_CastTechnique_6x47::bswap() {
    s32 i;
    header.bswap();
    for (i = 0; i < params.target_count; i++) {
        targets[i].bswap();
    }
}

void G_CastTechnique_6x47::send() {
    header.size = (get_size() >> 2) & 0x3F;
    bswap();
    send_subcommand(this);
}

void G_Attack_6x43::init() {
    angle_y = 0;
    action_type = PLAYER_ATTACK_KIND_NORMAL;
    header.subcommand = SUBCMD_6x43_ATTACK;
    header.size = 2;
}

void G_Attack_6x43::bswap() {
    header.bswap();
    bswap_16((u16 *)&angle_y);
    bswap_16((u16 *)&action_type);
}

void G_Attack_6x43::send() {
    bswap();
    broadcast_subcommand(this);
}

void G_Attack_6x44::init() {
    angle_y = 0;
    action_type = PLAYER_ATTACK_KIND_NORMAL;
    header.subcommand = SUBCMD_6x44_ATTACK;
    header.size = 2;
}

void G_Attack_6x44::bswap() {
    header.bswap();
    bswap_16((u16 *)&angle_y);
    bswap_16((u16 *)&action_type);
}

void G_Attack_6x44::send() {
    bswap();
    broadcast_subcommand(this);
}

void G_Attack_6x45::init() {
    angle_y = 0;
    action_type = PLAYER_ATTACK_KIND_NORMAL;
    header.subcommand = SUBCMD_6x45_ATTACK;
    header.size = 2;
}

void G_Attack_6x45::bswap() {
    header.bswap();
    bswap_16((u16 *)&angle_y);
    bswap_16((u16 *)&action_type);
}

void G_Attack_6x45::send() {
    bswap();
    broadcast_subcommand(this);
}

void PartnerCounters::clear() {
    s32 i;
    for (i = 0; i < ARRAY_COUNT(count); i++) {
        count[i] = 0;
    }
}

PartnerCounters::PartnerCounters() {
    clear();
}

void NpcPlayerView::set_target(u32 id, s32 collider) {
    prev_target_id = target_id;
    target_id = id;
    target_collider = collider;
}

NpcPlayerView *NpcPlayerView::target_list() {
    return this;
}

s32 PartnerCounters::clamp(s32 index, s32 limit) {
    if (is_reached(index, limit)) {
        count[index] = limit;
        return 1;
    }
    return 0;
}

void NpcPlayerView::clear_flags() {
    status = 0;
    condition = 0;
}

u32 NpcPlayerView::get_status() {
    return status;
}

void NpcPlayerViewTarget::copy(NpcPlayerViewTarget *src) {
    entity_id = src->entity_id;
    collider = src->collider;
    distance_sq = src->distance_sq;
}

void NpcPlayerView::copy_target(NpcPlayerViewTarget *src, NpcPlayerViewTarget *dst) {
    dst->copy(src);
}

u32 NpcPlayerView::get_condition() {
    return condition;
}

u32 NpcPlayerView::get_prev_target_id() {
    return prev_target_id;
}

void PartnerCounters::set(s32 index, s16 value) {
    count[index] = value;
}

s32 PartnerCounters::is_reached(s32 index, s32 value) {
    return value <= count[index] ? 1 : 0;
}

s32 PartnerCounters::reset_if_reached(s32 index, s32 limit) {
    if (is_reached(index, limit)) {
        count[index] = 0;
        return 1;
    }
    return 0;
}

s16 PartnerCounters::get(s32 index) {
    return count[index];
}

s32 NpcPlayerView::get_client_id() {
    return client_id;
}

u32 NpcPlayerView::get_target_id() {
    return target_id;
}

s32 NpcPlayerView::get_target_collider() {
    return target_collider;
}

void PartnerCounters::increment(s32 index) {
    count[index]++;
}

void PartnerCounters::reset(s32 index) {
    count[index] = 0;
}

void PlayerTechniqueState::set_technique_level(s16 technique, u8 level) {
    levels[technique] = level;
}

#endif
