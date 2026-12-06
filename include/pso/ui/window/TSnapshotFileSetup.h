#ifndef PSO_UI_WINDOW_TSNAPSHOTFILESETUP_H
#define PSO_UI_WINDOW_TSNAPSHOTFILESETUP_H
#include "types.h"
#include "pso/system/task/TObject.h"

// The option menu's Snapshot file check: asks to create the file on the Memory Card in Slot B and walks
// through the card errors (TEXT_GROUP_SNAPSHOT).
struct TWindowMessageYesNo;

// The prompts show TEXT_GROUP_SNAPSHOT entries; an OPEN_ or BEGIN_ state falls through to the state after it.
enum TSnapshotFileSetup_state {
    SNAPSHOT_FILE_SETUP_STATE_START = 0,
    SNAPSHOT_FILE_SETUP_STATE_OPEN_CREATE_PROMPT = 1,
    SNAPSHOT_FILE_SETUP_STATE_CREATE_PROMPT = 2, // "Would you like to create this file?"
    SNAPSHOT_FILE_SETUP_STATE_BEGIN_CARD_CHECK = 3,
    // Acts on what TObjBoss2Tunnel::save_snapshot finds on the card; A or B cancels.
    SNAPSHOT_FILE_SETUP_STATE_CARD_CHECK = 4,
    SNAPSHOT_FILE_SETUP_STATE_BEGIN_CREATE_FILE = 5, // "Creating new Snapshot file."
    SNAPSHOT_FILE_SETUP_STATE_CREATING_FILE = 6,
    SNAPSHOT_FILE_SETUP_STATE_OPEN_MANAGE_PROMPT = 7,
    SNAPSHOT_FILE_SETUP_STATE_MANAGE_PROMPT = 8, // insufficient space: "Would you like to manage your Memory Card?"
    SNAPSHOT_FILE_SETUP_STATE_OPEN_CORRUPT_FILE_PROMPT = 9,
    SNAPSHOT_FILE_SETUP_STATE_CORRUPT_FILE_PROMPT = 10, // "The Snapshot file in Slot B is corrupt and must be deleted."
    SNAPSHOT_FILE_SETUP_STATE_OPEN_FORMAT_PROMPT = 11,
    SNAPSHOT_FILE_SETUP_STATE_FORMAT_PROMPT = 12, // "Do you want to format?"
    SNAPSHOT_FILE_SETUP_STATE_START_FORMAT = 13,
    SNAPSHOT_FILE_SETUP_STATE_FORMATTING = 14,    // "Now Formatting."
    SNAPSHOT_FILE_SETUP_STATE_FORMAT_FAILED = 15, // "Formatting failed." until A or B
    SNAPSHOT_FILE_SETUP_STATE_DONE = 16,
};

enum TSnapshotFileSetup_result {
    SNAPSHOT_FILE_SETUP_NONE = 0,
    SNAPSHOT_FILE_SETUP_FILE_READY = 1,
    SNAPSHOT_FILE_SETUP_CANCELLED = 2,
    SNAPSHOT_FILE_SETUP_MANAGE_MEMORY_CARD = 3,
};

class TSnapshotFileSetup : public TObject {
public:
    TSnapshotFileSetup(TObject *parent);
    virtual ~TSnapshotFileSetup();
    TSnapshotFileSetup_result get_result();
    // yes_no: a Yes/No prompt instead of the option dialog.
    void open_confirm_dialog(const char *message, s32 yes_no);
    void set_option_and_confirm(s32 option, s32 yes_no);
    virtual void render();
    virtual void run_task();
    TSnapshotFileSetup_state state;
    s32 flags;
    TSnapshotFileSetup_result result;
    u32 shown_message; // the TEXT_GROUP_SNAPSHOT entry on screen
    TWindowMessageYesNo *message_window;
};

LAYOUT_ASSERT(TSnapshotFileSetup_size, sizeof(TSnapshotFileSetup) == 0x30);

// The floor resource callbacks (load, unload) that clear the lobby information board.
void reset_info_board_on_load();
void reset_info_board_on_unload();

#endif
