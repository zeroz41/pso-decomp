#ifndef PSO_BOSS_VOLOPT_TBOSS3VOLOPTP01_H
#define PSO_BOSS_VOLOPT_TBOSS3VOLOPTP01_H

#include "types.h"
#include "pso/enemy/TObjEnemyCustom.h"
#include "pso/player/TargetCursorList.h"
#include "pso/system/BmlResource.h"

#include <dolphin/mtx.h>
class TObjVoloptShutter;
class TBreakUpMdlInfo;
struct TBoss3Volopt;

class TParticleCtrl;

struct TBoss3VoloptP01Params {
    u8 pad_0[0x18];
    s32 values[1];
};

// The steps of each mode's handler in TObjEnemyCustom::state, after TObjEnemyCustom::STATE_ENTER.

struct TBoss3VoloptP01 : public TObjEnemyCustom {
    // The modes, named after their handlers in dispatch_state; run_hit_reaction requests MODE_HIT.
    enum mode_id {
        MODE_IDLE = 0,
        MODE_ATTACK = 2,
        MODE_HIT = 4,
        MODE_BREAKUP = 5,
        // update_glow: rises if lowered, glows (glow_effect) for effect_timer frames and sinks again;
        // start_glow requests it (VOLOPT_ACTION_HIRAISIN_START_ATTACK).
        MODE_GLOW = 9,
    };

    // rise_phase: update_rise takes y_offset up past its rest height, then back down onto it.
    enum rise_phase_id {
        RISE_OVERSHOOT = 0,
        RISE_SETTLE = 1,
    };

    // The P01's own bits in TObjEnemyCustom::behavior_flags.
    enum behavior_flag_id {
        BEHAVIOR_FLAG_RESUME_ATTACK =
            0x10000,                         // from the attack's start to its cast: a hit P01 goes back to resume_state
        BEHAVIOR_FLAG_RESUME_GLOW = 0x20000, // while effect_timer runs: a hit P01 goes back to MODE_GLOW
        BEHAVIOR_FLAG_BROKEN = 0x40000,      // is_broken
        BEHAVIOR_FLAG_PRIMARY_ATTACKING = 0x80000, // a primary P01 in its attack: render pulses its colour
    };

    // update_hit (MODE_HIT): ver.1 plays the hit motion first; a P01 that was not attacking or glowing sinks.
    enum hit_step_id {
        HIT_STEP_MOTION = 1,
        HIT_STEP_SINK = 2,
    };

    // update_breakup: the break motion runs for 90 frames, then the break-up model replaces the pillar.
    enum breakup_step_id {
        BREAKUP_STEP_MOTION = 1,
        BREAKUP_STEP_BROKEN = 2,
    };

    // update_glow (MODE_GLOW).
    enum glow_step_id {
        GLOW_STEP_RISE = 1,
        GLOW_STEP_START_GLOW = 2, // creates glow_effect
        GLOW_STEP_GLOW = 3,       // for effect_timer frames
        GLOW_STEP_SINK = 4,
    };

    // update_attack. resume_state keeps the step a hit P01 goes back to (the handler's ENTER restores it).
    enum attack_step_id {
        ATTACK_STEP_WAIT_SHUTTER = 1,    // the 20 frames the shutter takes to open
        ATTACK_STEP_RISE = 2,            // update_rise
        ATTACK_STEP_RISE_MOTION = 3,     // until the rise motion chains into the cast motion
        ATTACK_STEP_START_CHARGE = 4,    // creates charge_effect
        ATTACK_STEP_CHARGE = 5,          // for attack_timer frames
        ATTACK_STEP_CAST_MOTION = 6,     // up to the frame the technique leaves on
        ATTACK_STEP_CAST = 7,            // a primary P01 casts (cast_tech_on_players / fire_zonde_at_players)
        ATTACK_STEP_WAIT_AFTER_CAST = 8, // 120 frames
        ATTACK_STEP_RECOVER = 9,         // the cast motion ends: charge again, or sink after two casts
        ATTACK_STEP_START_SINK = 10,
        ATTACK_STEP_SINK = 11, // update_sink, then the shutter closes
        // a P01 that is not primary stands for attack_timer frames, then sinks
        ATTACK_STEP_WAIT_NOT_PRIMARY = 12,
    };

    TBoss3VoloptP01(TBoss3Volopt *parent, s32 index, u16 id, s32 group);
    TBoss3VoloptP01(TObject *parent, EnemyPlacement *set_data);
    virtual ~TBoss3VoloptP01();
    virtual void run_task();
    virtual void render();

    void cast_tech_on_players();
    s32 fire_zonde_at_players();
    void set_primary(s32 primary);
    void push_nearby_players();
    BOOL is_idle();
    int is_broken();
    void get_node_position(s32 node, Vec *out);
    void start_glow();
    s32 update_sink();
    s32 update_rise();
    void start_rise();
    void update_attack();
    void update_glow();
    void update_idle();
    void update_breakup();
    void update_hit();
    void run_demo_task();
    void dispatch_state();
    static void destroy();
    static void init_breakup_effect();
    static TObjEnemy *create(EnemyPlacement *set_data);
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
    attack_step_id resume_state;
    s32 last_state;
    s32 is_primary;
    TObject *charge_effect;
    TParticleCtrl *glow_effect;
    s32 pulse_angle;
    TObjVoloptShutter *shutter;
    TargetCursorList targets;
    static TBoss3VoloptP01Params *movement_params;
    static BmlResource *resource_bundle;
    static TBreakUpMdlInfo *breakup_model;
};

LAYOUT_ASSERT(TBoss3VoloptP01_size, sizeof(TBoss3VoloptP01) == 0x418);

inline void TBoss3VoloptP01::load_model(s32 index) {
    model = resource_bundle->models[index].model;
    texlist = resource_bundle->models[index].texlist;
}

inline s32 TBoss3VoloptP01::get_shared_value(s32 index) {
    return movement_params->values[index];
}

inline int TBoss3VoloptP01::is_broken() {
    return (behavior_flags & 0x40000) != 0;
}

#endif
