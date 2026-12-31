#ifndef PSO_ENEMY_GYARANZO_TOBJENEGYARANZO_H
#define PSO_ENEMY_GYARANZO_TOBJENEGYARANZO_H

#include "types.h"
#include "dolphin/mtx.h"
#include "pso/enemy/TObjEnemyCustom.h"
#include "pso/render/TCloseUpAlpha.h"
#include "pso/enemy/TAppearAlpha.h"

struct BmlResource;

struct EnemyPlacement;

struct TObjEneGyaranzo : public TObjEnemyCustom {
    // The Gyaranzo's modes (TObjEnemyCustom::mode, next_action and resume_action); the comments name the
    // dispatch_state_update handler each runs. MINE_CHASE runs the chase too, dropping a mine every mine_drop_distance
    // and counting mine_chase_count.
    enum mode_id {
        MODE_IDLE = 0,          // TObjEnemyCustom::update_idle
        MODE_CHASE = 1,         // update_chase_target
        MODE_AIM_AND_FIRE = 2,  // update_aim_and_fire
        MODE_DAMAGED = 4,       // update_damaged
        MODE_DEATH_BREAKUP = 5, // update_death_breakup
        MODE_FADE_IN = 7,       // update_fade_in
        MODE_RETURN_HOME = 8,   // update_return_home
        MODE_MINE_CHASE = 9,    // update_chase_target
    };

    // The steps (state) of the handler that runs in several steps.
    enum aim_and_fire_step_id {
        AIM_AND_FIRE_STEP_AIM = 1,  // turns until the target is within 20 degrees
        AIM_AND_FIRE_STEP_FIRE = 2, // motion 2 to frame 28: the missile volley
        AIM_AND_FIRE_STEP_WAIT = 3, // timer frames, then idle
    };

    TObjEneGyaranzo(TObject *parent, EnemyPlacement *set_data);
    virtual ~TObjEneGyaranzo();
    // Throws three chips of the hahen01-03 fragment models from above the body.
    void spawn_hit_fragments();
    void select_targets();
    virtual void run_task();
    virtual void render();
    void update_target_selection();
    // Advances break_stage and throws the parts that break off as chips.
    void break_off_parts();
    void init_params_from_table();
    virtual void run_hit_reaction();
    virtual void run_death_reaction();

    virtual void run_miss_reaction() {}

    virtual void run_move_action() {}

    virtual s32 is_target_in_attack_range() {
        return 0;
    }

    virtual void run_idle_action() {}

    virtual s32 update_movement_status();
    virtual s32 update_shock_clock();
    void cancel_appearance();
    void spawn_missile();
    void spawn_missile_volley();
    void update_return_home();
    void dispatch_state_update();
    void update_death_breakup();
    void update_aim_and_fire();
    // MODE_CHASE and MODE_MINE_CHASE: walk after the target (MINE_CHASE drops a mine every 20 units).
    void update_chase_target();
    // MODE_DAMAGED: the damage02 action while the knockback velocity dies down.
    void update_damaged();
    // MODE_FADE_IN: fade the body in (appear_fade).
    void update_fade_in();
    // Hides the first broken_part_count parts and, from break stage 1, two more nodes.
    void hide_broken_parts();
    void run_demo_task();
    s32 broken_part_count;
    Vec chase_destination;
    f32 chase_distance;       // walked since the chase began
    f32 chase_distance_limit; // the chase ends here
    f32 mine_drop_distance;   // walked since the last mine
    s32 break_stage;          // 0-2, see break_off_parts
    u32 pad_3AC;
    s32 low_hp_threshold; // a third of the starting hp
    u32 mine_chase_count;
    s32 fragment_cooldown; // frames until the next spawn_hit_fragments
    u32 target_ids[4];     // select_targets, nearest first
    s32 target_count;
    TAppearAlpha appear_fade;
    TCloseUpAlpha camera_fades[4]; // one per camera (render indexes it by camera mode)
    static TObjEnemy *create(EnemyPlacement *set_data);
    static void load_resources();
    static void free_static_instances();
};

LAYOUT_ASSERT(TObjEneGyaranzo_size, sizeof(TObjEneGyaranzo) == 0x45C);
LAYOUT_ASSERT(TObjEneGyaranzo_target_ids, offsetof(TObjEneGyaranzo, target_ids) == 0x3BC);

extern BmlResource *gyaranzo_bml_resource;
// The frame count after which spawn_missile_volley's missiles go off.
extern s32 gyaranzo_missile_volley_end_time;

// The Gyaranzo parameter table (get_battle_movement_params(29)).
struct GyaranzoParameters {
    f32 floats[6];
    s32 ints[4];
};

extern GyaranzoParameters *gyaranzo_missile_param_table;

// Entries of gyaranzo_missile_param_table.
inline f32 get_gyaranzo_missile_float_parameter(s32 i) {
    return gyaranzo_missile_param_table->floats[i];
}

inline s32 get_gyaranzo_missile_int_parameter(s32 i) {
    return gyaranzo_missile_param_table->ints[i];
}

#endif
