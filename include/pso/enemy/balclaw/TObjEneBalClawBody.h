#ifndef PSO_ENEMY_BALCLAW_TOBJENEBALCLAWBODY_H
#define PSO_ENEMY_BALCLAW_TOBJENEBALCLAWBODY_H

struct EnemyPlacement;

#include "types.h"
#include "pso/system/NinjaTypes.h"
#include "pso/enemy/balclaw/TObjEneBalClaw.h"

class TParticleCtrl;

// The body's own modes beside TObjEneBalClaw_mode.
enum TObjEneBalClawBody_mode {
    BALCLAW_BODY_MODE_COMBINED_ATTACK = 9,
    BALCLAW_BODY_MODE_COMBINE = 10,
    BALCLAW_BODY_MODE_SPLIT = 11,
};

// The steps (state) of the handlers that run in several steps.
enum TObjEneBalClawBody_death_sequence_step {
    BALCLAW_DEATH_SEQUENCE_STEP_FALL_DOWN = 1,  // combined form: death motion to frame 20
    BALCLAW_DEATH_SEQUENCE_STEP_DESCEND = 2,    // body alone: comes down from hover_height
    BALCLAW_DEATH_SEQUENCE_STEP_START_FADE = 3, // starts the fade out and the particles
    BALCLAW_DEATH_SEQUENCE_STEP_FADE_OUT = 4,   // then the dead spot
};

enum TObjEneBalClawBody_attack_step {
    BALCLAW_ATTACK_STEP_APPROACH = 1, // until the target is in attack range
    BALCLAW_ATTACK_STEP_STRIKE = 2,   // hits at frame 10; the body dies when the motion ends
};

enum TObjEneBalClawBody_combined_attack_step {
    BALCLAW_COMBINED_ATTACK_STEP_APPROACH = 1, // until the target is in attack range
    BALCLAW_COMBINED_ATTACK_STEP_STRIKE = 2,   // hits at frame 10
};

enum TObjEneBalClawBody_combine_step {
    BALCLAW_COMBINE_STEP_GATHER = 1, // until every summoned claw is close (at most state_timer frames)
    BALCLAW_COMBINE_STEP_MERGE = 2,  // attaches the claws; motion 11 to its end, then the combined form
    BALCLAW_COMBINE_STEP_REST = 3,   // 30 frames
};

struct TObjEneBalClawBody : public TObjEneBalClaw {
    TObjEneBalClawBody(TObject *parent, EnemyPlacement *set_data);
    virtual ~TObjEneBalClawBody();
    void return_home_or_idle();
    int is_form_1();
    s32 get_int_parameter(s32 i); // balclaw_body_behavior_params[variant]->int_params[i]
    virtual void run_task();
    virtual void render();
    virtual void run_attack_action();
    virtual void run_idle_action();
    void load_params();
    void update_return_home();
    s32 summon_claws();
    void update_split();
    void update_combine();
    void update_appear();
    void update_combined_attack();
    void update_attack();
    void update_damage();
    void update_chase();
    void run_death_sequence();
    void update_retreat();
    void reset_enemy_state();
    void set_form(s32 form);
    void show_claw_arms(s32 count);
    void calc_slot_offset_position(s32 slot, Vec *out, s32 *angle_out);
    void run_demo_task();
    void update_attack_distance_state();
    void update_state();
    void update_wait();
    static void *create(EnemyPlacement *set_data);
    static void load_resources(); // registers the bcbody model for the NPC model registry
    static void free_resources();
    f32 target_distance_sq; // xz distance squared to the target
    u32 child_ids[4];       // entity ids of the claws; the dtor destroys the first child_count of them
    s32 form_timer;         // frames since the last merge/split (not counted while idle or returning home)
    s16 child_count;        // how many of child_ids are in use (the ctor sets 4)
    // melee hits landed since set_form(1); at 2 update_attack_distance_state requests BALCLAW_BODY_MODE_SPLIT
    s16 melee_hit_count;
    TParticleCtrl *effects[4];  // queue_destruction'd by the dtor
    Vec attack_effect_position; // node 8, where effects[2] and [3] (particles 0x12B/0x12C) sit
    Angle3 attack_effect_angle; // their direction
};

LAYOUT_ASSERT(TObjEneBalClawBody_size, sizeof(TObjEneBalClawBody) == 0x404);
#endif
