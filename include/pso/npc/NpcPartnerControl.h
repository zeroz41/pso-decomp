#ifndef PSO_NPC_NPCPARTNERCONTROL_H
#define PSO_NPC_NPCPARTNERCONTROL_H

#include "types.h"
#include <dolphin/mtx.h>
#include "pso/system/task/TObject.h"

struct game_subcommand;

// G_NPCControl_6x69::command, named after the quest opcodes that send it (npc_crt, npc_stop, npc_play,
// npc_crtpk): create an NPC player, release one, hand every NPC to a new controller, create one in PK mode.
enum npc_control_command {
    NPC_CONTROL_CREATE = 0,
    NPC_CONTROL_STOP = 1,
    NPC_CONTROL_PLAY = 2,
    NPC_CONTROL_CREATE_PK = 3,
};

// apply_player_slot_status's status, named after the quest opcodes that pass it (qst_op_set_slot_poison ..
// qst_op_restore_tp): an ailment flag, a support technique cast on the player, or an HP/TP restore.
enum player_slot_status {
    PLAYER_SLOT_STATUS_POISON = 0,
    PLAYER_SLOT_STATUS_PARALYZE = 1,
    PLAYER_SLOT_STATUS_SHOCK = 2,
    PLAYER_SLOT_STATUS_FREEZE = 3,
    PLAYER_SLOT_STATUS_SLOW = 4,
    PLAYER_SLOT_STATUS_CONFUSE = 5,
    PLAYER_SLOT_STATUS_SHIFTA = 6,
    PLAYER_SLOT_STATUS_DEBAND = 7,
    PLAYER_SLOT_STATUS_JELLEN = 8,
    PLAYER_SLOT_STATUS_ZALURE = 9,
    PLAYER_SLOT_STATUS_RESTORE_HP = 10,
    PLAYER_SLOT_STATUS_RESTORE_TP = 11,
};

// Spawns a TNpcPlayer partner for every client slot an NPC holds when the party
// area loads, and deletes the NPC players again when it is destroyed.
class TNpcPartnerSpawner : public TObject {
public:
    TNpcPartnerSpawner(TObject *parent);
    virtual ~TNpcPartnerSpawner();
    virtual void run_task();

    u32 partner_count; // partners the constructor created
};

LAYOUT_ASSERT(TNpcPartnerSpawner_size, sizeof(TNpcPartnerSpawner) == 0x20);

// partner_chatter_flags bits.
enum partner_chatter_flag {
    PARTNER_CHATTER_DISABLED = 0x2, // set by disable_partner_chatter: partners make no remarks
};

// The partner remark kinds, named after when the partner AI asks for them (TNpcPlayer::request_chatter)
// or the function that shows them. Quest scripts set their texts (set_partner_common_remark,
// set_partner_dialogue_override). Kinds 6, 10 and 21 (shown by show_partner_chatter_for_key) stay numbered.
enum partner_remark_kind {
    PARTNER_REMARK_SURROUNDED = 0,              // three or more enemies in range
    PARTNER_REMARK_SURROUNDED_HP_LOW = 1,       // the same with NPC_CONDITION_HP_LOW
    PARTNER_REMARK_CAST_OTHER_TECHNIQUE = 2,    // any other technique than the two CAST_ kinds below
    PARTNER_REMARK_TP_LOW = 3,                  // the attack technique leaves 20% TP or less
    PARTNER_REMARK_DEAD = 4,                    // the partner is dead
    PARTNER_REMARK_DEAD_LONG = 5,               // dead for 1024 frames
    PARTNER_REMARK_STUCK = 7,                   // NPC_AI_STUCK set
    PARTNER_REMARK_NO_CLEAR_TARGET = 8,         // NPC_AI_NO_CLEAR_TARGET set
    PARTNER_REMARK_LEADER_AILMENT = 9,          // the leader has NPC_CONDITION_STATUS_AILMENT
    PARTNER_REMARK_IDLE = 11,                   // TNpcPlayer::AI_STATE_IDLE for 5400 frames
    PARTNER_REMARK_LEADER_HP_LOW = 12,          // the leader has NPC_CONDITION_HP_LOW in combat
    PARTNER_REMARK_COMBO_FINISHED = 13,         // the third attack of a combo was sent
    PARTNER_REMARK_BIG_DAMAGE = 14,             // NPC_CONDITION_BIG_DAMAGE
    PARTNER_REMARK_MEDIUM_DAMAGE = 15,          // NPC_CONDITION_MEDIUM_DAMAGE
    PARTNER_REMARK_SMALL_DAMAGE = 16,           // any other HP loss
    PARTNER_REMARK_HEALED = 17,                 // NPC_CONDITION_HEALED
    PARTNER_REMARK_ROOM_CLEARED = 18,           // notify_partner_room_cleared
    PARTNER_REMARK_RECOVERING = 19,             // the partner goes to recover itself
    PARTNER_REMARK_CANNOT_RECOVER = 20,         // HP low and nothing to recover it with
    PARTNER_REMARK_CAST_SUPPORT_TECHNIQUE = 22, // resta or anti
    PARTNER_REMARK_CAST_ATTACK_TECHNIQUE = 23,  // foie, barta or zonde
    PARTNER_REMARK_UNSTUCK = 24,                // NPC_AI_STUCK cleared
    PARTNER_REMARK_COUNT = 25,
    PARTNER_REMARK_NONE = PARTNER_REMARK_COUNT, // no remark (chatter_id), a free PartnerDialogueSet slot
};

// The common partner remarks, one per remark kind; an empty text means none is set.
struct PartnerRemark {
    char text[54];
};

extern PartnerRemark npc_partner_dialogue_state[PARTNER_REMARK_COUNT];

// Custom partner remarks per player: up to six texts, each keyed by a remark kind (PARTNER_REMARK_NONE =
// free slot).
struct PartnerDialogueSet {
    const char *text[6];
    s32 kind[6];
};

extern PartnerDialogueSet partner_dialogue_table[4];

const char *get_partner_custom_text(s32 kind, u16 player);
void set_partner_dialogue_override(const char *text, s32 kind, u16 player);
void set_partner_common_remark(s32 kind, const char *text);
void show_partner_chatter_for_key(s16 key);
void quest_remove_npc_player(u16 client);

// Applies a player_slot_status to the player in client's slot.
void apply_player_slot_status(s32 client, u32 status);
// Where and facing which way the NPC partners arrive, per episode, when the player is sent back to the
// hospital (TObjPlayer::prepare_hospital_return) or to the hunter's guild (prepare_guild_return).
const Vec *get_npc_hospital_return_position();
s32 get_npc_hospital_return_yaw();
const Vec *get_npc_guild_return_position();
s32 get_npc_guild_return_yaw();

// The floor load and release callbacks of the partner dialogue state.
void init_partner_dialogue();
void release_partner_dialogue();

void clear_partner_dialogue_flags();
void notify_partner_room_cleared(s32 room);
void quest_player_look_at_partner(u16 src);
void quest_player_face_actor(u16 src, u16 dst);

void handle_6x69_npc_control(game_subcommand *subcommand);
void send_npc_create(s32 controller_id, s32 npc_type);
void send_npc_control_notify_players(s32 controller_id, s32 npc_client_id, s32 npc_type);
void create_default_companion(u16 leader, s32 appearance, Vec *pos, s32 heading);
void create_companion(u16 leader, u16 slot, s32 appearance, Vec *pos, s32 heading);
void send_npc_control_create(u16 controller_id, u16 npc_client_id, s32 npc_type, Vec *pos, s32 heading);
void send_npc_stop_6x69(s32 npc_client_id);
void send_npc_control_6x69(s32 controller_id);

void apply_to_battle_player_slot(u16 client, s16 photon_blast);
void end_camera_pan_for_client(u16 client);
void update_player_field(u16 client, s32 frames);
void reset_player_lobby_model(u16 client);
void send_inter_level_warp_all(s32 value);
void apply_to_players(s32 value, const Vec *pos, s32 heading);
void send_6x3e_to_all_players(const Vec *pos, s32 angle);
// Deletes every NPC player (control_state CONTROL_STATE_LOCAL_NPC) when the
// quest or the floor's objects are torn down.
void delete_npc_players();
// quest opcodes pl_pkon / pl_pkoff: send 6x1B / 6x1C for every player present.
void enable_pk_mode_for_all_players();
void disable_pk_mode_for_all_players();
void disable_partner_chatter();
void enable_partner_chatter();
void send_stop_at_position(u16 id, const Vec *pos, s32 angle);
void play_effect(int client);
void send_code_45_to_player(int client);
void send_warp_toward_player(u16 id, const Vec *destination);

#endif
