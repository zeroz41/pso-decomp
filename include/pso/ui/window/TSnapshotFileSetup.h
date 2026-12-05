#ifndef PSO_UI_WINDOW_TSNAPSHOTFILESETUP_H
#define PSO_UI_WINDOW_TSNAPSHOTFILESETUP_H
#include "types.h"
#include "pso/system/task/TObject.h"

// The option menu's Snapshot file check: asks to create the file on the Memory Card in Slot B and walks
// through the card errors (TEXT_GROUP_SNAPSHOT).
struct TWindowMessageYesNo;

class TSnapshotFileSetup : public TObject {
public:
    TSnapshotFileSetup(TObject *parent);
    virtual ~TSnapshotFileSetup();
    s32 get_result();
    // yes_no: a Yes/No prompt instead of the option dialog.
    void open_confirm_dialog(const char *message, s32 yes_no);
    void set_option_and_confirm(s32 option, s32 yes_no);
    virtual void render();
    virtual void run_task();
    s32 state;
    s32 flags;
    s32 result;        // 1 file ready, 2 cancelled, 3 manage the Memory Card
    u32 shown_message; // the TEXT_GROUP_SNAPSHOT entry on screen
    TWindowMessageYesNo *message_window;
};

LAYOUT_ASSERT(TSnapshotFileSetup_size, sizeof(TSnapshotFileSetup) == 0x30);

// The floor resource callbacks (load, unload) that clear the lobby information board.
void reset_info_board_on_load();
void reset_info_board_on_unload();

#endif
