#ifndef PSO_UI_FRONTEND_TADPLAYERLOADGC_H
#define PSO_UI_FRONTEND_TADPLAYERLOADGC_H
#include "pso/system/task/TObject.h"
#include "types.h"
#include "pso/system/MemCardResult.h"

struct CardSaveDescriptor;

// Memory-card watcher of the character-select screens: run_task steps through the probe,
// mount and file checks of slot A and, depending on mode, of slot B.
struct CardFileInfo;

class TAdPlayerLoadGC : public TObject {
public:
    static const char *class_name;
    static int load_state;
    TAdPlayerLoadGC(TObject *parent, int mode);
    // render is declared first: it is the class's key function, so the vtable is emitted
    // with it (ahead of run_task's switch table), as in the original data.
    virtual void render();
    virtual ~TAdPlayerLoadGC();
    virtual void run_task();

public:
    static void set_state(int state);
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
    s32 get_slot_index();

    u32 state;
    int mode; // 0, 1 or 2, given by the creator; from state 12 on, mode 1 also watches slot B
};

LAYOUT_ASSERT(TAdPlayerLoadGCExtent, sizeof(TAdPlayerLoadGC) == 0x24);

int get_player_load_state(void);
void set_character_select_b_slot_state(int a0);

#endif
