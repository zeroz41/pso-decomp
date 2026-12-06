#ifndef PSO_UI_TCHARSAVESEQUENCE_H
#define PSO_UI_TCHARSAVESEQUENCE_H
#include "types.h"
#include "pso/system/task/TObject.h"

class TCheckMemoryCard;
struct TWindowMenu;
struct TWindowMessage;

// TCharSaveSequence::state: the index of run_task's handler table. The RETRY states run handle_retry_menu after an
// error message.
enum char_save_state_id {
    CHAR_SAVE_START_CARD_CHECK = 0,      // start_check_memory_card
    CHAR_SAVE_WAIT_CARD_CHECK = 1,       // wait_card_check
    CHAR_SAVE_START_CHARACTER_READ = 2,  // start_character_read
    CHAR_SAVE_LOAD_RESULT = 3,           // handle_load_result
    CHAR_SAVE_START_CHARACTER_WRITE = 4, // update_select_state: start_character_file_write
    CHAR_SAVE_WAIT_CHARACTER_WRITE = 5,  // wait_character_file_write
    CHAR_SAVE_CHECK_MEMCARD_SPACE = 6,   // check_memcard_space: room for the Guild Card file
    CHAR_SAVE_SETUP = 7,                 // update_setup
    CHAR_SAVE_PLAYER_LOAD = 8,           // handle_player_load
    CHAR_SAVE_RETRY_UNUSED = 9,          // handle_retry_menu
    CHAR_SAVE_RETRY_NO_SPACE = 10,       // "... requires: 1 file and 10 blocks to create Guild Card File."
    CHAR_SAVE_RETRY_MISSING_FILE = 11,   // report_missing_file; also a corrupt character file
    CHAR_SAVE_RETRY_SAVE_MISMATCH = 12,  // the character file is not the one this game started with
    CHAR_SAVE_RETRY_SAVE_FAILED = 13,    // "Attempt to save was unsuccessful."
    CHAR_SAVE_DESTROY = 14,              // queue_destruction; set when the scene fades out
    CHAR_SAVE_STATE_COUNT = 15,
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
    s32 state;            // run_task's handler index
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
