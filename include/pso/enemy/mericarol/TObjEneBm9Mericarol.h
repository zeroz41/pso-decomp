#ifndef PSO_ENEMY_MERICAROL_TOBJENEBM9MERICAROL_H
#define PSO_ENEMY_MERICAROL_TOBJENEBM9MERICAROL_H

#include <stddef.h>
#include "types.h"

struct NJS_OBJECT;
#include "pso/enemy/dd/TObjEneDD_ST.h"
#include "pso/render/RenderFadeState.h"
#include "pso/enemy/TObjEnemyColorFade.h"
#include "pso/effect/TAttackTrace.h"
#include "pso/enemy/AttackTargetHistory.h"
#include "pso/enemy/TObjEnemyCustom.h"

class TObjPlayer;
class TParticleCtrl;

struct TObjEneBm9MericarolParams {
    f32 attack_power;    // the swipe's DirectAttackPayload power
    f32 technique_value; // TTecKafun::create's value
    f32 bomb_power;      // the bomb's DirectAttackPayload power
    f32 bomb_speed;
    f32 technique_radius; // TTecKafun::create's radius
    f32 laugh_chance;     // chance to laugh (MERICAROL_STATE_LAUGH) instead of casting
    s32 pad_18;
    s32 pad_1c;
    s32 shot_delay;          // chase frames before the bomb shot
    s32 technique_delay;     // wait frames before casting
    s32 attack_recovery;     // frames after the swipe
    s32 final_blast_percent; // percent chance the bomb gets its final blast
};

// The state numbers, named after their handlers in dispatch_action.
enum TObjEneBm9Mericarol_state {
    MERICAROL_STATE_HIDDEN = 0,
    MERICAROL_STATE_FADE_IN = 1,
    MERICAROL_STATE_WAIT = 2,
    MERICAROL_STATE_CHASE_TARGET = 3,
    MERICAROL_STATE_SHOOT = 4,
    MERICAROL_STATE_ATTACK = 5,
    MERICAROL_STATE_RUSH = 6,
    MERICAROL_STATE_CURSE = 7,
    MERICAROL_STATE_LAUGH = 8,
    MERICAROL_STATE_CAST_TECHNIQUE = 9,
    MERICAROL_STATE_DAMAGED = 10,
    MERICAROL_STATE_DIE = 11,
    MERICAROL_STATE_DESTROY = 12,
};

// The three colour variants, named after the enemy each one is (the rt index the constructor registers).
enum TObjEneBm9Mericarol_phase {
    MERICAROL_PHASE_MERICAROL = 0,
    MERICAROL_PHASE_MERIKLE = 1,
    MERICAROL_PHASE_MERICUS = 2,
    MERICAROL_PHASE_COUNT,
};

// The steps (state_step) of the handlers that run in several steps.
enum TObjEneBm9Mericarol_attack_step {
    MERICAROL_ATTACK_STEP_SWING = 0,
    MERICAROL_ATTACK_STEP_RECOVER = 1,
    MERICAROL_ATTACK_STEP_DONE = 2,
};

enum TObjEneBm9Mericarol_rush_step {
    MERICAROL_RUSH_STEP_AIM = 0,
    MERICAROL_RUSH_STEP_RUSH = 1,
    MERICAROL_RUSH_STEP_SLIDE = 2,
    MERICAROL_RUSH_STEP_DONE = 3,
};

enum TObjEneBm9Mericarol_die_step {
    MERICAROL_DIE_STEP_FALL_DOWN = 0,
    MERICAROL_DIE_STEP_SINK = 1,
    MERICAROL_DIE_STEP_DONE = 2,
};

enum TObjEneBm9Mericarol_cast_technique_step {
    MERICAROL_CAST_TECHNIQUE_STEP_WAIT = 0,
    MERICAROL_CAST_TECHNIQUE_STEP_CAST = 1,
    MERICAROL_CAST_TECHNIQUE_STEP_LAUGH = 2,
    MERICAROL_CAST_TECHNIQUE_STEP_DONE = 3,
};

struct TObjEneBm9Mericarol : public TObjEneDD_ST {
    TObjEneBm9Mericarol(TObject *parent, EnemyPlacement *set_data);
    virtual ~TObjEneBm9Mericarol();
    virtual void run_task();
    virtual void render();
    virtual void dispatch_action(u32 state, s32 reason);
    virtual void update_body_colliders();
    virtual void run_demo_task();
    virtual void draw_color_variant();
    virtual void run_death_reaction();
    virtual void run_hit_reaction();
    virtual void run_miss_reaction();
    virtual void refresh_target();
    TObjEneBm9Mericarol_phase get_phase();
    void init_size_tier_and_offsets();
    TObjPlayer *find_nearby_target();
    // flags 0x2 (its bomb hit): laugh (MERICAROL_STATE_LAUGH) instead; the Re2 Flower twin's check_hit_flag.
    s32 check_hit_flag();
    void sync_center_position();
    static void load_resources();
    static void free_shared_instances();
    static void *create(EnemyPlacement *set_data);
    static void update_particle_effect(NJS_OBJECT *);
    // inferred: footstep sound plus splash or dust on frames 5, 15 and 25 of a rush step (Dell Biter's
    // play_step_effect shape).
    void play_step_effect();
    void get_node_position(Vec *out, s32 node);
    // The bomb sets flags 0x2 on its owner when it hits (the Re2 Flower twin's notify_bomb_hit).
    void notify_bomb_hit();
    s32 get_clamped_level();
    // dispatch_action's state handlers (TObjEneBm9Mericarol_state), named by the motions they request through
    // mericarol_motion_actions (atack0 damage1 dead2 fire3 laugh4 wait5 wait2_6 wake7) with the Re2 Flower twin's
    // names: SHOOT fires the bomb, RUSH is the 200-unit rush, CURSE is EffCurse3 plus set_tp(0), CAST_TECHNIQUE
    // casts TTecKafun, DIE sinks.
    void state_cast_technique(s32 reason);
    void state_laugh(s32 reason);
    void state_destroy(s32 reason);
    void state_die(s32 reason);
    void state_wait(s32 reason);
    void state_hidden(s32 reason);
    void state_damaged(s32 reason);
    void state_curse(s32 reason);
    s32 check_attack_hits();
    void state_rush(s32 reason);
    void state_attack(s32 reason);
    void state_shoot(s32 reason);
    void state_chase_target(s32 reason);
    void state_fade_in(s32 reason);
    // The persistent move sound of the walking states (Bringer's play_move_sound shape).
    void play_move_sound();
    // Empty here; the Re2 Flower twin's states call its clear/set_child_flags at the same points.
    void clear_child_flags();
    void set_child_flags();
    TAttackTraceStrip *trails[2];    // fed the two sampled arm points each swipe frame
    RenderFadeState camera_fades[4]; // one per split-screen camera
    u32 flags;                       // 0x10 while it has a target, 0x400 for the rare colour
    f32 draw_offset_y;               // render's translate_matrix y
    f32 rush_chance;                 // chance to rush (MERICAROL_STATE_RUSH) when hurt
    f32 rush_speed;
    f32 technique_chance; // chance to cast (MERICAROL_STATE_CAST_TECHNIQUE) instead of swiping
    s32 pad_44c;
    s32 retarget_counter;            // tick_period_counter of the chase's target search
    s32 hit_cooldown;                // only zeroed here; the Re2 Flower twin's hit cooldown
    s32 blink_level;                 // only zeroed here; the Re2 Flower twin's blink level
    TObjEneBm9Mericarol_phase phase; // param table and texture set
    Vec shot_origin;                 // node 0x43, where the bomb starts
    TObjEnemyColorFade appear_fade;
    AreaAttackHistory *attack_history;
    TObjCollidable *attack_body; // the swipe's 50-radius hit body
    s32 state_step;              // step inside the current state
    s32 state_timer;             // frame counter of the current state
    s32 rush_delay;              // frames before the rush starts
    s32 pad_49c;
    s32 target_angle;             // rotation_y turns toward it
    f32 slide_speed;              // the rush's slowing speed; the death sink depth
    f32 rush_distance;            // the rush stops at 200
    TParticleCtrl *charge_effect; // destroyed when the shot ends, as the Re2 Flower twin's
};

extern TObjEneBm9MericarolParams *mericarol_phase_param_table[MERICAROL_PHASE_COUNT];

// MericarolData.cpp: the battle-parameter ids of the three phases, one table per TLobby lookup.
extern const u32 mericarol_phase_hp_ids[MERICAROL_PHASE_COUNT];
extern const u32 mericarol_phase_attack_ids[MERICAROL_PHASE_COUNT];
extern const u32 mericarol_phase_resist_ids[MERICAROL_PHASE_COUNT];
extern const u32 mericarol_phase_param_ids[MERICAROL_PHASE_COUNT];

LAYOUT_ASSERT(TObjEneBm9MericarolParams_size, sizeof(TObjEneBm9MericarolParams) == 0x30);
LAYOUT_ASSERT(TObjEneBm9MericarolFadeOffset, offsetof(TObjEneBm9Mericarol, appear_fade) == 0x46C);
LAYOUT_ASSERT(TObjEneBm9Mericarol_size, sizeof(TObjEneBm9Mericarol) == 0x4B0);
#endif
