#ifndef PSO_ENEMY_PANARMS_TOBJENEPANARMS_H
#define PSO_ENEMY_PANARMS_TOBJENEPANARMS_H

struct EnemyPlacement;

#include "types.h"
#include "pso/object/base/ActorStatusFlags.h"
#include "pso/enemy/TObjEnemy.h"
#include "pso/render/TCloseUpAlpha.h"

class ModelNodePositionCapture;
class TObjEnePanBARA;
struct BmlResource;
class TParticleCtrl;

struct TObjEnePanarms : public TObjEnemy {
    // The states, named after their {enter, update} pairs in panarms_state_table.
    enum state_id {
        STATE_IDLE = 0,
        STATE_WAIT_HIDDEN = 1,
        STATE_RISE = 2,
        STATE_MOVE = 3,
        STATE_DEAD = 4,
        STATE_CHARGE_BEAM_UP = 5,
        STATE_BEAM_UP = 6,
        STATE_CHARGE_BEAM_DOWN = 7,
        STATE_BEAM_DOWN = 8,
        STATE_SPLIT = 9,
        STATE_SEPARATED = 10,
        STATE_MERGE = 11,
        STATE_REJOIN = 12,
        STATE_SPIN = 13,
        STATE_COUNT = 14,
    };

    TObjEnePanarms(TObject *parent, EnemyPlacement *set_data);
    virtual ~TObjEnePanarms();
    virtual void run_task();
    virtual void render();
    // STATE_SEPARATED when a half starts dying while the body is up; 1 if it switched.
    s32 check_half_dying();
    void run_death_reaction();
    void run_hit_reaction();
    void run_miss_reaction();
    s32 state;         // index into the TU's {enter, update} state table
    Vec move_velocity; // added to position every frame (0x378)
    f32 ground_y;      // height of the ground under the body (snap_to_ground); hidden, it waits 39.6 below it
    s32 state_timer;   // countdown of the current state (wait_frames hidden, 0xA4 dead, 0x5A arm attacks)
    s32 step_right;    // toggled by enter_move: 1 steps right (walkr), 0 left (walkl); picks the next state
    CollisionBody *collision_body_parts;    // init_collision_body_parts / free_collision_body_parts
    TParticleCtrl *particle_handles[2];     // released by destroy_handles
    ModelNodePositionCapture *node_capture; // panarms_model_node_desc -> draw_positions
    Vec draw_positions[5];
    s32 visible;               // nonzero: drawn, animated, targetable and on the minimap (run_task, render)
    s32 shadow_visible;        // render draws the shadow; cleared while hidden and as the body sinks dead
    TObjEnePanBARA *halves[2]; // create_bara(index 0 / 1)
    s32 attack_count;          // bit 0 / bit 1 pick the next arm attack
    s32 spin_count;
    s32 max_hp; // the split starts at max_hp / 3
    s32 has_split;
    s32 move_count;         // moves since the last split check
    TCloseUpAlpha fades[4]; // one per camera (render)
    f32 pad_470;
    s32 search_range; // range passed to find_nearest_visible_player while waiting hidden
    s32 wait_frames;  // state timer start value of the hidden wait
    int find_nearest_enemy_with_flag(Vec *direction, f32 range);
    static void spawn_npc_pair();
    static TObjEnePanBARA *create_bara(EnemyPlacement *set_data, s32 index);
    static TObjEnemy *create(EnemyPlacement *set_data);
    int is_confused();
    // State table (enter, update), named after the action each state plays (panarms_motion_param_table):
    // idle (demo), wait hidden under the ground, rise out of it, move (walkl / walkr), dead (deada /
    // deadb), charge the upper beam (btameu), upper beam (beamup), charge the lower beam (btamed),
    // lower beam (beamdwn), split (cry), separated, merge, rejoin (cry), spin (walk).
    void enter_idle();
    void try_activate();
    void enter_wait_hidden();
    void update_wait_hidden();
    void enter_rise();
    void update_rise();
    void enter_move();
    void update_move();
    void enter_dead();
    void update_dead();
    void enter_charge_beam_up();
    void update_charge_beam_up();
    void enter_beam_up();
    void update_beam_up();
    void enter_charge_beam_down();
    void update_charge_beam_down();
    void enter_beam_down();
    void update_beam_down();
    void enter_split();
    void update_split();
    void enter_separated();
    void update_separated();
    void enter_merge();
    void update_merge();
    void enter_rejoin();
    void update_rejoin();
    void enter_spin();
    void update_spin();
    // Walks from the halves' midpoint toward the body until has_ground_around and both halves'
    // paths to the spot hold ground; moves the body there facing across the halves.
    s32 find_combine_position();
    s32 check_ground_along_path(Vec *from, Vec *to, f32 step, f32 rise);
    // Ground under pos and on the rings 10 and 20 units around it.
    s32 has_ground_around(Vec *pos);
    // 1 when no player stands within 500 units (update_move hides the body again).
    s32 is_far_from_players();
    // The split / merge burst (particle 0x106) above body_center.
    void spawn_split_effect(s32 a, s32 b);
    // Steps toward pos; when the ground or a wall stops it, retries turned 22.5, -45, 67.5, ... degrees.
    s32 try_warp_to_position(Vec *pos);
    void draw();
    void turn_toward_target(s32 max_step);
    u16 turn_to_nearest_player(s32 max_step, s32 mode);
    void snap_to_ground();
    void set_state(s32 next);
    void draw_shadow();
    void destroy_handles();
    static void free_data();
    static void load_and_spawn_npc();
};

// The Pan Arms bml (models and motions of the body and both halves).
extern BmlResource *panarms_entry_params_resource;

typedef void (TObjEnePanarms::*PanarmsStateFn)();

// State table entry of TObjEnePanarms: {enter, update} per state.
struct PanarmsState {
    PanarmsStateFn enter;
    PanarmsStateFn update;
};

// What get_battle_movement_params(49) returns for Pan Arms.
struct PanarmsParams {
    f32 pad_0;
    u8 pad_4[0x14];
    s32 search_range;
    s32 wait_frames;
};

inline int TObjEnePanarms::is_confused() {
    return (this->actorFlags & ACTOR_STATUS_CONFUSE) != 0;
}

inline int TObjEnePanarms::find_nearest_enemy_with_flag(Vec *direction, f32 range) {
    s32 target_id;
    this->actorFlags |= ACTOR_FLAG_HIDDEN;
    target_id = find_nearest_hittable_enemy(direction, range);
    this->actorFlags &= ~ACTOR_FLAG_HIDDEN;
    return static_cast<u16>(target_id);
}

#endif
