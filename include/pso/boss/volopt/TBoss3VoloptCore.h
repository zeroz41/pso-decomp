#ifndef PSO_BOSS_VOLOPT_TBOSS3VOLOPTCORE_H
#define PSO_BOSS_VOLOPT_TBOSS3VOLOPTCORE_H

#include "types.h"
#include "pso/enemy/TObjEnemyCustom.h"
#include <dolphin/mtx.h>

struct BmlResource;
class TBoss3Volopt;

// The modes, named after their handlers in dispatch_reaction_state; run_death_reaction requests
// VOLOPT_CORE_MODE_DEATH.
enum TBoss3VoloptCore_mode {
    VOLOPT_CORE_MODE_FREEZE = 0,
    VOLOPT_CORE_MODE_ORBIT = 1,
    VOLOPT_CORE_MODE_CHARGE = 2,
    VOLOPT_CORE_MODE_GRABBED = 4,
    VOLOPT_CORE_MODE_DEATH = 5,
    VOLOPT_CORE_MODE_SPIN = 7,
    VOLOPT_CORE_MODE_ORBIT_END = 9,
    VOLOPT_CORE_MODE_TOPPLE = 10,
};

// The steps of each mode's handler in TObjEnemyCustom::state, after ENEMY_CUSTOM_STATE_ENTER.

// update_charge_state. charge_step keeps the step, which the handler's ENTER restores after VOLOPT_CORE_MODE_GRABBED.
enum TBoss3VoloptCore_charge_step {
    VOLOPT_CORE_CHARGE_STEP_AIM = 1,    // turns toward the target for 30 frames
    VOLOPT_CORE_CHARGE_STEP_CHASE = 2,  // flies at the target until it touches it or 150 frames pass
    VOLOPT_CORE_CHARGE_STEP_RETURN = 4, // flies back to home_pos
};

// update_orbit_end_state.
enum TBoss3VoloptCore_orbit_end_step {
    VOLOPT_CORE_ORBIT_END_STEP_TURN = 1, // turns around
    VOLOPT_CORE_ORBIT_END_STEP_WAIT = 2, // waits `timer`, then starts the particle effect
    VOLOPT_CORE_ORBIT_END_STEP_DONE = 3, // marks the core active and goes idle
};

// update_topple_state.
enum TBoss3VoloptCore_topple_step {
    VOLOPT_CORE_TOPPLE_STEP_WAIT = 1, // waits `delay` (set_grabbed_state)
    VOLOPT_CORE_TOPPLE_STEP_TURN = 2, // turns to face along the orbit
    VOLOPT_CORE_TOPPLE_STEP_MOVE = 3, // moves on along the orbit
};

class TBoss3VoloptCore : public TObjEnemyCustom {
public:
    TBoss3VoloptCore(TBoss3Volopt *parent, u16 id, s32 param);
    TBoss3VoloptCore(TObject *parent, EnemyPlacement *set_data);
    virtual ~TBoss3VoloptCore();
    virtual void run_task();
    virtual void render();
    virtual s32 is_target_in_attack_range();

    static void *create(EnemyPlacement *set_data);
    static TBoss3VoloptCore *create(TBoss3Volopt *parent, u16 id, s32 group);
    static void load_resources();
    static void release();
    static void set_grabbed_state(s32 delay);
    static void link_photon(u16 id, s32);

    void init_params();
    void load_entry_params_volopt(s32 index);
    void dispatch_reaction_state();
    void run_demo_task();
    s32 calc_hit_zone_index();
    s32 alloc_boss_target_slot();
    void set_boss_target_pos(s32 slot, s32 moves, s32 delay);
    void update_orbit_position();
    s32 calc_spin_value();
    s32 check_target_collision();
    static s32 get_orbit_speed(s32 index);
    BOOL is_mode_0();

    void run_freeze_state();
    void update_orbit_state();
    void update_charge_state();
    void update_grabbed_state();
    void update_reaction_animation();
    void update_state_spin();
    // VOLOPT_CORE_MODE_ORBIT_END: entered when the last orbit move ends; turns the core around, then marks it active.
    void update_orbit_end_state();
    void update_topple_state();

    f32 orbit_radius;
    s32 orbit_angle;
    s32 sweep_angle;
    s32 facing_angle;
    Vec home_pos;
    s32 slot_index;
    u8 pad_3AC[0x8];
    TBoss3VoloptCore_charge_step charge_step;
    s32 charge_timer;
    s32 target_slot;
    s32 moves_left;
    s32 delay;
    s32 hit_cooldown;
    TObject *effect;
    s32 drop_angle;
};

LAYOUT_ASSERT(TBoss3VoloptCore_size, sizeof(TBoss3VoloptCore) == 0x3D4);

extern s32 boss3_volopt_core_active_flag;

struct TBoss3VoloptOrbitSpeeds {
    u8 pad_0[0x18];
    s32 speeds[1];
};

#endif
