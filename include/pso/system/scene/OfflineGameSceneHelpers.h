#ifndef PSO_SYSTEM_SCENE_OFFLINEGAMESCENEHELPERS_H
#define PSO_SYSTEM_SCENE_OFFLINEGAMESCENEHELPERS_H

#ifndef OFFLINEGAMESCENE_CPP
#error "OfflineGameSceneHelpers.h holds definitions of OfflineGameScene.cpp; include it only there"
#endif

#include "pso/camera/TCameraCtrl.h"
#include "pso/network/TLobby.h"
#include "pso/object/door/TODoor.h"
#include "pso/object/door/TObjDoor.h"
#include "pso/object/warp/ForestWarpResources.h"

// Quest and door state accessors, defined here and compiled only by OfflineGameScene.cpp, which includes this
// before reset_quest_state.

void clear_switch_doors_force_closed() {
    switch_doors_force_closed = 0;
}

void TObjDoor::reset_instance() {
    door_masterkey_on = 0;
}

void enable_quest_warp() {
    quest_warp_enabled = 1;
}

void restore_warp_dest_floor() {
    warp_dest_floor_overridden = 0;
}

#endif
