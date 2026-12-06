#ifndef PSO_ENEMY_CANADIN_TOBJENEME1CANADINLEADER_H
#define PSO_ENEMY_CANADIN_TOBJENEME1CANADINLEADER_H

#include <stddef.h>
#include "types.h"
#include "pso/enemy/canadin/TObjEneMe1Canadin.h"

// The leader's formation states: it signals with a core colour fade (start_fade_sequence), then orders
// the members marked for that wave to attack (order_attack) or lets them all go (release_from_formation).
enum TObjEneMe1CanadinLeader_formation_state {
    CANADIN_FORMATION_STATE_NONE = 0, // the constructor's value, until state_activate starts the first signal
    CANADIN_FORMATION_STATE_SIGNAL_FIRST_WAVE = 1,  // starts fade sequence 0
    CANADIN_FORMATION_STATE_ORDER_FIRST_WAVE = 2,   // fade over: orders the members with status flag 0x200 to attack
    CANADIN_FORMATION_STATE_FIRST_WAVE_OUT = 3,     // until status flag 8 is set
    CANADIN_FORMATION_STATE_SIGNAL_SECOND_WAVE = 4, // starts fade sequence 2
    CANADIN_FORMATION_STATE_ORDER_SECOND_WAVE = 5,  // fade over: orders the members with status flag 0x100 to attack
    CANADIN_FORMATION_STATE_SECOND_WAVE_OUT = 6,    // until status flag 0x10 asks for the release
    CANADIN_FORMATION_STATE_SIGNAL_RELEASE = 7,     // starts fade sequence 4
    CANADIN_FORMATION_STATE_RELEASE = 8,            // fade over: releases every member and itself from the formation
    CANADIN_FORMATION_STATE_RELEASED = 9,           // nothing more to do
};

struct TObjEneMe1CanadinLeader : public TObjEneMe1Canadin {
    TObjEneMe1CanadinLeader(TObject *parent, EnemyPlacement *set_data);
    virtual ~TObjEneMe1CanadinLeader();
    virtual void run_task();
    virtual void select_next_attack_state();
    virtual void select_model();
    virtual void spawn_members();
    virtual s32 check_retreat_trigger();
    virtual int has_no_members();
    virtual void state_activate(s32);
    virtual void state_rise(s32);
    virtual void state_dead(s32);
    virtual void apply_model_color();
    virtual int can_member_attack_target(TObjChara *);
    virtual void remove_member(TObjEneMe1Canadin *member);
    s32 member_total;
    s32 member_count;
    TObjEneMe1Canadin *members[8];
    TObjEneMe1CanadinLeader_formation_state formation_state;
    void update_formation_state();
    static void *create(EnemyPlacement *set_data);
    static TObjEneMe1Canadin *create_canadin(TObjEneMe1Canadin *leader, Vec *position, s32 id, s32 index);
};

LAYOUT_ASSERT(TObjEneMe1CanadinLeader_size, sizeof(TObjEneMe1CanadinLeader) == 0x4F8);

LAYOUT_ASSERT(CanadinLeaderMembersOffset, offsetof(TObjEneMe1CanadinLeader, members) == 0x4D4);

#endif
