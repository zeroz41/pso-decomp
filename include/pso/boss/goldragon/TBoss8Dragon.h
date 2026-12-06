#ifndef PSO_BOSS_GOLDRAGON_TBOSS8DRAGON_H
#define PSO_BOSS_GOLDRAGON_TBOSS8DRAGON_H

#include "types.h"
#include <dolphin/mtx/GeoTypes.h>
#include "pso/system/task/TObject.h"
#include "pso/render/RenderFadeState.h"
#include "pso/enemy/dd/TObjEneDD_ST.h"
#include "pso/boss/derolle/AccelerationCurve.h"

#include "pso/math/CurvePathPoint.h"
#include "pso/system/SubtractiveRng.h"
class AreaAttackHistory;
struct DragonAttackParams;
struct TBoss8DragonEffTail;
class TParticleCtrl;
struct ControllerInputContext;
struct G_GolDragonBossActions_6xA8;
class TBoss8DragonColli;

// The mode numbers, named after their handlers in dispatch_action.
enum TBoss8Dragon_mode {
    GOL_DRAGON_MODE_IDLE = 0,
    GOL_DRAGON_MODE_STAND = 1,
    GOL_DRAGON_MODE_WALKING = 2,
    GOL_DRAGON_MODE_BREATH_ATTACK = 3,
    GOL_DRAGON_MODE_TAIL_ATTACK = 4,
    GOL_DRAGON_MODE_LIFT = 5,
    GOL_DRAGON_MODE_TURN_AND_CHARGE = 6,
    GOL_DRAGON_MODE_AIR_FIRE = 7,
    GOL_DRAGON_MODE_FALL = 8,
    GOL_DRAGON_MODE_HEAD_DOWN_ATTACK = 9,
    GOL_DRAGON_MODE_FALL_TO_HEAD_DOWN_ATTACK = 10,
    GOL_DRAGON_MODE_FALL_TO_STRETCH = 11,
    GOL_DRAGON_MODE_FALL_TO_DEATH = 12,
    GOL_DRAGON_MODE_STRETCH = 13,
    GOL_DRAGON_MODE_ROAR = 14,
    GOL_DRAGON_MODE_DIVE = 15,
    GOL_DRAGON_MODE_BURROW_FIRST_RUN = 16,
    GOL_DRAGON_MODE_BURROW_REPEAT_RUN = 17,
    GOL_DRAGON_MODE_BURROW_OUTWARD_RUN = 18,
    GOL_DRAGON_MODE_LEAP = 19,
    GOL_DRAGON_MODE_DEATH = 21,
    GOL_DRAGON_MODE_FADE = 22,
    GOL_DRAGON_MODE_FADE_OUT = 23,
    GOL_DRAGON_MODE_CONTROLLED_STAND = 24,
    GOL_DRAGON_MODE_CONTROLLED_WALK = 25,
    GOL_DRAGON_MODE_CONTROLLED_HOVER = 26,
    GOL_DRAGON_MODE_CONTROLLED_FLIGHT = 27,
    GOL_DRAGON_MODE_CONTROLLED_BURROW = 28,
    GOL_DRAGON_MODE_CONTROLLED_BURROW_RUN = 29,
    GOL_DRAGON_MODE_APPEARANCE = 30,
    GOL_DRAGON_MODE_WAIT_FOR_PLAYERS = 31,
    GOL_DRAGON_MODE_WANDER = 32,
    GOL_DRAGON_MODE_SPINNING_PROJECTILE_ATTACK = 35,
    GOL_DRAGON_MODE_SPIRAL = 36,
    GOL_DRAGON_MODE_CIRCLE_FLIGHT = 37,
    GOL_DRAGON_MODE_UNDERGROUND_RUN = 38,
    GOL_DRAGON_MODE_VANISH_WALK = 39,
    GOL_DRAGON_MODE_APPEAR_WALK = 40,
    GOL_DRAGON_MODE_VANISH_LIFT = 41,
    GOL_DRAGON_MODE_APPEAR_FALL = 42,
    GOL_DRAGON_MODE_PARTS_BURROW = 43,
};

// Indices into boss8_dragon_motion_actions (requested_action), named after the motion file each one plays
// (boss8_dragon_motion_names).
enum TBoss8Dragon_motion {
    GOL_DRAGON_MOTION_STAND = 0,
    GOL_DRAGON_MOTION_WALK = 1,
    GOL_DRAGON_MOTION_NOBI = 2,
    GOL_DRAGON_MOTION_FIRE = 3,
    GOL_DRAGON_MOTION_FRIN = 4,
    GOL_DRAGON_MOTION_FRLOOP = 5,
    GOL_DRAGON_MOTION_FROUT = 6,
    GOL_DRAGON_MOTION_TATK = 7,
    GOL_DRAGON_MOTION_NKDOWN = 8, // nkdown, then DOWN
    GOL_DRAGON_MOTION_DOWN = 9,
    GOL_DRAGON_MOTION_NKUP = 10,
    GOL_DRAGON_MOTION_DAMS = 11,
    GOL_DRAGON_MOTION_DAML = 12,
    GOL_DRAGON_MOTION_WNGOPN = 13,
    GOL_DRAGON_MOTION_WNGCLOSE = 14,
    GOL_DRAGON_MOTION_LIFT = 15,
    GOL_DRAGON_MOTION_FLY = 16,
    GOL_DRAGON_MOTION_LAND = 17,    // land, then WNGCLOSE
    GOL_DRAGON_MOTION_FLYSHOT = 18, // flyshot, then FLY
    GOL_DRAGON_MOTION_DEAD = 19,
    GOL_DRAGON_MOTION_WING = 20,
    GOL_DRAGON_MOTION_WGWALK = 21,
    GOL_DRAGON_MOTION_TUKOMI_TO_KIRI = 22, // tukomi, then KIRI
    GOL_DRAGON_MOTION_KIRI = 23,
    GOL_DRAGON_MOTION_TOBIDASI = 24, // tobidasi, then FLY
    GOL_DRAGON_MOTION_TUKOMI = 25,
    GOL_DRAGON_MOTION_BOSSOPGC = 26,
    GOL_DRAGON_MOTION_DAMS_TO_NKDOWN = 27, // dams, then NKDOWN
    GOL_DRAGON_MOTION_COUNT = 28,
};

// Entries of the action tables that are not modes (pick_next_action).
enum TBoss8Dragon_sequence_marker {
    GOL_DRAGON_SEQUENCE_RESTART_PRIMARY = 33,   // sequenceCursor back to GOL_DRAGON_PRIMARY_SEQUENCE_START
    GOL_DRAGON_SEQUENCE_RESTART_SECONDARY = 34, // sequenceCursor back to GOL_DRAGON_SECONDARY_SEQUENCE_START
};

// Where the two action sequences start in sequenceCursor (is_primary_sequence, is_secondary_sequence).
enum TBoss8Dragon_sequence_start {
    GOL_DRAGON_PRIMARY_SEQUENCE_START = 0,
    GOL_DRAGON_SECONDARY_SEQUENCE_START = 50,
};

// TBoss8Dragon::effect_mode: the attack kind set_mode_params gives the breath and fire bullets.
enum TBoss8Dragon_effect_mode {
    GOL_DRAGON_EFFECT_MODE_FIRE = 0,
    GOL_DRAGON_EFFECT_MODE_ICE = 1,
    GOL_DRAGON_EFFECT_MODE_THUNDER = 2,
    GOL_DRAGON_EFFECT_MODE_COUNT,
};

// Where the dragon is (phase; reset_timer, set_state, set_action_state). The ground modes set GROUND, the flying ones
// AIR, the burrowing ones UNDERGROUND; from AIR it has to fall before a ground reaction.
enum TBoss8Dragon_phase {
    GOL_DRAGON_PHASE_GROUND = 0,
    GOL_DRAGON_PHASE_AIR = 1,
    GOL_DRAGON_PHASE_UNDERGROUND = 2,
};

// The steps below are the values stateStep takes inside one mode handler (ENTER sets the first one), with the words
// of the TBoss1Dragon steps where the handlers match. The other handlers use stateStep as a frame counter.

// state_breath_attack
enum TBoss8Dragon_breath_attack_step {
    GOL_DRAGON_BREATH_ATTACK_STEP_CHARGE = 0,  // turns to the target while FRIN plays
    GOL_DRAGON_BREATH_ATTACK_STEP_FIRE = 1,    // FRLOOP: breathes for 120 frames
    GOL_DRAGON_BREATH_ATTACK_STEP_RECOVER = 2, // FROUT plays
    GOL_DRAGON_BREATH_ATTACK_STEP_DONE = 3,
};

// update_lift_state, and update_vanish_lift_state on top of it
enum TBoss8Dragon_lift_step {
    GOL_DRAGON_LIFT_STEP_MOTION = 0, // LIFT plays up to frame 35
    GOL_DRAGON_LIFT_STEP_RISE = 1,   // climbs along the lift curve (the vanish lift fades out meanwhile)
};

// state_turn_and_charge
enum TBoss8Dragon_turn_and_charge_step {
    GOL_DRAGON_TURN_AND_CHARGE_STEP_TURN = 0, // turns to the destination
    GOL_DRAGON_TURN_AND_CHARGE_STEP_MOVE = 1, // flies to the destination
    GOL_DRAGON_TURN_AND_CHARGE_STEP_DONE = 2,
};

// update_air_fire_state
enum TBoss8Dragon_air_fire_step {
    GOL_DRAGON_AIR_FIRE_STEP_AIM = 0,     // picks the target and falls through to TURN
    GOL_DRAGON_AIR_FIRE_STEP_TURN = 1,    // turns to the target
    GOL_DRAGON_AIR_FIRE_STEP_FIRE = 2,    // FLYSHOT: three bullets at frame 47
    GOL_DRAGON_AIR_FIRE_STEP_RECOVER = 3, // 10 frames, then AIM again or DONE after the second volley
    GOL_DRAGON_AIR_FIRE_STEP_DONE = 4,
};

// update_spinning_projectile_attack
enum TBoss8Dragon_spinning_projectile_attack_step {
    GOL_DRAGON_SPINNING_PROJECTILE_ATTACK_STEP_WIND_UP = 0,   // TUKOMI up to frame 39
    GOL_DRAGON_SPINNING_PROJECTILE_ATTACK_STEP_PITCH = 1,     // the rest of TUKOMI: pitches nose down
    GOL_DRAGON_SPINNING_PROJECTILE_ATTACK_STEP_LEAP = 2,      // TOBIDASI up to frame 22
    GOL_DRAGON_SPINNING_PROJECTILE_ATTACK_STEP_FIRE = 3,      // spins up and fires 40 bullets
    GOL_DRAGON_SPINNING_PROJECTILE_ATTACK_STEP_SPIN_DOWN = 4, // slows the spin until level
    GOL_DRAGON_SPINNING_PROJECTILE_ATTACK_STEP_TURN = 5,      // turns to the arena centre
    GOL_DRAGON_SPINNING_PROJECTILE_ATTACK_STEP_DONE = 6,
};

// update_fall_state
enum TBoss8Dragon_fall_step {
    GOL_DRAGON_FALL_STEP_DESCEND = 0, // LAND plays: comes down along the fall curve, landing attack at frame 50
    GOL_DRAGON_FALL_STEP_LAND = 1,    // on the ground, LAND plays out
};

// update_head_down_attack_state. This handler keeps its step in impactAge; stateStep counts the frames of DOWN.
enum TBoss8Dragon_head_down_attack_step {
    GOL_DRAGON_HEAD_DOWN_ATTACK_STEP_FALL = 0, // NKDOWN plays: the head comes down
    GOL_DRAGON_HEAD_DOWN_ATTACK_STEP_DOWN = 1, // lies down for up to 450 frames
    GOL_DRAGON_HEAD_DOWN_ATTACK_STEP_RISE = 2, // NKUP plays
};

// update_dive_state
enum TBoss8Dragon_dive_step {
    GOL_DRAGON_DIVE_STEP_START = 0,    // goes straight on to TURN
    GOL_DRAGON_DIVE_STEP_TURN = 1,     // turns to the destination
    GOL_DRAGON_DIVE_STEP_WIND_UP = 2,  // TUKOMI_TO_KIRI up to frame 14
    GOL_DRAGON_DIVE_STEP_APPROACH = 3, // moves along the dive height curve up to frame 39
    GOL_DRAGON_DIVE_STEP_DIVE = 4,     // goes on down the curve spinning until the head is under the ground
    GOL_DRAGON_DIVE_STEP_SINK = 5,     // as DIVE, to the end of the curve
    GOL_DRAGON_DIVE_STEP_DONE = 6,
};

// update_burrow_inward_run
enum TBoss8Dragon_burrow_inward_run_step {
    GOL_DRAGON_BURROW_INWARD_RUN_STEP_WAIT = 0, // 60 frames
    GOL_DRAGON_BURROW_INWARD_RUN_STEP_MOVE = 1, // runs towards the arena centre
};

// handle_spiral_state
enum TBoss8Dragon_spiral_step {
    GOL_DRAGON_SPIRAL_STEP_WAIT = 0, // 60 frames
    GOL_DRAGON_SPIRAL_STEP_MOVE = 1, // spirals in to the arena centre
    GOL_DRAGON_SPIRAL_STEP_DONE = 2,
};

// handle_leap_state (TBoss1Dragon's emergence)
enum TBoss8Dragon_leap_step {
    GOL_DRAGON_LEAP_STEP_WAIT = 0,  // 100 frames underground
    GOL_DRAGON_LEAP_STEP_RISE = 1,  // rises to the ground and breaks through
    GOL_DRAGON_LEAP_STEP_LEAP = 2,  // climbs to height 110, slowing
    GOL_DRAGON_LEAP_STEP_ARC = 3,   // TOBIDASI plays: over the top and down to height 220
    GOL_DRAGON_LEAP_STEP_BRAKE = 4, // slows the fall to a stop
    GOL_DRAGON_LEAP_STEP_HOVER = 5, // 50 frames
    GOL_DRAGON_LEAP_STEP_DONE = 6,
};

// update_death_state
enum TBoss8Dragon_death_step {
    GOL_DRAGON_DEATH_STEP_MOTION = 0, // DEAD plays
    GOL_DRAGON_DEATH_STEP_REST = 1,   // lies still; after 50 frames the windows and cameras come back
};

// update_appearance_state
enum TBoss8Dragon_appearance_step {
    GOL_DRAGON_APPEARANCE_STEP_MOTION = 0, // BOSSOPGC plays
    GOL_DRAGON_APPEARANCE_STEP_DONE = 1,
};

// TBoss8Dragon::flags (the other bits stay raw).
enum TBoss8Dragon_flag {
    GOL_DRAGON_FLAG_ALREADY_BEATEN = 0x8, // set from the stored object state: run_task removes the boss
};

// The gold dragon (Episode 2's Gol Dragon) boss.
class TBoss8Dragon : public TObjEneDD_ST {
public:
    TBoss8Dragon(TObject *parent, EnemyPlacement *set_data);
    virtual ~TBoss8Dragon();
    virtual void run_task();
    virtual void render();
    virtual void render_shadows();
    // Slot 23: kinds 0xB and 0xC do it no damage; the rest go to TObjChara's.
    virtual f32 receive_direct_attack(TObjBase *attacker, DirectAttackPayload payload, CollisionBody *collision,
                                      s32 tech, s32 flags);
    virtual void refresh_target();
    // Slots 44-50: the status ailments TObjChara applies; the dragon ignores them.
    virtual void apply_poison_status();
    virtual void apply_paralysis();
    virtual void apply_slow_status();
    virtual void apply_confusion_status();
    virtual void apply_movement_ailment(CollisionBody *);
    virtual void apply_shock_status();
    virtual void clear_harmful_statuses();
    virtual void run_miss_reaction();
    virtual void run_hit_reaction();
    virtual void run_death_reaction();
    // Slot 87: runs the current action's handler (one per action, handlers[] in the body).
    virtual void dispatch_action(u32 action, s32 event);
    // Slot 88: moves the seven collider bodies to the model's node positions.
    virtual void update_body_colliders();
    // Slots 105 and 106, the two the dragon adds to TObjEneDD_ST's table.
    virtual int run_demo_task();
    virtual void draw_motion_model();

    void get_render_position(Vec *pos);
    s32 hasActiveRenderFade();
    s32 is_any_fade_visible(); // one of renderFadeStates still has visible opacity
    // As TBoss1Dragon::is_sphere_visible: the sphere lies in the cone from the camera towards its target.
    s32 is_sphere_visible(Vec *center, f32 radius);
    // One of four model nodes stands between the camera and its target (name inferred: draw_with_fade fades
    // the dragon out while it does).
    s32 is_hiding_camera_target();
    void update_damage_threshold();
    void reload_stats_for_phase();
    void reload_impact_stats();
    void remap_sequence_after_recovery();
    void sweep_head_fall_spheres_late();
    // Walks to target's xz on the ground (wall checked), keeping its height; undone near another part.
    void move_to_on_ground(Vec *target);
    void update_flap_effect();
    void apply_landing_attack();
    void apply_head_fall_attack();
    void copySavedX(s32 *x);
    void calc_target_vector();
    void init_air_turn(s32 targetAngle);
    s32 advance_air_turn();
    s32 choose_burrow_ring_destination(f32 *out);
    s32 select_air_fire_target(Vec *out); // as TBoss1Dragon::select_air_fire_target
    s32 check_attack_ready(); // as TBoss1Dragon::check_attack_ready: controlled 150 frames and BUTTON_X pressed
    // As TBoss1Dragon::apply_trail_attack, which the fall, flight and burrow runs call right after moving; empty here.
    void apply_trail_attack();
    s32 check_phase_advance(); // as TBoss1Dragon::check_phase_advance; the Gol Dragon's always returns 0
    s32 is_secondary_sequence();
    // As TBoss1Dragon::prepare_flight_destination: away from the arena centre when the health is low, else to it.
    void prepare_flight_destination(Vec *dest);

    u32 flags;         // TBoss8Dragon_flag; 0x100 stops the fade updates
    TObject sub_tasks; // the dragon's collider task hangs under it; run_task runs its tasks
    boss_run_mode run_mode;
    TBoss8Dragon_phase phase;
    // TBoss8Dragon_effect_mode: set_mode_params picks attack_kind and particle_ids by it (TBoss1Dragon picks them by
    // isV2Mode).
    s32 effect_mode;
    Vec breath_node_points[3]; // as TBoss1Dragon::breath_node_points
    Vec breath_origin;         // the TBoss8DragonEffBreath and the fire bullets start here
    Vec breath_direction;      // breath_node_points[1] - [0], the breath's direction
    Vec breath_effect_position;
    Vec node_positions[34]; // the model's node positions; update_body_colliders reads seven
    Vec target_vector;      // as TBoss1Dragon::target_vector: calc_target_vector's normalized xz direction
    f32 target_distance;    // its length before normalizing
    f32 height;             // as TBoss1Dragon::height
    Vec last_flight_direction; // as TBoss1Dragon::last_flight_direction: destination_direction when the flight state is left
    AccelerationCurve curve0; // fed to init_acceleration_curve / sample_acceleration_curve
    AccelerationCurve curve1;
    Vec sound_origin;      // project_sound_origin_from_camera's result; the dragon's sounds play from it
    Vec last_body_center;  // body_center, copied at the end of each run_task
    u32 camera_eye_raised; // as TBoss1Dragon::camera_eye_raised
    s32 airTurnVelocity;
    s32 airTurnDirection;
    s32 airTurnStartAngle;
    f32 airTurnAcceleration;
    f32 airTurnFinalAcceleration;
    f32 airTurnInitialVelocity;
    f32 airTurnFinalVelocity;
    f32 airTurnMidpointAngle;
    f32 airTurnTime;
    s32 sequenceCursor; // as TBoss1Dragon: sent in the 6xA8 packet; TBoss8Dragon_sequence_start
    s16 hpThreshold;
    s16 finalHpThreshold;      // hp is clamped to it, as in TBoss1Dragon
    TBoss8DragonEffTail *tail; // the TBoss8DragonEffTail the constructor creates
    AreaAttackHistory *attack_history;
    TBoss8DragonColli *collider; // the constructor hangs it under sub_tasks
    f32 destinationX;
    f32 destinationZ;
    f32 savedX;
    f32 savedZ;
    s32 sector_count; // how many of sector_radii choose_burrow_ring_destination has filled

    u32 crater_count;     // as TBoss1Dragon::crater_count; the Gol Dragon only clears it
    f32 sector_radii[12]; // one random radius per 30-degree sector, picked by choose_burrow_ring_destination
    s32 burrow_run_count; // 0 on the first update_burrow_inward_run, +1 on each after it; calc_step_value speeds up with it
    s32 run_mode_locked; // as TBoss1Dragon::run_mode_locked: while set, run_task stops refreshing run_mode
    ControllerInputContext *controller_input; // points into controller_input_state.controllers
    RenderFadeState renderFadeStates[4];
    s32 player_controlled; // 1 while a player steers the dragon (select_freeze_target, boss8_dragon_player_control)
    u16 target_client_id;  // as TBoss1Dragon::target_client_id: the steering player, frozen at the dragon
    u8 _pad752[0x2];
    s32 controlTimer;        // as TBoss1Dragon::controlTimer: frames of player control
    u32 facingAngle;         // as TBoss1Dragon::facingAngle: the angle state_circle_flight circles on
    s32 attack_kind;         // as TBoss1Dragon::attack_kind: the breath and fire bullets' attack kind (set_mode_params)
    const s32 *particle_ids; // TBoss1Dragon reads the same ids through effectResource->particle_ids
    SubtractiveRng randomState; // as TBoss1Dragon::randomState
    s32 stateStep;              // step and frame counter of the current action, as in TBoss1Dragon
    s32 impactAge;
    s32 action_frames;
    s32 demo_flag; // 1 while the opening TBoss8DragonDemo runs (update_appearance_state); the demo ends when it reads 0
    s32 action_angle;
    s32 action_spin; // as TBoss1Dragon::action_spin: a heading to turn to, the dive's roll speed
    f32 fallVelocity;
    f32 rootHeight;
    f32 action_speed;      // as TBoss1Dragon::action_speed: the dive's fall acceleration, the spiral's radius
    f32 vertical_speed;    // as TBoss1Dragon::vertical_speed
    f32 root_height_speed; // as TBoss1Dragon::root_height_speed
    Vec action_point;      // the current action's point or step, as TBoss1Dragon::action_point
    f32 pad_884;
    f32 pad_888;
    f32 pad_88c;
    s32 ground_impact_done;             // as TBoss1Dragon::ground_impact_done: the dive has hit the ground
    TParticleCtrl *breath_particles[3]; // as TBoss1Dragon::breath_particles
    s32 run_mode_changed;               // as TBoss1Dragon::run_mode_changed: run_mode became OWNER
    static void sync_target_pos(void *p);
    static s32 restore_target_pos(void *p);
    static s32 set_destination_to_position(void *p);
    static void capture_node_points(NJS_OBJECT *);
    void calc_velocity_from_angle();
    f32 clamp_step_in_radius(f32 a, f32 b, f32 s);
    void freeze_player_at_self();
    u16 find_player_on_floor();
    void spawn_ground_effect();
    void setup_instance(Vec *pos, DragonAttackParams *params, AreaAttackHistory *history);
    void apply_pillar_attack(
        Vec *pos,
        f32 radius); // pillar area attack at pos (boss8_dragon_pillar_attack_params); TObjBoss8Piller::run_task
    void apply_fireball_impact_damage(
        Vec *pos,
        u32 kind); // fireball impact attack at pos (boss8_dragon_fireball_impact_params); TBoss8DragonEffBullet::run_task
    void setup_breath_instance(Vec *pos, u32 kind, AreaAttackHistory *history);
    void emit_effect(const Vec *pos, const DragonAttackParams *params, AreaAttackHistory *history);
    void get_state_flags(const DragonAttackParams *params);
    void apply_ground_impact_attack();
    // As TBoss1Dragon::apply_foot_step_attack: the step attack at foot nodes 5/6 (side 0) or 3/4 (side 1).
    void apply_foot_step_attack(int side);
    void apply_foot_attack_pair_1();
    void apply_foot_attack_pair_0();
    void start_rumble(); // as TBoss1Dragon::start_rumble: pad rumble at the dragon
    void play_effect_sound(s32 sound_id);
    void spawn_trap(s32 id);
    void spawn_effect_if_in_band();
    s32 mask_flags(s32 input_flags, s32 mask);
    s32 check_can_attack();
    s32 select_target_in_front();
    s32 update_linked_position();
    void update_movement();
    void apply_6xA8_action(G_GolDragonBossActions_6xA8 *cmd);
    f32 calc_step_value();
    s32 check_damage_reaction();
    void pick_next_action();
    void setDestinationX(s32 x);
    void save_position();
    void send_6xA8_action();
    void send_action_packet(int action);
    void apply_ground_movement(Vec *step);
    void sweep_body_attack_spheres(f32 a, f32 b, f32 c);
    void set_destination_to_position();
    void restore_target_pos();
    void sync_target_pos();
    void release_grabbed_player();
    s32 is_primary_sequence();
    void reset_tail_hp();
    void reload_boss_stats();
    void set_air_turn_direction(s32 angle, s32 target_angle);
    void reset_action();
    void activate_attack();
    void set_active_flag();
    void set_action_state();
    void set_state();
    void reset_timer();
    void play_sound_if_in_band();
    void try_spawn_trap();
    void select_sequence(s32 secondary);
    void restart_primary_sequence();
    s32 is_near_target();
    void calc_forward_point(f32 *x, f32 *z);
    void update_position_history(); // as TBoss1Dragon::update_position_history
    void set_state_22();
    // Nonzero once the dragon has left GOL_DRAGON_MODE_APPEARANCE (update_appearance_state).
    s32 has_appeared();
    void check_death();
    void select_next_action();
    static void free_static();
    // Listed with free_static in TLobby's floor resource callbacks.
    static void load_resources();
    // Hands the dragon back from the debug player control (boss8_dragon_player_control).
    static void clear_player_control();
    static NJS_OBJECT *clone_node_tree(NJS_OBJECT *src, NJS_OBJECT *dst, NJS_CNK_MODEL *model);
    static void *create(EnemyPlacement *set_data);
    static void place_parts_in_ring(s32 n, s32 hp, s32 seed);
    static s32 find_target_enemy();
    static s32 is_any_part_alive();
    static void update_all_parts();
    static s32 has_enough_enemies();
    void set_mode_params(s8 mode);
    void sweep_head_fall_spheres_early();
    void render_nodes_flagged();
    void copy_vectors();
    static s32 eval_bezier_curve(CurvePathPoint *points, int count, int closed, Vec *out, f32 t);
    static void get_camera_offsets(Vec *target_offset, Vec *eye_offset);
    void render_body_model();
    void select_freeze_target();
    void sweep_death_body_attack();
    s32 is_closest_part();
    s32 push_apart_from_parts();
    s32 is_near_other_part();
    void draw_with_fade(Vec *pos, s32 view);
    void draw();

    // Per-action event handlers, run by dispatch_action (vtable slot 87).
    // Underground until no part is left; leaving it rings the dragon and its parts (place_parts_in_ring).
    void update_parts_burrow_state(s32 event);
    // As TBoss1Dragon::wait_for_players: stands until a player has been present 150 frames.
    void wait_for_players(s32 event);
    // As TBoss1Dragon::update_appearance_state: the opening demo (bossopgc motion, TBoss8DragonDemo).
    void update_appearance_state(s32 event);
    void update_wander_state(s32 event);
    void update_appear_walk_state(s32 event);
    void update_vanish_walk_state(s32 event);
    // GOL_DRAGON_MODE_UNDERGROUND_RUN, as TBoss1Dragon::handle_fall_state: underground run to the arena centre, then
    // GOL_DRAGON_MODE_LEAP.
    void handle_fall_state(s32 event);
    // As TBoss1Dragon::state_circle_flight: circles underground, then GOL_DRAGON_MODE_UNDERGROUND_RUN.
    void state_circle_flight(s32 event);
    void handle_walk_state(s32 event);
    // The update_controlled_* handlers run while a player steers the dragon (player_controlled).
    void update_controlled_burrow_state(s32 event);
    void update_controlled_flight_state(s32 event);
    void update_controlled_hover_state(s32 event);
    void update_controlled_walk_state(s32 event);
    void update_controlled_stand_state(s32 event);
    // After update_fade_state: the dead motion while the render fades go out, then the dragon is removed.
    void update_fade_out_state(s32 event);
    void update_fade_state(s32 event);
    void update_death_state(s32 event);
    void handle_leap_state(s32 event);
    void handle_spiral_state(s32 event);
    void update_burrow_outward_run(s32 event);
    // Both run update_burrow_inward_run: update_burrow_first_run for the first run, update_burrow_repeat_run for each
    // run after it.
    void update_burrow_repeat_run(s32 event);
    void update_burrow_first_run(s32 event);
    void update_burrow_inward_run(u32 event, s32 action);
    void update_dive_state(s32 event);
    void state_roar(s32 event);
    void update_stretch_state(s32 event);
    void update_head_down_attack_state(s32 event);
    void update_fall_state(s32 event);
    // Runs update_fall_state near the target while the render fades come back.
    void update_appear_fall_state(s32 event);
    // As TBoss1Dragon::update_spinning_projectile_attack (tukomi, then tobidasi).
    void update_spinning_projectile_attack(s32 event);
    void update_air_fire_state(s32 event);
    void state_turn_and_charge(s32 event);
    void update_lift_state(s32 event);
    // Runs update_lift_state while the render fades go out.
    void update_vanish_lift_state(s32 event);
    void handle_tail_attack_state(s32 event);
    void state_breath_attack(s32 event);
    void update_walking_state(s32 event);
    // A controller sends it to GOL_DRAGON_MODE_BREATH_ATTACK, GOL_DRAGON_MODE_LIFT or GOL_DRAGON_MODE_CONTROLLED_WALK.
    void update_stand_state(s32 event);
    // No motion of its own; the next choice picks the next action (GOL_DRAGON_MODE_CONTROLLED_STAND when controlled).
    void update_idle_state(s32 event);
    static CurvePathPoint dive_height_curve[3];
    static s32 part_stat_param_ids[5];
    static const DragonAttackParams breath_params;
};

#include <stddef.h>
LAYOUT_ASSERT(TBoss8DragonFadeStride, sizeof(RenderFadeState) == 0x1C);
LAYOUT_ASSERT(TBoss8DragonFadeOffset, offsetof(TBoss8Dragon, renderFadeStates) == 0x6DC);
LAYOUT_ASSERT(TBoss8DragonSize, sizeof(TBoss8Dragon) == 0x8A4);
LAYOUT_ASSERT(TBoss8DragonSubTasksOffset, offsetof(TBoss8Dragon, sub_tasks) == 0x3C4);
LAYOUT_ASSERT(TBoss8DragonAfterFadeOffset, offsetof(TBoss8Dragon, player_controlled) == 0x74C);

// The camera's xz position and its normalized xz direction to the camera target, which the visibility test
// TBoss8Dragon::is_hiding_camera_target sets before it tests the model's points.
extern Vec boss8_dragon_reference_pos_vec;
extern Vec dragon_forward_reference_vec;
// What TBoss8Dragon::capture_node_points turns into view space: the origin of each listed node, and
// three points on the breath node (into breath_node_points).
extern Vec boss8_dragon_node_origin;
extern Vec boss8_dragon_breath_local_points[3];

// A tuning record of dispatch_shared_handler_a (ids 0x11-0x13 for the Gol Dragon): six floats,
// then six words, each read per id.
struct Boss8DragonParams {
    f32 values[6];
    s32 ints[6];
};

// Nonzero while a debug controller steers the dragon (TBoss8Dragon::select_freeze_target).
extern s32 boss8_dragon_player_control;

void handle_6xA8_gol_dragon_boss_actions(G_GolDragonBossActions_6xA8 *packet);

// The parts are numbered from boss8_dragon_leader_part's set entry; part 0 is the leader.
TBoss8Dragon *get_boss8_dragon_part(s32 index);
u16 get_boss8_dragon_part_entity_id(s32 index);
// How many live monitor slots stay on: fewer while more parts are alive, -1 in split screen.
s32 get_boss8_live_monitor_count();

#endif
