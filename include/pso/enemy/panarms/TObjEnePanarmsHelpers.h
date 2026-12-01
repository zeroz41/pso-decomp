#ifndef PSO_ENEMY_PANARMS_TOBJENEPANARMSHELPERS_H
#define PSO_ENEMY_PANARMS_TOBJENEPANARMSHELPERS_H

#ifndef TOBJENEPANARMS_CPP
#error "TObjEnePanarmsHelpers.h holds definitions of TObjEnePanarms.cpp; include it only there"
#endif

#include "pso/enemy/panarms/TObjEnePanBARA.h"
#include "pso/enemy/panarms/TObjEnePanarms.h"
#include "pso/object/base/TObjMotion.h"

// State queries of Pan Arms and its halves and TObjMotion::init, defined here and compiled only by
// TObjEnePanarms.cpp, which includes this after TObjEnePanarms::create. The unit is built -inline off,deferred,
// which emits functions last to first, so they are written here in reverse address order.

int TObjEnePanarms::get_state_flag() { return (this->actorFlags >> 4) & 0x1; }

s32 TObjEnePanBARA::is_dead() {
    return (u8)(state == 8);
}

s32 TObjEnePanBARA::is_attacking() {
    return (u8)(state == 11);
}

int TObjEnePanBARA::is_slide_in_done() {
    u8 result = 0;
    if (state == 4 && action_timer < 0) {
        result = 1;
    }
    return result;
}

int TObjEnePanBARA::get_state_flag() { return (this->actorFlags >> 4) & 0x1; }

s32 TObjEnePanBARA::is_dying() {
    return state == 7 || state == 8;
}

void TObjMotion::init(s16 action) {
    disable_motion_blend();
    change_action(action);
    enable_motion_blend();
}

#endif
