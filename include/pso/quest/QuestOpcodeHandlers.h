#ifndef PSO_QUEST_QUESTOPCODEHANDLERS_H
#define PSO_QUEST_QUESTOPCODEHANDLERS_H

#include "types.h"
#include "pso/quest/QuestVm.h"
#include "pso/system/NinjaTypes.h"
#include "pso/map/Episode.h"
#include "pso/system/GbaDownloadRuntime.h"

struct TItemData;
struct TObjPlayer;
struct TObjNpcBase;

int is_player_in_service_hold(TObjPlayer *p);
int is_player_guarding(TObjPlayer *p);
int is_player_using_photon_blast(TObjPlayer *p);
int is_player_casting_technique(TObjPlayer *p);
int is_player_attacking(TObjPlayer *p);
int is_player_idle(TObjPlayer *p);
void gba_set_identifiers(int a0, int a1);
gba_download_state_id get_gba_download_state(void);
void set_screen_bw(void);
void clear_lobby_count(void);
void set_ult_map(void);
void override_warp_dest_floor(void);
void disable_quest_warp(void);
// The quest opcode masterkey_on sets door_masterkey_on.
void enable_door_masterkey(void);
void force_switch_doors_closed(void);
int quest_op_F822_stub(s32);
int quest_op_F821_stub(s32, s32, s32, TItemData *);
int quest_op_F822_split_screen_stub(s32);
int quest_op_F821_split_screen_stub(s32, s32, s32, TItemData *);
char *get_entered_item_name(void);
quest_suspend_reason dispatch_quest_opcode(void);
// Closes every window and item-name entry the running quest script opened.
void close_windows();
void enable_player_warp(TObjPlayer *p);
void disable_player_warp(TObjPlayer *p);
s32 get_npc_object_number(TObjNpcBase *npc);
s32 get_field_d4(void *p);

extern int quest_active_flag;

// Where the quest that is starting comes from: TQuestThread::create_by_mode reads its script there and
// setup_quest_list its floor sets. The counter sequences set it when they close.
enum quest_source_id {
    QUEST_SOURCE_NONE = 0,
    QUEST_SOURCE_OFFLINE_FILE = 1,         // the disc file the offline counter chose
    QUEST_SOURCE_ONLINE = 2,               // downloaded from the online counter
    QUEST_SOURCE_MEMCARD_DOWNLOAD = 3,     // a download quest file (TQuestListVM)
    QUEST_SOURCE_ONLINE_CHALLENGE = 4,     // online in challenge mode: rebuilds every floor's sets
    QUEST_SOURCE_OFFLINE_FILE_REFRESH = 5, // the offline file through refresh_quest_list
};

extern quest_source_id quest_source;

char *expand_message_substitutions(u8 *source, char *result);
// Hands a chat line the local player sent to the chat sensors and the sensor capture.
void capture_chat_sensor(char *message);

struct QuestCommand {
    const char *name;
    void (*fn)(void);
};

struct QuestCommandTable {
    QuestCommand e[12];
};

struct StartOrUpdateGbaJoybootTable {
    s32 w[5];
};

struct InitialFloorTable {
    u32 w[FLOOR_COUNT];
};

struct BaInitialFloorTable {
    u32 w[FLOOR_COUNT];
};

union IntFloat {
    s32 i;
    f32 f;
};

struct SetQuestBoardHandlerEntry {
    u8 name[32];
    s32 v;
};

struct VaCallPair {
    s32 a;
    s32 b;
};

// Size of the window disp_msg_qb opens.
extern NJS_POINT2 qb_message_window_size[];

struct QuestNpcVisualRecord {
    s32 value;
    u8 remaining[76];
};

void parse_message_tag();
void append_unit_list_name();
void append_card_window_text();
void append_default_string();

void append_color_code(s32 color);

s32 parse_color_code(char *s);

void append_float_value(s32 reg);

void append_int_param(s32 reg);

s8 read_byte_advance();

void clear_quest_vm_flag();

void suspend_quest_mission_manager();

int is_warning_aram_load_done();

int get_lobby_count();

void set_lobby_id(int a0);

void set_area_total(int a0);

#endif
