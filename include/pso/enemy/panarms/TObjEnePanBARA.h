#ifndef PSO_ENEMY_PANARMS_TOBJENEPANBARA_H
#define PSO_ENEMY_PANARMS_TOBJENEPANBARA_H

struct EnemyPlacement;
#include "types.h"
#include "pso/object/base/ActorStatusFlags.h"
#include "pso/enemy/TObjEnemy.h"
#include "pso/object/base/TObjMotion.h"
#include "pso/render/TCloseUpAlpha.h"
#include "pso/enemy/EnemyTargeting.h"

class ModelNodePositionCapture;
class TObjEnePanarms;

// One Pan Arms half (0x470 bytes, TObjEnePanarms::create_bara).

class TObjEnePanBARA : public TObjEnemy {
public:
    // States of a Pan Arms half, named after their {enter, update} pairs in panarms_state_fn_table (14 is left unnamed).
    enum state_id {
        STATE_RESET = 0,
        STATE_SPLIT = 1,
        STATE_WAIT = 2,
        STATE_MOVE_TO_TARGET = 3,
        STATE_SLIDE_IN = 4,
        STATE_MERGE = 5,
        STATE_DAMAGE = 6,
        STATE_DEAD = 7,
        STATE_VANISHED = 8,
        STATE_CHASE_TARGET = 9,
        STATE_RETREAT = 10,
        STATE_ATTACK = 11,
        STATE_CALL_PARTNER = 12,
        STATE_MOVE_TO_PARTNER = 13,
        STATE_HEAL = 15,
        STATE_PARTNER_DIED = 16,
        STATE_COUNT = 17,
    };

    TObjEnePanBARA(TObject *parent, EnemyPlacement *set_data, s32 index);
    virtual ~TObjEnePanBARA();
    void set_state(s32 next);
    // Links the half to the body and to the other half (the body's constructor).
    void set_links(TObjEnePanarms *body, TObjEnePanBARA *partner);
    // Death: run_death_reaction enters STATE_DEAD (sink), whose update enters STATE_VANISHED
    // when it ends.
    s32 is_dying();
    int is_confused();
    int is_slide_in_done();
    s32 is_attacking();
    s32 is_dead();
    void do_action_2();
    void die_with_body();
    void start_merge();
    void start_split();
    s32 is_chasing_or_attacking();
    s32 find_target_in_front();
    s32 is_below_half_hp();
    s32 has_reached_partner();
    s32 is_moving_to_partner();
    s32 is_partner_newly_dead();
    s32 is_calling_partner();
    virtual void run_task();
    virtual void render();
    // The half's place beside the body (pos) and its facing (rotation, may be NULL).
    void calc_part_position(Vec *pos, s32 *rotation);
    void calc_default_part_position();
    // Moves by delta; when the ground or a wall stops it, retries with delta turned
    // 22.5, -45, 67.5, ... degrees. Nonzero when the half moved.
    s32 try_move_with_detour(Vec *delta);
    virtual void run_death_reaction();
    virtual void run_hit_reaction();
    virtual void run_miss_reaction();
    void set_random_action_timer(int minimum, int range);
    void update_partner_died();
    void enter_partner_died();
    void enter_heal();
    void update_move_timer();
    void start_phase3_timer12();
    void enter_move_to_partner();
    void update_attack();
    void enter_attack();
    void enter_retreat();
    void update_chase_target();
    void enter_chase_target();
    void update_damage();
    void update_merge();
    void enter_merge();
    void enter_slide_in();
    void update_move_to_target();
    void enter_move_to_target();
    void enter_wait();
    void update_split();
    void enter_split();
    void snap_to_parent_position();
    void enter_reset();
    void spawn_periodic_particle();
    void update_offset_from_parent();
    void reset_split();
    void init_state();
    void update_linked_effect();
    void draw();
    int find_nearest_enemy_with_flag_alt_target(Vec *direction, f32 range);
    void attack_target_player(s32 id);
    // The state table's entries that have no name yet.
    void update_wait();
    void update_slide_in();
    void enter_damage();
    void enter_dead();
    void update_dead();
    void enter_vanished();
    void update_vanished();
    void update_retreat();
    void enter_call_partner();
    void update_call_partner();
    void update_move_to_partner();
    void update_heal();
    s32 prev_state;                      // the state before the last set_state
    s32 state;                           // index into the TU's {enter, update} state table (set_state)
    CollisionBody *collision_body_parts; // init_collision_body_parts / free_collision_body_parts
    s32 half_index;                      // create_bara's index: picks the half's model, motions and tables
    s32 visible;                         // nonzero: drawn, animated, targetable and on the minimap (run_task, render)
    s32 collision_enabled;               // zero: run_task clears the collision body's flag bit 0 every frame
    Vec rejoin_position;                 // the half's spot beside the body (update_offset_from_parent)
    s32 rejoin_rotation;                 // the half's facing at that spot
    TObjEnePanarms *body;
    TObjEnePanBARA *partner; // the other half
    Vec shadow_position;     // draw_callback_position dropped to the ground: blob shadow and dust
    f32 move_speed;          // scales the step passed to try_move_with_detour
    s32 action_timer;
    s32 target_id;          // entity id of the attack target (find_entity_by_id)
    s32 split_hp;           // hp the half starts with when the body splits
    s32 heal_called;        // set by STATE_CALL_PARTNER (half 0 calls the other half to heal); blocks is_below_half_hp
    s32 partner_death_seen; // set on entering STATE_PARTNER_DIED (is_partner_newly_dead)
    Vec partner_delta;      // partner position - position, y zeroed (run_task)
    s32 partner_angle;      // facing toward the partner
    f32 partner_distance;
    ModelNodePositionCapture *node_capture; // writes the model node's position into draw_callback_position
    Vec draw_callback_position;
    TCloseUpAlpha fades[4]; // one per camera (render)
    s32 frame_count;        // run_task frames (spawn_periodic_particle every 8th)
    f32 pad_460;            // value 0 of the half's 50/51 parameter table, not read
    f32 attack_power;       // half 0: power of its direct attack
    f32 jelin_chance;       // half 1: random_ratio up to it casts Jelin
    f32 zalure_chance;      // half 1: up to jelin_chance + it casts Zalure
};

typedef void (TObjEnePanBARA::*PanBARAStateFn)();

struct PanBARAState {
    PanBARAStateFn enter;
    PanBARAStateFn update;
};

inline s32 TObjEnePanBARA::is_dead() {
    return (u8)(state == STATE_VANISHED);
}

inline s32 TObjEnePanBARA::is_attacking() {
    return (u8)(state == STATE_ATTACK);
}

inline int TObjEnePanBARA::is_slide_in_done() {
    return state == STATE_SLIDE_IN && action_timer < 0;
}

inline int TObjEnePanBARA::is_confused() {
    return (this->actorFlags & ACTOR_STATUS_CONFUSE) != 0;
}

inline s32 TObjEnePanBARA::is_dying() {
    return state == STATE_DEAD || state == STATE_VANISHED;
}

inline s32 TObjEnePanBARA::is_chasing_or_attacking() {
    return state == STATE_CHASE_TARGET || state == STATE_ATTACK;
}

inline int TObjEnePanBARA::find_nearest_enemy_with_flag_alt_target(Vec *direction, f32 range) {
    s32 target_id;
    this->actorFlags |= ACTOR_FLAG_HIDDEN;
    target_id = find_nearest_hittable_enemy(direction, range);
    this->actorFlags &= ~ACTOR_FLAG_HIDDEN;
    return static_cast<u16>(target_id);
}

inline void TObjEnePanBARA::set_random_action_timer(int minimum, int range) {
    action_timer = (s32)__fmadds((f32)range, random_ratio(), (f32)minimum);
}

inline s32 TObjEnePanBARA::is_below_half_hp() {
    return half_index == 0 && !partner->is_dying() && heal_called == 0 && hp <= split_hp / 2;
}

inline s32 TObjEnePanBARA::has_reached_partner() {
    return (u8)(state == 14);
}

inline s32 TObjEnePanBARA::is_moving_to_partner() {
    return (u8)(state == STATE_MOVE_TO_PARTNER);
}

inline s32 TObjEnePanBARA::is_partner_newly_dead() {
    return partner_death_seen == 0 && partner->is_dying();
}

inline s32 TObjEnePanBARA::is_calling_partner() {
    return (u8)(state == STATE_CALL_PARTNER);
}

#endif
