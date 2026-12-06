#ifndef PSO_ENEMY_WOLF_TOBJENEBM5WOLF_H
#define PSO_ENEMY_WOLF_TOBJENEBM5WOLF_H

#include "types.h"

struct NJS_OBJECT;
#include <stddef.h>
#include "pso/enemy/dd/TObjEneDD_ST.h"
#include "pso/object/base/TObjMotion.h"
#include "pso/system/BmlResource.h"
#include "pso/enemy/deldepth/DelDepthData.h"

struct TObjEneBm5Wolf;

struct TObjEneBm5WolfNode {
    TObjEneBm5WolfNode *prev;
    TObjEneBm5WolfNode *next;
    u16 entity_id;

    TObjEneBm5WolfNode();
    ~TObjEneBm5WolfNode();
    void set_owner(TObjEneBm5Wolf *owner);
    TObjEneBm5Wolf *get_owner();
    void append_to(TObjEneBm5WolfNode **head, TObjEneBm5WolfNode **tail);
    void unlink_from(TObjEneBm5WolfNode **head, TObjEneBm5WolfNode **tail);
};

struct TObjEneBm5WolfList {
    TObjEneBm5WolfNode *head;
    TObjEneBm5WolfNode *tail;

    TObjEneBm5WolfList();
    ~TObjEneBm5WolfList();
    void clear();
    void append(TObjEneBm5WolfNode *node);
    void remove(TObjEneBm5WolfNode *node);
};

// The mode numbers, named after their handlers in dispatch_action (PACK_REACTION runs action, entered when
// reaction_delay runs out: the pack reaction schedule_pack_reaction sets up).
enum TObjEneBm5Wolf_mode {
    WOLF_MODE_ANCHOR = 0,
    WOLF_MODE_APPEARING = 1,
    WOLF_MODE_SLEEPING = 2,
    WOLF_MODE_EMPTY_UNUSED = 3,
    WOLF_MODE_ALERTED = 4,
    WOLF_MODE_STANDING = 5,
    WOLF_MODE_HOWLING = 6,
    WOLF_MODE_ROAMING = 7,
    WOLF_MODE_CHASING = 8,
    WOLF_MODE_FLANKING = 9,
    WOLF_MODE_CIRCLING = 10,
    WOLF_MODE_LUNGE = 11,
    WOLF_MODE_RETURNING = 12,
    WOLF_MODE_REPOSITIONING = 13,
    WOLF_MODE_PACK_REACTION = 14,
    WOLF_MODE_HURT = 15,
    WOLF_MODE_DYING = 16,
    WOLF_MODE_DESPAWN = 17,
};

// The steps (substate) of the handlers that run in several steps; other handlers count frames in it.
enum TObjEneBm5Wolf_roaming_substate {
    WOLF_ROAMING_SUBSTATE_WALK = 0,
    WOLF_ROAMING_SUBSTATE_SLOW_DOWN = 1,
    WOLF_ROAMING_SUBSTATE_REST = 2,
};

enum TObjEneBm5Wolf_lunge_substate {
    WOLF_LUNGE_SUBSTATE_LEAP = 0,
    WOLF_LUNGE_SUBSTATE_RECOVER = 1,
    WOLF_LUNGE_SUBSTATE_DONE = 2,
};

enum TObjEneBm5Wolf_repositioning_substate {
    WOLF_REPOSITIONING_SUBSTATE_PICK_DIRECTION = 0,
    WOLF_REPOSITIONING_SUBSTATE_HOP = 1,
    WOLF_REPOSITIONING_SUBSTATE_DONE = 2,
};

enum TObjEneBm5Wolf_dying_substate {
    WOLF_DYING_SUBSTATE_FALL_DOWN = 0,
    WOLF_DYING_SUBSTATE_SINK = 1,
    WOLF_DYING_SUBSTATE_DONE = 2,
};

// random_phase in circling_state (roaming_state keeps a random number in it).
enum TObjEneBm5Wolf_circling_random_phase {
    WOLF_CIRCLING_RANDOM_PHASE_START = 0, // picks the circle around the target
    WOLF_CIRCLING_RANDOM_PHASE_CIRCLE = 1,
    WOLF_CIRCLING_RANDOM_PHASE_BLOCKED = 2, // ten failed moves: 80 frames on another heading
};

struct TObjEneBm5Wolf : public TObjEneDD_ST {
    TObjEneBm5Wolf(TObject *parent, EnemyPlacement *set_data);
    virtual ~TObjEneBm5Wolf();
    virtual void run_task();
    virtual void render();
    virtual void dispatch_action(u32 state, s32 event);
    virtual void update_body_colliders();
    virtual void update_state();
    virtual void render_debug();
    void update_collision_center();
    void select_subtype();
    void run_death_reaction();
    void run_hit_reaction();
    void run_miss_reaction();
    void refresh_target();
    void roaming_state(int event);
    void choose_roaming_destination();
    TObjEneBm5WolfNode pack_node;     // linked into bm5_wolf_pack_member_list
    TObjEneBm5WolfNode instance_node; // linked into bm5_wolf_instance_list
    s32 is_leader;
    s32 group_id;
    u16 leader_id;
    u8 pad_3e2[0x2];
    s32 turn_offset;
    Vec spawn_position;
    Vec group_anchor;
    f32 desired_speed;
    f32 current_speed;
    u32 status_flags;
    f32 jump_height; // lunge hop above position (body centre, render translation)
    TObjCollidable *attack_collider;
    s32 reaction_delay;
    u16 reaction_attacker_id; // attacker of a fallen pack member (schedule_pack_reaction)
    u8 pad_41a[0x2];
    s32 substate;
    s32 state_timer;
    s32 random_phase;
    // Shared with TObjEneBm5GibonU at the same place; the states reuse these as scratch.
    s32 circle_shift_timer; // circling: frames the radius keeps shifting after a hit
    s32 target_heading;     // heading the turning states approach (circling: +1/-1 side)
    s32 base_heading;       // heading saved at the start of returning/flanking
    f32 stopping_distance;
    f32 circle_radius; // circling: radius the circle settles to; appear/lunge: jump arc base
    f32 sink_depth;    // dying: how far the body has sunk
    f32 pad_440;
    Vec work_point;  // appear: landing point; circling: target position; flanking: aim
    Vec work_vector; // returning: start point; circling/flanking: side direction
    f32 pad_45c;
    f32 pad_460;
    f32 pad_464;
    s32 near_target;
    static void advance_spawn_timer(NJS_OBJECT *);
    void despawn_state(s32 msg);
    void update_dying_state(s32 event);
    void hurt_state(s32 event);
    void action(s32 event);
    void repositioning_state(s32 event);
    void update_lunge(s32 event);
    void circling_state(s32 event);
    void chasing_state(s32 event);
    void empty_state(s32 event);
    void standing_state(s32 event);
    void alerted_state(s32 event);
    void sleeping_state(s32 event);
    void apply_mourning_jellen();
    void apply_mourning_zalure();
    void play_proximity_effect();
    void set_attack_flag();
    void set_anim_state();
    void turn_pose_to_target();
    void remove_from_pack_member_list();
    void add_to_pack_member_list();
    static void free_resources();
    static void *create(EnemyPlacement *set_data);
    static void load_resources();
    void flanking_state(s32 event);
    void howling_state(s32 event);
    void anchor_state(s32 event);
    void remove_from_instance_list();
    void add_to_instance_list();

    s32 get_group_id() {
        return this->group_id;
    }

    // &spawn_position: the pack leader's, copied into each member's group_anchor.
    Vec *get_spawn_position() {
        return &spawn_position;
    }

    static TObjEneBm5Wolf *find_pack_leader(s32 id);
    void advance_pose_turn(s32 target);
    void approach_target(f32 step);
    void set_state_by_timer();
    s32 select_death_direction(s32 *heading);
    s32 select_target();
    s32 play_variant_sound();
    void play_footsteps();
    f32 calc_death_slide_speed(f32 speed);
    int get_flag_bit0();
    s32 calc_lunge_aim();
    void schedule_pack_reaction(s32 delay, u16 attacker_id);
    void appearing_state(s32 event);
    void returning_state(s32 event);
    void calc_rotated_vector(s32 angle, Vec *out, s32 *heading);
    f32 calc_circle_offset(Vec *target, Vec *out);
    void spawn_recoil_dust(Vec *dir);
};

// Stat ids of the two variants (WolfData); load_resources registers them with TLobby.
extern const u32 wolf_base_stat_ids[2];
extern const u32 wolf_attack_stat_ids[2];
extern const u32 wolf_resist_stat_ids[2];
extern const u32 wolf_param_ids[2];

LAYOUT_ASSERT(WolfOffset_current_target, offsetof(TObjEneBm5Wolf, current_target) == 0x390);
LAYOUT_ASSERT(WolfOffset_destination, offsetof(TObjEneBm5Wolf, destination) == 0x394);
LAYOUT_ASSERT(WolfOffset_destination_direction, offsetof(TObjEneBm5Wolf, destination_direction) == 0x3A0);
LAYOUT_ASSERT(WolfOffset_destination_distance, offsetof(TObjEneBm5Wolf, destination_distance) == 0x3AC);
LAYOUT_ASSERT(WolfOffset_pack_node, offsetof(TObjEneBm5Wolf, pack_node) == 0x3C0);
LAYOUT_ASSERT(WolfOffset_is_leader, offsetof(TObjEneBm5Wolf, is_leader) == 0x3D8);
LAYOUT_ASSERT(WolfOffset_turnOffset, offsetof(TObjEneBm5Wolf, turn_offset) == 0x3E4);
LAYOUT_ASSERT(WolfOffset_groupAnchor, offsetof(TObjEneBm5Wolf, group_anchor) == 0x3F4);
LAYOUT_ASSERT(WolfOffset_desiredSpeed, offsetof(TObjEneBm5Wolf, desired_speed) == 0x400);
LAYOUT_ASSERT(WolfOffset_currentSpeed, offsetof(TObjEneBm5Wolf, current_speed) == 0x404);
LAYOUT_ASSERT(WolfOffset_roamingSubstate, offsetof(TObjEneBm5Wolf, substate) == 0x41C);
LAYOUT_ASSERT(WolfOffset_roamingTimer, offsetof(TObjEneBm5Wolf, state_timer) == 0x420);
LAYOUT_ASSERT(WolfOffset_randomPhase, offsetof(TObjEneBm5Wolf, random_phase) == 0x424);
LAYOUT_ASSERT(WolfOffset_stoppingDistance, offsetof(TObjEneBm5Wolf, stopping_distance) == 0x434);
LAYOUT_ASSERT(WolfOffset_nearTarget, offsetof(TObjEneBm5Wolf, near_target) == 0x468);

LAYOUT_ASSERT(TObjEneBm5Wolf_size, sizeof(TObjEneBm5Wolf) == 0x46C);

s32 actor_rand_int(TObjChara *actor, s32 range);

#endif
