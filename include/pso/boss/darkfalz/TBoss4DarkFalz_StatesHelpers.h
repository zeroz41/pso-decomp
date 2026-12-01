#ifndef PSO_BOSS_DARKFALZ_TBOSS4DARKFALZ_STATESHELPERS_H
#define PSO_BOSS_DARKFALZ_TBOSS4DARKFALZ_STATESHELPERS_H

#ifndef TBOSS4DARKFALZ_STATES_CPP
#error "TBoss4DarkFalz_StatesHelpers.h holds definitions of TBoss4DarkFalz_States.cpp; include it only there"
#endif

#include "types.h"
#include "pso/boss/darkfalz/TBoss4DarkFalz.h"
#include "pso/boss/darkfalz/TBoss4Type2.h"
#include "pso/boss/darkfalz/TBoss4Type3.h"
#include "pso/boss/darkfalz/TObjDFUsoTower.h"

// Accessors of Dark Falz and its forms, defined here and compiled only by TBoss4DarkFalz_States.cpp, which
// includes this before its last function.

void TBoss4Type3::get_defeat_params(u16 *a, u16 *b, u16 *out) {
    s32 i;
    *a = local_attacker_id;
    *b = attacker_id;
    for (i = 0; i < 4; i++) {
        out[i] = get_attack_credit_slot(i);
    }
}

void TBoss4Type2::get_demo2_params(u16 *a, u16 *b, u16 *out) {
    s32 i;
    *a = local_attacker_id;
    *b = attacker_id;
    for (i = 0; i < 4; i++) {
        out[i] = get_attack_credit_slot(i);
    }
}

s32 TBoss4DarkFalz::get_live_minion_count() {
    return minions_spawned - minions_lost;
}

void TObjDFUsoTower::set_fade_state(s32 state) { fade_state = state; }

#endif
