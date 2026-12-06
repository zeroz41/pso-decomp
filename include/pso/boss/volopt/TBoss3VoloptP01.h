#ifndef PSO_BOSS_VOLOPT_TBOSS3VOLOPTP01_H
#define PSO_BOSS_VOLOPT_TBOSS3VOLOPTP01_H

#include "types.h"
#include "pso/enemy/TObjEnemyCustom.h"
#include "pso/player/TargetCursorList.h"
#include "pso/system/BmlResource.h"

#include <dolphin/mtx.h>
class TObjVoloptShutter;
class TBreakUpMdlData;
struct TBoss3Volopt;

class TParticleCtrl;

struct TBoss3VoloptP01Params {
    u8 pad_0[0x18];
    s32 values[1];
};

// The modes, named after their handlers in dispatch_state; run_hit_reaction requests VOLOPT_P01_MODE_HIT.
enum TBoss3VoloptP01_mode {
    VOLOPT_P01_MODE_IDLE = 0,
    VOLOPT_P01_MODE_ATTACK = 2,
    VOLOPT_P01_MODE_HIT = 4,
    VOLOPT_P01_MODE_BREAKUP = 5,
    // run_state_machine: rises if lowered, glows (glow_effect) for effect_timer frames and sinks again;
    // enter_state_machine requests it (VOLOPT_ACTION_HIRAISIN_START_ATTACK).
    VOLOPT_P01_MODE_GLOW = 9,
};

// TBoss3VoloptP01::rise_phase: update_rise takes y_offset up past its rest height, then back down onto it.
enum TBoss3VoloptP01_rise_phase {
    VOLOPT_P01_RISE_OVERSHOOT = 0,
    VOLOPT_P01_RISE_SETTLE = 1,
};

// The P01's own bits in TObjEnemyCustom::behavior_flags.
enum TBoss3VoloptP01_behavior_flag {
    VOLOPT_P01_RESUME_ATTACK = 0x10000,     // from the attack's start to its cast: a hit P01 goes back to resume_state
    VOLOPT_P01_RESUME_GLOW = 0x20000,       // while effect_timer runs: a hit P01 goes back to VOLOPT_P01_MODE_GLOW
    VOLOPT_P01_BROKEN = 0x40000,            // is_broken
    VOLOPT_P01_PRIMARY_ATTACKING = 0x80000, // a primary P01 in its attack: render pulses its colour
};

// The steps of each mode's handler in TObjEnemyCustom::state, after ENEMY_CUSTOM_STATE_ENTER.

// update_state (VOLOPT_P01_MODE_HIT): ver.1 plays the hit motion first; a P01 that was not attacking or glowing sinks.
enum TBoss3VoloptP01_hit_step {
    VOLOPT_P01_HIT_STEP_MOTION = 1,
    VOLOPT_P01_HIT_STEP_SINK = 2,
};

// update_breakup: the break motion runs for 90 frames, then the break-up model replaces the pillar.
enum TBoss3VoloptP01_breakup_step {
    VOLOPT_P01_BREAKUP_STEP_MOTION = 1,
    VOLOPT_P01_BREAKUP_STEP_BROKEN = 2,
};

// run_state_machine (VOLOPT_P01_MODE_GLOW).
enum TBoss3VoloptP01_glow_step {
    VOLOPT_P01_GLOW_STEP_RISE = 1,
    VOLOPT_P01_GLOW_STEP_START_GLOW = 2, // creates glow_effect
    VOLOPT_P01_GLOW_STEP_GLOW = 3,       // for effect_timer frames
    VOLOPT_P01_GLOW_STEP_SINK = 4,
};

// update_attack. resume_state keeps the step a hit P01 goes back to (the handler's ENTER restores it).
enum TBoss3VoloptP01_attack_step {
    VOLOPT_P01_ATTACK_STEP_WAIT_SHUTTER = 1,    // the 20 frames the shutter takes to open
    VOLOPT_P01_ATTACK_STEP_RISE = 2,            // update_rise
    VOLOPT_P01_ATTACK_STEP_RISE_MOTION = 3,     // until the rise motion chains into the cast motion
    VOLOPT_P01_ATTACK_STEP_START_CHARGE = 4,    // creates charge_effect
    VOLOPT_P01_ATTACK_STEP_CHARGE = 5,          // for attack_timer frames
    VOLOPT_P01_ATTACK_STEP_CAST_MOTION = 6,     // up to the frame the technique leaves on
    VOLOPT_P01_ATTACK_STEP_CAST = 7,            // a primary P01 casts (cast_tech_on_players / fire_zonde_at_players)
    VOLOPT_P01_ATTACK_STEP_WAIT_AFTER_CAST = 8, // 120 frames
    VOLOPT_P01_ATTACK_STEP_RECOVER = 9,         // the cast motion ends: charge again, or sink after two casts
    VOLOPT_P01_ATTACK_STEP_START_SINK = 10,
    VOLOPT_P01_ATTACK_STEP_SINK = 11, // update_sink, then the shutter closes
    // a P01 that is not primary stands for attack_timer frames, then sinks
    VOLOPT_P01_ATTACK_STEP_WAIT_NOT_PRIMARY = 12,
};

struct TBoss3VoloptP01 : public TObjEnemyCustom {
    TBoss3VoloptP01(TBoss3Volopt *parent, s32 index, u16 id, s32 group);
    TBoss3VoloptP01(TObject *parent, EnemyPlacement *set_data);
    virtual ~TBoss3VoloptP01();
    virtual void run_task();
    virtual void render();

    void cast_tech_on_players();
    s32 fire_zonde_at_players();
    void set_primary(s32 primary);
    void push_nearby_players();
    BOOL is_mode_0();
    int is_broken();
    void get_node_position(s32 node, Vec *out);
    void enter_state_machine();
    s32 update_sink();
    s32 update_rise();
    void start_rise();
    void update_attack();
    void run_state_machine();
    void update_idle();
    void update_breakup();
    void update_state();
    void run_demo_task();
    void dispatch_state();
    static void destroy();
    static void init_breakup_effect();
    static void *create(EnemyPlacement *set_data);
    void init_params();
    s32 get_shared_value(s32 index);
    void load_model(s32 index);

    f32 y_offset;
    s8 rise_phase;
    u8 pad_391[0x3];
    s32 quarter_hp;
    s16 attack_timer;
    s16 effect_timer;
    s16 cast_count;
    u8 pad_39E[0x2];
    TBoss3VoloptP01_attack_step resume_state;
    s32 last_state;
    s32 is_primary;
    TObject *charge_effect;
    TParticleCtrl *glow_effect;
    s32 pulse_angle;
    TObjVoloptShutter *shutter;
    TargetCursorList targets;
    static BmlResource *resource_bundle;
    static TBreakUpMdlData *breakup_model;
};

LAYOUT_ASSERT(TBoss3VoloptP01_size, sizeof(TBoss3VoloptP01) == 0x418);

#endif
