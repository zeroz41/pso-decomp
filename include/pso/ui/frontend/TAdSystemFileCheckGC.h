#ifndef PSO_UI_FRONTEND_TADSYSTEMFILECHECKGC_H
#define PSO_UI_FRONTEND_TADSYSTEMFILECHECKGC_H
#include "types.h"
#include "pso/system/task/TObject.h"

struct TWindowMessage;
struct TWindowMenu;
class TAdBackGC;
class TAdBackTxtGC;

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
    // state: the entry of system_file_check_state_table that is running. The scene offers to
    // overwrite PSO 1&2 save files with PSO 1&2 Plus ones.
    enum state_id {
        STATE_NONE = -1, // before the constructor picks the first state
        // Asks for a Memory Card in Slot A.
        STATE_NO_CARD = 0,
        // Loads the system file.
        STATE_LOAD_SYSTEM_FILE = 1,
        // After the load: only a PSO 1&2 character file (CARD_SAVE_CHECK_BAD_MAGIC) goes on to the notice.
        STATE_CHECK_CHARACTER_FILE = 2,
        // The overwrite notice: "Next Page" or the language switch.
        STATE_NOTICE_PAGE_1 = 3,
        // Its second page: YES / NO.
        STATE_NOTICE_PAGE_2 = 4,
        // "Are you sure?": YES / NO.
        STATE_CONFIRM = 5,
        // Shows "Saving." and writes the converted save.
        STATE_START_SAVE = 6,
        // Until the card is idle.
        STATE_WAIT_SAVE = 7,
        // Opens the title scene.
        STATE_OPEN_TITLE = 8,
        // Opens the time set scene (no card, or the card or its files are not usable).
        STATE_OPEN_TIME_SET = 9,
        // Closes the windows and reopens the notice in the other language.
        STATE_SWITCH_LANGUAGE = 10,
        STATE_COUNT = 11,
    };

    TAdSystemFileCheckGC(TObject *object);
    virtual ~TAdSystemFileCheckGC();
    virtual void run_task();
    void update_switch_language();
    s32 check_system_file_status();
    const char *get_system_file_check_text(s32 index, s32 text_set);
    void enter_switch_language();
    void update_confirm();
    void enter_confirm();
    void update_notice_page_2();
    void enter_notice_page_2();
    void close_windows();
    void update_notice_page_1();
    void create_back_objects();
    void enter_notice_page_1();
    void update_load_system_file();
    void enter_load_system_file();
    s32 leave_if_card_unusable();
    void update_wait_save();
    void enter_wait_save();
    void update_start_save();
    void enter_start_save();
    void update_check_character_file();
    void enter_check_character_file();
    void update_open_time_set();
    void enter_open_time_set();
    void update_open_title();
    void enter_open_title();
    void set_state(state_id new_state);
    void update_no_card();
    void enter_no_card();
    void setup_mode_menu(s32 mode);
    void open_message_window(s32 index);
    void close_menu_window();

    state_id state; // the entry of system_file_check_state_table that is running
    s32 status;     // what check_system_file_status reported
    s32 language;
    TAdBackGC *back;
    TAdBackTxtGC *back_text;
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
