#ifndef PSO_BOSS_GALGRYPHON_TBOSS5GRYPHON_H
#define PSO_BOSS_GALGRYPHON_TBOSS5GRYPHON_H

#include "types.h"
#include "pso/enemy/dd/TObjEneDD_ST.h"
#include "pso/render/RenderFadeState.h"
#include "pso/boss/galgryphon/Boss5GryphonMotionEntry.h"
#include "pso/system/SubtractiveRng.h"
#include <stddef.h>

struct NJS_OBJECT;
struct NJS_TEXLIST;
struct NJS_MOTION;

class AreaAttackHistory;
class TParticleCtrl;
class TBoss5GryphonColli;
class TBoss5GryphonLightningHorn;
struct Boss5GryphonActionStep;
struct G_GalGryphonBossActions_6x9F;
struct G_GalGryphonBossActions_6xA0;

// The steps of the state handlers that run a step machine, one enum per handler, named after the handler's mode.
// Each handler starts at its first step on ENEMY_STATE_ENTER.

// update_ground_takeoff.
enum TBoss5Gryphon_ground_takeoff_step {
    GAL_GRYPHON_GROUND_TAKEOFF_STEP_WIND_UP = 0,   // the takeoff motion up to frame 25, then it leaves the ground
    GAL_GRYPHON_GROUND_TAKEOFF_STEP_RISE = 1,      // rises faster each frame, to frame 27
    GAL_GRYPHON_GROUND_TAKEOFF_STEP_LEVEL_OFF = 2, // slows into the flight height, to frame 30
    GAL_GRYPHON_GROUND_TAKEOFF_STEP_RECOVER = 3,   // the motion ends
};

// update_shockwave_attack.
enum TBoss5Gryphon_shockwave_attack_step {
    GAL_GRYPHON_SHOCKWAVE_ATTACK_STEP_START = 0,   // falls through to the charge
    GAL_GRYPHON_SHOCKWAVE_ATTACK_STEP_CHARGE = 1,  // the charge particle runs, then the shock wave is created
    GAL_GRYPHON_SHOCKWAVE_ATTACK_STEP_RECOVER = 2, // the motion ends
};

// update_landing_attack.
enum TBoss5Gryphon_landing_attack_step {
    GAL_GRYPHON_LANDING_ATTACK_STEP_HOVER = 0,   // at the flight height up to frame 1
    GAL_GRYPHON_LANDING_ATTACK_STEP_SINK = 1,    // drops to the ground by frame 23, then the landing impact
    GAL_GRYPHON_LANDING_ATTACK_STEP_RECOVER = 2, // the motion ends
};

// update_death_state.
enum TBoss5Gryphon_death_step {
    GAL_GRYPHON_DEATH_STEP_MOTION = 0, // until the death motion holds its last frame
    GAL_GRYPHON_DEATH_STEP_WAIT = 1,   // 50 frames
};

// update_demo_state.
enum TBoss5Gryphon_demo_step {
    GAL_GRYPHON_DEMO_STEP_MOTION = 0, // the opening motion with its effect, sound and rumble cues
    GAL_GRYPHON_DEMO_STEP_DONE = 1,   // flies at the demo position until the first action script starts
};

// update_glide_in.
enum TBoss5Gryphon_glide_in_step {
    GAL_GRYPHON_GLIDE_IN_STEP_RISE = 0,        // rises above the flight height, to frame 18
    GAL_GRYPHON_GLIDE_IN_STEP_SINK = 1,        // 30 frames down to the low flight height
    GAL_GRYPHON_GLIDE_IN_STEP_WAIT_MOTION = 2, // until the kaku loop motion plays
};

// update_bezier_descent.
enum TBoss5Gryphon_bezier_descent_step {
    GAL_GRYPHON_BEZIER_DESCENT_STEP_SINK = 0,    // down the landing curve to the ground by frame 20, then the impact
    GAL_GRYPHON_BEZIER_DESCENT_STEP_RECOVER = 1, // the motion ends
};

// update_dive_motion.
enum TBoss5Gryphon_dive_step {
    GAL_GRYPHON_DIVE_STEP_CLIMB = 0,     // 39 frames up from the low flight height; the kakuout motion from frame 17
    GAL_GRYPHON_DIVE_STEP_LEVEL_OFF = 1, // eases back down to the flight height until the motion ends
};

// update_spiral_in.
enum TBoss5Gryphon_spiral_in_step {
    GAL_GRYPHON_SPIRAL_IN_STEP_RISE = 0,        // rises above the flight height, to frame 9
    GAL_GRYPHON_SPIRAL_IN_STEP_SINK = 1,        // 20 frames down to the low flight height
    GAL_GRYPHON_SPIRAL_IN_STEP_WAIT_MOTION = 2, // until the kiri loop motion plays
};

// handle_descend_state.
enum TBoss5Gryphon_descend_step {
    GAL_GRYPHON_DESCEND_STEP_SINK = 0,    // down the descend curve to the ground by frame 17, then the impact
    GAL_GRYPHON_DESCEND_STEP_RECOVER = 1, // the motion ends
};

// handle_takeoff_state.
enum TBoss5Gryphon_takeoff_step {
    GAL_GRYPHON_TAKEOFF_STEP_CLIMB = 0,     // 39 frames up from the low flight height; the kiriout motion from frame 11
    GAL_GRYPHON_TAKEOFF_STEP_LEVEL_OFF = 1, // eases back down to the flight height until the motion ends
};

// update_offscreen_climb.
enum TBoss5Gryphon_offscreen_climb_step {
    GAL_GRYPHON_OFFSCREEN_CLIMB_STEP_RISE = 0,  // rises faster each frame, to frame 5
    GAL_GRYPHON_OFFSCREEN_CLIMB_STEP_CLIMB = 1, // 40 frames straight up, then it is offscreen
};

// update_offscreen_dive.
enum TBoss5Gryphon_offscreen_dive_step {
    GAL_GRYPHON_OFFSCREEN_DIVE_STEP_LIGHTNING = 0, // falls nose down and spinning; wing lightning every 5 frames
    GAL_GRYPHON_OFFSCREEN_DIVE_STEP_PULL_UP = 1,   // the kiriland motion to frame 7: the pitch and roll go back to 0
    GAL_GRYPHON_OFFSCREEN_DIVE_STEP_SINK = 2,      // falls on to the ground by frame 17, then the landing impact
    GAL_GRYPHON_OFFSCREEN_DIVE_STEP_DONE = 3,      // on the ground until the motion entry's frames run out
};

// Per-state work area at 0x6DC (TBoss5Gryphon::work / dive / lightning share it).
struct Boss5GryphonStepWork {
    s32 step;         // the handler's step (its TBoss5Gryphon_*_step enum); wait_for_players counts frames in it
    s32 timer;        // frames in the step
    s32 substep;      // update_demo_state's frame-cue switch
    s32 demo_flag;    // update_demo_state hands its address to the TBoss5GryphonDemo
    s32 target_angle; // move_to_motion_destination's heading
    u32 pad_14;
    f32 fall_speed;
    f32 pad_1C[10];
};

struct Boss5GryphonDiveWork {
    TBoss5Gryphon_offscreen_dive_step step;
    s32 frame_limit; // frames left in the motion entry when the LIGHTNING step ends
    u32 pad_8;
    s32 frame; // frames in the LIGHTNING step
    u32 pad_10[2];
    f32 fall_speed; // position.y drops by it each frame
};

struct Boss5GryphonTakeoffWork {
    u32 pad_0;
    TBoss5Gryphon_ground_takeoff_step step; // update_ground_takeoff's step switch
};

struct Boss5GryphonLightningWork {
    TBoss5GryphonLightningHorn *horns[2]; // left, right: spawn_ground_lightning's two horns
    s32 frame;
};

// TBoss5Gryphon::flight_mode, named after its setters (enter_ground_mode, enter_flight_mode, ...).
enum TBoss5Gryphon_flight_mode {
    GAL_GRYPHON_FLIGHT_MODE_GROUND = 0,
    GAL_GRYPHON_FLIGHT_MODE_FLIGHT = 1,
    GAL_GRYPHON_FLIGHT_MODE_LOW_FLIGHT = 2,
    GAL_GRYPHON_FLIGHT_MODE_OFFSCREEN = 3,
    GAL_GRYPHON_FLIGHT_MODE_COUNT = 4,
};

// The rows of boss5_gryphon_action_table (TObjMotion::requested_action), named after the motion file each one
// plays. A row with a tag in its TObjMotionAction::flags carries its own index there; the handlers compare
// action_flags with it.
enum TBoss5Gryphon_motion {
    GAL_GRYPHON_MOTION_STAND = 0,
    GAL_GRYPHON_MOTION_WALK = 1,
    GAL_GRYPHON_MOTION_HOE = 2,
    GAL_GRYPHON_MOTION_TAKEOFF = 3,
    GAL_GRYPHON_MOTION_FLY = 4,
    GAL_GRYPHON_MOTION_LAND = 5,
    GAL_GRYPHON_MOTION_KAKUIN = 6,
    GAL_GRYPHON_MOTION_KAKU = 7,
    GAL_GRYPHON_MOTION_KAKUOUT = 8,
    GAL_GRYPHON_MOTION_KAKULAND = 9,
    GAL_GRYPHON_MOTION_RUNIN = 10,
    GAL_GRYPHON_MOTION_RUN = 11,
    GAL_GRYPHON_MOTION_RUNOUT = 12,
    GAL_GRYPHON_MOTION_HUSEIN = 13,
    GAL_GRYPHON_MOTION_HUSE = 14,
    GAL_GRYPHON_MOTION_HUSEOUT = 15,
    GAL_GRYPHON_MOTION_TUNOIN = 16,
    GAL_GRYPHON_MOTION_TUNO = 17,
    GAL_GRYPHON_MOTION_TUNOUT = 18,
    GAL_GRYPHON_MOTION_KIRIN = 19,
    GAL_GRYPHON_MOTION_KIRI = 20,
    GAL_GRYPHON_MOTION_KIRIOUT = 21,
    GAL_GRYPHON_MOTION_KIRILAND = 22,
    GAL_GRYPHON_MOTION_HOUKO = 23,
    GAL_GRYPHON_MOTION_SHOT = 24,
    GAL_GRYPHON_MOTION_OP = 25,
    GAL_GRYPHON_MOTION_DEAD = 26,
    GAL_GRYPHON_MOTION_COUNT = 27,
};

// TBoss5Gryphon::flags.
enum TBoss5Gryphon_flag {
    // The saved enemy state says the gryphon is dead: run_task sends its flags and destroys it.
    GAL_GRYPHON_FLAG_ALREADY_BEATEN = 0x1,
    // apply_remote_action took another client's motion entry; flush_pending_effect sends the next of its own.
    GAL_GRYPHON_FLAG_REMOTE_ACTION_PENDING = 0x2,
    // Set by the handlers that change the flight mode, while they run: hp 0 does not start the death yet.
    GAL_GRYPHON_FLAG_DEFER_DEATH = 0x4,
    GAL_GRYPHON_FLAG_DEATH_STARTED = 0x8,  // set_animation_by_state has started the death script
    GAL_GRYPHON_FLAG_GROUND_MOVE = 0x10,   // walking or running: apply_velocity moves it over the ground collision
    GAL_GRYPHON_FLAG_KEEP_VELOCITY = 0x20, // running: apply_velocity leaves out the flight mode's scale_size
    GAL_GRYPHON_FLAG_DEAD = 0x40,          // get_flag_bit6; set by the death state: run_task keeps ACTOR_FLAG_DEAD on
    GAL_GRYPHON_FLAG_NO_BODIES = 0x80,     // demo, death and destroy: update_body_colliders disables every body
    // Set by update_spiral_in: the low flight plays the kiri motion and hits with the body, not the wings.
    GAL_GRYPHON_FLAG_KIRI_FLIGHT = 0x100,
    // Set by a GAL_GRYPHON_ACTION_CHOICE_FLIGHT_ATTACK that did not force the offscreen dive: at action level 5 and up
    // the next one does (and clears it).
    GAL_GRYPHON_FLAG_DIVE_DUE = 0x200,
};

struct TBoss5Gryphon : public TObjEneDD_ST {
    TBoss5Gryphon(TObject *parent, EnemyPlacement *data);
    virtual ~TBoss5Gryphon();
    int get_flag_bit6();
    static TBoss5Gryphon *get_instance(); // the gryphon of the running fight, NULL without one
    // Hit descriptors of the gryphon's attacks, set up at pos on owner's behalf.
    static void apply_lightning_hit(TBoss5Gryphon *owner, Vec *pos, f32 inner);
    static void apply_snarl_hit(TBoss5Gryphon *owner, Vec *pos, f32 inner, f32 scale);
    static void apply_tornado_hit(TBoss5Gryphon *owner, Vec *pos);
    static void apply_shockwave_hit(TBoss5Gryphon *owner, Vec *pos);
    static void spawn_switch_attack(const Vec *pos);
    static void spawn_attack_effect(const Vec *pos);
    virtual void render();
    virtual void dispatch_action(u32 state, s32 event);
    void state_action_noop();
    void update_idle_state(u32);
    void update_ground_pursuit(s32);
    void wait_for_players(s32);
    void update_demo_state(u32);
    void update_death_state(u32);
    void update_ground_takeoff(u32);
    void update_shockwave_attack(u32);
    void update_turning_flight(s32); // fly motion: flies on, turning by motion->args.flight.turn
    void circle_arena(s32);
    void move_to_motion_destination(s32);
    void update_landing_attack(u32);
    void update_glide_in(s32); // kakuin motion: glides down into low flight
    void update_low_flight_straight(s32);
    void update_low_flight_circle(s32);
    void update_bezier_descent(s32);
    void update_dive_motion(s32);
    void update_spiral_in(s32); // kirin motion: the same drop into low flight
    void handle_descend_state(s32);
    void handle_takeoff_state(s32);
    void update_run_in(s32); // runin motion
    void state_move(s32);
    void update_run_out(s32);    // runout motion: skids to a stop
    void update_crouch_in(s32);  // husein motion
    void update_crouch(s32);     // huse motion
    void update_crouch_out(s32); // huseout motion
    void update_horn_in(s32);    // tunoin motion, before update_ground_lightning_attack
    void update_ground_lightning_attack(s32);
    void update_horn_out(s32); // tunout motion
    void update_offscreen_climb(s32);
    void update_offscreen_dive(u32); // kiri / kiriland motions: drops from offscreen onto a player
    void update_roar_state(s32);
    void update_howl_state(s32); // houko motion
    void update_mode_idle(s32);  // stand, fly or kaku loop for the current flight_mode
    void handle_message(s32);
    virtual void run_task();
    virtual void refresh_target();
    virtual void run_death_reaction();
    virtual void run_hit_reaction();
    virtual void run_miss_reaction();
    virtual void update_body_colliders();
    virtual void render_shadows();
    virtual void run_demo_task();
    virtual void render_demo();
    virtual void clear_harmful_statuses();
    virtual void apply_shock_status();
    virtual void apply_movement_ailment(CollisionBody *);
    virtual void apply_confusion_status();
    virtual void apply_slow_status();
    virtual void apply_paralysis();
    virtual void apply_poison_status();
    Vec bone_positions[15];  // draw_body captures the boss5_gryphon_bone_capture_node_indices nodes
    Vec move_velocity;       // scaled by scale_size; apply_velocity moves along its x and z
    s32 turn_velocity;       // apply_velocity adds it to rotation_y
    Vec position_correction; // apply_position_correction adds it to position once, then clears it
    s32 targetRefreshCounter;
    Boss5GryphonMotionEntry motions[2];
    Boss5GryphonMotionEntry *motion;
    u32 flags;         // TBoss5Gryphon_flag bits
    TObject sub_tasks; // the Colli and Snarl tasks hang under it; run_task runs its tasks
    boss_run_mode run_mode;
    TBoss5Gryphon_flight_mode flight_mode; // set by the enter_*_mode setters
    Vec body_points[10];                   // update_local_colliders_from_world turns them into body offsets
    Vec sound_origin;                      // projected from the camera each frame; sounds play from it
    Vec last_body_center;                  // body_center, copied at the end of each run_task
    AreaAttackHistory *attack_history;
    TBoss5GryphonColli *collider;
    RenderFadeState renderFadeStates[4];
    const s32 *effect_ids;
    SubtractiveRng rng;

    // The state handlers reset the words they use on ENTER and read them their own way.
    union {
        Boss5GryphonStepWork work;           // the step machine most handlers run
        Boss5GryphonDiveWork dive;           // update_offscreen_dive
        Boss5GryphonTakeoffWork takeoff;     // update_ground_takeoff
        Boss5GryphonLightningWork lightning; // update_ground_lightning_attack
    };

    u32 pad_720;
    TParticleCtrl *particles[3];             // spawned and moved by update_low_flight_particles in low flight
    s32 run_mode_changed;                    // run_task sets it when run_mode returns to OWNER
    TParticleCtrl *parts[16];                // update_ground_effects keeps one on the ground under each body point
    Boss5GryphonActionStep *script_entry;    // the action script step being run
    Boss5GryphonActionStep **action_scripts; // boss5_gryphon_action_scripts
    void render_nodes_with_flag();
    void render_with_fade(s32 fade_index);
    void render_model();
    void copy_bone_positions();
    void draw_body();
    // draw_body's chunk-node callback: stores the view position of each boss5_gryphon_bone_capture_node_indices node.
    static void capture_bone_node(NJS_OBJECT *node);
    void free_parts();
    void update_particle_positions();
    void destroy_parts();
    void enable_particles();
    void update_ground_effects();
    void update_heading(s32 ang);
    void advance_motion_entry();
    void advance_motion_timer();
    void apply_velocity();
    void spawn_lightning_effect();
    void spawn_ground_splash();
    void update_collider_from_table();
    void set_target_from_action(G_GalGryphonBossActions_6x9F *packet);
    void apply_remote_action(G_GalGryphonBossActions_6xA0 *packet); // starts the packet's motion entry where it says
    void reload_stats_for_phase(void *);
    void reload_stats_for_type();
    void set_flight_height();
    void refresh_target_periodically();
    void update_linked_ground_position();
    void update_state_or_dispatch_tick();
    void set_offscreen_height();
    void set_low_flight_height();
    void set_ground_height();
    void enter_offscreen_mode();
    void enter_low_flight_mode();
    void enter_ground_mode();
    void play_se(s32 se_id);
    void shift_position_history();
    static void cleanup();
    static void *create(EnemyPlacement *data);
    void set_random_param(Boss5GryphonMotionEntry *motion); // the seed of the next lightning or dive
    void calc_params(Boss5GryphonMotionEntry *motion, Boss5GryphonActionStep *step); // fills the circle view
    // fills the flight turn and speed
    void calc_product_and_ratio(Boss5GryphonMotionEntry *motion, Boss5GryphonActionStep *step);
    void calc_attack_params(Boss5GryphonMotionEntry *motion, Boss5GryphonActionStep *step); // fills the flight view
    void calc_move_params(Boss5GryphonMotionEntry *motion, Boss5GryphonActionStep *step);   // fills the move view
    s32 get_random_sign(Boss5GryphonActionStep *step, s32 i);
    s32 calc_product(Boss5GryphonActionStep *step, s32 sign_index, s32 range_index);
    s32 rand_scaled_offset(s32 base, s32 spread);
    s32 get_table_min(Boss5GryphonActionStep *step, s32 i);
    s32 random_in_table_range(Boss5GryphonActionStep *step, s32 i);
    f32 random_in_range(f32 min, f32 range);
    f32 random_float_in_table_range(Boss5GryphonActionStep *step, s32 i);
    s32 run_action_script_step(Boss5GryphonMotionEntry *out, Boss5GryphonActionStep *step);
    void init_packet_motion(G_GalGryphonBossActions_6xA0 *packet);
    // runs the action script into the packet's motion entry
    void fill_action_steps(G_GalGryphonBossActions_6xA0 *packet);
    void copy_angle_state(Boss5GryphonMotionEntry *dst, Boss5GryphonActionStep *src);
    void update_target_from_state();
    void choose_next_action(Boss5GryphonActionStep *step);
    s32 get_player_pos_in_arc(s32 left, s32 client_id, Vec *org, Vec *out);
    void fire_horn_lightning(s32 left, s32 client_id);
    void play_animation_index(s32 index);
    void flush_pending_effect();
    void scale_size(f32 scale, f32 scale_y, f32 turn_scale);
    // adds entity_id, position and rotation_y, then sends it
    void copy_spawn_params(G_GalGryphonBossActions_6xA0 *packet);
    void fill_follow_camera_params(Vec *target_offset, Vec *eye_offset); // the follow camera offsets of the flight mode
    void set_animation_by_state();
    void init_state_zero();
    void enter_flight_mode();
    void fire_at_angle(s32 ang);
    void turn_toward_angle_limited(s32 ang, s32 target);
    void update_facing(f32 speed);
    void move_along_angle(f32 speed, s32 ang);
    void emit_part_attack_effect(int part);
    void query_default();
    void attack_default();
    void set_state_2();
    void update_state_3();
    void run_default_state();
    void emit_run_foot_attacks();  // the same on the run step frames
    void emit_walk_foot_attacks(); // emit_part_attack_effect per foot on the walk step frames
    void apply_position_correction();
    void spawn_flight_splash();        // spawn_ground_splash on fly frame 14
    void emit_ground_contact_attack(); // hit at bone_positions[14] while it is near the ground
    void emit_landing_impact();        // area hit at position when the body comes down
    void play_run_footsteps();         // run motion step frames
    void play_walk_footsteps();        // walk motion step frames
    void spawn_ancient_trap(s32 id);
    s32 blocks_camera_view();     // a foot is in the camera-to-player cone: render_with_fade fades
    void snap_to_ground_height(); // in ground mode
    s32 is_sphere_in_camera_cone(Vec *point, f32 radius);
    void update_low_flight_particles();
    s32 is_motion_finished();        // play_speed has run down to 0
    void emit_run_body_attack();     // hit between bone_positions[0] and [11] while running
    void emit_flight_body_attacks(); // hits at bone_positions[11] and [0] in low flight
    void emit_wing_attacks();        // hits along bone_positions[3..10] in low flight
    s32 angle_to_move_target();      // heading from position to the move target, in Ninja angles
    void send_target_update();       // sends entity_id, target_id and destination to the other clients
};

LAYOUT_ASSERT(TBoss5Gryphon_size, sizeof(TBoss5Gryphon) == 0x77C);
LAYOUT_ASSERT(TBoss5Gryphon_turn_velocity, offsetof(TBoss5Gryphon, turn_velocity) == 0x480);
LAYOUT_ASSERT(TBoss5Gryphon_sound_origin, offsetof(TBoss5Gryphon, sound_origin) == 0x560);
LAYOUT_ASSERT(TBoss5Gryphon_action_scripts, offsetof(TBoss5Gryphon, action_scripts) == 0x778);
LAYOUT_ASSERT(TBoss5Gryphon_fade, offsetof(TBoss5Gryphon, renderFadeStates) == 0x580);
LAYOUT_ASSERT(TBoss5Gryphon_work, offsetof(TBoss5Gryphon, work) == 0x6DC);
LAYOUT_ASSERT(TBoss5Gryphon_particles, offsetof(TBoss5Gryphon, particles) == 0x724);

void load_boss5_gryphon_resources(void);
const Vec *get_arena_center(void);
void attach_particle_model(TParticleCtrl *particle, NJS_OBJECT *model, NJS_TEXLIST *texlist, NJS_MOTION *motion,
                           s32 loop, f32 frame);
#endif
