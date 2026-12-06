#ifndef PSO_BOSS_DEROLLE_TBOSS2DEROLLE_H
#define PSO_BOSS_DEROLLE_TBOSS2DEROLLE_H

#include "types.h"

struct NJS_OBJECT;
struct BmlResource;
#include "pso/enemy/dd/TObjEneDD_ST.h"
#include "pso/system/task/TObject.h"
#include "pso/boss/derolle/TBoss2MotionProfile.h"
#include "pso/system/ControllerInputState.h"
#include "pso/system/NinjaTypes.h"
#include <dolphin/mtx.h>
#include "pso/network/protocol/protocol_types.h"

struct TBoss2Joint;
class TBoss2Tentacle;
class TBoss2Fin;
class TObjChara;
class TParticleCtrl;
struct TBoss2LaserLight;
class TBoss2FloorMine;
class TBoss2TargetMine;
class TBoss2DeRolLeLaserTrail;
class AreaAttackHistory;

// The boss's models and motions, loaded from bm_boss2_de_rol_le(_a).bml by load_resources.
extern BmlResource *boss2_derolle_resource;

// The 6x13 subcommand: the boss's new action state (handle_6x13_de_rol_le_boss_actions).
struct DeRolLeActionPacket {
    G_ClientIDHeader header;
    s16 state;
    s16 sequence_index;
};

// The 6x14 subcommand: 6x13 plus the target (handle_6x14_de_rol_le_boss_actions_with_target).
struct DeRolLeActionTargetPacket {
    G_ClientIDHeader header;
    s16 state;
    s16 sequence_index;
    s32 target_id;
};

// Boss parameter block 15 from dispatch_shared_handler_a (TBoss7DeRolLeCParams is its twin).
struct TBoss2DeRolLeParams {
    f32 laser_power;      // the laser hit's attack power
    f32 bullet_power;     // TBoss2PhotonBullet's attack power
    f32 mine_power;       // TBoss2Mine's hit power
    f32 ceil_junk_drift;  // x drift per elapsed frame of a dropped TObjBoss2CeilJunk
    f32 ceil_junk_chance; // per-frame chance of dropping one during the ceiling run
    u8 pad_14[4];
    s32 body_hp;          // TBoss2DeRolLe::body_hp's start
    s32 shell_max_hp;     // TBoss2Joint's shell hp
    s32 shell_hp;         // TBoss2DeRolLe::shell_hp's start
    s32 volley_interval;  // frames between tentacle volleys in v2 mode (else 180)
    s32 volley_hold_time; // start_attack_at_target's hold_time in v2 mode (else 120)
};

// The mode numbers, named after their handlers in dispatch_action. The numbers in the names are position_index values
// (position_point_table); the 6x13/6x14 packets carry the mode as their state.
enum TBoss2DeRolLe_mode {
    DE_ROL_LE_MODE_OPENING = 0,
    DE_ROL_LE_MODE_INTRO_CAMERA = 1,
    DE_ROL_LE_MODE_DEBUG_PAD_INPUT = 2,
    DE_ROL_LE_MODE_TRAVEL_0_TO_1 = 3,
    DE_ROL_LE_MODE_SIDE_JUMP_0_TO_2 = 4,
    DE_ROL_LE_MODE_TRAVEL_0_TO_3 = 5,
    DE_ROL_LE_MODE_TRAVEL_1_TO_2 = 6,
    DE_ROL_LE_MODE_TRAVEL_1_TO_0 = 8,
    DE_ROL_LE_MODE_TRAVEL_2_TO_3 = 9,
    DE_ROL_LE_MODE_SIDE_JUMP_2_TO_0 = 10,
    DE_ROL_LE_MODE_TRAVEL_2_TO_1 = 11,
    DE_ROL_LE_MODE_TRAVEL_3_TO_0 = 12,
    DE_ROL_LE_MODE_FORWARD_JUMP = 13,
    DE_ROL_LE_MODE_TRAVEL_3_TO_2 = 14,
    DE_ROL_LE_MODE_CEILING_PASS = 15,
    DE_ROL_LE_MODE_PHOTON_PADS_AT_0 = 16,
    DE_ROL_LE_MODE_PHOTON_PADS_AT_2 = 17,
    DE_ROL_LE_MODE_BITE_AT_0 = 18,
    DE_ROL_LE_MODE_BITE_AT_2 = 19,
    DE_ROL_LE_MODE_TENTACLE_VOLLEY_AT_0 = 20,
    DE_ROL_LE_MODE_TENTACLE_VOLLEY_AT_2 = 21,
    DE_ROL_LE_MODE_ROLL_DIVE_AT_0 = 22,
    DE_ROL_LE_MODE_ROLL_DIVE_AT_2 = 23,
    DE_ROL_LE_MODE_LAUNCH_FLOOR_MINES = 24,
    DE_ROL_LE_MODE_LAUNCH_TARGET_MINES = 25,
    DE_ROL_LE_MODE_CEILING_ATTACK = 26,
    DE_ROL_LE_MODE_LASER_ATTACK = 27,
    DE_ROL_LE_MODE_SURFACE = 28,
    DE_ROL_LE_MODE_SURFACE_SET_TUNNEL_FLAG = 29,
    DE_ROL_LE_MODE_DEEP_SINK = 30,
    DE_ROL_LE_MODE_DEATH = 31,
    DE_ROL_LE_MODE_DESPAWN = 32,
};

// Entries of the action sequence tables that advance_action_sequence turns into a mode: by a random pick, or by the
// side (position 0 or 2) the boss is at.
enum TBoss2DeRolLe_sequence_step {
    DE_ROL_LE_SEQUENCE_STEP_TRAVEL_1_TO_SIDE = 33,
    DE_ROL_LE_SEQUENCE_STEP_TRAVEL_SIDE_TO_3 = 34,
    DE_ROL_LE_SEQUENCE_STEP_TRAVEL_3_TO_SIDE = 35,
    DE_ROL_LE_SEQUENCE_STEP_TRAVEL_SIDE_TO_1 = 36,
    DE_ROL_LE_SEQUENCE_STEP_LAUNCH_MINES = 37,
    DE_ROL_LE_SEQUENCE_STEP_SIDE_JUMP = 39,
    DE_ROL_LE_SEQUENCE_STEP_PHOTON_PADS = 40,
    DE_ROL_LE_SEQUENCE_STEP_BITE = 41,
    DE_ROL_LE_SEQUENCE_STEP_TENTACLE_VOLLEY = 42,
    DE_ROL_LE_SEQUENCE_STEP_ROLL_DIVE = 43,
    DE_ROL_LE_SEQUENCE_STEP_RESTART = 44,
};

// The steps of the mode handlers, in state_step (each handler's ENTER event starts it). One enum per handler.

// handle_intro_camera_state.
enum TBoss2DeRolLe_intro_camera_step {
    DE_ROL_LE_INTRO_CAMERA_STEP_WAIT_UNUSED = 0, // 55 frames, then puts the body at its start point
    DE_ROL_LE_INTRO_CAMERA_STEP_MOTION = 1,      // the enter motion, with ceiling junk falling, until it holds
    DE_ROL_LE_INTRO_CAMERA_STEP_START_MOVE = 2,  // switches to the forward motion and aims at position 0
    DE_ROL_LE_INTRO_CAMERA_STEP_MOVE = 3,        // swims to position 0
    DE_ROL_LE_INTRO_CAMERA_STEP_WAIT_CAMERA = 4, // until the scripted camera is done
    DE_ROL_LE_INTRO_CAMERA_STEP_DONE = 5,
};

// handle_position_travel_state.
enum TBoss2DeRolLe_travel_step {
    DE_ROL_LE_TRAVEL_STEP_MOVE = 0, // until the route's update says it arrived
    DE_ROL_LE_TRAVEL_STEP_DONE = 1,
};

// handle_side_jump_state.
enum TBoss2DeRolLe_side_jump_step {
    DE_ROL_LE_SIDE_JUMP_STEP_WAIT_BLEND = 0, // until the jump motion has blended in
    DE_ROL_LE_SIDE_JUMP_STEP_JUMP = 1,       // runs the TBoss2DeRolLe_side_jump_phase values
    DE_ROL_LE_SIDE_JUMP_STEP_DONE = 2,
};

// handle_forward_jump_state.
enum TBoss2DeRolLe_forward_jump_step {
    DE_ROL_LE_FORWARD_JUMP_STEP_FALL_BACK = 0,  // drifts back for 20 frames, then starts the jump motion
    DE_ROL_LE_FORWARD_JUMP_STEP_WAIT_BLEND = 1, // until the jump motion has blended in
    DE_ROL_LE_FORWARD_JUMP_STEP_JUMP = 2,       // runs the TBoss2DeRolLe_forward_jump_phase values
    DE_ROL_LE_FORWARD_JUMP_STEP_DONE = 3,
};

// handle_bite_state. The bite motion chains into its loop motion, which is what ends the mode.
enum TBoss2DeRolLe_bite_step {
    DE_ROL_LE_BITE_STEP_WAIT = 0,       // 10 frames, then starts the bite motion
    DE_ROL_LE_BITE_STEP_WAIT_BLEND = 1, // until the bite motion has blended in
    DE_ROL_LE_BITE_STEP_FALL_BACK = 2,  // to motion frame 6: keeps drifting back
    DE_ROL_LE_BITE_STEP_CLOSE_IN = 3,   // to frame 13: moves in to x 100 on its side
    DE_ROL_LE_BITE_STEP_RISE = 4,       // to frame 20: back out to x 135, lifting the body
    DE_ROL_LE_BITE_STEP_ROLL = 5, // to frame 25: in to x 100 again while rolling; ends in the shake and tunnel sway
    DE_ROL_LE_BITE_STEP_HOLD = 6, // stays there with the tentacles raised
};

// handle_tentacle_volley_state.
enum TBoss2DeRolLe_tentacle_volley_step {
    DE_ROL_LE_TENTACLE_VOLLEY_STEP_WAIT = 0,      // 40 frames
    DE_ROL_LE_TENTACLE_VOLLEY_STEP_ATTACK = 1,    // one tentacle attacks per volley interval
    DE_ROL_LE_TENTACLE_VOLLEY_STEP_WAIT_REST = 2, // until every tentacle turns back to rest, or 600 frames
    DE_ROL_LE_TENTACLE_VOLLEY_STEP_DONE = 3,
};

// handle_roll_dive_state.
enum TBoss2DeRolLe_roll_dive_step {
    DE_ROL_LE_ROLL_DIVE_STEP_SINK = 0, // rolls over and sinks out of sight
    DE_ROL_LE_ROLL_DIVE_STEP_RISE = 1, // comes back up at its position, upright
    DE_ROL_LE_ROLL_DIVE_STEP_DONE = 2,
};

// handle_ceiling_pass_state.
enum TBoss2DeRolLe_ceiling_pass_step {
    DE_ROL_LE_CEILING_PASS_STEP_SINK = 0,             // falls back and sinks out of sight
    DE_ROL_LE_CEILING_PASS_STEP_WAIT_BEFORE_PASS = 1, // 45 frames, then moves behind the raft, turned around
    DE_ROL_LE_CEILING_PASS_STEP_PASS = 2,             // swims over the raft, dropping ceiling junk
    DE_ROL_LE_CEILING_PASS_STEP_SINK_AFTER_PASS = 3,  // slows down and sinks out of sight again
    DE_ROL_LE_CEILING_PASS_STEP_WAIT_AFTER_PASS = 4,  // 45 frames, then moves to position 1 and requests the fog
    DE_ROL_LE_CEILING_PASS_STEP_RISE = 5,             // comes back up
    DE_ROL_LE_CEILING_PASS_STEP_DONE = 6,
};

// handle_laser_attack_state.
enum TBoss2DeRolLe_laser_attack_step {
    DE_ROL_LE_LASER_ATTACK_STEP_WAIT = 0,    // 20 frames, then starts the beam motion and the laser light
    DE_ROL_LE_LASER_ATTACK_STEP_CHARGE = 1,  // the charge effect at the muzzle, to motion frame 13
    DE_ROL_LE_LASER_ATTACK_STEP_FIRE = 2,    // the beam grows to its full length, hitting what it reaches
    DE_ROL_LE_LASER_ATTACK_STEP_RECOVER = 3, // until the motion holds (at once in v2 mode)
    DE_ROL_LE_LASER_ATTACK_STEP_DONE = 4,
};

// handle_death_state.
enum TBoss2DeRolLe_death_step {
    DE_ROL_LE_DEATH_STEP_MOTION = 0,     // the death motion to frame 100, with ceiling junk falling
    DE_ROL_LE_DEATH_STEP_BOB_UNUSED = 1, // bobs up and down
    DE_ROL_LE_DEATH_STEP_SINK = 2,       // sinks out of sight, then gives the cameras back
    DE_ROL_LE_DEATH_STEP_DONE = 3,
};

// The parts of the side jump (handle_side_jump_state's state_ints[1]), each starting at a frame of the jump motion.
enum TBoss2DeRolLe_side_jump_phase {
    DE_ROL_LE_SIDE_JUMP_PHASE_FALL_BACK = 0,    // to frame 10: drifts back
    DE_ROL_LE_SIDE_JUMP_PHASE_SWING_OUT = 1,    // to frame 20: also moves sideways, away from the far side
    DE_ROL_LE_SIDE_JUMP_PHASE_CLOSE_IN = 2,     // to frame 28: turns towards the far side and catches up with the raft
    DE_ROL_LE_SIDE_JUMP_PHASE_LEAP = 3,         // to frame 45: the arc over the raft, with the motion slowed down
    DE_ROL_LE_SIDE_JUMP_PHASE_LAND = 4,         // to frame 46: comes down, starting the move back to its distance
    DE_ROL_LE_SIDE_JUMP_PHASE_MOVE_TO_SIDE = 5, // to frame 64: slides out to the far side's x
    DE_ROL_LE_SIDE_JUMP_PHASE_SETTLE = 6,       // until the move back arrives
};

// The parts of the forward jump (handle_forward_jump_state's state_ints[0]), each starting at a frame of the jump
// motion.
enum TBoss2DeRolLe_forward_jump_phase {
    DE_ROL_LE_FORWARD_JUMP_PHASE_FALL_BACK = 0, // to frame 10.5: keeps drifting back
    DE_ROL_LE_FORWARD_JUMP_PHASE_CLOSE_IN = 1,  // to frame 16: catches up with the raft
    DE_ROL_LE_FORWARD_JUMP_PHASE_LEAP = 2,      // to frame 22: the arc over the raft, with the motion slowed down
    DE_ROL_LE_FORWARD_JUMP_PHASE_LAND = 3,      // to frame 29: slows down, then moves ahead to position 1
    DE_ROL_LE_FORWARD_JUMP_PHASE_SETTLE = 4,    // as LAND, until the move arrives
};

// state_photon_pads' step (its state_ints[0]; state_step holds the joint that spawns the next pad).
enum TBoss2DeRolLe_photon_pads_step {
    DE_ROL_LE_PHOTON_PADS_STEP_WAIT_BLEND = 0, // until the beam motion has blended in, then the first pad
    DE_ROL_LE_PHOTON_PADS_STEP_SPAWN = 1,      // the next joint spawns a pad as it comes up
    DE_ROL_LE_PHOTON_PADS_STEP_DONE = 2,
};

// The path handle_position_travel_state takes (its state_ints[0]), from the positions it travels between. A side
// is position 0 or 2.
enum TBoss2DeRolLe_travel_route {
    DE_ROL_LE_TRAVEL_ROUTE_3_TO_SIDE = 0, // init_wave_params / update_phase_rising
    DE_ROL_LE_TRAVEL_ROUTE_SIDE_TO_1 = 1, // init_head_params / update_phase_is_done
    DE_ROL_LE_TRAVEL_ROUTE_1_TO_SIDE = 2, // init_movement / update_phase_settling
    DE_ROL_LE_TRAVEL_ROUTE_SIDE_TO_3 = 3, // init_move_params / update_state
};

// TBoss2DeRolLe::travel_step_zx.
enum TBoss2DeRolLe_travel_zx_step {
    DE_ROL_LE_TRAVEL_ZX_STEP_Z = 0,       // motion_z alone, for a set distance
    DE_ROL_LE_TRAVEL_ZX_STEP_Z_AND_X = 1, // motion_x too, until it arrives
    DE_ROL_LE_TRAVEL_ZX_STEP_DONE = 2,
};

// TBoss2DeRolLe::travel_step_xz.
enum TBoss2DeRolLe_travel_xz_step {
    DE_ROL_LE_TRAVEL_XZ_STEP_X = 0,            // motion_x alone, for a set distance
    DE_ROL_LE_TRAVEL_XZ_STEP_X_BACKING_UP = 1, // motion_x while motion_z runs backwards, for a set distance
    DE_ROL_LE_TRAVEL_XZ_STEP_SLOW_DOWN = 2,    // slows the swim motion
    DE_ROL_LE_TRAVEL_XZ_STEP_X_AND_Z = 3,      // motion_z too, until it arrives
    DE_ROL_LE_TRAVEL_XZ_STEP_DONE = 4,
};

// The rows of boss2_derolle_action_table (TObjMotion::requested_action), named after the motion file each one
// plays.
enum TBoss2DeRolLe_motion {
    DE_ROL_LE_MOTION_ENTER = 0,
    DE_ROL_LE_MOTION_FORWARD = 1,
    DE_ROL_LE_MOTION_FD02 = 2,
    DE_ROL_LE_MOTION_BEAM02 = 3,
    DE_ROL_LE_MOTION_FJUMP = 4,
    DE_ROL_LE_MOTION_RLJUMP = 5,
    DE_ROL_LE_MOTION_LRJUMP = 6,
    DE_ROL_LE_MOTION_R_BITE = 7,
    DE_ROL_LE_MOTION_L_BITE = 8,
    DE_ROL_LE_MOTION_BITE_RLOOP = 9,
    DE_ROL_LE_MOTION_BITE_LLOOP = 10,
    DE_ROL_LE_MOTION_SCATTER = 11,
    DE_ROL_LE_MOTION_BEAM_A = 12,
    DE_ROL_LE_MOTION_BEAM_B = 13,
    DE_ROL_LE_MOTION_BEAM_C = 14,
    DE_ROL_LE_MOTION_BEAMWAIT = 15,
    DE_ROL_LE_MOTION_DIE = 16,
    DE_ROL_LE_MOTION_COUNT = 17,
};

// The attack stats reload_stats_for_phase loads (the rows of attack_params_table).
enum TBoss2DeRolLe_stat_phase {
    DE_ROL_LE_STAT_PHASE_DEFAULT = 0,   // the boss's own attacks
    DE_ROL_LE_STAT_PHASE_CEIL_JUNK = 1, // a ceiling junk piece landing on a player (switch_phase_stats)
    DE_ROL_LE_STAT_PHASE_TENTACLE = 2,  // a tentacle's strike (emit_effect_and_step)
};

// TBoss2DeRolLe::state_flags.
enum TBoss2DeRolLe_state_flag {
    DE_ROL_LE_FLAG_HOLD_DEATH = 0x4,              // is_ready stays false while set
    DE_ROL_LE_FLAG_SHELL_BROKEN = 0x8,            // hits drain body_hp
    DE_ROL_LE_FLAG_LASER_LIGHT_ON = 0x10,         // activate_laser_light / free_laser
    DE_ROL_LE_FLAG_BODY_BREAKUP_SPAWNED = 0x40,   // the shell flew off as a TBoss2BodyBreakUp: render hides its nodes
    DE_ROL_LE_FLAG_BODY_BREAKUP_REQUESTED = 0x80, // the shell broke: run_task spawns the TBoss2BodyBreakUp
    DE_ROL_LE_FLAG_LOOP_SOUND_CUES = 0x100,       // the looping sound restarts on motion frames 3 and 20
    DE_ROL_LE_FLAG_ALREADY_BEATEN = 0x8000,       // set from the stored object state: run_task removes the boss
};

struct TBoss2DeRolLe : public TObjEneDD_ST {
    TBoss2DeRolLe(TObject *parent, EnemyPlacement *set_data);
    virtual ~TBoss2DeRolLe();
    virtual void run_task();
    virtual void render();
    virtual void refresh_target();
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
    virtual void dispatch_action(u32 state, s32 reason);
    virtual void update_body_colliders(); // refreshes the colliders from the body's offsets
    virtual void enable_body_collision();
    virtual int vfunc_105();
    virtual void render_body();
    static TBoss2DeRolLe *get_instance();
    static void *create(EnemyPlacement *set_data);
    static void load_resources();
    static void reset_parts();
    void advance_phase_wrap();
    void backup_pos();
    // Plays sound id at pos as a persistent sound owned by owner.
    static s32 spawn_trap(s32 id, void *owner, Vec *pos);
    void clear_play_flags();
    s32 update_phase_is_done();
    void init_movement();
    s32 update_phase_settling();
    void init_move_params();
    s32 update_state();
    void init_wave_params();
    s32 update_phase_rising();
    void spawn_photon_pad(s32 joint, s32 level);
    void calc_offset_position();
    void activate_laser_light();
    void free_laser();
    void apply_hp_damage_with_sound(s32 damage, u16);
    void set_flags_play_sound();
    static void spawn_offset_particle(Vec *position, f32 height, f32 distance);
    void set_state_and_send(s32 state);
    s32 is_ready();
    void start_death_sequence(); // once is_ready: the death or deep-sink state, unless one runs (inferred name)
    void advance_action_sequence();
    void update_or_dispatch();
    void set_position_index(s32 index);
    void pick_random_target();
    void set_all_intangible();   // the body and its ten joints (inferred name)
    void clear_all_intangible(); // the body and its ten joints (inferred name)
    void handle_opening_state(u32 reason);
    void handle_surface_state(u32 reason, s32 set_tunnel_flag); // undoes handle_deep_sink_state (inferred name)
    void handle_deep_sink_state(u32 reason);
    void handle_despawn_state(u32 reason);
    void reload_stats_for_phase(TBoss2DeRolLe_stat_phase kind);
    void set_move_target_point(s32 index);
    void update_angle();
    void init_head_params();
    void state_photon_pads(u32 reason, s32 position);
    void state_launch_mines(u32 reason, s32 state);
    void state_ceiling_attack(u32 reason);
    void spawn_ceil_junk(Vec *pos);
    void update_particle_ctrls();
    void release_splash_particles(TParticleCtrl *ctrl);
    void update_projectile_spawns();
    void position_travel_stub();
    void update_pulsing_colors();
    void handle_roll_dive_state(u32 reason, s32 side);
    void set_move_direction(s32 side);
    void handle_tentacle_volley_state(u32 reason, s32 side);
    void handle_ceiling_pass_state(u32 reason);
    void handle_debug_pad_input(u32 reason);
    void handle_position_travel_state(u32 reason, s32 from, s32 to);
    f32 calc_node_height();
    void get_node_world_pos(Vec *out);
    void handle_side_jump_state(u32 reason, s32 from, s32 to);
    void handle_forward_jump_state(u32 reason);
    void handle_bite_state(u32 reason, s32 side);
    void handle_death_state(u32 reason);
    void handle_intro_camera_state(u32 reason);
    void handle_laser_attack_state(u32 reason);
    static void forward_switch_phase_stats(TObjChara *victim);
    // The parameter block's attack powers and shell hp, for the parts the boss spawns.
    static f32 get_bullet_power();
    static f32 get_mine_power();
    static s32 get_shell_max_hp();
    void switch_phase_stats(TObjChara *victim);
    void emit_effect_and_step(Vec *pos);
    // 6x13/6x14 senders and receivers (the TBoss7DeRolLeC twin's are G_BarbaRayBossActions_6xA9/6xAA members)
    static void init_6x14(DeRolLeActionTargetPacket *packet);
    static void update_and_send(DeRolLeActionTargetPacket *packet);
    static void init_6x13(DeRolLeActionPacket *packet);
    static void send_6x13(DeRolLeActionPacket *packet);
    static void swap_6x13_fields(DeRolLeActionPacket *packet);
    static void swap_endian(DeRolLeActionTargetPacket *packet);
    void init_from_param(DeRolLeActionPacket *packet);
    void set_params(DeRolLeActionTargetPacket *packet);
    void reset_action_sequence();
    s32 state_flags;                     // TBoss2DeRolLe_state_flag
    TBoss2DeRolLe_stat_phase stat_phase; // the stat phase reload_stats_for_phase restores after a hit
    s32 debug_pad_active;                // handle_debug_pad_input drives the boss from debug_pad when set
    ControllerInputContext *debug_pad;   // controller_input_state.controllers[1]
    s32 pad_3D0;
    s32 action_index;   // the action sequence step, sent in the 6x13/6x14 packets
    TObject part_group; // parent of the tentacles, mines, fin and laser light
    boss_run_mode run_mode;
    Vec node_positions[20];  // the derolle_position_node_ids nodes, recorded while the body draws
    Vec part_points[4];      // derolle_part_transform_template placed on node 0x33; [1] made relative to [0]
    Vec sound_origins[3];    // project_sound_origin_from_camera of position and node 18, and their midpoint
    s32 loop_sound_frames;   // frames the body's looping sound has played (update_projectile_spawns)
    Vec joint_positions[10]; // one per TBoss2Joint in joints
    s32 pad_5B8[10];
    TBoss2Joint *joints[10];
    NJS_ARGB body_color;       // white; copied to derolle_capture_color while the body draws
    GC_Mtx *node_matrices;     // 12 matrices of nodes 0x4D-0x58, recorded while the body draws
    GC_Mtx *tentacle_matrices; // one per tentacle root
    TBoss2Tentacle *tentacles[4];
    TBoss2FloorMine *mines[5];
    TBoss2TargetMine *target_mines[3]; // launched at the target (init_launch)
    TBoss2Fin *fin;
    s32 position_index;
    s32 next_position_index;                     // where the running move ends; it becomes position_index
    TBoss2DeRolLe_travel_zx_step travel_step_zx; // step of the moves that run motion_z, then motion_x
    TBoss2DeRolLe_travel_xz_step travel_step_xz; // step of the moves that run motion_x, then motion_z
    TBoss2MotionProfile motion_x;                // drives position.x (TBoss7DeRolLeC's motion_x)
    TBoss2MotionProfile motion_z;                // drives position.z
    f32 height_offset;                           // body height the render matrix is translated by (render)
    s32 body_max_hp;                             // derolle_params[0]->body_hp
    s32 body_hp;                                 // drained by hits once the shell is broken; at 0 is_ready turns true
    // Drained by hits while the shell is whole; at 0 the shell breaks (DE_ROL_LE_FLAG_SHELL_BROKEN |
    // DE_ROL_LE_FLAG_BODY_BREAKUP_REQUESTED).
    s32 shell_hp;
    s32 photon_pad_level; // 0-2, cycled by state_photon_pads; TBoss2PhotonPad's level
    TBoss2LaserLight *laser_light;
    Vec laser_light_pos; // the position the laser light follows
    AreaAttackHistory *attack_history;
    TBoss2DeRolLeLaserTrail *hit_trail;      // ring trail of the laser's hit point (limit 6, effect 0x124)
    TBoss2DeRolLeLaserTrail *hit_trail_long; // the same with limit 15, effect 0x125
    f32 pulse_phase;                         // 0..2, advanced by pulse_speed (advance_phase_wrap)
    f32 pulse_speed;
    s32 laser_shot_count; // laser shots since the state that clears it; 4 ends the laser runs
    s32 state_step;       // the running state's step (every state handler switches on it)
    s32 state_ints[6];    // per-state scratch: each state handler gives them its own meaning
    f32 state_floats[10]; // per-state scratch, as state_ints
    Vec state_vectors[2]; // per-state scratch: handle_intro_camera_state's node offset; the laser's aim and hit point
    TParticleCtrl *state_emitter;   // the running state's emitter: 0x161 on nodes 7/8 (bite), 0x122/0x177 (laser)
    TParticleCtrl *splash_ctrls[6]; // splash emitters kept on the joints (update_particle_ctrls)
    s32 splash_joint;               // when set, the joint the first splash pair moves to for one update
    static TBoss2DeRolLe *instance;
    static ActorParamBlock *resistance_params[1];
    static player_stats *base_params[1];
    static AttackParams *attack_params_table[3];
    static const Vec position_point_table[4];
    static Vec mine_ground_targets[5];
    static s32 shared_handler_id_table[3];
};

LAYOUT_ASSERT(TBoss2DeRolLe_size, sizeof(TBoss2DeRolLe) == 0x75C);
void derolle_capture_node_points(NJS_OBJECT *);
void derolle_begin_node_capture(TBoss2DeRolLe *boss);
void handle_6x13_de_rol_le_boss_actions(DeRolLeActionPacket *packet);
void handle_6x14_de_rol_le_boss_actions_with_target(DeRolLeActionTargetPacket *packet);
s32 play_sound(s32 id, Vec *position);

#endif
