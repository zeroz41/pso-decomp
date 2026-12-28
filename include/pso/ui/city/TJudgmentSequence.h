#ifndef PSO_UI_CITY_TJUDGMENTSEQUENCE_H
#define PSO_UI_CITY_TJUDGMENTSEQUENCE_H

#include "types.h"
#include "pso/ui/city/TShopSequence.h"

struct TObjPlayer;
class TWindowBase;

// TJudgmentSequence::state, named after what update_state runs for each one.
enum judgment_state_id {
    JUDGMENT_RESTORE_PLAYER_STATE = 0,
    JUDGMENT_OPEN_GREETING = 1, // message window, welcome text, meseta window, counter camera
    JUDGMENT_GREETING_ACK = 2,
    JUDGMENT_OPEN_ITEM_WINDOW = 3,
    JUDGMENT_CLOSE = 4,
    JUDGMENT_ITEM_WINDOW_OPEN = 5, // a no-op: the item window's callbacks set the next state
};

struct TJudgmentSequence : public TShopSequence {
    static const char *class_name;
    static s32 slot_flags[4];
    TJudgmentSequence(TObject *parent, TObjPlayer *player);
    virtual ~TJudgmentSequence();
    virtual void hold_player_for_service();
    void update_state();
    void handle_close_input();
    void handle_confirm();
    void setup_counter_camera();
    static TShopSequence *create(TObjPlayer *player);
    TWindowBase *meseta_window; // meseta window
    TObject *counter_camera;    // 0x30: set_service_counter_camera
    void open_judgment_window();
    static void on_judgment_closed(TShopWindowBase *window);
    static void on_judgment_cancelled(TShopWindowBase *window);
    static void release_slot_flags();
    static void init_slot_flags();
};

LAYOUT_ASSERT(TJudgmentSequence_size, sizeof(TJudgmentSequence) == 0x34);

// --- C functions defined in TJudgmentSequence.cpp ---
void on_judgment_item_window_state_8(TShopWindowBase *window);

#endif
