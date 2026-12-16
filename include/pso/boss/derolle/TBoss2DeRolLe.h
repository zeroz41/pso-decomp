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
#include "pso/boss/derolle/TBoss2DeRolLe_Define.h"

struct TBoss2Joint;
class TBoss2Tentacle;
class TBoss2Fin;
class TObjAction;
class TParticleCtrl;
struct TBoss2LaserLight;
class TBoss2Mine1;
class TBoss2Mine2;
class TBoss2LaserTracePtcl;
class AreaAttackHistory;

// The boss's models and motions, loaded from bm_boss2_de_rol_le(_a).bml by load_resources.

// The 6x13 subcommand: the boss's new action state (handle_6x13_de_rol_le_boss_actions).
struct DeRolLeActionPacket : game_subcommand {
    G_ClientIDHeader header;
    s16 state;
    s16 sequence_index;
};

// The 6x14 subcommand: 6x13 plus the target (handle_6x14_de_rol_le_boss_actions_with_target).
struct DeRolLeActionTargetPacket : game_subcommand {
    G_ClientIDHeader header;
    s16 state;
    s16 sequence_index;
    s32 target_id;
};

// Boss parameter block 15 from get_battle_movement_params (TBoss7DeRolLeCParams is its twin).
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

// The steps of the mode handlers, in state_step (each handler's ENTER event starts it). One enum per handler.

struct TBoss2DeRolLe : public TObjEneDD_ST, public TBoss2DeRolLe_Define {
    // The mode numbers, named after their handlers in dispatch_action. The numbers in the names are position_index values
    // (position_point_table); the 6x13/6x14 packets carry the mode as their state.
    enum mode_id {
        MODE_OPENING = 0,
        MODE_INTRO_CAMERA = 1,
        MODE_DEBUG_PAD_INPUT = 2,
        MODE_TRAVEL_0_TO_1 = 3,
        MODE_SIDE_JUMP_0_TO_2 = 4,
        MODE_TRAVEL_0_TO_3 = 5,
        MODE_TRAVEL_1_TO_2 = 6,
        MODE_TRAVEL_1_TO_0 = 8,
        MODE_TRAVEL_2_TO_3 = 9,
        MODE_SIDE_JUMP_2_TO_0 = 10,
        MODE_TRAVEL_2_TO_1 = 11,
        MODE_TRAVEL_3_TO_0 = 12,
        MODE_FORWARD_JUMP = 13,
        MODE_TRAVEL_3_TO_2 = 14,
        MODE_CEILING_PASS = 15,
        MODE_PHOTON_PADS_AT_0 = 16,
        MODE_PHOTON_PADS_AT_2 = 17,
        MODE_BITE_AT_0 = 18,
        MODE_BITE_AT_2 = 19,
        MODE_TENTACLE_VOLLEY_AT_0 = 20,
        MODE_TENTACLE_VOLLEY_AT_2 = 21,
        MODE_ROLL_DIVE_AT_0 = 22,
        MODE_ROLL_DIVE_AT_2 = 23,
        MODE_LAUNCH_FLOOR_MINES = 24,
        MODE_LAUNCH_TARGET_MINES = 25,
        MODE_CEILING_ATTACK = 26,
        MODE_LASER_ATTACK = 27,
        MODE_SURFACE = 28,
        MODE_SURFACE_SET_TUNNEL_FLAG = 29,
        MODE_DEEP_SINK = 30,
        MODE_DEATH = 31,
        MODE_DESPAWN = 32,
    };

    // Entries of the action sequence tables that advance_action_sequence turns into a mode: by a random pick, or by the
    // side (position 0 or 2) the boss is at.
    enum sequence_step_id {
        SEQUENCE_STEP_TRAVEL_1_TO_SIDE = 33,
        SEQUENCE_STEP_TRAVEL_SIDE_TO_3 = 34,
        SEQUENCE_STEP_TRAVEL_3_TO_SIDE = 35,
        SEQUENCE_STEP_TRAVEL_SIDE_TO_1 = 36,
        SEQUENCE_STEP_LAUNCH_MINES = 37,
        SEQUENCE_STEP_SIDE_JUMP = 39,
        SEQUENCE_STEP_PHOTON_PADS = 40,
        SEQUENCE_STEP_BITE = 41,
        SEQUENCE_STEP_TENTACLE_VOLLEY = 42,
        SEQUENCE_STEP_ROLL_DIVE = 43,
        SEQUENCE_STEP_RESTART = 44,
    };

    // handle_intro_camera_state.
    enum intro_camera_step_id {
        INTRO_CAMERA_STEP_WAIT_UNUSED = 0, // 55 frames, then puts the body at its start point
        INTRO_CAMERA_STEP_MOTION = 1,      // the enter motion, with ceiling junk falling, until it holds
        INTRO_CAMERA_STEP_START_MOVE = 2,  // switches to the forward motion and aims at position 0
        INTRO_CAMERA_STEP_MOVE = 3,        // swims to position 0
        INTRO_CAMERA_STEP_WAIT_CAMERA = 4, // until the scripted camera is done
        INTRO_CAMERA_STEP_DONE = 5,
    };

    // handle_position_travel_state.
    enum travel_step_id {
        TRAVEL_STEP_MOVE = 0, // until the route's update says it arrived
        TRAVEL_STEP_DONE = 1,
    };

    // handle_side_jump_state.
    enum side_jump_step_id {
        SIDE_JUMP_STEP_WAIT_BLEND = 0, // until the jump motion has blended in
        SIDE_JUMP_STEP_JUMP = 1,       // runs the side_jump_phase_id values
        SIDE_JUMP_STEP_DONE = 2,
    };

    // handle_forward_jump_state.
    enum forward_jump_step_id {
        FORWARD_JUMP_STEP_FALL_BACK = 0,  // drifts back for 20 frames, then starts the jump motion
        FORWARD_JUMP_STEP_WAIT_BLEND = 1, // until the jump motion has blended in
        FORWARD_JUMP_STEP_JUMP = 2,       // runs the forward_jump_phase_id values
        FORWARD_JUMP_STEP_DONE = 3,
    };

    // handle_bite_state. The bite motion chains into its loop motion, which is what ends the mode.
    enum bite_step_id {
        BITE_STEP_WAIT = 0,       // 10 frames, then starts the bite motion
        BITE_STEP_WAIT_BLEND = 1, // until the bite motion has blended in
        BITE_STEP_FALL_BACK = 2,  // to motion frame 6: keeps drifting back
        BITE_STEP_CLOSE_IN = 3,   // to frame 13: moves in to x 100 on its side
        BITE_STEP_RISE = 4,       // to frame 20: back out to x 135, lifting the body
        BITE_STEP_ROLL = 5,       // to frame 25: in to x 100 again while rolling; ends in the shake and tunnel sway
        BITE_STEP_HOLD = 6,       // stays there with the tentacles raised
    };

    // handle_tentacle_volley_state.
    enum tentacle_volley_step_id {
        TENTACLE_VOLLEY_STEP_WAIT = 0,      // 40 frames
        TENTACLE_VOLLEY_STEP_ATTACK = 1,    // one tentacle attacks per volley interval
        TENTACLE_VOLLEY_STEP_WAIT_REST = 2, // until every tentacle turns back to rest, or 600 frames
        TENTACLE_VOLLEY_STEP_DONE = 3,
    };

    // handle_roll_dive_state.
    enum roll_dive_step_id {
        ROLL_DIVE_STEP_SINK = 0, // rolls over and sinks out of sight
        ROLL_DIVE_STEP_RISE = 1, // comes back up at its position, upright
        ROLL_DIVE_STEP_DONE = 2,
    };

    // handle_ceiling_pass_state.
    enum ceiling_pass_step_id {
        CEILING_PASS_STEP_SINK = 0,             // falls back and sinks out of sight
        CEILING_PASS_STEP_WAIT_BEFORE_PASS = 1, // 45 frames, then moves behind the raft, turned around
        CEILING_PASS_STEP_PASS = 2,             // swims over the raft, dropping ceiling junk
        CEILING_PASS_STEP_SINK_AFTER_PASS = 3,  // slows down and sinks out of sight again
        CEILING_PASS_STEP_WAIT_AFTER_PASS = 4,  // 45 frames, then moves to position 1 and requests the fog
        CEILING_PASS_STEP_RISE = 5,             // comes back up
        CEILING_PASS_STEP_DONE = 6,
    };

    // handle_laser_attack_state.
    enum laser_attack_step_id {
        LASER_ATTACK_STEP_WAIT = 0,    // 20 frames, then starts the beam motion and the laser light
        LASER_ATTACK_STEP_CHARGE = 1,  // the charge effect at the muzzle, to motion frame 13
        LASER_ATTACK_STEP_FIRE = 2,    // the beam grows to its full length, hitting what it reaches
        LASER_ATTACK_STEP_RECOVER = 3, // until the motion holds (at once in v2 mode)
        LASER_ATTACK_STEP_DONE = 4,
    };

    // handle_death_state.
    enum death_step_id {
        DEATH_STEP_MOTION = 0,     // the death motion to frame 100, with ceiling junk falling
        DEATH_STEP_BOB_UNUSED = 1, // bobs up and down
        DEATH_STEP_SINK = 2,       // sinks out of sight, then gives the cameras back
        DEATH_STEP_DONE = 3,
    };

    // The parts of the side jump (handle_side_jump_state's state_ints[1]), each starting at a frame of the jump motion.
    enum side_jump_phase_id {
        SIDE_JUMP_PHASE_FALL_BACK = 0,    // to frame 10: drifts back
        SIDE_JUMP_PHASE_SWING_OUT = 1,    // to frame 20: also moves sideways, away from the far side
        SIDE_JUMP_PHASE_CLOSE_IN = 2,     // to frame 28: turns towards the far side and catches up with the raft
        SIDE_JUMP_PHASE_LEAP = 3,         // to frame 45: the arc over the raft, with the motion slowed down
        SIDE_JUMP_PHASE_LAND = 4,         // to frame 46: comes down, starting the move back to its distance
        SIDE_JUMP_PHASE_MOVE_TO_SIDE = 5, // to frame 64: slides out to the far side's x
        SIDE_JUMP_PHASE_SETTLE = 6,       // until the move back arrives
    };

    // The parts of the forward jump (handle_forward_jump_state's state_ints[0]), each starting at a frame of the jump
    // motion.
    enum forward_jump_phase_id {
        FORWARD_JUMP_PHASE_FALL_BACK = 0, // to frame 10.5: keeps drifting back
        FORWARD_JUMP_PHASE_CLOSE_IN = 1,  // to frame 16: catches up with the raft
        FORWARD_JUMP_PHASE_LEAP = 2,      // to frame 22: the arc over the raft, with the motion slowed down
        FORWARD_JUMP_PHASE_LAND = 3,      // to frame 29: slows down, then moves ahead to position 1
        FORWARD_JUMP_PHASE_SETTLE = 4,    // as LAND, until the move arrives
    };

    // state_photon_pads' step (its state_ints[0]; state_step holds the joint that spawns the next pad).
    enum photon_pads_step_id {
        PHOTON_PADS_STEP_WAIT_BLEND = 0, // until the beam motion has blended in, then the first pad
        PHOTON_PADS_STEP_SPAWN = 1,      // the next joint spawns a pad as it comes up
        PHOTON_PADS_STEP_DONE = 2,
    };

    // The path handle_position_travel_state takes (its state_ints[0]), from the positions it travels between. A side
    // is position 0 or 2.
    enum travel_route_id {
        TRAVEL_ROUTE_3_TO_SIDE = 0, // init_route_3_to_side / update_route_3_to_side
        TRAVEL_ROUTE_SIDE_TO_1 = 1, // init_route_side_to_1 / update_route_side_to_1
        TRAVEL_ROUTE_1_TO_SIDE = 2, // init_route_1_to_side / update_route_1_to_side
        TRAVEL_ROUTE_SIDE_TO_3 = 3, // init_route_side_to_3 / update_route_side_to_3
    };

    // Values of travel_step_zx.
    enum travel_zx_step_id {
        TRAVEL_ZX_STEP_Z = 0,       // motion_z alone, for a set distance
        TRAVEL_ZX_STEP_Z_AND_X = 1, // motion_x too, until it arrives
        TRAVEL_ZX_STEP_DONE = 2,
    };

    // Values of travel_step_xz.
    enum travel_xz_step_id {
        TRAVEL_XZ_STEP_X = 0,            // motion_x alone, for a set distance
        TRAVEL_XZ_STEP_X_BACKING_UP = 1, // motion_x while motion_z runs backwards, for a set distance
        TRAVEL_XZ_STEP_SLOW_DOWN = 2,    // slows the swim motion
        TRAVEL_XZ_STEP_X_AND_Z = 3,      // motion_z too, until it arrives
        TRAVEL_XZ_STEP_DONE = 4,
    };

    // The rows of boss2_derolle_action_table (TObjMotion::requested_action), named after the motion file each one
    // plays.
    enum motion_id {
        MOTION_ENTER = 0,
        MOTION_FORWARD = 1,
        MOTION_FD02 = 2,
        MOTION_BEAM02 = 3,
        MOTION_FJUMP = 4,
        MOTION_RLJUMP = 5,
        MOTION_LRJUMP = 6,
        MOTION_R_BITE = 7,
        MOTION_L_BITE = 8,
        MOTION_BITE_RLOOP = 9,
        MOTION_BITE_LLOOP = 10,
        MOTION_SCATTER = 11,
        MOTION_BEAM_A = 12,
        MOTION_BEAM_B = 13,
        MOTION_BEAM_C = 14,
        MOTION_BEAMWAIT = 15,
        MOTION_DIE = 16,
        MOTION_COUNT = 17,
    };

    // The attack stats reload_stats_for_phase loads (the rows of battle_attack_params).
    enum stat_phase_id {
        STAT_PHASE_DEFAULT = 0,   // the boss's own attacks
        STAT_PHASE_CEIL_JUNK = 1, // a ceiling junk piece landing on a player (hit_with_ceil_junk_stats)
        STAT_PHASE_TENTACLE = 2,  // a tentacle's strike (emit_tentacle_hit_effect)
    };

    // Values of state_flags.
    enum state_flag_id {
        FLAG_HOLD_DEATH = 0x4,              // should_start_death stays false while set
        FLAG_SHELL_BROKEN = 0x8,            // hits drain body_hp
        FLAG_LASER_LIGHT_ON = 0x10,         // activate_laser_light / free_laser
        FLAG_BODY_BREAKUP_SPAWNED = 0x40,   // the shell flew off as a TBoss2BreakParts_Mask: render hides its nodes
        FLAG_BODY_BREAKUP_REQUESTED = 0x80, // the shell broke: run_task spawns the TBoss2BreakParts_Mask
        FLAG_LOOP_SOUND_CUES = 0x100,       // the looping sound restarts on motion frames 3 and 20
        FLAG_ALREADY_BEATEN = 0x8000,       // set from the stored object state: run_task removes the boss
    };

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
    virtual int run_demo_task();
    virtual void render_body();
    static TBoss2DeRolLe *get_instance();
    static TObjEnemy *create(EnemyPlacement *set_data);
    static void load_resources();
    static void reset_parts();
    void advance_phase_wrap();
    void backup_pos();
    // Plays sound id at pos as a persistent sound owned by owner.
    static s32 play_persistent_sound_at(s32 id, void *owner, Vec *pos);
    void disable_shell_bodies();
    s32 update_route_side_to_1();
    void init_route_1_to_side();
    s32 update_route_1_to_side();
    void init_route_side_to_3();
    s32 update_route_side_to_3();
    void init_route_3_to_side();
    s32 update_route_3_to_side();
    void spawn_photon_pad(s32 joint, s32 level);
    void calc_offset_position();
    void activate_laser_light();
    void free_laser();
    void apply_hp_damage_with_sound(s32 damage, u16);
    void break_shell();
    static void spawn_offset_particle(Vec *position, f32 height, f32 distance);
    void set_state_and_send(s32 state);
    s32 should_start_death();
    void start_death_sequence(); // if should_start_death: the death or deep-sink state, unless one runs (inferred name)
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
    void reload_stats_for_phase(stat_phase_id kind);
    void set_move_target_point(s32 index);
    void update_angle();
    void init_route_side_to_1();
    void state_photon_pads(u32 reason, s32 position);
    void state_launch_mines(u32 reason, s32 state);
    void state_ceiling_attack(u32 reason);
    void spawn_ceil_junk(Vec *pos);
    void update_particle_ctrls();
    void release_splash_particles(TParticleCtrl *ctrl);
    void update_sound_origins_and_loop();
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
    static void forward_ceil_junk_hit(TObjAction *victim);
    // The parameter block's attack powers and shell hp, for the parts the boss spawns.
    static f32 get_bullet_power();
    static f32 get_mine_power();
    static s32 get_shell_max_hp();
    void hit_with_ceil_junk_stats(TObjAction *victim);
    void emit_tentacle_hit_effect(Vec *pos);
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
    s32 state_flags;                   // state_flag_id
    stat_phase_id stat_phase;          // the stat phase reload_stats_for_phase restores after a hit
    s32 debug_pad_active;              // handle_debug_pad_input drives the boss from debug_pad when set
    ControllerInputContext *debug_pad; // controller_input_state.controllers[1]
    s32 pad_3D0;
    s32 action_index;   // the action sequence step, sent in the 6x13/6x14 packets
    TObject part_group; // parent of the tentacles, mines, fin and laser light
    boss_run_mode run_mode;
    Vec node_positions[20];  // the derolle_position_node_ids nodes, recorded while the body draws
    Vec part_points[4];      // derolle_part_transform_template placed on node 0x33; [1] made relative to [0]
    Vec sound_origins[3];    // project_sound_origin_from_camera of position and node 18, and their midpoint
    s32 loop_sound_frames;   // frames the body's looping sound has played (update_sound_origins_and_loop)
    Vec joint_positions[10]; // one per TBoss2Joint in joints
    s32 pad_5B8[10];
    TBoss2Joint *joints[10];
    NJS_ARGB body_color;       // white; copied to derolle_capture_color while the body draws
    GC_Mtx *node_matrices;     // 12 matrices of nodes 0x4D-0x58, recorded while the body draws
    GC_Mtx *tentacle_matrices; // one per tentacle root
    TBoss2Tentacle *tentacles[4];
    TBoss2Mine1 *mines[5];
    TBoss2Mine2 *target_mines[3]; // launched at the target (init_launch)
    TBoss2Fin *fin;
    s32 position_index;
    s32 next_position_index;          // where the running move ends; it becomes position_index
    travel_zx_step_id travel_step_zx; // step of the moves that run motion_z, then motion_x
    travel_xz_step_id travel_step_xz; // step of the moves that run motion_x, then motion_z
    TBoss2MotionProfile motion_x;     // drives position.x (TBoss7DeRolLeC's motion_x)
    TBoss2MotionProfile motion_z;     // drives position.z
    f32 height_offset;                // body height the render matrix is translated by (render)
    s32 body_max_hp;                  // de_rol_le_movement_params[0]->body_hp
    s32 body_hp;                      // drained by hits after the shell breaks; at 0 should_start_death is true
    // Drained by hits while the shell is whole; at 0 the shell breaks (FLAG_SHELL_BROKEN |
    // FLAG_BODY_BREAKUP_REQUESTED).
    s32 shell_hp;
    s32 photon_pad_level; // 0-2, cycled by state_photon_pads; TBoss2PhotonPad's level
    TBoss2LaserLight *laser_light;
    Vec laser_light_pos; // the position the laser light follows
    AreaAttackHistory *attack_history;
    TBoss2LaserTracePtcl *hit_trail;      // ring trail of the laser's hit point (limit 6, effect 0x124)
    TBoss2LaserTracePtcl *hit_trail_long; // the same with limit 15, effect 0x125
    f32 pulse_phase;                      // 0..2, advanced by pulse_speed (advance_phase_wrap)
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
    static ActorParamBlock *battle_resistance_params[1];
    static player_stats *battle_stats_params[1];
    static AttackParams *battle_attack_params[3];
    static const Vec position_point_table[4];
    static Vec mine_ground_targets[5];
    static s32 attack_param_ids[3];
};

LAYOUT_ASSERT(TBoss2DeRolLe_size, sizeof(TBoss2DeRolLe) == 0x75C);
void derolle_capture_node_points(NJS_OBJECT *);
void derolle_begin_node_capture(TBoss2DeRolLe *boss);
void handle_6x13_de_rol_le_boss_actions(game_subcommand *subcommand);
void handle_6x14_de_rol_le_boss_actions_with_target(game_subcommand *subcommand);
s32 play_sound(s32 id, Vec *position);

#endif
