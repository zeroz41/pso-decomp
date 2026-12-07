#ifndef PSO_BOSS_BARBARAY_TBOSS7DEROLLEC_H
#define PSO_BOSS_BARBARAY_TBOSS7DEROLLEC_H

#include "types.h"
#include "pso/system/NinjaTypes.h"

struct game_subcommand;
struct NJS_OBJECT;
#include "pso/enemy/dd/TObjEneDD_ST.h"
#include "pso/system/task/TObject.h"
#include "pso/boss/derolle/TBoss2MotionProfile.h"
#include "pso/object/base/TObjMotion.h"
#include "pso/system/ControllerInputState.h"
#include <dolphin/mtx.h>

struct NJS_MOTION;
struct NJS_TEXLIST;
struct TBoss7Joint;
class TBoss7Tentacle;
class TBoss7LaserLight;
class AreaAttackHistory;
class TNodeMatrixRecorder;
class TParticleCtrl;
class TBoss7DeRolLeCLaserTrail;
struct G_BarbaRayBossActions_6xA9;
struct G_BarbaRayBossActions_6xAA;
struct TBoss7LaserPtcl;

// Boss parameter block 15 from dispatch_shared_handler_a.
struct TBoss7DeRolLeCParams {
    f32 laser_power;  // the laser hit's attack power (handle_laser_attack_state)
    f32 target_pos_y; // TBoss7PhotonBullet::get_target_pos_y
    u8 pad_08[0x10];
    s32 body_hp;      // TBoss7DeRolLeC::body_hp's start
    s32 shell_max_hp; // TBoss7Joint_get_shell_max_hp
    s32 shell_hp;     // TBoss7DeRolLeC::shell_hp's start
};

// The mode numbers, named after their handlers in dispatch_action. The numbers in the names are position slots
// (boss7_derolle_c_position_points: 0-4 at the surface, 5-9 the same points under water). SUBMERGE and EMERGE share
// one handler that moves between a point and the one under it; in all four action sequences they strictly alternate,
// SUBMERGE first. The crawfish spawns are named after their boss7_derolle_c_crawfish_position_sets row.
// SURFACE_1 runs SURFACE's handler with an argument of 1 that the handler ignores (De Rol Le's twin sets its tunnel
// flag by it); no action sequence uses it.
enum TBoss7DeRolLeC_mode {
    BARBA_RAY_MODE_OPENING = 0,
    BARBA_RAY_MODE_INTRO_CAMERA = 1,
    BARBA_RAY_MODE_DEBUG_PAD_INPUT = 2,
    BARBA_RAY_MODE_TRAVEL_0_TO_1 = 3,
    BARBA_RAY_MODE_SIDE_JUMP_0_TO_2 = 4,
    BARBA_RAY_MODE_TRAVEL_0_TO_3 = 5,
    BARBA_RAY_MODE_TRAVEL_1_TO_2 = 6,
    BARBA_RAY_MODE_TRAVEL_1_TO_0 = 8,
    BARBA_RAY_MODE_TRAVEL_2_TO_3 = 9,
    BARBA_RAY_MODE_SIDE_JUMP_2_TO_0 = 10,
    BARBA_RAY_MODE_TRAVEL_2_TO_1 = 11,
    BARBA_RAY_MODE_TRAVEL_3_TO_0 = 12,
    BARBA_RAY_MODE_FORWARD_JUMP = 13,
    BARBA_RAY_MODE_TRAVEL_3_TO_2 = 14,
    BARBA_RAY_MODE_PHOTON_PAD_SPAWN_AT_0 = 15,
    BARBA_RAY_MODE_PHOTON_PAD_SPAWN_AT_2 = 16,
    BARBA_RAY_MODE_BITE_AT_0 = 17,
    BARBA_RAY_MODE_BITE_AT_2 = 18,
    BARBA_RAY_MODE_TENTACLE_ATTACK_AT_0 = 19,
    BARBA_RAY_MODE_TENTACLE_ATTACK_AT_2 = 20,
    BARBA_RAY_MODE_ROLL_DIVE_AT_0 = 21,
    BARBA_RAY_MODE_ROLL_DIVE_AT_2 = 22,
    BARBA_RAY_MODE_CEILING_ATTACK = 23,
    BARBA_RAY_MODE_LASER_ATTACK = 24,
    BARBA_RAY_MODE_SURFACE = 25,
    BARBA_RAY_MODE_SURFACE_1 = 26,
    BARBA_RAY_MODE_DEEP_SINK = 27,
    BARBA_RAY_MODE_DEATH = 28,
    BARBA_RAY_MODE_DESPAWN = 29,
    BARBA_RAY_MODE_SUBMERGE = 40,
    BARBA_RAY_MODE_EMERGE = 41,
    BARBA_RAY_MODE_TRAVEL_6_TO_7 = 42,
    BARBA_RAY_MODE_TRAVEL_7_TO_8 = 43,
    BARBA_RAY_MODE_TRAVEL_8_TO_5 = 44,
    BARBA_RAY_MODE_TRAVEL_5_TO_6 = 45,
    BARBA_RAY_MODE_TRAVEL_6_TO_5 = 46,
    BARBA_RAY_MODE_TRAVEL_5_TO_8 = 47,
    BARBA_RAY_MODE_TRAVEL_8_TO_7 = 48,
    BARBA_RAY_MODE_TRAVEL_7_TO_6 = 49,
    BARBA_RAY_MODE_TRAVEL_6_TO_9 = 50,
    BARBA_RAY_MODE_TRAVEL_9_TO_8 = 51,
    BARBA_RAY_MODE_TRAVEL_8_TO_9 = 52,
    BARBA_RAY_MODE_TRAVEL_9_TO_6 = 53,
    BARBA_RAY_MODE_TRAVEL_5_TO_9 = 54,
    BARBA_RAY_MODE_TRAVEL_9_TO_7 = 55,
    BARBA_RAY_MODE_TRAVEL_7_TO_9 = 56,
    BARBA_RAY_MODE_TRAVEL_9_TO_5 = 57,
    BARBA_RAY_MODE_CRAWFISH_SPAWN_POS_X = 58,
    BARBA_RAY_MODE_CRAWFISH_SPAWN_NEG_X = 59,
    BARBA_RAY_MODE_CRAWFISH_SPAWN_POS_Z = 60,
    BARBA_RAY_MODE_CRAWFISH_SPAWN_NEG_Z = 61,
    BARBA_RAY_MODE_CRAWFISH_DRAIN = 62,
    BARBA_RAY_MODE_WAIT = 63,
    BARBA_RAY_MODE_TENTACLE_VOLLEY_AT_0 = 64,
    BARBA_RAY_MODE_TENTACLE_VOLLEY_AT_2 = 65,
    BARBA_RAY_MODE_RETRACT_TENTACLES = 66,
    BARBA_RAY_MODE_EXTEND_TENTACLES = 67,
    BARBA_RAY_MODE_TENTACLE_NEEDLE_BARRAGE = 68,
};

// Entries of the action sequences that advance_action_sequence turns into a mode: by a random pick, or by the side
// (position slot 0 or 2) the boss is at.
enum TBoss7DeRolLeC_sequence_step {
    BARBA_RAY_STEP_TRAVEL_1_TO_SIDE = 30,
    BARBA_RAY_STEP_TRAVEL_SIDE_TO_3 = 31,
    BARBA_RAY_STEP_TRAVEL_3_TO_SIDE = 32,
    BARBA_RAY_STEP_TRAVEL_SIDE_TO_1 = 33,
    BARBA_RAY_STEP_SIDE_JUMP = 35,
    BARBA_RAY_STEP_PHOTON_PAD_SPAWN = 36,
    BARBA_RAY_STEP_BITE = 37,
    BARBA_RAY_STEP_TENTACLE_ATTACK = 38,
    BARBA_RAY_STEP_ROLL_DIVE = 39,
    BARBA_RAY_STEP_RESTART = 69,
};

struct TBoss7DeRolLeC : public TObjEneDD_ST {
    TBoss7DeRolLeC(TObject *parent, EnemyPlacement *set_data);
    virtual ~TBoss7DeRolLeC();
    void update_projectile_spawns();
    virtual void run_task();
    virtual void render();
    virtual void dispatch_action(u32 state, s32 reason);
    void update_or_dispatch();
    void flee_if_disturbed();
    void set_state_and_send(s32 state);
    static NJS_TEXLIST *get_archive_textures();
    // set_texture_list(get_archive_textures()).
    static void set_archive_textures();
    // The live boss (boss7_joint_state).
    static TBoss7DeRolLeC *get_instance();
    static NJS_OBJECT *get_archive_model(s32 index);
    void emit_hit_effect(const Vec *position);
    s32 is_ready();              // name from the TBoss2DeRolLe twin
    void start_death_sequence(); // once is_ready: the death or deep-sink state, unless one runs (inferred name)
    void handle_position_travel_state(u32 event, s32 mode, s32 next_mode);
    void advance_action_sequence();
    // Resets the node-walk state that record_node_transforms advances during a draw.
    void reset_node_transforms();
    // Draw callback of the body model: counts the nodes and records the points and
    // matrices of the ones the boss tracks.
    static void record_node_transforms(NJS_OBJECT *node);
    void mark_hit_received();
    virtual void update_body_colliders();
    virtual void render_shadows();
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
    void sync_position_vectors();
    void update_wobble_angle();
    s32 is_all_parts_done();
    u32 update_anim_state();
    u32 update_phase_settling();
    u32 update_tail_anim_state();
    u32 update_phase_rising();
    void turn_on_laser_light();
    void turn_off_laser_light();
    void pick_random_target();
    void set_all_intangible();   // the body and its ten joints (inferred name)
    void clear_all_intangible(); // the body and its ten joints (inferred name)
    void apply_damage_and_set_effect(s32 damage, u16);
    void set_hooked_effect_target();
    void play_sound_at(s32 id, Vec *pos);
    void play_persistent_sound_at(s32 id, Vec *pos);
    void spawn_splash_particle(Vec *pos);
    void set_position_index(s32 index);
    void set_swim_direction(s32);
    f32 calc_node_height();
    void destroy_child();
    void update_attached_orientation();
    void handle_death_state(u32 event);
    void handle_despawn_state(u32 event);
    void handle_opening_state(u32 event);
    void handle_retract_tentacles_state(u32 event);
    void handle_extend_tentacles_state(u32 event);
    void handle_tentacle_needle_barrage_state(u32 event);
    void retract_all_tentacles();
    void extend_all_tentacles();
    void handle_surface_state(u32 event, s32); // undoes handle_deep_sink_state (inferred name)
    void handle_deep_sink_state(u32 event);
    void handle_crawfish_spawn_state(u32 event, s32 variant);
    void handle_crawfish_drain_state(u32 event);
    void handle_wait_state(u32 event);
    void spawn_photon_pad(s32 joint, s32 shot_level);
    void handle_photon_pad_spawn_state(u32 event, s32 position_index);
    void handle_ceiling_attack_state(u32 event);
    void calc_offset_position(); // name from the TBoss2DeRolLe twin: laser_light_pos = 30 units along the head axis
    void handle_laser_attack_state(u32 event);
    void handle_tentacle_attack_state(u32 event, s32 position_index);
    void handle_roll_dive_state(u32 event, s32 position_index);
    void position_travel_stub();
    void reload_stats_for_phase(s32 phase);
    void update_particle_ctrls();
    void release_splash_particles(TParticleCtrl *ctrl);
    // The ten joints' model nodes: save_joint_polygons keeps their polygon lists, hide_joint_polygons
    // clears one joint's pair while it draws, restore_joint_polygons puts them back.
    void save_joint_polygons();
    void hide_joint_polygons(s32 joint);
    void restore_joint_polygons();
    void calc_joint_positions();
    s16 find_free_crawfish_slot();
    void spawn_crawfish_child(s16 slot, const Vec *position, Angle3 *angle, s32 flags);
    void try_spawn_pattern_crawfish(s32 variant, s32 index);
    void handle_intro_camera_state(u32 event);
    void handle_debug_pad_input(u32 event); // name from the TBoss2DeRolLe twin; reads controller 2 (debug_pad)
    void handle_forward_jump_state(u32 event);
    void handle_bite_state(u32 event, s32 position_index);
    // 6xA9/6xAA receivers; names from the TBoss2DeRolLe twin (init_from_param, set_params)
    void init_from_param(G_BarbaRayBossActions_6xA9 *cmd);
    void set_params(G_BarbaRayBossActions_6xAA *cmd);
    // a particle at pos, lifted and pulled back along the camera's view (name from the TBoss2DeRolLe twin)
    static void spawn_offset_particle(const Vec *pos, f32 lift, f32 back);
    void reset_action_sequence(); // zeroes pad_6B0 and action_index (inferred name)
    void handle_side_jump_state(u32 event, s32 position_index, s32 next_index);
    void handle_tentacle_volley_state(u32 event, s32 position_index);
    CollisionBody collision_body; // copy of boss7_derolle_c_collision_body, the body's collision sphere
    Vec node_positions[20];       // the boss7_derolle_c_body_point_node_ids nodes, recorded while the body draws
    Vec part_points[4];           // boss7_derolle_c_part_points: [0] the head, [1] its axis (calc_offset_position)
    Vec sound_origins[3];         // project_sound_origin_from_camera of position and node 18, and their midpoint
    Vec joint_positions[10];      // one per TBoss7Joint in joints (field names from the TBoss2DeRolLe twin)
    s16 *joint_polygons[10];      // polygon lists of the boss7_derolle_c_joint_node_ids nodes, saved by the ctor
    s16 *shell_polygons[10];      // polygon lists of the boss7_derolle_c_shell_node_ids nodes
    TBoss7Joint *joints[10];
    TBoss7DeRolLeCParams *boss_params; // dispatch_shared_handler_a(15)
    ControllerInputContext *debug_pad; // controller_input_state.controllers[1], read by handle_debug_pad_input
    s32 state_flags;                   // 0x4, 0x8 shell broken, 0x40/0x80 breakup pieces, 0x8000 already beaten
    s32 stat_phase;                    // the stat phase reload_stats_for_phase restores after a hit
    TBoss2MotionProfile motion_x;      // drives position.x (handle_position_travel_state)
    TBoss2MotionProfile motion_y;      // drives position.y
    TBoss2MotionProfile motion_z;      // drives position.z
    TObject part_group;   // embedded task group: the ctor builds it with TObject(TObject *), run_task/render walk it
    s32 debug_pad_active; // run_task steps run_mode from debug_pad when set
    s32 pad_6B0;
    s32 action_index; // step in boss7_derolle_c_difficulty_actions[difficulty][], advanced by advance_action_sequence
    s32 run_mode;     // 0 runs the action sequence, 1 holds it (lobby not ready), 2 checks is_ready only
    s32 loop_sound_frames;     // frames the body's looping sound has played (update_projectile_spawns)
    s32 position_slot;         // the boss7_derolle_c_position_points point the body is at or leaves (inferred name)
    s32 next_position_slot;    // the boss7_derolle_c_position_points point it moves to (handle_position_travel_state)
    s32 travel_step_zx;        // step of the moves that run motion_z, then motion_x (update_anim_state)
    s32 motion_y_done;         // set once motion_y finishes the running move
    s32 travel_step_xz;        // step of the moves that run motion_x, then motion_z (update_phase_settling)
    GC_Mtx *node_matrices;     // 12 matrices, allocated by the ctor (freed by the destructor)
    GC_Mtx *tentacle_matrices; // 4 matrices, one per tentacle root (freed by the destructor)
    TBoss7Tentacle *tentacles[4]; // released by the destructor
    Vec body_offset;              // added to position for the body's model matrix (run_task)
    s32 body_max_hp;              // boss_params->body_hp
    s32 body_hp;                  // drained by hits once the shell is broken; at 0 is_ready turns true
    s32 shell_hp;                 // drained by hits while the shell is whole; at 0 set_hooked_effect_target breaks it
    s32 photon_pad_level;         // 0-2, cycled by handle_photon_pad_spawn_state; spawn_photon_pad's shot_level
    TBoss7LaserLight *laser_light;
    Vec laser_light_pos; // the position the laser light follows
    AreaAttackHistory *attack_history;
    TBoss7DeRolLeCLaserTrail *hit_trail;      // ring trail of the laser's hit point (limit 6, effect 0x208)
    TBoss7DeRolLeCLaserTrail *hit_trail_long; // the same with limit 15, effect 0x209
    s32 laser_shot_count;                     // laser shots since the state that clears it
    s32 state_step;                           // the running state's step (every state handler switches on it)
    s32 state_ints[6];                        // per-state scratch: each state handler gives them its own meaning
    f32 state_floats[10];                     // per-state scratch, as state_ints
    Vec state_vectors[2]; // the laser's aim (the target's position, or the origin) and the beam's hit point
    // the running state's emitter (0x161 on nodes 7/8 in handle_bite_state); released by the destructor
    TParticleCtrl *state_emitter;
    // splash emitters kept on the joints (update_particle_ctrls); released by the destructor
    TParticleCtrl *splash_ctrls[6];
    s32 splash_joint;         // when set, the joint the first splash pair moves to for one update
    TObject *crawfish_parent; // the group spawned crawfish are children of
    TBoss7LaserPtcl *laser_ptcl;
    TNodeMatrixRecorder *node_recorder; // walks the body model with record_node_transforms each run_task
    TParticleCtrl *aimed_emitter;       // effect 0x20F; destroy_child releases it, update_attached_orientation aims it
    // boss7_derolle_c_emitter_points: where aimed_emitter sits, and the point it is aimed away from
    Vec emitter_points[2];
    // client ids of the players handle_tentacle_needle_barrage_state sends a TBoss7TentacleNeedle under
    u16 needle_targets[4];
    static void load_resources();
    static void run_exit_callbacks();
    static void *create(EnemyPlacement *set_data);
    static const char *class_name;
    static const char class_name_string[];
};

LAYOUT_ASSERT(TBoss7DeRolLeCCollisionBody, offsetof(TBoss7DeRolLeC, collision_body) == 0x3C0);
LAYOUT_ASSERT(TBoss7DeRolLeCPartGroup, offsetof(TBoss7DeRolLeC, part_group) == 0x690);
LAYOUT_ASSERT(TBoss7DeRolLeCActionIndex, offsetof(TBoss7DeRolLeC, action_index) == 0x6B4);
LAYOUT_ASSERT(TBoss7DeRolLeCTentacleMatrices, offsetof(TBoss7DeRolLeC, tentacle_matrices) == 0x6D8);
LAYOUT_ASSERT(TBoss7DeRolLeCTentacles, offsetof(TBoss7DeRolLeC, tentacles) == 0x6DC);
LAYOUT_ASSERT(TBoss7DeRolLeCNodeRecorder, offsetof(TBoss7DeRolLeC, node_recorder) == 0x7AC);
LAYOUT_ASSERT(TBoss7DeRolLeC_size, sizeof(TBoss7DeRolLeC) == 0x7D4);

// Globals of the De Rol Le C translation unit.
// 11 empty nodes chained through child (evalflags 0xF, the last 0x1F); render hangs
// them under model node 0x4D in place of its own child while state_flags & 0x40.
extern NJS_OBJECT boss7_derolle_light_pool[11];

void boss7_run_task_stub(void);

// Functions defined in TBoss7DeRolLeC.cpp.
struct TObjEneDD;
s32 TBoss7Joint_get_shell_max_hp(void);
void handle_6xA9_barba_ray_boss_actions(game_subcommand *subcommand);
void handle_6xAA_barba_ray_boss_actions(game_subcommand *subcommand);
NJS_MOTION *get_boss7_motion(s32 kind);

// Load and release hooks run by run_load_callback_table / call_funcs_reverse.
struct Boss7LoadCallback {
    void (*load)(void);
    void (*release)(void);
};

// Step of a De Rol Le C action sequence: the action id and its parameter, a
// duration in seconds (the timer compares against param * 30) or the
// boss7_derolle_c_crawfish_patterns row of a crawfish spawn.
struct Boss7ActionStep {
    s32 action;
    s32 param;
};

// Spawns a crawfish in child slot `slot` unless one with that entity id is
// already alive.
struct CrawfishSlotOffset {
    s16 value;
};

#endif
