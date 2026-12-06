#ifndef PSO_NPC_TOBJNPCBASE_H
#define PSO_NPC_TOBJNPCBASE_H

#include "types.h"

struct BmlMotionEntry;
#include "pso/enemy/TObjEnemy.h"

class TQuestThread;

// TObjNpcBase's mode (TObjChara::mode), named after the handlers run_task calls for it.
enum TObjNpcBase_mode {
    NPC_MODE_IDLE = 0,
    NPC_MODE_STANDING = 1,
    NPC_MODE_WANDERING = 2,
    NPC_MODE_CONVERSATION = 3,
    NPC_MODE_COUNT = 4,
};

// update_standing's phases: turn back to home_rotation_y if needed, then stand still.
enum TObjNpcBase_standing_phase {
    NPC_STANDING_START = 0,
    NPC_STANDING_STILL = 1,
    NPC_STANDING_TURN_HOME = 2,
};

// update_wandering's phases: pick a point around home_position, walk there, wait 120 frames. Phase 2 has a
// case but nothing enters it.
enum TObjNpcBase_wandering_phase {
    NPC_WANDERING_PICK_DESTINATION = 0,
    NPC_WANDERING_WALK = 1,
    NPC_WANDERING_PAUSE = 3,
};

// update_conversation's phases: turn to the player, start the conversation camera and the quest thread,
// wait for the thread to end, then go back to NPC_MODE_IDLE.
enum TObjNpcBase_conversation_phase {
    NPC_CONVERSATION_FACE_PLAYER = 0,
    NPC_CONVERSATION_BEGIN = 1,
    NPC_CONVERSATION_WAIT_QUEST_THREAD = 2,
    NPC_CONVERSATION_END = 3,
};

// The town NPCs' motion rows (request_action, requested_action): standing, and walking (also while turning to the
// player or back to home_rotation_y).
enum TObjNpcBase_motion {
    NPC_MOTION_STAND = 0,
    NPC_MOTION_WALK = 1,
};

struct TObjNpcBase : public TObjEnemy {
    TObjNpcBase(TObject *parent);
    virtual ~TObjNpcBase();
    virtual void run_task();
    virtual void render();
    virtual void interact(u16 client);
    virtual void update_idle();
    virtual void update_standing();
    virtual void update_wandering();
    virtual void update_conversation();
    virtual void apply_set_params(s32, s32);
    virtual void request_action(s32 action);
    virtual void debug_draw_talk();
    virtual void play_voice();
    virtual void vfunc_91();
    virtual void vfunc_92();
    virtual void draw_debug_info();
    void set_message_label(s32 label);
    void set_object_number(s32 number);
    virtual void run_move_action();
    virtual void run_idle_action();

    virtual s32 is_target_in_attack_range() {
        return 0;
    }

    virtual void refresh_target();
    u8 pad_374[0x10];
    s32 home_rotation_y; // rotation_y on setup; update_standing turns back to it
    s32 pad_388;
    s32 uses_area_flags;   // disp flags >= 1000: read from the area quest's registers
    s32 visible;           // the disp on/off quest registers allow drawing
    s32 draws_chunk_model; // lobby NPCs draw `model` as a chunk object
    f32 view_distance;
    f32 view_radius;
    s32 disp_on_flag;           // quest register that shows the NPC (0: always shown)
    s32 disp_off_flag;          // quest register that hides the NPC
    s32 message_label;          // quest label run on talk; <= 0 cannot be talked to
    s32 object_number;          // conversation camera / quest thread selector
    TQuestThread *quest_thread; // the conversation's running quest thread
    TObject *conversation_camera;
    static const char *class_name;
    static void load_resources();
    static void free_static();
    void setup_common();
};

extern player_stats npc_default_battle_stats;
extern EnemyMoveParams npc_movement_parameters;
extern CollisionBody npc_base_collision_body_desc;
// PlyMotionNpcTown.cpt, the walk/talk motions the town NPCs share.
extern BmlMotionEntry **npc_town_motion_data;
// The shared resource of the plain town NPCs (TObjNpcFemale, TObjNpcMale, TObjNpcFomarl); nothing assigns it.
extern u32 town_npc_shared_resource;

LAYOUT_ASSERT(NpcBaseHomeRotation, offsetof(TObjNpcBase, home_rotation_y) == 0x384);
LAYOUT_ASSERT(NpcBaseVisible, offsetof(TObjNpcBase, visible) == 0x390);
LAYOUT_ASSERT(NpcBaseViewDistance, offsetof(TObjNpcBase, view_distance) == 0x398);
LAYOUT_ASSERT(NpcBaseMessageLabel, offsetof(TObjNpcBase, message_label) == 0x3A8);
LAYOUT_ASSERT(NpcBaseConversationCamera, offsetof(TObjNpcBase, conversation_camera) == 0x3B4);
LAYOUT_ASSERT(NpcBaseSize, sizeof(TObjNpcBase) == 0x3B8);

#endif
