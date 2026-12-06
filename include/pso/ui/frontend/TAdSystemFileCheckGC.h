#ifndef PSO_UI_FRONTEND_TADSYSTEMFILECHECKGC_H
#define PSO_UI_FRONTEND_TADSYSTEMFILECHECKGC_H
#include "types.h"
#include "pso/system/task/TObject.h"

struct TWindowMessage;
struct TWindowMenu;

// TAdSystemFileCheckGC::state: the entry of multi_chg_game_mode_entry_table that is running. The scene offers to
// overwrite PSO 1&2 save files with PSO 1&2 Plus ones.
enum TAdSystemFileCheckGC_state {
    SYSTEM_FILE_CHECK_STATE_NONE = -1, // before the constructor picks the first state
    // Asks for a Memory Card in Slot A.
    SYSTEM_FILE_CHECK_STATE_NO_CARD = 0,
    // Loads the system file.
    SYSTEM_FILE_CHECK_STATE_LOAD_SYSTEM_FILE = 1,
    // After the load: only a PSO 1&2 character file (CARD_SAVE_CHECK_BAD_MAGIC) goes on to the notice.
    SYSTEM_FILE_CHECK_STATE_CHECK_CHARACTER_FILE = 2,
    // The overwrite notice: "Next Page" or the language switch.
    SYSTEM_FILE_CHECK_STATE_NOTICE_PAGE_1 = 3,
    // Its second page: YES / NO.
    SYSTEM_FILE_CHECK_STATE_NOTICE_PAGE_2 = 4,
    // "Are you sure?": YES / NO.
    SYSTEM_FILE_CHECK_STATE_CONFIRM = 5,
    // Shows "Saving." and writes the converted save.
    SYSTEM_FILE_CHECK_STATE_START_SAVE = 6,
    // Until the card is idle.
    SYSTEM_FILE_CHECK_STATE_WAIT_SAVE = 7,
    // Opens the title scene.
    SYSTEM_FILE_CHECK_STATE_OPEN_TITLE = 8,
    // Opens the time set scene (no card, or the card or its files are not usable).
    SYSTEM_FILE_CHECK_STATE_OPEN_TIME_SET = 9,
    // Closes the windows and reopens the notice in the other language.
    SYSTEM_FILE_CHECK_STATE_SWITCH_LANGUAGE = 10,
    SYSTEM_FILE_CHECK_STATE_COUNT = 11,
};

// What check_system_file_status reports about the Memory Card in Slot A (0 when all is well). Every one but
// CARD_BUSY sends the scene to the time set scene.
enum system_file_status {
    SYSTEM_FILE_STATUS_NO_CARD = 0x1,
    SYSTEM_FILE_STATUS_CARD_BUSY = 0x2,     // the card's last operation has not finished
    SYSTEM_FILE_STATUS_CARD_UNUSABLE = 0x4, // the card check fails
    SYSTEM_FILE_STATUS_FILES_MISSING = 0x8, // no character, guild card or system file
};

class TAdSystemFileCheckGC : public TObject {
public:
    TAdSystemFileCheckGC(TObject *object);
    virtual ~TAdSystemFileCheckGC();
    virtual void run_task();
    void close_windows_on_selection();
    s32 check_system_file_status();
    const char *get_system_file_check_text(s32 index, s32 text_set);
    void enter_state_10();
    void update_confirm_selection();
    void close_windows_and_cleanup();
    void update_card_confirm_selection();
    void close_windows_and_reopen();
    void close_window_30();
    void handle_menu_input();
    void create_back_objects();
    void enter_state_3();
    void update_mode_selection();
    void load_system_on_mode_default();
    s32 handle_mode_selection();
    void run_state_7();
    void enter_state_7();
    void update_mode_selection_and_save();
    void enter_state_6();
    void check_player_load_result();
    void enter_state_2();
    void request_scene_change_vt();
    void enter_state_9();
    void run_state_8();
    void enter_state_8();
    void set_state(TAdSystemFileCheckGC_state new_state);
    void confirm_mode_selection();
    void enter_state_0();
    void setup_mode_menu(s32 mode);
    void open_message_window(s32 index);
    void close_menu_window();

    TAdSystemFileCheckGC_state state; // the entry of multi_chg_game_mode_entry_table that is running
    s32 status;                       // what check_system_file_status reported
    s32 language;
    void *back;
    void *back_text;
    TWindowMessage *message_window;
    TWindowMenu *menu_window;
};

LAYOUT_ASSERT(TAdSystemFileCheckGC_size, sizeof(TAdSystemFileCheckGC) == 0x38);

typedef void (TAdSystemFileCheckGC::*TAdSystemFileCheckGCAction)();

// One entry per state: enter is called by set_state, task by run_task every frame.
struct TAdSystemFileCheckGCState {
    TAdSystemFileCheckGCAction enter;
    TAdSystemFileCheckGCAction task;
};

#endif
