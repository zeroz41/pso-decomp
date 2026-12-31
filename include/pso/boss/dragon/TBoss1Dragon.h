#ifndef PSO_BOSS_DRAGON_TBOSS1DRAGON_H
#define PSO_BOSS_DRAGON_TBOSS1DRAGON_H

#include "types.h"
struct game_subcommand;
struct G_DragonBossActions_6x10_6x11;
struct G_DragonBossActions_6x12;

struct NJS_TEXLIST;
#include "pso/render/TCloseUpAlpha.h"
#include "pso/system/MotionCurves.h"
#include "pso/enemy/dd/TObjEneDD_ST.h"
#include "pso/system/SubtractiveRng.h"

class TBoss1DragonEffTail;
class TParticleCtrl;
class AreaAttackHistory;
class TObject;
class TBoss1DragonColli;
class TBoss1Dragon_FreezeDamage;
class TObjBoss1MokoHill_SoloM;
class TObjAction;
struct TObjPlayer;
struct ControllerInputContext;

struct NJS_OBJECT;
struct Boss1DragonParams;

// The steps below are the values stateStep takes inside one mode handler (ENTER sets the first one; the appearance
// picks MOTION or MOTION_V2). The other handlers use stateStep as a frame counter.

struct TBoss1Dragon : public TObjEneDD_ST {
    // The mode numbers, named after their handlers in dispatch_action.
    enum mode_id {
        MODE_IDLE = 0,
        MODE_STAND = 1,
        MODE_WALKING = 2,
        MODE_BREATH_ATTACK = 3,
        MODE_TAIL_ATTACK = 4,
        MODE_LIFT = 5,
        MODE_FLIGHT = 6,
        MODE_AIR_FIRE = 7,
        MODE_FALL = 8,
        MODE_HEAD_DOWN_ATTACK = 9,
        MODE_FALL_TO_HEAD_DOWN_ATTACK = 10,
        MODE_FALL_TO_STRETCH = 11,
        MODE_FALL_TO_DEATH = 12,
        MODE_STRETCH = 13,
        MODE_ROAR = 14,
        MODE_DIVE = 15,
        MODE_BURROW_FIRST_INWARD_RUN = 16,
        MODE_BURROW_REPEAT_INWARD_RUN = 17,
        MODE_BURROW_OUTWARD_RUN = 18,
        MODE_EMERGENCE = 19,
        MODE_DEATH = 21,
        MODE_FADE = 22,
        MODE_CONTROLLED_STAND = 23,
        MODE_CONTROLLED_WALK = 24,
        MODE_CONTROLLED_HOVER = 25,
        MODE_CONTROLLED_FLIGHT = 26,
        MODE_CONTROLLED_BURROW = 27,
        MODE_CONTROLLED_BURROW_RUN = 28,
        MODE_APPEARANCE = 29,
        MODE_WAIT_FOR_PLAYERS = 30,
        MODE_WANDER = 31,
        MODE_SPINNING_PROJECTILE_ATTACK = 34,
        MODE_SPIRAL = 35,
        MODE_CIRCLE_FLIGHT = 36,
        MODE_UNDERGROUND_RUN = 37,
    };

    // Indices into boss1_dragon_motion_actions (requested_action), named after the motion file each one plays
    // (boss1_dragon_motion_names).
    enum motion_id {
        MOTION_STAND = 0,
        MOTION_WALK = 1,
        MOTION_NOBI = 2,
        MOTION_FIRE = 3,
        MOTION_FRIN = 4,
        MOTION_FRLOOP = 5,
        MOTION_FROUT = 6,
        MOTION_TATK = 7,
        MOTION_NKDOWN = 8, // nkdown, then DOWN
        MOTION_DOWN = 9,
        MOTION_NKUP = 10,
        MOTION_DAMS = 11,
        MOTION_DAML = 12,
        MOTION_WNGOPN = 13,
        MOTION_WNGCLOSE = 14,
        MOTION_LIFT = 15,
        MOTION_FLY = 16,
        MOTION_LAND = 17,    // land, then WNGCLOSE
        MOTION_FLYSHOT = 18, // flyshot, then FLY
        MOTION_DEAD = 19,
        MOTION_WING = 20,
        MOTION_WGWALK = 21,
        MOTION_TUKOMI = 22,
        MOTION_KIRI = 23,
        MOTION_TOBIDASI = 24, // tobidasi, then FLY
        MOTION_BOSSOP = 25,
        MOTION_DAMS_TO_NKDOWN = 26, // dams, then NKDOWN
        MOTION_COUNT = 27,
    };

    // Entries of the action sequence tables that are not modes (next_sequence_action).
    enum sequence_marker_id {
        SEQUENCE_RESTART_PRIMARY = 32,   // back to PRIMARY_SEQUENCE_START
        SEQUENCE_RESTART_SECONDARY = 33, // back to SECONDARY_SEQUENCE_START
    };

    // Where the two action sequences start in sequenceCursor (is_primary_sequence, is_secondary_sequence).
    enum sequence_start_id {
        PRIMARY_SEQUENCE_START = 0,
        SECONDARY_SEQUENCE_START = 50,
    };

    // Where the dragon is (phase; set_phase_ground, set_phase_air, set_phase_underground). The ground modes set GROUND,
    // the flying ones AIR, the burrowing ones UNDERGROUND; from AIR it has to fall before a ground reaction.
    enum phase_id {
        PHASE_GROUND = 0,
        PHASE_AIR = 1,
        PHASE_UNDERGROUND = 2,
    };

    // update_breath_attack_state
    enum breath_attack_step_id {
        BREATH_ATTACK_STEP_CHARGE = 0,  // turns to the target while FRIN plays
        BREATH_ATTACK_STEP_FIRE = 1,    // FRLOOP: breathes for 120 frames
        BREATH_ATTACK_STEP_RECOVER = 2, // FROUT plays
        BREATH_ATTACK_STEP_DONE = 3,
    };

    // update_lift_state. This handler keeps its step in impactAge; stateStep counts its frames.
    enum lift_step_id {
        LIFT_STEP_MOTION = 0, // LIFT plays up to frame 40
        LIFT_STEP_RISE = 1,   // climbs to the flight height
    };

    // update_flight_state
    enum flight_step_id {
        FLIGHT_STEP_TURN = 0, // turns to the destination
        FLIGHT_STEP_MOVE = 1, // flies to the destination
        FLIGHT_STEP_DONE = 2,
    };

    // update_air_fire_state
    enum air_fire_step_id {
        AIR_FIRE_STEP_AIM = 0,     // picks the target and falls through to TURN
        AIR_FIRE_STEP_TURN = 1,    // turns to the target
        AIR_FIRE_STEP_FIRE = 2,    // FLYSHOT: three bullets at frame 47
        AIR_FIRE_STEP_RECOVER = 3, // 10 frames, then AIM again or DONE after the second volley
        AIR_FIRE_STEP_DONE = 4,
    };

    // update_spinning_projectile_attack
    enum spinning_projectile_attack_step_id {
        SPINNING_PROJECTILE_ATTACK_STEP_WIND_UP = 0,   // TUKOMI up to frame 18
        SPINNING_PROJECTILE_ATTACK_STEP_PITCH = 1,     // the rest of TUKOMI: pitches nose down
        SPINNING_PROJECTILE_ATTACK_STEP_LEAP = 2,      // TOBIDASI up to frame 22
        SPINNING_PROJECTILE_ATTACK_STEP_FIRE = 3,      // spins up and fires 40 bullets
        SPINNING_PROJECTILE_ATTACK_STEP_SPIN_DOWN = 4, // slows the spin until level
        SPINNING_PROJECTILE_ATTACK_STEP_TURN = 5,      // turns to the arena centre
        SPINNING_PROJECTILE_ATTACK_STEP_DONE = 6,
    };

    // handleFallState
    enum fall_step_id {
        FALL_STEP_DESCEND = 0, // LAND plays to frame 44, falling from frame 18
        FALL_STEP_DROP = 1,    // motion held, falls to the ground
        FALL_STEP_LAND = 2,    // on the ground: landing attack on the fourth frame, LAND plays out
    };

    // update_head_down_attack_state. This handler keeps its step in impactAge; stateStep counts the frames of DOWN.
    enum head_down_attack_step_id {
        HEAD_DOWN_ATTACK_STEP_FALL = 0, // NKDOWN plays: the head comes down
        HEAD_DOWN_ATTACK_STEP_DOWN = 1, // lies down for up to 450 frames
        HEAD_DOWN_ATTACK_STEP_RISE = 2, // NKUP plays
    };

    // update_dive_state
    enum dive_step_id {
        DIVE_STEP_TURN = 0,    // turns to the destination
        DIVE_STEP_WIND_UP = 1, // TUKOMI up to frame 18
        DIVE_STEP_DIVE = 2,    // arcs down spinning until the head is under the ground
        DIVE_STEP_SINK = 3,    // sinks into the ground, throwing rocks
        DIVE_STEP_DONE = 4,
    };

    // update_burrow_inward_run
    enum burrow_inward_run_step_id {
        BURROW_INWARD_RUN_STEP_WAIT = 0, // 60 frames
        BURROW_INWARD_RUN_STEP_MOVE = 1, // runs towards the arena centre
    };

    // handle_spiral_state
    enum spiral_step_id {
        SPIRAL_STEP_WAIT = 0, // 60 frames
        SPIRAL_STEP_MOVE = 1, // spirals in to the arena centre
        SPIRAL_STEP_DONE = 2,
    };

    // update_emergence_state
    enum emergence_step_id {
        EMERGENCE_STEP_WAIT = 0,  // 100 frames underground
        EMERGENCE_STEP_RISE = 1,  // rises to the ground and breaks through
        EMERGENCE_STEP_LEAP = 2,  // climbs to height 110, slowing
        EMERGENCE_STEP_ARC = 3,   // TOBIDASI plays: over the top and down to height 220
        EMERGENCE_STEP_BRAKE = 4, // slows the fall to a stop
        EMERGENCE_STEP_HOVER = 5, // 50 frames
        EMERGENCE_STEP_DONE = 6,
    };

    // update_death_state
    enum death_step_id {
        DEATH_STEP_MOTION = 0, // DEAD plays
        DEATH_STEP_REST = 1,   // lies still; after 50 frames the windows and cameras come back
    };

    // update_appearance_state
    enum appearance_step_id {
        APPEARANCE_STEP_UNUSED = 0,            // does nothing
        APPEARANCE_STEP_MOTION = 1,            // BOSSOP plays
        APPEARANCE_STEP_MOTION_V2 = 2,         // BOSSOP plays with the isV2Mode sound and effect cues
        APPEARANCE_STEP_MOTION_ALT_UNUSED = 3, // as MOTION_V2 with other cue frames
        APPEARANCE_STEP_DONE = 4,
    };

    // flags (the other bits stay raw).
    enum flag_id {
        FLAG_ALREADY_BEATEN = 0x40, // set from the stored object state: run_task removes the boss
    };

    TBoss1Dragon(TObject *parent, EnemyPlacement *set_data);
    virtual ~TBoss1Dragon();
    static void load_resources();
    void request_state_change(u32 state);
    virtual void dispatch_action(u32 state, s32 reason);
    virtual void run_task();
    virtual void update_body_colliders();
    virtual void render();
    virtual void render_shadows();
    virtual int run_demo_task();
    virtual void render_low_detail();
    void run_death_reaction();
    void run_hit_reaction();
    void run_miss_reaction();
    void clear_harmful_statuses();
    void apply_shock_status();
    void apply_movement_ailment(CollisionBody *);
    void apply_confusion_status();
    void apply_slow_status();
    void apply_paralysis();
    void apply_poison_status();
    void refresh_target();
    static s32 isV2Mode();
    static NJS_OBJECT *cloneModelHierarchy(NJS_OBJECT *source, NJS_OBJECT *output, void *model);
    static s32 countModelNodes(NJS_OBJECT *source);
    void updateFacingPosition();
    void handleFallState(u32 reason);
    void apply_foot_attack_pair_1();
    void apply_foot_attack_pair_0();
    void saveCurrentDestination();
    void setDestinationX(int x);
    void saveTargetDestination();
    void restorePosition();
    void copySavedX(int *x);
    void restoreTargetPosition();
    void beginHeightTransition();
    void set_phase_underground();
    void set_phase_air();
    void set_phase_ground();
    void update_damage_threshold();
    void update_spinning_projectile_attack(u32 reason);
    s32 is_secondary_sequence();
    s32 is_primary_sequence();
    void select_sequence(int secondary);
    void restart_primary_sequence();
    static void clearControlOverride();
    static void setControlOverride(u16 controlId);
    static void enable_pad_control();
    u32 flags; // flag_id
    TObject sub_tasks;
    boss_run_mode run_mode; // from is_local_floor_leader
    phase_id phase;
    // dragon_capture_node_points writes them in render; breath_origin/direction come from them
    Vec breath_node_points[3];
    Vec breath_origin;    // the TBoss1DragonEffBreath and the fire bullets start here
    Vec breath_direction; // breath_node_points[1] - [0], the breath's direction
    Vec breath_effect_position;
    Vec node_positions[34];
    Vec target_vector;   // calc_target_vector: target - breath_origin in xz, normalized
    f32 target_distance; // its length before normalizing
    f32 height;
    f32 heightOffset;
    f32 defaultHeightOffset;
    f32 pad_5e4;
    Vec last_flight_direction; // destination_direction when the flight state is left
    AccelerationCurve curve0;  // as TBoss8Dragon::curve0
    AccelerationCurve curve1;
    Vec sound_origin; // as TBoss8Dragon::sound_origin
    Vec last_body_center;
    u32 camera_eye_raised; // calc_follow_camera_offsets raises and pulls back the follow camera eye while it is 1
    s32 airTurnVelocity;
    s32 airTurnDirection;
    s32 airTurnStartAngle;
    f32 airTurnAcceleration;
    f32 airTurnFinalAcceleration;
    f32 airTurnInitialVelocity;
    f32 airTurnFinalVelocity;
    f32 airTurnMidpointAngle;
    f32 airTurnTime;
    s32 sequenceCursor;
    s16 hpThreshold;
    s16 finalHpThreshold;
    TBoss1DragonEffTail *tail;
    AreaAttackHistory *attack_history;
    TBoss1DragonColli *collider;
    f32 destinationX;
    f32 destinationZ;
    f32 savedX;
    f32 savedZ;
    s32 sector_count;
    s32 crater_count; // craters spawn_impact_crater has placed (at most 12)
    f32 sector_radii[12];
    TObjBoss1MokoHill_SoloM *moko_hill;       // the mound that follows the Dragon underground
    s32 burrow_run_count;                     // burrow runs so far; calc_burrow_speed grows with it
    s32 run_mode_locked;                      // while set, run_task stops refreshing run_mode
    ControllerInputContext *controller_input; // controller_input_state.controllers[2], [0] once init_control_mode runs
    TCloseUpAlpha viewFade[4];
    s32 pad_758;
    s32 pad_75c;
    s32 player_controlled; // init_control_mode: a player (target_client_id) steers the Dragon
    u16 target_client_id;
    u8 pad_766[0x2];
    s32 controlTimer;
    s32 facingAngle;
    s32 attack_kind; // the fire attacks' DragonAttackParams kind: ATTACK_KIND_FIRE, ATTACK_KIND_ICE_NO_FREEZE in V2
    TBoss1Dragon_FreezeDamage *attack_collider; // the V2 attacks place this sphere instead of TObjEneDD's effects
    const s32 *particle_ids; // boss1_dragon_normal_action_table or, in Ultimate, boss1_dragon_normal_particle_table
    SubtractiveRng randomState;
    s32 stateStep;
    s32 impactAge;
    s32 action_frames; // frames into the current action step (twin TBoss8Dragon::action_frames)
    s32 demo_flag;     // the flag TBoss1DragonDemo clears when the opening demo ends
    s32 action_angle;  // the heading the current action turns to
    s32 action_spin;   // the spinning attack's heading; the dive's roll speed
    f32 fallVelocity;
    f32 rootHeight;
    f32 action_speed;      // the dive's ground speed, the spiral's radius, the emergence's rise
    f32 vertical_speed;    // the dive's heightOffset speed
    f32 root_height_speed; // the dive's rootHeight speed
    Vec action_point;      // the current action's point or step
    f32 pad_89c;
    f32 pad_8a0;
    f32 pad_8a4;
    s32 ground_impact_done;             // the dive has made its crater and ground impact
    TParticleCtrl *breath_particles[3]; // breath and fire particles kept at breath_effect_position / breath_origin
    s32 run_mode_changed;               // run_mode became OWNER; the burrow states then move to the next action
    void wait_for_players(s32 reason);
    void update_appearance_state(u32 reason);
    void update_wander_state(s32 reason);
    void handle_fall_state(u32 reason);
    void state_circle_flight(u32 reason);
    void handle_state(u32 reason);
    void update_fade_state(u32 reason);
    void update_burrow_outward_run(u32 reason);
    void update_roar_state(u32 reason);
    void update_stretch_state(u32 reason);
    void update_head_down_attack_state(u32 reason);
    void update_flight_state(u32 reason);
    void update_lift_state(u32 reason);
    void update_tail_attack_state(u32 reason);
    void update_breath_attack_state(u32 reason);
    void update_walking_state(u32 reason);
    s32 check_can_attack();
    void hold_captured_player();
    u16 find_player_on_floor();
    void update_switch_attack();
    void apply_ground_impact_attack();
    void apply_head_fall_attack();
    void spawn_impact_crater(Vec *pos);
    s32 check_phase_advance();
    s32 check_final_phase();
    void set_params(G_DragonBossActions_6x10_6x11 *packet);
    void copy_params(G_DragonBossActions_6x10_6x11 *packet);
    void reload_impact_stats();
    void reload_stats_for_phase(Boss1DragonParams *);
    void reset_tail_hp();
    void reload_difficulty_stats();
    f32 get_crater_attack_power(); // 0.666 of the first parameter block's power at +4 (TObjBoss1Crater's hits)
    s32 advance_air_turn();
    void init_air_turn(s32 targetAngle);
    void set_air_turn_direction(s32 angle, s32 target_angle);
    void play_flap_sound();
    s32 select_air_fire_target(Vec *out);
    f32 sample_root_height();
    void calc_forward_point(f32 *x, f32 *z);
    s32 update_long_range_target_acquisition();
    void update_position_history();
    void check_death();
    void choose_next_action();
    static void free_resources();
    static TObjEnemy *create(EnemyPlacement *set_data);
    static TBoss1Dragon *get_instance();
    static void select_fireball_particle_table();
    void draw();
    void update_burrow_inward_run(u32 reason, s32 state);
    void release_held_player();
    void init_control_mode();
    void apply_fireball_impact_damage(Vec *position);
    void deliver_breath_attack(Vec *position, AreaAttackHistory *attack_history);
    void sweep_death_body_attack();
    void apply_foot_step_attack(int side);
    void next_sequence_action();
    void receive_state_request(G_DragonBossActions_6x12 *packet);
    void update_air_fire_state(u32 reason);
    void remap_sequence_after_recovery();
    void update_emergence_state(u32 reason);
    void update_death_state(u32 reason);
    void update_dive_state(u32 reason);
    s32 filter_input_flags(s32 input_flags, s32 mask);
    void start_rumble(); // pad rumble at the Dragon (start_pad_rumble_at)
    f32 calc_burrow_speed();
    void calc_target_vector();
    s32 check_parts_visible(TObjColli *parts);
    s32 is_sphere_visible(Vec *center, f32 radius);
    s32 check_attack_ready();
    void sweep_head_fall_spheres_late();
    void sweep_head_fall_spheres_early();
    void sweep_body_attack_spheres(f32 a, f32 b, f32 c);
    void apply_landing_attack();
    void send_state_sync();
    void play_persistent_sound_at_origin(s32 id);
    void play_se_at_origin(s32 id);
    s32 select_forward_target();
    s32 choose_burrow_ring_destination(Vec *out);
    s32 is_destination_ahead();
    void prepare_flight_destination(Vec *dest);
    void calc_follow_camera_offsets(Vec *target_offset, Vec *eye_offset);
    void play_sound_if_in_band();
    void handle_walk_state(u32 reason);
    void update_controlled_flight_state(u32 reason);
    void update_controlled_hover_state(u32 reason);
    void update_controlled_walk_state(u32 reason);
    void update_controlled_stand_state(u32 reason);
    void handle_spiral_state(u32 reason);
    void update_stand_state(u32 reason);
    void update_idle_state(u32 reason);
    f32 clamp_step_in_radius(f32 dir_x, f32 dir_z, f32 step);
    void update_flap_effect();
    void apply_trail_attack();
    void setup_v2_instance(const Vec *position, DragonAttackParams *params, AreaAttackHistory *history);
    void emit_v2_effect_at_position(const DragonAttackParams *params);
    void emit_v2_enemy_effect(const Vec *position, const DragonAttackParams *params, AreaAttackHistory *history);
    void set_burrow_height();
    void set_flight_height();
    static const char *name;
    static const DragonAttackParams foot_step_attack_params;
    static const f32 gravity_accel;
};

void get_dragon_follow_camera_offsets(Vec *target_offset, Vec *eye_offset);
// The movement ailment (kind 0) the Dragon's hit boxes, tail and craters give a target not in state 2.
void apply_dragon_hit_ailment(TObjAction *target);

void handle_6x10_dragon_boss_actions(game_subcommand *subcommand);
void handle_6x11_dragon_boss_actions(game_subcommand *subcommand);
void handle_6x12_dragon_boss_actions(game_subcommand *subcommand);

#include <stddef.h>
#define DRAGON_OFFSET(member, offset) LAYOUT_ASSERT(DragonOffset_##member, offsetof(TBoss1Dragon, member) == offset)
DRAGON_OFFSET(target_id, 0x38C);
DRAGON_OFFSET(breath_origin, 0x40C);
DRAGON_OFFSET(breath_effect_position, 0x424);
DRAGON_OFFSET(demo_flag, 0x870);
DRAGON_OFFSET(breath_particles, 0x8AC);
DRAGON_OFFSET(action_speed, 0x884);
DRAGON_OFFSET(wall_reach, 0x37C);
DRAGON_OFFSET(run_mode, 0x3E0);
DRAGON_OFFSET(sound_origin, 0x63C);
DRAGON_OFFSET(attack_collider, 0x774);
DRAGON_OFFSET(destination_direction, 0x3A0);
DRAGON_OFFSET(ground_impact_done, 0x8A8);
DRAGON_OFFSET(run_mode_changed, 0x8B8);
DRAGON_OFFSET(camera_eye_raised, 0x654);
DRAGON_OFFSET(attack_history, 0x688);
DRAGON_OFFSET(sector_count, 0x6A0);
DRAGON_OFFSET(sector_radii, 0x6A8);
DRAGON_OFFSET(moko_hill, 0x6D8);
DRAGON_OFFSET(controller_input, 0x6E4);
DRAGON_OFFSET(player_controlled, 0x760);
DRAGON_OFFSET(target_client_id, 0x764);
DRAGON_OFFSET(randomState, 0x77C);
DRAGON_OFFSET(action_frames, 0x86C);
DRAGON_OFFSET(action_angle, 0x874);
DRAGON_OFFSET(action_spin, 0x878);
DRAGON_OFFSET(airTurnVelocity, 0x658);
DRAGON_OFFSET(airTurnTime, 0x678);
DRAGON_OFFSET(controlTimer, 0x768);
DRAGON_OFFSET(particle_ids, 0x778);
DRAGON_OFFSET(stateStep, 0x864);
DRAGON_OFFSET(impactAge, 0x868);
DRAGON_OFFSET(fallVelocity, 0x87C);
DRAGON_OFFSET(rootHeight, 0x880);
DRAGON_OFFSET(destination, 0x394);
DRAGON_OFFSET(flags, 0x3C0);
DRAGON_OFFSET(phase, 0x3E4);
DRAGON_OFFSET(height, 0x5D8);
DRAGON_OFFSET(sequenceCursor, 0x67C);
DRAGON_OFFSET(hpThreshold, 0x680);
DRAGON_OFFSET(destinationX, 0x690);
DRAGON_OFFSET(savedX, 0x698);
DRAGON_OFFSET(facingAngle, 0x76C);
LAYOUT_ASSERT(DragonSize, sizeof(TBoss1Dragon) == 0x8BC);
#undef DRAGON_OFFSET

struct DragonCaptureVectors {
    Vec vectors[3];
};

// The Dragon's block from get_battle_movement_params (boss1_dragon_movement_param_ids): the powers and the
// landing radius its attacks put in their DragonAttackParams copies, the V2 speeds, and the body parts' defenses.
struct Boss1DragonParams {
    f32 breath_attack_power;   // deliver_breath_attack
    f32 fireball_impact_power; // apply_fireball_impact_damage; 0.666 of it for the craters
    f32 trail_attack_power;    // the burrow trail hit while the mound trail is damaging (apply_trail_attack)
    f32 landing_attack_radius; // apply_landing_attack: the hit body radius
    f32 walk_speed_scale;      // V2 walking speed scale (V1 uses 0.8)
    f32 flight_speed;          // V2 flight speed (V1 2.0); 256 times it is the turn speed
    s32 defense[3];            // update_body_colliders: [0] body 5, [1] bodies 1 and 2, [2] bodies 0, 3, 4, 6
};

struct DragonModelState {
    s32 state[2];
    f32 params[4];
};

// The shoulder button that switches the action palette (and pages and modes in menus): BUTTON_L when the
// player's button config option is set, else BUTTON_R.
s32 get_palette_button(s32 client_id);

#endif
