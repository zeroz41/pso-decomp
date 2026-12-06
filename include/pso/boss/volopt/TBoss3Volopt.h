#ifndef PSO_BOSS_VOLOPT_TBOSS3VOLOPT_H
#define PSO_BOSS_VOLOPT_TBOSS3VOLOPT_H

#include "types.h"
#include "pso/boss/volopt/VoloptWalls.h"
#include "pso/network/protocol/protocol_types.h"
#include <dolphin/mtx.h>
#include "pso/enemy/TObjEnemyCustom.h"

struct BmlResource;
class TBreakUpMdlData;
struct BreakUpParamRow;
struct GinjaTextureList;
class TBoss3VoloptCore;
struct TObjPlayer;
struct VoloptPhase2Message;

// The 6x15 actions, named after what handle_6x15_vol_opt_boss_actions starts
// (for the P02 ones, the mode the called member requests).
enum volopt_boss_action {
    VOLOPT_ACTION_MOVE_CORE = 0,
    VOLOPT_ACTION_RELEASE_CORE = 1,
    VOLOPT_ACTION_HIRAISIN_START_ATTACK = 2,
    VOLOPT_ACTION_P02_BACK_ATTACK = 3,
    VOLOPT_ACTION_P02_ATTACK = 4,
    VOLOPT_ACTION_P02_PILLAR_HEAL = 5,
    VOLOPT_ACTION_P02_FRONT_ATTACK = 6,
    VOLOPT_ACTION_P02_RING_ATTACK = 7,
};

// The 6x15 Vol Opt boss action message: action selects what the part with the
// matching id does (see handle_6x15_vol_opt_boss_actions).
struct TBoss3VoloptActionPacket {
    G_EntityIDHeader header;
    s16 action;
    u16 target_id;
    s16 param;
    s16 moves;

    void init();
    void swap();
    void send();
};

// The 6x16 message: the shuffled P01 order and how many of them to make primary.
struct TBoss3VoloptTargetsPacket {
    G_EntityIDHeader header;
    s8 order[VOLOPT_WALL_COUNT];
    s16 count;

    void init();
    void swap();
    void send();
};

// The 6x84 message: the 6x16 targets plus the technique the primary P01s cast.
struct TBoss3VoloptAttackPacket {
    G_EntityIDHeader header;
    s8 order[VOLOPT_WALL_COUNT];
    s16 count;
    s16 tech;
    s16 reserved;

    void init();
    void swap();
    void send();
};

// The 6x17 message: moves the entity id to pos facing rotation_y.
struct TBoss3VoloptPositionPacket {
    G_EntityIDHeader header;
    Vec pos;
    s32 rotation_y;

    void init();
    void swap();
    void send();
};

// The modes, named after their handlers in dispatch_mode.
enum TBoss3Volopt_mode {
    VOLOPT_MODE_SPAWN_PARTS = 0,
    VOLOPT_MODE_INTRO_CUTSCENE = 1,
    VOLOPT_MODE_PHASE1 = 2,
    VOLOPT_MODE_PHASE2_INTRO = 3,
    VOLOPT_MODE_PHASE2 = 4,
    VOLOPT_MODE_DEAD = 5,
};

// The steps of each mode's handler in TObjEnemyCustom::state, after ENEMY_CUSTOM_STATE_ENTER.

// update_intro_cutscene.
enum TBoss3Volopt_intro_cutscene_step {
    VOLOPT_INTRO_CUTSCENE_STEP_HOLD_CAMERA = 1, // 210 frames on the scripted camera's first frame
    VOLOPT_INTRO_CUTSCENE_STEP_PLAY_CAMERA = 2, // until the scripted camera is done, then the core appears
    VOLOPT_INTRO_CUTSCENE_STEP_WAIT_CORE = 3,   // 90 frames
};

// update_phase1.
enum TBoss3Volopt_phase1_step {
    VOLOPT_PHASE1_STEP_FIGHT = 1,          // select_phase1_attack until every P01 is broken
    VOLOPT_PHASE1_STEP_START_SHAKE = 2,    // camera shake and rumble; the P01s stop and the core dies
    VOLOPT_PHASE1_STEP_SHAKE = 3,          // 150 frames of particles around the room
    VOLOPT_PHASE1_STEP_START_FADE_OUT = 4, // creates the TBoss3VoloptFadeOut
    VOLOPT_PHASE1_STEP_WAIT_FADE_OUT = 5,
};

// update_phase2_intro.
enum TBoss3Volopt_phase2_intro_step {
    VOLOPT_PHASE2_INTRO_STEP_WAIT_FADE_IN = 1,
    VOLOPT_PHASE2_INTRO_STEP_HOLD_CAMERA = 2,  // 150 frames on the fixed camera pose
    VOLOPT_PHASE2_INTRO_STEP_START_CAMERA = 3, // starts the scripted camera
    VOLOPT_PHASE2_INTRO_STEP_PLAY_CAMERA = 4,  // until it is done
};

// TBoss3Volopt::attack_step in phase 1 (select_phase1_attack): the core moves to a wall, then the P01s attack until
// a primary one is hit or broken or two rounds have gone, and the core is released.
enum TBoss3Volopt_phase1_attack_step {
    VOLOPT_PHASE1_ATTACK_STEP_MOVE_CORE = 0,
    VOLOPT_PHASE1_ATTACK_STEP_WAIT_CORE = 1,
    VOLOPT_PHASE1_ATTACK_STEP_RESET_TRIES = 2,
    VOLOPT_PHASE1_ATTACK_STEP_P01_ATTACK = 3,
};

// TBoss3Volopt::attack_step in phase 2 (select_phase2_attack), named after the P02 action each step sends.
enum TBoss3Volopt_phase2_attack_step {
    VOLOPT_PHASE2_ATTACK_STEP_NONE = -1, // select_phase2_attack before its roll picks one
    VOLOPT_PHASE2_ATTACK_STEP_BACK_ATTACK = 0,
    VOLOPT_PHASE2_ATTACK_STEP_ATTACK = 1,
    VOLOPT_PHASE2_ATTACK_STEP_PILLAR_HEAL = 2,
    VOLOPT_PHASE2_ATTACK_STEP_FRONT_ATTACK = 3,
    VOLOPT_PHASE2_ATTACK_STEP_RING_ATTACK = 4,
};

// volopt_p01_tech: the technique the primary P01s cast (TBoss3VoloptP01::cast_tech_on_players). The 6x84 message
// sets it; the 6x16 message (ver.1) has none.
enum volopt_p01_tech_id {
    VOLOPT_P01_TECH_NONE = -1,
    VOLOPT_P01_TECH_GIZONDE = 0,
    VOLOPT_P01_TECH_FOIE = 1,
    VOLOPT_P01_TECH_GIBARTA = 2,
    VOLOPT_P01_TECH_COUNT = 3,
};

struct TBoss3Volopt : public TObjEnemyCustom {
    TBoss3Volopt(EnemyPlacement *set_data);
    virtual ~TBoss3Volopt();
    virtual void render();
    virtual void run_task();

    static void *create(EnemyPlacement *set_data);
    static void free_parts();
    static void load_resources();

    static u16 find_strongest_player();
    static u16 find_random_player();
    static s32 collect_candidate_players();
    static void update_phase();
    static void stop_rumble();
    static void start_rumble();
    static BOOL is_death_active();
    static void send_position(TObjPlayer *player, Vec *pos, s32 rotation_y);
    static void push_actors_out(s32 phase2);
    static void set_camera_focus(Vec *pos);
    static Vec *get_camera_focus();
    static void set_primary_p01s(s32 count);
    s32 shuffle_p01_order();
    BOOL is_dead();
    BOOL are_p01s_broken();
    static BOOL is_p02_idle();
    static BOOL are_p01s_idle();
    void spawn_parts();
    void update_phase2();
    void update_phase2_intro();
    void update_phase1();
    void update_intro_cutscene();
    void start_phase2();
    void start_phase1();
    void select_phase2_attack();
    void select_phase1_attack();
    static void move_to_arena(s32 phase2);
    void dispatch_mode();
    static BOOL is_v2_mode();
    s32 get_part_group(s32 index);
    u16 get_part_id(s32 index);
    u16 find_attack_target();

    // Defined in other units; most are helpers of other classes filed under
    // TBoss3Volopt.
    void create_cage(u16 target_id);

    u8 pad_38C[0x18];
    s32 core_slot;
    s32 in_phase2;
    u8 pad_3AC[0x10];
    u32 pad_3bc;
    u8 pad_3C0[0x20];
    s32 pad_3e0;
    u8 pad_3E4[0xC];
    s16 attack_step;
    s16 attack_delay;
    s16 pad_3f4;
    u8 pad_3F6[0x2];
    s16 breakup_tries;
    s16 pad_3fa;
    s16 max_targets;
    u8 pad_3FE[0x2];
    s32 pad_400;
    s32 attack_count;

    static TObjPlayer *candidate_players[5];
};

LAYOUT_ASSERT(TBoss3Volopt_size, sizeof(TBoss3Volopt) == 0x408);

void handle_6x85_vol_opt_phase2_boss_actions(VoloptPhase2Message *message);
void handle_6x84_vol_opt_boss_actions(TBoss3VoloptAttackPacket *packet);
void handle_6x17_set_entity_position_and_angle(TBoss3VoloptPositionPacket *packet);
void handle_6x16_vol_opt_boss_actions(TBoss3VoloptTargetsPacket *packet);
void handle_6x15_vol_opt_boss_actions(TBoss3VoloptActionPacket *packet);
void clear_volopt_cage_flag();

extern u16 volopt_cage_id;
extern s32 volopt_cage_group;
extern u16 volopt_p02_id;
extern u16 volopt_hiraisin_id;
extern u16 volopt_core_id;
extern BmlResource *boss3_volopt_resources;
extern s32 vol_opt_active_hit_zone;
extern u16 boss3_volopt_monitor_base_actor_id;
extern s32 volopt_death_active;
extern s32 volopt_breakup_flag;
extern s32 volopt_resources_loaded;
extern s32 boss3_volopt_cage_flag;
extern s32 volopt_p01_tech;
extern Vec boss3_volopt_spawn_pos;

// Camera offsets for the follow camera, from TLobby's shared parameter tables.
struct VoloptCameraParams {
    f32 target_z;
    f32 target_y;
    f32 position_z;
    f32 position_y;
    u8 pad_10[0x8];
    s32 enabled;
};

#endif
