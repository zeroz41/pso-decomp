#ifndef PSO_NPC_TOBJNPCBASE_H
#define PSO_NPC_TOBJNPCBASE_H

#include "types.h"

struct BmlMotionEntry;
#include "pso/enemy/TObjEnemy.h"

class TQuestThread;

struct TObjNpcBase : public TObjEnemy {
    // TObjNpcBase's mode (TObjAction::mode), named after the handlers run_task calls for it. run_move_action picks
    // MODE_STANDING or MODE_WANDERING by variant, interact starts MODE_CONVERSATION with the local player and
    // run_idle_action returns to MODE_IDLE.
    enum mode_id {
        MODE_IDLE = 0,
        MODE_STANDING = 1,
        MODE_WANDERING = 2,
        MODE_CONVERSATION = 3,
        MODE_COUNT = 4,
    };

    // update_standing's phases: turn back to home_rotation_y if needed, then stand still.
    enum standing_phase_id {
        STANDING_START = 0,
        STANDING_STILL = 1,
        STANDING_TURN_HOME = 2,
    };

    // update_wandering's phases: pick a point around home_position, walk there, wait 120 frames. Phase 2 has a
    // case but nothing enters it.
    enum wandering_phase_id {
        WANDERING_PICK_DESTINATION = 0,
        WANDERING_WALK = 1,
        WANDERING_PAUSE = 3,
    };

    // update_conversation's phases: turn to the player, start the conversation camera and the quest thread,
    // wait for the thread to end, then go back to MODE_IDLE.
    enum conversation_phase_id {
        CONVERSATION_FACE_PLAYER = 0,
        CONVERSATION_BEGIN = 1,
        CONVERSATION_WAIT_QUEST_THREAD = 2,
        CONVERSATION_END = 3,
    };

    // object_number (set data param 4) of the story NPCs that talk through their own conversation camera. Numbers
    // 100-999 run a label of the quest script, numbers from 1000 one of the area's free-play script.
    enum object_number_id {
        OBJECT_NUMBER_PRINCIPAL_TYRELL = 1001,
        OBJECT_NUMBER_IRENE = 1002,
        OBJECT_NUMBER_PIONEER_HISTORY = 1003, // Principal's office: tells how Pioneer 1 and 2 came to Ragol
        OBJECT_NUMBER_NATASHA = 1050,
        OBJECT_NUMBER_DAN = 1051,
        OBJECT_NUMBER_ELLY = 1055,
    };

    // The town NPCs' motion rows (request_action, requested_action): standing, and walking (also while turning to the
    // player or back to home_rotation_y).
    enum motion_id {
        MOTION_STAND = 0,
        MOTION_WALK = 1,
    };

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
