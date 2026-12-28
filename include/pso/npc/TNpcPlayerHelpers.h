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

// Accessors of the NPC partner, defined here and compiled only by TNpcPlayer.cpp,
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

#endif
