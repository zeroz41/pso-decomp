#ifndef PSO_ENEMY_GIBON_TOBJENEBM5GIBONU_H
#define PSO_ENEMY_GIBON_TOBJENEBM5GIBONU_H

#include "types.h"

struct NJS_OBJECT;
#include "pso/enemy/dd/TObjEneDD_ST.h"
#include "dolphin/mtx.h"
#include "pso/render/TCloseUpAlpha.h"
#include "pso/enemy/TAppearAlpha.h"
#include "pso/player/TargetCursorList.h"

struct TObjPlayer;
struct TObjEneBm5GibonU;

// A link in one of the Gibbon lists, tagged with its owner's entity id.
struct TObjEneBm5GibonUNode {
    TObjEneBm5GibonUNode();
    ~TObjEneBm5GibonUNode();
    TObjEneBm5GibonU *get_owner();
    void set_owner(TObjEneBm5GibonU *owner);
    void append_to(TObjEneBm5GibonUNode **head, TObjEneBm5GibonUNode **tail);
    void unlink_from(TObjEneBm5GibonUNode **head, TObjEneBm5GibonUNode **tail);

    TObjEneBm5GibonUNode *prev;
    TObjEneBm5GibonUNode *next;
    u16 entity_id;
};

struct TObjEneBm5GibonUList {
    TObjEneBm5GibonUList();
    ~TObjEneBm5GibonUList();
    void clear();
    void append(TObjEneBm5GibonUNode *node);
    void remove(TObjEneBm5GibonUNode *node);

    TObjEneBm5GibonUNode *head;
    TObjEneBm5GibonUNode *tail;
};

struct TObjEneBm5GibonU : public TObjEneDD_ST {
    // The state numbers, named after their handlers in dispatch_action (INIT picks one of the two appearances; DESTROY
    // queues the destruction; PACK_REACTION is entered when reaction_delay runs out, as the Wolf's).
    enum state_id {
        STATE_INIT = 0,
        STATE_APPEARING = 1,
        STATE_SPOT_APPEARING = 2,
        STATE_SLEEPING = 3,
        STATE_EMPTY = 4,
        STATE_ALERTED = 5,
        STATE_STANDING = 6,
        STATE_HOWLING = 7,
        STATE_ROAMING = 8,
        STATE_CHASING = 9,
        STATE_FLANKING = 10,
        STATE_CIRCLING = 11,
        STATE_LUNGE = 12,
        STATE_RETURNING = 13,
        STATE_REPOSITIONING = 14,
        STATE_PACK_REACTION = 15,
        STATE_HURT = 16,
        STATE_DYING = 17,
        STATE_DESTROY = 18,
        STATE_BACKJUMP = 19,
        STATE_CAST_TECHNIQUE = 20,
    };

    // appear_mode, named after render_debug's texts.
    enum appear_mode_id {
        APPEAR_JUMP = 0,
        APPEAR_SPOT = 1,
    };

    // The steps (substate) of the handlers that run in several steps; other handlers count frames in it.
    enum roaming_substate_id {
        ROAMING_SUBSTATE_WALK = 0,
        ROAMING_SUBSTATE_SLOW_DOWN = 1,
        ROAMING_SUBSTATE_REST = 2,
    };

    enum lunge_substate_id {
        LUNGE_SUBSTATE_LEAP = 0,
        LUNGE_SUBSTATE_DONE = 1,
    };

    enum repositioning_substate_id {
        REPOSITIONING_SUBSTATE_PICK_DIRECTION = 0,
        REPOSITIONING_SUBSTATE_HOP = 1,
        REPOSITIONING_SUBSTATE_DONE = 2,
    };

    enum dying_substate_id {
        DYING_SUBSTATE_FALL_DOWN = 0,
        DYING_SUBSTATE_SINK = 1,
        DYING_SUBSTATE_DONE = 2,
    };

    enum backjump_substate_id {
        BACKJUMP_SUBSTATE_JUMP = 0,
        BACKJUMP_SUBSTATE_DONE = 1,
    };

    enum cast_technique_substate_id {
        CAST_TECHNIQUE_SUBSTATE_AIM = 0,
        CAST_TECHNIQUE_SUBSTATE_CAST = 1,
        CAST_TECHNIQUE_SUBSTATE_DONE = 2,
    };

    // random_phase in circling_state, which circles the target (the roaming handler keeps a random number in it).
    enum circling_random_phase_id {
        CIRCLING_RANDOM_PHASE_START = 0, // picks the circle around the target
        CIRCLING_RANDOM_PHASE_CIRCLE = 1,
        CIRCLING_RANDOM_PHASE_BLOCKED = 2, // ten failed moves: 80 frames on another heading
    };

    TObjEneBm5GibonU(TObject *parent, EnemyPlacement *set_data);
    virtual ~TObjEneBm5GibonU();
    virtual void run_task();
    virtual void render();
    virtual void refresh_target();
    virtual void run_miss_reaction();
    virtual void run_hit_reaction();
    virtual void run_death_reaction();
    virtual void dispatch_action(u32 state, s32 reason);
    virtual void update_body_colliders();
    virtual void run_demo_task();
    virtual void render_debug();
    void select_subtype();
    void update_center_position();
    TObjEneBm5GibonUNode pack_node;
    TObjEneBm5GibonUNode instance_node;
    TAppearAlpha appear_fade;
    TCloseUpAlpha camera_fades[4];
    s32 is_leader;              // render_debug "L/M:LEADER" / "MEMBER"
    s32 technique_type;         // state_cast_technique switch, case 1 casts GiBarta
    s32 group_id;               // render_debug "GROUP:%2d"
    appear_mode_id appear_mode; // render_debug "SPOT APPEAR" / "JUMP APPEAR"
    u16 leader_id;
    u8 _pad476[0x2];
    s32 turn_offset;
    Vec spawn_position;
    Vec group_anchor;
    f32 desired_speed;
    f32 current_speed;
    f32 run_distance;     // distance run since the last RUN_FOIE roll (every 50 units)
    f32 backjump_chance;  // 0.4 + parameters[2] ("BACKJUMP(+0.4f)"), picks STATE_BACKJUMP over the lunge
    f32 run_foie_chance;  // 0.3 + parameters[3] ("RUN_FOIE(+0.3f)"), foie while running
    f32 back_foie_chance; // 0.3 + parameters[4] ("BACK_FOIE(+0.3f)"), foie after a back jump
    s32 status_flags;
    TargetCursorList targets;
    TObjColli *attack_collider;
    s32 reaction_delay;
    u16 reaction_attacker_id;
    u8 _pad516[0x2];
    s32 substate;
    s32 state_timer;
    s32 random_phase;
    // Shared with TObjEneBm5Wolf at the same place; the states reuse these as scratch.
    s32 circle_shift_timer; // circling: frames the radius keeps shifting after a hit
    s32 target_heading;     // heading the turning states approach (circling: +1/-1 side)
    s32 base_heading;       // heading saved at the start of returning/flanking
    f32 stopping_distance;  // roaming stop distance; circling radius, appear and death slide speed
    f32 circle_radius;      // circling: radius the circle settles to
    f32 sink_depth;         // dying: how far the body has sunk
    f32 pad_53c;
    Vec work_point;  // appear: landing point; circling: target position; flanking: aim
    Vec work_vector; // returning: start point; circling/flanking: side direction
    f32 pad_558;
    f32 pad_55c;
    f32 pad_560;
    s32 near_target;
    void remove_from_pack_member_list();
    void add_to_pack_member_list();
    static void release_static_resource();
    static TObjEnemy *create(EnemyPlacement *set_data);
    static void load_resources();
    s32 get_clamped_level();
    s32 check_hit_sphere(int angle, f32 scale);
    void get_attack_state(Vec *pos);
    void spawn_landing_effect(Vec *pos);
    static void advance_anim_frame(NJS_OBJECT *);
    void destroy_state(s32 msg);
    void state_cast_technique(s32 msg);
    void circling_state(s32 msg);
    void init_state(s32 msg);
    void damage_linked_entity();
    void damage_linked_entity_type10();
    s32 update_target_acquisition_by_rank();
    void set_flag();
    void set_anim_by_state();
    void select_attack_by_range();
    void approach_target(f32 step);
    void face_target();
    void remove_from_instance_list();
    void add_to_instance_list();
    int is_active();
    f32 calc_anim_speed(f32 speed);
    s32 update_target();
    void pick_wander_destination();
    void turn_toward_angle(s32 angle);
    static TObjEneBm5GibonU *find_pack_leader(s32 id);
    void play_jump_footsteps();
    void play_run_footstep();
    void play_walk_footsteps();
    void backjump_state(s32 msg);
    // The state handlers and helpers TObjEneBm5Wolf shares: same order, sizes and bodies
    // as the wolf's, so they carry its names.
    void update_dying_state(s32 msg);
    void hurt_state(s32 msg);
    void repositioning_state(s32 msg);
    void returning_state(s32 msg);
    void update_lunge(s32 msg);
    void flanking_state(s32 msg);
    void chasing_state(s32 msg);
    void roaming_state(s32 msg);
    void howling_state(s32 msg);
    void standing_state(s32 msg);
    void alerted_state(s32 msg);
    void sleeping_state(s32 msg);
    void spot_appearing_state(s32 msg);
    void appearing_state(s32 msg);
    void empty_state(s32);
    void pack_reaction_state(s32 msg);
    void schedule_pack_reaction(s32 timer, u16 id);
    s32 calc_lunge_aim(int);
    void spawn_recoil_dust(Vec *dir);
    f32 calc_xz_direction_to(Vec *target, Vec *dir);
    void calc_rotated_vector(s32 angle, Vec *out, s32 *rotation);

    s32 get_group_id() {
        return this->group_id;
    }

    Vec *get_spawn_position() {
        return &this->spawn_position;
    }
};

// Battle-param row ids of the normal and the leader variant (GibonData), read by load_resources.
extern const u32 gibon_stats_param_ids[2];
extern const u32 gibon_attack_param_ids[2];
extern const u32 gibon_resistance_param_ids[2];
extern const u32 gibon_movement_param_ids[2];

// The rows themselves, looked up by load_resources (normal, leader).
extern player_stats *gibon_stats_params[];
extern AttackParams *gibon_attack_params[];
extern ActorParamBlock *gibon_resistance_params[];
extern u8 *gibon_battle_movement_params[];
extern f32 bm5_gibon_u_zero_vector[];

LAYOUT_ASSERT(TObjEneBm5GibonU_size, sizeof(TObjEneBm5GibonU) == 0x568);
LAYOUT_ASSERT(TObjEneBm5GibonU_pack_node, offsetof(TObjEneBm5GibonU, pack_node) == 0x3C0);
LAYOUT_ASSERT(TObjEneBm5GibonU_appear_fade, offsetof(TObjEneBm5GibonU, appear_fade) == 0x3D8);
LAYOUT_ASSERT(TObjEneBm5GibonU_is_leader, offsetof(TObjEneBm5GibonU, is_leader) == 0x464);
LAYOUT_ASSERT(TObjEneBm5GibonU_near_target, offsetof(TObjEneBm5GibonU, near_target) == 0x564);

#endif
