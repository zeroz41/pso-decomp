#ifndef PSO_ENEMY_GEE_TOBJENEME1GEELEADER_H
#define PSO_ENEMY_GEE_TOBJENEME1GEELEADER_H
#include "types.h"
#include "pso/enemy/gee/TObjEneMe1Gee.h"

// The leader's formation states: it signals with a core colour fade (start_fade_sequence), then orders
// the members marked for that wave to attack (order_attack) or lets them all go (release_from_formation).
enum TObjEneMe1GeeLeader_formation_state {
    GEE_FORMATION_STATE_SIGNAL_FIRST_WAVE = 1,
    GEE_FORMATION_STATE_ORDER_FIRST_WAVE = 2,
    GEE_FORMATION_STATE_FIRST_WAVE_OUT = 3,
    GEE_FORMATION_STATE_SIGNAL_SECOND_WAVE = 4,
    GEE_FORMATION_STATE_ORDER_SECOND_WAVE = 5,
    GEE_FORMATION_STATE_SECOND_WAVE_OUT = 6,
    GEE_FORMATION_STATE_SIGNAL_RELEASE = 7,
    GEE_FORMATION_STATE_RELEASE = 8,
    GEE_FORMATION_STATE_RELEASED = 9,
};

// The Gee formation leader. Its constructor installs the "TObjEneMe1Gee" name; it overrides the same
// leader slots as TObjEneMe1CanadinLeader: dtor, run_task, spawn_members, remove_member, select_model, ...
class TObjEneMe1GeeLeader : public TObjEneMe1Gee {
public:
    virtual ~TObjEneMe1GeeLeader();
    void run_task();
    virtual void spawn_members();
    virtual void remove_member(TObjEneMe1Gee *member);
    virtual void select_model();
    virtual void select_next_attack_state();
    virtual s32 check_retreat_trigger();
    virtual int can_member_attack_target(TObjChara *target);
    virtual void apply_model_color();
    virtual int has_no_members();
    virtual void state_activate(s32);
    virtual void state_rise(s32);
    virtual void state_dead(s32);
    void update_formation_state();
    s32 member_total;
    s32 member_count;
    TObjEneMe1Gee *members[8];
    TObjEneMe1GeeLeader_formation_state formation_state;
};

#endif
