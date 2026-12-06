#ifndef PSO_ENEMY_SHINOWA_TOBJENEME3SHINOWAREAL_H
#define PSO_ENEMY_SHINOWA_TOBJENEME3SHINOWAREAL_H

#include "types.h"
#include "pso/enemy/shinowa/TObjEneMe3Shinowa.h"

struct TObjEneMe3ShinowaMirage;

// The steps (state_step) of the handlers that run in several steps.
enum TObjEneMe3ShinowaReal_toggle_cloak_step {
    SHINOWA_TOGGLE_CLOAK_STEP_MOTION = 0,
    SHINOWA_TOGGLE_CLOAK_STEP_FADE_IN = 1,
    SHINOWA_TOGGLE_CLOAK_STEP_FADE_OUT = 2,
    SHINOWA_TOGGLE_CLOAK_STEP_DONE = 3,
};

struct TObjEneMe3ShinowaReal : public TObjEneMe3Shinowa {
    TObjEneMe3ShinowaReal(TObject *parent, EnemyPlacement *set_data);
    virtual ~TObjEneMe3ShinowaReal();
    virtual void state_split_mirages(s32);
    virtual void state_toggle_cloak(s32);
    virtual void select_next_attack_state();
    virtual void on_target_lost();
    void consume_spawn_request();
    void run_death_reaction();
    void run_hit_reaction();
    void spawn_mirages();
    TObjEneMe3ShinowaMirage *get_or_create_mirage(s32 index);
    void try_spawn_mirages();
    static TObjEneMe3ShinowaReal *create(EnemyPlacement *set_data);
    u16 mirage_ids[4];
    u16 get_target_id();
};

LAYOUT_ASSERT(TObjEneMe3ShinowaReal_size, sizeof(TObjEneMe3ShinowaReal) == 0x434);

#endif
