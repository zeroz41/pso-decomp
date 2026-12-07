#ifndef PSO_UI_FRONTEND_TADPLAYERLOADGC_H
#define PSO_UI_FRONTEND_TADPLAYERLOADGC_H
#include "pso/system/task/TObject.h"
#include "types.h"
#include "pso/system/MemCardResult.h"
#include "pso/ui/frontend/CardCheckState.h"

struct CardSaveDescriptor;

// Memory-card watcher of the character-select screens: run_task steps through the probe,
// mount and file checks of slot A and, depending on mode, of slot B.
struct CardFileInfo;

class TAdPlayerLoadGC : public TObject {
public:
    // mode: which slots the creator has it check.
    enum mode_id {
        MODE_SLOT_A,        // slot A only
        MODE_SLOTS_A_AND_B, // slot A, then slot B once slot A is ready
        // TWindowOptionCtrl's: slot A only, and a card in slot A is taken up only while poll_memcard_result(1) is 0
        MODE_OPTION_WINDOW,
    };

    static const char *class_name;
    static int restart_requested; // set after a disc error or a failed save; update restarts the card check
    TAdPlayerLoadGC(TObject *parent, mode_id mode);
    // render is declared first: it is the class's key function, so the vtable is emitted
    // with it (ahead of run_task's switch table), as in the original data.
    virtual void render();
    virtual ~TAdPlayerLoadGC();
    virtual void run_task();

public:
    static void set_restart_requested(int requested);
    static void reset_load_state(s32 channel, u64 *serial_number);
    static void poll_card_load(s32 chan);
    static s32 check_card_result_code(s32 channel);
    static s32 probe_and_check_card(s32 chan);
    static void unmount_card_and_clear_flags(s32 channel, s32 result);
    static void load_banner_files();
    static s32 get_load_result(s32 channel);
    static s32 build_save_file_image(void *image, CardSaveDescriptor *file);
    static s32 probe_card_slot(s32 chan);
    static s32 find_card_file(s32 chan, const char *name);
    static s32 check_memcard_status(s32 chan);
    static s32 query_memcard_capacity(s32 channel, s32 unused);
    static s32 delete_memcard_file(s32 chan, const char *name);

public:
    static s32 get_card_file_info(s32 channel, const char *name, CardFileInfo *info);
    // Defined at the end of TAdChrSelASlotGC.cpp, its only user (the original's last function there).
    card_check_state get_card_check_state();

    card_check_state state;
    mode_id mode; // given by the creator
};

LAYOUT_ASSERT(TAdPlayerLoadGCExtent, sizeof(TAdPlayerLoadGC) == 0x24);

int is_restart_requested(void);
void publish_card_check_state(card_check_state state);

#endif
