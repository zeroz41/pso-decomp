#ifndef PSO_ENEMY_DD_TOBJENEDD_H
#define PSO_ENEMY_DD_TOBJENEDD_H

#include "types.h"
#include "pso/enemy/TObjEnemy.h"

struct CsnHit;
struct DragonAttackParams;

// How a boss's run_task treats its action sequence (the bosses' run_mode fields). Online it follows
// TObjEneDD::is_local_floor_leader every frame; offline it stays OWNER.
enum boss_run_mode {
    BOSS_RUN_MODE_OWNER = 0,    // this machine is the floor leader: it runs the action sequence
    BOSS_RUN_MODE_FOLLOWER = 1, // another machine is: the sequence is held, only the current action updates
    // De Rol Le and Barba Ray reach it only from the debug pad: the action gets ENEMY_STATE_DEBUG_DECIDE.
    BOSS_RUN_MODE_DEBUG = 2,
};

class AreaAttackHistory;
class TObjEneDD_ST;
struct TargetCandidate;

struct TObjEneDD : public TObjEnemy {
    TObjEneDD(TObject *parent);
    virtual ~TObjEneDD();
    void set_part_local_pos(Vec *v, s32 i);
    static void set_part_position(TObjColli *actor, Vec *v, int i);
    void transition_enemy_state(s32);
    void save_mode();
    void invoke_initialization_hook(EnemyPlacement *set_data);
    void reset_state_fields();
    void init_common_from(TObjBase *source);
    void noop();
    void clear_attack_receipts();
    virtual void apply_enemy_state(EnemyStateRecord *);
    virtual s32 update_status_effects();
    virtual s32 update_immobilizing_statuses();
    virtual void update_action_state();
    virtual s32 has_action_state_changed();
    virtual void dispatch_action(u32 state, s32 reason) = 0;
    virtual void update_body_colliders();
    virtual void check_collisions();
    // Whether any body carries a contact flag that check_collisions sets (0x80000 player, 0x100000 enemy).
    virtual s32 has_body_contact();
    virtual void set_invulnerable();
    virtual void clear_invulnerable();
    virtual void enable_body_collision();
    virtual void disable_body_collision();
    virtual void set_intangible();
    virtual void clear_intangible();
    virtual void set_colliders_contact_high();
    virtual void set_colliders_contact_low();
    virtual s32 is_confused();
    virtual void render_minimap_dot();
    virtual CsnHit *move_xz_on_ground(Vec *);
    virtual CsnHit *update_ground_contact();
    // Not const: a const target lets CW hoist the loads of target ahead of the stat block read.
    virtual CsnHit *snap_to_ground_at(Vec *target);
    // The table ends at slot 103 (the word after it is padding): dispatch_action's state handlers
    // start at slot 104 and each subclass declares its own (TObjEneDD_ST f32, TBoss2Mine s32, FlyNest init).

    // The same test as TObjMotion::is_motion_held (MOTION_HELD), in its own out-of-line copy.
    int test_motion_held();
    f32 calc_elapsed_scaled();
    static void init_lights();
    static s32 clamp_frame_index(s32 frame);
    static s32 check_v2_mode();
    void release_cutscene_players();
    void get_target_state_b();
    static int query_teammate_state();
    int is_local_floor_leader();
    // Clears model_render_flags 0x400, which makes model draws leave the depth buffer unwritten.
    static void enable_model_depth_write();
    void draw_ground_shadow(const Vec *scale, s32 forceDraw);
    static void draw_oriented_shadow(const Vec *position, const Vec *normal, s32 angle, const Vec *scale);
    void update_primary_light();
    void update_secondary_light();
    void reload_stats_keep_hp_tp(player_stats *base_stats, AttackParams *attack_stats,
                                 ActorParamBlock *resistance_stats);
    void reset_hp(player_stats *base_stats, AttackParams *attack_stats, ActorParamBlock *resistance_stats);
    void initialize_enemy_state(s32 rt_index);
    s32 get_random_scaled();
    f32 rand_range(f32 low, f32 high);
    // Add TARGET_ATTRIBUTE_DARK, _MACHINE, _A_BEAST and _NATIVE to target_attribute_mask.
    void add_dark_attribute();
    void add_machine_attribute();
    void add_altered_beast_attribute();
    void add_native_attribute();
    static void inflict_slow(TObjAction *attacker, TObjAction *target);      // ATTACK_KIND_SLOW
    static void inflict_paralysis(TObjAction *attacker, TObjAction *target); // ATTACK_KIND_PARALYSIS
    static void inflict_confusion(TObjAction *attacker, TObjAction *target); // ATTACK_KIND_CONFUSE
    static void inflict_poison(TObjAction *attacker, TObjAction *target);
    void emit_effect_at_position(const DragonAttackParams *params);
    void emit_effect(const Vec *pos, const DragonAttackParams *params);
    void emit_enemy_effect(const Vec *pos, DragonAttackParams *params, AreaAttackHistory *attack_history);
    // Fires the shared DD hitbox (obj_ene_dd_instance) at pos for owner with the given attack.
    static void setup(TObjBase *owner, Vec *pos, DragonAttackParams *params);
    static void setup_instance(TObjBase *owner, Vec *pos, DragonAttackParams *params,
                               AreaAttackHistory *attack_history);
    void transform_part_positions();
    void init_model(CollisionBody *bodies, s32 count);
    void clear_active_flags();
    int has_move_failures(s32 limit);
    CsnHit *enemy_probe_wall_ahead(f32 dx, f32 dz, f32 dist);
    void calc_shot_position(Vec *, f32, f32, f32);
    CsnHit *try_move_actor_xz_on_ground(Vec *);
    void move_to_wall_clamped_destination(f32 dx, f32 dz, f32 dist);
    CsnHit *move_with_wall_slide_commit(f32 dx, f32 dz, f32 dist);
    void move_with_wall_stop(f32 dx, f32 dz, f32 dist);
    void move_clamped_on_ground(f32 dx, f32 dz, f32 dist);
    void move_with_wall_slide_on_ground(f32 dx, f32 dz, f32 dist);
    void move_to_shot_position(f32 dx, f32 dz, f32 dist);
    // Fills enemy_target_candidate_table for actor; returns how many it found.
    static s32 collect_target_candidates(TObjEneDD *actor, f32 range);
    static void create_instance();
    static int get_enemy_count();
    int get_target_info();
    void set_next_mode(s32 v);
    void init_position_vectors();
    static void release_resource();
    // Where a move of dist along (dx, dz) ends, stopped wall_reach short of a wall the probe hits.
    void calc_wall_clamped_destination(Vec *dest, f32 dx, f32 dz, f32 dist);
    void calc_wall_slide_destination(Vec *out, f32 dx, f32 dz, f32 dist);
    // Copies world points into the collision body centers and stores them, moved into the actor's
    // frame, in the bodies' offsets.
    void update_local_colliders_from_world(Vec *world_points);
    // The living players within range (squared, all when range <= 0), nearest first; returns how
    // many it wrote to out.
    s32 collect_enemy_target_candidates(TargetCandidate *out, f32 range);
    s32 is_target_unobstructed_from(TObjAction *target);
    // The entity id of the nearest living player (squared range) the actor can see, NO_ENTITY_ID when none.
    u16 enemy_nearest_visible_player_sq(f32 range);
    u16 enemy_find_nearest_player_in_range(f32 range);
    // The entity id of the nearest other living enemy (squared range) the actor can see.
    u16 enemy_nearest_visible_enemy_sq(f32 range);
    u16 enemy_nearest_visible_enemy(f32 range);
    void debug_effect_hook(int id);
    void debug_effect_hook_scaled(s32 id, f32 scale);
    void enemy_death_stub();

    s32 previous_mode;         // mode when the last state handler finished; has_action_state_changed tests for a change
    s32 next_mode;             // mode a finished action hands back to (transition_enemy_state(next_mode))
    f32 wall_reach;            // extra distance the wall probe looks ahead of a move (5.0)
    s32 wall_probe_failures;   // moves the wall probe blocked in a row
    s32 ground_probe_failures; // moves that found no ground in a row
    s32 active_flags;          // bit 0 set by TObjEneDD_ST::set_active
};

// One entry collect_enemy_target_candidates fills: a player's entity id and
// its horizontal squared distance from the actor.
struct TargetCandidate {
    u16 id;
    f32 dist;
};

extern TargetCandidate enemy_target_candidate_table[4];
void forward_split_screen_view_matrix();
void forward_transform_to_view(const Vec *in, Vec *out);
s32 is_player_entity_id(u16 id);
// 1 for an enemy's entity id (FIRST_ENEMY_ID up to FIRST_OBJECT_ID).
int is_enemy_entity_id(u16 id);
s32 pack_debug_text_position(s32 x, s32 y);
void project_sound_origin_from_camera(const Vec *source, Vec *out, f32 distance);
void setup_attack_at_owner(TObjBase *owner, DragonAttackParams *params);
// The class flags of a target that is a player.
int is_target_android(TObjAction *target);
int is_target_ranger(TObjAction *target);
void copy_target_candidate(TargetCandidate *dst, TargetCandidate *src);

void set_collider_contact_high(CollisionBody *body);
void set_collider_contact_low(CollisionBody *body);
void update_collider_contact_by_height(CollisionBody *body, f32 height);
s32 tick_period_counter(TObjEnemy *enemy, s32 *counter, s32 limit);

// The far (310) and near (155) depths the enemies' render() hands classify_actor_view_detail.
extern const f32 view_detail_far_depth;
extern const f32 view_detail_near_depth;

// The fall speed (-0.1) enemies add each frame; the bosses scale it for their own lift and fall.
extern const f32 enemy_gravity_accel;

class TObjAction;
struct BmlResource;
struct BmlResourceDescriptor;

BmlResource *load_enemy_bml_resource_named(BmlResourceDescriptor *descriptor, const char *archive_filename);

// Empty in the release build.
void lappy_render_scale_stub(f32);

#endif
