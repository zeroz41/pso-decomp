#ifndef PSO_ENEMY_SLIME_TOBJENESLIMEONE_H
#define PSO_ENEMY_SLIME_TOBJENESLIMEONE_H

#include <stddef.h>
#include "types.h"
#include "pso/enemy/TObjEnemy.h"
#include "dolphin/mtx.h"

struct TObjEneSlime;
struct SlimeAnimationState;
struct BmlResource;
class TParticleCtrl;

// States named after their {enter, update} pairs in slime_one_state_table (EMERGE: the state before the scan,
// DIVE: update_dive_timer, MISS: run_miss_reaction).
enum TObjEneSlimeOne_state {
    SLIME_ONE_STATE_WAIT_SEARCH = 0,
    SLIME_ONE_STATE_GROW = 1,
    SLIME_ONE_STATE_SHRINK = 2,
    SLIME_ONE_STATE_SLIDE = 3,
    SLIME_ONE_STATE_EMERGE = 4,
    SLIME_ONE_STATE_DIVE = 5,
    SLIME_ONE_STATE_SCAN = 6,
    SLIME_ONE_STATE_AIM_AT_ENEMY = 7,
    SLIME_ONE_STATE_APPROACH = 8,
    SLIME_ONE_STATE_WATER_BOMB = 9,
    SLIME_ONE_STATE_TAIL_ATTACK = 10,
    SLIME_ONE_STATE_MISS = 11,
    SLIME_ONE_STATE_DAMAGE = 12,
    SLIME_ONE_STATE_DEATH = 13,
    SLIME_ONE_STATE_LAUNCHED = 14,
    SLIME_ONE_STATE_COUNT = 15,
};

// What set_display_mode sets up: the collision body flags and targetable.
enum TObjEneSlimeOne_display_mode {
    // Ignores players and enemies and does not respond to them; invulnerable, no lock-on.
    SLIME_ONE_DISPLAY_MODE_UNTARGETABLE_NO_RESPONSE = 0,
    // Ignores players and enemies; invulnerable, no lock-on.
    SLIME_ONE_DISPLAY_MODE_UNTARGETABLE = 1,
    // Full collision; a lock-on candidate.
    SLIME_ONE_DISPLAY_MODE_TARGETABLE = 2,
};

struct TObjEneSlimeOne : public TObjEnemy {
    TObjEneSlimeOne(TObject *parent, TObjEneSlime *owner, EnemyPlacement *set_data);
    TObjEneSlimeOne(TObject *parent, TObjEneSlime *owner, EnemyPlacement *set_data, const Vec *velocity);
    virtual ~TObjEneSlimeOne();
    void initialize_slime_instance_state();
    void render_trail();
    virtual void run_death_reaction();
    virtual void run_hit_reaction();
    virtual void run_miss_reaction();
    virtual f32 receive_direct_attack(TObjBase *, DirectAttackPayload, CollisionBody *, s32, s32);
    virtual void render();
    virtual void run_task();
    Vec trail_position;
    BmlResource *model_archive; // get_instance(); its texlist and bml models
    s32 state;                  // index into the {enter, update} state table; set_state
    SlimeAnimationState *animation;
    CollisionBody *collision_body_parts; // init_collision_body_parts / free_collision_body_parts
    s32 state_timer;                     // set_random_timer, counted down by the states
    s32 effect_timer;
    f32 state_value; // grow/shrink progress (0 puddle .. 1 full size); the slide distance left in update_slide
    s32 motion_phase;
    f32 alpha;         // render skips the slime at 0 and fades it below 1
    f32 draw_offset_y; // render adds it to the position's y
    Vec draw_scale;    // render's scale_matrix_vec3
    f32 move_speed;
    Vec movement_direction; // position += move_speed * movement_direction
    s32 turn_speed; // added to rotation.yaw per frame: +-12 degrees while aiming; while scanning +-1024 units (5.6 degrees) scaled by the scan phase
    s32 search_count;     // update_wait_search: searches without a player in range; at 5 it snaps back home
    s32 target_client_id; // NO_ENTITY_ID for none; calc_distance_to_client
    Vec attack_position;
    Vec launch_velocity;     // the ctor's start vector; falls by 0.075 per frame, added to position
    TParticleCtrl *particle; // TParticleCtrl, released in the dtor
    // 1 only in SLIME_ONE_DISPLAY_MODE_TARGETABLE (fully out): run_task submits it as a lock-on candidate; while 0,
    // clear_child_flag clears COLLISION_BODY_ENABLED.
    u32 targetable;
    TObjEneSlime *parent_slime; // the ctor's spawner; try_spawn_child is called on it when this one is hit
    s32 variant;
    s32 get_attack_target();
    s32 is_in_water_bomb_states();
    static BmlResource *get_instance();
    int is_timer_active();
    int find_nearest_enemy_with_flag(Vec *direction, f32 range);
    void copy_position();
    void clear_parent_slime();
    void set_random_timer_15();
    void set_random_timer(s32 minimum, s32 range);
    void set_display_mode(TObjEneSlimeOne_display_mode mode);
    s32 project_to_ground();
    void clear_child_flag();
    void set_target_flag_bit0();
    static TObjEneSlimeOne *create(TObjEneSlime *owner, EnemyPlacement *set_data, const Vec *velocity);
    static TObjEneSlimeOne *create(TObjEneSlime *owner, EnemyPlacement *set_data);
    void set_state(s32 new_state);
    void update_trail_position();
    // The {enter, update} pairs of the state table (TObjEneSlimeOne_state): WAIT_SEARCH,
    // GROW (out of the puddle; SLIDE if a player is near, else SHRINK), SHRINK (back into the
    // puddle, then WAIT_SEARCH), SLIDE (towards the player, 50..70 units), SCAN (pulsed turns until
    // a player is in front, then APPROACH, else DIVE), AIM_AT_ENEMY (turns to the nearest flagged enemy,
    // then WATER_BOMB), APPROACH (creeps to the target, then WATER_BOMB or TAIL_ATTACK), DAMAGE
    // (until the motion ends, then DIVE), DEATH, LAUNCHED (falls along launch_velocity, splashes on
    // landing, then GROW). render ends with render_trail.
    void update_launched();
    void enter_launched();
    void update_effect_fade_lifetime();
    void enter_death();
    void update_damage();
    void init_split_effect();
    void update_tick();
    void reset_display_state();
    void tick_timer();
    void start_tail_attack();
    void update_water_bomb_timer();
    void begin_appear();
    void update_approach();
    void enter_approach();
    void update_aim_at_enemy();
    void init_slime_state();
    void update_scan();
    void enter_scan();
    void update_dive_timer();
    void enter_appear_state();
    void update_slime_timer();
    void enter_slime_state();
    void update_slide();
    void enter_slide();
    void update_shrink();
    void init_slime_display();
    void update_grow();
    void reset_display();
    void update_wait_search();
    void init_state();
};

LAYOUT_ASSERT(SlimeOneAnimationOffset, offsetof(TObjEneSlimeOne, animation) == 0x388);
LAYOUT_ASSERT(SlimeOneEffectTimerOffset, offsetof(TObjEneSlimeOne, effect_timer) == 0x394);
LAYOUT_ASSERT(SlimeOneAttackPositionOffset, offsetof(TObjEneSlimeOne, attack_position) == 0x3D0);
LAYOUT_ASSERT(SlimeOneVariantOffset, offsetof(TObjEneSlimeOne, variant) == 0x3F4);
LAYOUT_ASSERT(TObjEneSlimeOne_size, sizeof(TObjEneSlimeOne) == 0x3F8);

// State table entry of TObjEneSlimeOne: {enter, update} per state.
typedef void (TObjEneSlimeOne::*SlimeOneStateFn)();

struct SlimeOneState {
    SlimeOneStateFn enter;
    SlimeOneStateFn update;
};
#endif
