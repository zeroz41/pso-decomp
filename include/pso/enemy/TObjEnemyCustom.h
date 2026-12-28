#ifndef PSO_ENEMY_TOBJENEMYCUSTOM_H
#define PSO_ENEMY_TOBJENEMYCUSTOM_H

#include "types.h"
#include "pso/enemy/TObjEnemy.h"

struct Vec;
struct NJS_OBJECT;

struct TObjEnemyCustom : public TObjEnemy {
    // The mode numbers TObjEnemyCustom itself requests or dispatch_state handles, named after the virtuals that request
    // them. Subclasses with their own dispatch reuse the numbers and add to them (their own enums). dispatch_state's
    // case 6 has no handler.
    enum mode_id {
        MODE_IDLE = 0,   // run_idle_action
        MODE_MOVE = 1,   // run_move_action
        MODE_ATTACK = 2, // run_attack_action
        // update_miss, the handler behind the empty run_miss_reaction: it waits out `timer` and clears the
        // missed-attack flag (ACTOR_FLAG_ATTACK_MISSED). Nothing requests it.
        MODE_MISS = 3,
        MODE_HIT = 4,    // run_hit_reaction
        MODE_DEATH = 5,  // run_death_reaction
        MODE_APPEAR = 7, // start_appear
    };

    // state, the step inside a mode. run_task dispatches a mode's handler with ENTER on the first frame
    // and once more with LEAVE before it changes mode; a handler sets LEAVE to end its mode. RUN is the running step of
    // the handlers that have only one step after ENTER; handlers with several steps (1, 2, ...) keep their own per-handler
    // step values.
    enum state_id {
        STATE_LEAVE = -1,
        STATE_ENTER = 0,
        STATE_RUN = 1,
    };

    TObjEnemyCustom(TObject *parent);
    virtual ~TObjEnemyCustom();
    u16 find_nearest_enemy(Vec *out, f32 radius);
    BOOL select_nearest_target(f32 radius);

    BOOL find_target_in_range(f32 radius);
    u16 pick_random_nearby_player(f32 radius);
    void pick_open_direction(f32 *dir, f32 reach, f32 radius);
    void move_along_ground_avoiding_walls(Vec dest, f32 speed, f32 probe);
    s32 turn_toward_point(Vec *point, s32 max_step, s32 angle_offset);
    void render_anim_model_at_pos();
    void run_demo_task();
    // Enters MODE_APPEAR (the subclass's appear / fade-in) with the action lock set.
    void start_appear();
    void release_destroyed_target();
    void clear_untargetable_invulnerable();
    void set_untargetable_invulnerable();
    virtual void apply_enemy_state(EnemyStateRecord *);
    virtual void get_anim_node_position(s32 node, Vec *out);
    virtual void run_death_reaction();
    virtual void run_hit_reaction();
    virtual void run_miss_reaction();
    virtual void run_attack_action();
    virtual void run_move_action();
    virtual void run_idle_action();
    virtual void refresh_target();
    virtual void render();
    virtual void run_task();
    s32 next_action;
    u32 resume_action; // the action to go back to after a reaction (Gyaranzo update_if_active(resume_action))
    u32 state;
    u32 previous_action; // set_state stores the mode it leaves
    s32 state_timer;     // frames left in the current state
    // Bit 0 locks the action (hit, death and appear set it, update_if_active then
    // requests nothing); the other bits belong to each subclass.
    u32 behavior_flags;
    void update_if_active(s32 action);
    void set_state(s32 action);
    void update_dying_state();
    void update_knockback_state();
    void update_miss();
    void update();
    void update_wander_state();
    void update_idle();
    void dispatch_state();
};

LAYOUT_ASSERT(TObjEnemyCustom_size, sizeof(TObjEnemyCustom) == 0x38C);

// Ninja node helpers (NJD_EVAL_HIDE on NULL-terminated node lists).
void hide_model_nodes(NJS_OBJECT **nodes);
void show_model_nodes(NJS_OBJECT **nodes);
// Every visible node with a model under `root` (not its siblings), NULL-terminated.
s32 collect_visible_nodes(NJS_OBJECT *root, NJS_OBJECT **out);

// 1 when this client acts for the floor: always outside MAIN_PHASE_ONLINE; in it, when it is the
// designated client on this floor, else the next client (in slot order) on this floor.
s32 is_local_client_floor_leader(void);

inline void TObjEnemyCustom::update_if_active(s32 action) {
    if (!(behavior_flags & 1)) {
        set_state(action);
    }
}

inline void TObjEnemyCustom::set_state(s32 action) {
    s16 current = mode;
    if (current != action) {
        previous_action = current;
        next_action = action;
    }
}

#endif
