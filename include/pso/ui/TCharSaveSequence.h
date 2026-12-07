#ifndef PSO_UI_TCHARSAVESEQUENCE_H
#define PSO_UI_TCHARSAVESEQUENCE_H
#include "types.h"
#include "pso/system/task/TObject.h"

class TCheckMemoryCard;
struct TWindowMenu;
struct TWindowMessage;

// The states of TCharSaveSequence, named after the handler run_task's table runs for each (RETRY_MENU and the four
// after it all run handle_retry_menu). The retry menus follow a full card (NO_SPACE), a missing character file or one
// that init_and_register refuses (NO_FILE), a save header that differs (HEADER_MISMATCH) and a failed card read or write
// (CARD_ERROR).
enum TCharSaveSequence_state {
    CHAR_SAVE_STATE_CHECK_MEMORY_CARD = 0,
    CHAR_SAVE_STATE_WAIT_CARD_CHECK = 1,
    CHAR_SAVE_STATE_CHARACTER_READ = 2,
    CHAR_SAVE_STATE_LOAD_RESULT = 3,
    CHAR_SAVE_STATE_START_FILE_WRITE = 4,
    CHAR_SAVE_STATE_WAIT_FILE_WRITE = 5,
    CHAR_SAVE_STATE_CHECK_MEMCARD_SPACE = 6,
    CHAR_SAVE_STATE_SETUP = 7,
    CHAR_SAVE_STATE_PLAYER_LOAD = 8,
    CHAR_SAVE_STATE_RETRY_MENU = 9,
    CHAR_SAVE_STATE_RETRY_NO_SPACE = 10,
    CHAR_SAVE_STATE_RETRY_NO_FILE = 11,
    CHAR_SAVE_STATE_RETRY_HEADER_MISMATCH = 12,
    CHAR_SAVE_STATE_RETRY_CARD_ERROR = 13,
    CHAR_SAVE_STATE_DESTROY = 14,
};

// Created under tl_01 by init_single_player_char_select_scene; run_task steps the single-player character
// select through a table of handlers indexed by state.
class TCharSaveSequence : public TObject {
public:
    TCharSaveSequence();
    virtual ~TCharSaveSequence();
    void alloc_download_buffer();
    void clear_buffer();
    void free_buffer();
    void report_missing_file();
    void queue_destruction();
    void handle_retry_menu();
    void handle_player_load();
    void update_setup();
    void check_memcard_space();
    void wait_character_file_write();
    void update_select_state();
    void handle_load_result();
    void start_character_read();
    void wait_card_check();
    void start_check_memory_card();
    void set_char_slots(s32 message, s32 sub_message);
    void close_window();
    void init_warp();
    void init_warps();
    void close_message_window();
    virtual void run_task();
    s32 download_buffer_size;
    void *download_buffer;
    s32 chr_select_state; // TAdSinglePlyChrSelectGC::get_chr_select_state() at construction
    s32 flag_count;       // TAdSinglePlyChrSelectGC::get_flag_count() at construction
    TCharSaveSequence_state state;
    s32 unk_30;
    s32 unk_34;
    TWindowMessage *message_window; // the handlers append lines to it
    TWindowMenu *menu;
    TCheckMemoryCard *check_memory_card;
};

LAYOUT_ASSERT(TCharSaveSequence_size, sizeof(TCharSaveSequence) == 0x44);

void on_chr_select_fade_out_done(TObject *fade);
void release_single_ply_chr_select_scene(void);
void init_single_player_char_select_scene(void);
void run_single_player_char_select_frame();
void seed_character_select_serial_rng(s32 seed);

void init_logo_state(s32 state);
void noop();

#endif
