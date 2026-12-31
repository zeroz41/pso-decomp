#ifndef PSO_UI_FRONTEND_TADSINGLEPLYCHRSELECTGC_H
#define PSO_UI_FRONTEND_TADSINGLEPLYCHRSELECTGC_H

#include <stddef.h>
#include "types.h"
struct NJS_POINT2;
#include "pso/system/task/TObject.h"
#include "pso/ui/frontend/CardLoadSequenceState.h"
#include "pso/ui/frontend/CardSaveCheck.h"

struct CreationTextureCacheEntry;
struct disp_data_part2;
struct OSContext;
class TAdGuideTxtGC;
class TAdChrSelPlayerGC;
class TPlyCharData;
struct CharacterFile;
class TCMCharacter;
struct CharacterSaveRecord;
struct TItemData;

struct TAdChrSelASlotGC;
class TAdSelectCurGC;
class TWindowBase;
struct TWindowMenu;
struct TWindowMessageYesNo;
class TAdFadeGC;

struct GuildCardSaveData;

// The split-screen players' buffers: a TPlyCharData and a save record for each of players 0-3.
struct CharacterBufferTable {
    TPlyCharData *char_data[4];
    CharacterSaveRecord *records[4];
};

// The 0x11C bytes of the system card file (the part after the card header).
struct SystemSaveData {
    s32 fields_equal(SystemSaveData *other);
    u32 checksum;
    s16 music_stream_gain;
    s8 cue_stream_gain;
    s8 language;
    s32 clock_offset_frames;
    s16 udp_option;      // option menu "UDP Option": 0 auto, 1 on, 2 off
    s16 surround_sound;  // non-zero: sound output mode 2 over the OS stereo mode
    u8 event_flags[256]; // quest opcodes get_eventflag / set_eventflag
    u8 serial_number[8];
    s32 serial_seed;
};

LAYOUT_ASSERT(SystemSaveData_size, sizeof(SystemSaveData) == 0x11C);

struct TAdSinglePlyChrSelectGC : public TObject {
    // menu_choice: the lines of the character menu (create_chr_warp; texts 1-4 of
    // TEXT_GROUP_SINGLE_CHARACTER_SELECT). -1 before a line is chosen.
    enum menu_choice_id {
        MENU_CHOICE_CONFIRM,
        MENU_CHOICE_DRESSING_ROOM,
        MENU_CHOICE_CANCEL,
        MENU_CHOICE_RECREATE,
    };

    // state: the index into run_task's handler table.
    enum state_id {
        // Cleanup: closes every window, then waits for the slot window to be ready.
        STATE_WAIT_SLOT_WINDOW = 0,
        // Shows a slot message while the guild card file is corrupt.
        STATE_CHECK_GUILD_CARD_FILE = 1,
        // Loads the guild card file; shows a slot message while there is none.
        STATE_LOAD_GUILD_CARD_FILE = 2,
        // Until the card load sequence is idle.
        STATE_WAIT_GUILD_CARD_LOAD = 3,
        // Adds the four slot entries to the cursor.
        STATE_ADD_CURSOR_ENTRIES = 4,
        // handle_slot_selection.
        STATE_SELECT_SLOT = 5,
        // handle_menu_selection: the character menu (menu_choice_id).
        STATE_CHARACTER_MENU = 6,
        // Yes/no for a slot whose character was transferred; yes clears the slot and saves.
        STATE_TRANSFERRED_PROMPT = 7,
        // Yes/no for an empty slot.
        STATE_CREATE_CHARACTER_PROMPT = 8,
        // Yes/no before the dressing room.
        STATE_MESETA_PROMPT = 9,
        // Yes/no before recreating the character.
        STATE_REPLACE_PROMPT = 10,
        // B pressed: back to the previous scene after a few frames.
        STATE_BACK = 11,
        // Carries out menu_choice after a few frames.
        STATE_LEAVE = 12,
        STATE_COUNT = 13,
    };

    static const char *class_name;
    static s32 selection_index;
    explicit TAdSinglePlyChrSelectGC(TObject *parent);
    virtual ~TAdSinglePlyChrSelectGC();
    void clear_members();
    static s32 can_pay_fee();
    virtual void render();
    s32 state_timer;               // 0x1C  frames spent in the current state
    state_id state;                // 0x20  index into the run_task handler table
    state_id prev_state;           // 0x24
    TAdChrSelASlotGC *slot_window; // 0x28
    TAdSelectCurGC *cursor;        // 0x2C
    TAdChrSelPlayerGC *player;     // 0x30
    TAdGuideTxtGC *guide;          // 0x34
    static void try_load_system_file();
    static s32 wait_for_card_load(s32 chan);
    static u32 check_slot_flags(s32 slot, u32 mask);
    void cleanup();
    virtual void run_task();
    static s32 get_chr_select_state();
    static SystemSaveData *get_global_state();
    static GuildCardSaveData *get_state();
    static int get_game_mode();
    static void copy_name(s32 chan);
    static void set_card_disk_id(s32 chan);
    static s32 is_ready();
    // Battle results of the client's character record (CharacterSaveRecord::split_screen_battle
    // and online_battle), shown in the status window.
    static u16 get_split_fourth_place_count(int client);
    static u16 get_split_second_place_count(int client);
    static u16 get_split_third_place_count(int client);
    static u16 get_split_first_place_count(int client);
    static u16 get_online_disconnect_count(int client);
    static u16 get_online_fourth_place_count(int client);
    static u16 get_online_third_place_count(int client);
    static u16 get_online_second_place_count(int client);
    static u16 get_online_first_place_count(int client);
    static s32 load_player_by_slot(s32 chan);
    static s32 verify_system_file();
    static s32 load_save_from_card();
    static s32 verify_card_player_data();
    static s32 poll_memcard_status();
    static int get_selection();
    static void set_global_flags(s32 flags);
    static CharacterFile *get_instance();
    static void set_card_load_sequence_state(card_load_sequence_state_id state);
    static void set_save_slot(int a0);
    static void clear_flags(s32 flags);
    static u32 check_flag(s32 flags);
    static void set_state(int a0);
    static void set_chr_select_state(int a0);
    void *init_guild_card_tag();
    static s32 map_button_code(s32 code);
    static void render(void *self);
    TWindowMenu *create_chr_warp(const NJS_POINT2 *pos);
    void close_and_change_scene();
    void handle_card_select();
    void handle_card_select2();
    void update_card_input();
    void update();
    void handle_menu_selection();
    void handle_slot_selection();
    void finish_character_selection_transition();
    void add_cursor_entries();
    void wait_guild_card_load();
    void load_guild_card_file();
    void check_guild_card_file();
    static int get_flag_count();
    static int get_selected_count();
    static int get_data();
    TWindowMenu *chr_menu;           // 0x38  Confirm / Dressing Room / Cancel / Recreate menu of an occupied slot
    TWindowBase *card_check_message; // 0x3C  shown while the card is polled for the guild card file
    TWindowBase *card_load_message;  // 0x40  shown while the guild card file is read
    TWindowMessageYesNo *create_character_prompt; // 0x44  empty slot: create a character?
    TWindowMessageYesNo *yes_no_prompt;           // 0x48  transferred character confirmation
    TWindowMessageYesNo *meseta_prompt;           // 0x4C  MENU_CHOICE_DRESSING_ROOM, costs 10000 meseta
    TWindowMessageYesNo *replace_prompt;          // 0x50  MENU_CHOICE_RECREATE
    TAdFadeGC *fade_task;                         // 0x54
    s32 last_cursor_index;                        // 0x58
    s32 menu_choice;                              // 0x5C  menu_choice_id
    static void reset_quest_id();
    static void set_quest_download_server(int quest_download_server);
    static TPlyCharData *get_char_index(unsigned int index);
    static TPlyCharData *get_char_table_entry(int index);
    static void run_save_load_sequence();
    static s32 init();
    static s32 load_character_from_card(int);
    static s32 save_character_to_card();
    static s32 forward_to_global_instance(TItemData *item);
    static s32 increment_frame();
    static s32 get_player_count();
    static s32 save_online_character();
    static void reset_character_data();
    static s32 all_players_loaded();
    static void alloc_char_buffers();
    static s32 apply_loaded_character(int verify_only);
    static void build_default_save_file();
    static void build_save_file();
    static s32 check_page_cross(CharacterFile *src_file, int src_slot, CharacterFile *dst_file, int dst_slot);
    static void clear_load_buffers();
    static void clear_slot_body(int i);
    static void clear_slot_entry(int i);
    static s32 copy_character_to_slot(CharacterFile *src_file, int src_slot, CharacterFile *dst_file, int dst_slot);
    static void copy_chr_slots_from_request();
    static void encrypt_save_data(CharacterFile *file);
    static void create_instance();
    static s32 encrypt_and_save();
    static s32 encrypt_save_and_write();
    static s32 free();
    static s32 free_buffer();
    static void free_callbacks();
    static s32 free_data();
    static void increment_counter();
    static void increment_counters();
    static s32 init_and_register(CharacterFile *source);
    static void init_char_select_globals();
    static s32 load_character_from_card();
    static s32 load_chr_select_slot();
    static s32 load_player_data();
    static s32 load_pso_system(int chan);
    static s32 load_pso_system_slot();
    static s32 load_selected_char();
    static s32 load_selected_character();
    static void open_confirm_window();
    static void prepare_save_data();
    static void refresh_char_slots();
    static void release_all();
    static void render_frame();
    static void reset_save_header();
    static void save_character_file(int use_primary);
    static s32 setup_player_battle_ctrls();
    static s32 update_elapsed_time(CharacterSaveRecord *record);
    static s32 update_play_time();
    static s32 verify_save_checksum(int keep_on_mismatch);
    static void verify_save_checksum();
    static s32 write_encrypted_save();
    static void alloc_char_records(CharacterBufferTable *table);
    static s32 check_ready();
    static s32 check_slot_swap_allowed(CharacterFile *src_file, int src_slot, CharacterFile *dst_file, int dst_slot);
    static s32 check_system_load_result();
    static void clear_entry(int i);
    static s32 compare_save_headers(CharacterSaveRecord *record_a, CharacterSaveRecord *record_b, CharacterFile *file_a,
                                    CharacterFile *file_b);
    static void decrypt_char_data(CharacterFile *file);
    static void free_char_data_slots(CharacterBufferTable *table);
    static TPlyCharData *get_entry(int i);
    static int get_serial_seed();
    static s32 is_same_slot_entry(CharacterFile *src_file, int src_slot, CharacterFile *dst_file, int dst_slot);
    static s32 is_slot_active(unsigned int slot);
    static s32 load_character_and_wait();
    static s32 load_player_and_wait();
    static s32 load_system_file(s32 chan, s32 *out_value);
    static s32 load_system_file_blocking();
    static s32 load_system_file_flag();
    static s32 setup(int quest_download_server);
    static s32 start_load();
    static s32 swap_characters(s32 src_slot, s32 i);
    static s32 try_confirm_selection();
    static s32 try_move_char(int src_slot, int dst_slot);
};

LAYOUT_ASSERT(TAdSinglePlyChrSelectGC_size, sizeof(TAdSinglePlyChrSelectGC) == 0x60);
LAYOUT_ASSERT(TAdSinglePlyChrSelectGC_slot_window_offset, offsetof(TAdSinglePlyChrSelectGC, slot_window) == 0x28);
LAYOUT_ASSERT(TAdSinglePlyChrSelectGC_cursor_offset, offsetof(TAdSinglePlyChrSelectGC, cursor) == 0x2C);
LAYOUT_ASSERT(TAdSinglePlyChrSelectGC_player_offset, offsetof(TAdSinglePlyChrSelectGC, player) == 0x30);
LAYOUT_ASSERT(TAdSinglePlyChrSelectGC_guide_offset, offsetof(TAdSinglePlyChrSelectGC, guide) == 0x34);
LAYOUT_ASSERT(TAdSinglePlyChrSelectGC_menu_choice_offset, offsetof(TAdSinglePlyChrSelectGC, menu_choice) == 0x5C);

// Memory-card save state of the character select scene (.sbss of TAdSinglePlyChrSelectGC_CardSequence.cpp,
// in definition order). The buffers hold heap addresses as words: every test of them against 0 is a cmplwi.
extern CharacterFile *card_character_save_buffer;
extern CharacterFile *secondary_card_character_save_buffer;
extern TPlyCharData *selected_character_data;
extern CharacterSaveRecord *active_character_save_record;
extern GuildCardSaveData *guild_card_save_payload;
extern SystemSaveData *system_save_payload;

inline SystemSaveData *TAdSinglePlyChrSelectGC::get_global_state() {
    return system_save_payload;
}

extern SystemSaveData *secondary_card_system_save_payload;
extern card_load_sequence_state_id card_load_sequence_state;
extern s32 character_save_card_slot;
extern s32 card_load_channel;
extern s32 character_save_file_block_count;
extern s32 guild_card_save_file_block_count;
extern s32 system_save_card_channel;
extern s32 system_save_file_block_count;
extern u8 *character_save_file_buffer;
extern u8 *guild_card_save_file_buffer;
extern u8 *system_save_file_buffer;
extern s32 chr_select_scene_state;

// Checks the character file loaded from card slot A / B against the system file's card serial.
card_save_check check_slot_a_card_save(void);
card_save_check check_slot_b_card_save(void);
extern s32 chr_select_game_mode;
extern s32 chr_select_save_slot;

class TAdTitleTexGC;
struct NJS_POINT2;
void set_title_tex_positions(TAdTitleTexGC *title, const NJS_POINT2 *first, const NJS_POINT2 *second,
                             const NJS_POINT2 *third);

s32 get_guild_card_file_block_count(void);
// Loads and decrypts the slot A character file: copies its serial into serial and its access key into desc;
// 1 when the file's CRC32 holds.
s32 load_and_verify_character_save(char *serial_number, char *access_key);

inline int TAdSinglePlyChrSelectGC::get_selected_count() {
    return system_save_file_block_count;
}

inline int TAdSinglePlyChrSelectGC::get_flag_count() {
    return character_save_file_block_count;
}

inline GuildCardSaveData *TAdSinglePlyChrSelectGC::get_state() {
    return guild_card_save_payload;
}

// CodeWarrior: the original calls GuildCardEntry's generated constructor, which placement new reaches only past a null check.
#ifdef __MWERKS__
extern "C" {

// The generated GuildCardEntry constructor (emitted in TWindowSubComCard_CardSlots.cpp).
void *__ct__14GuildCardEntryFv(void *card);
}

inline void *TAdSinglePlyChrSelectGC::init_guild_card_tag() {
    __ct__14GuildCardEntryFv(this);
    return this;
}
#else
#include <new>
#include "pso/player/GuildCardEntry.h"

inline void *TAdSinglePlyChrSelectGC::init_guild_card_tag() {
    new (this) GuildCardEntry;
    return this;
}
#endif

#include "pso/ui/frontend/TAdSinglePlyChrSelectGC_Accessors.h"

#endif
