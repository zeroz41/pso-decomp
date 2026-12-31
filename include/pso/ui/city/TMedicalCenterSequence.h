#ifndef PSO_UI_CITY_TMEDICALCENTERSEQUENCE_H
#define PSO_UI_CITY_TMEDICALCENTERSEQUENCE_H

#include "types.h"
#include "pso/ui/city/TShopSequence.h"

struct TObjPlayer;
class TWindowBase;
struct TWindowMenu;

// TMedicalCenterSequence::state, named after update_state's handlers.
enum medical_center_state_id {
    MEDICAL_CENTER_RESTORE_PLAYER_STATE = 0,
    MEDICAL_CENTER_OPEN_GREETING = 1,
    MEDICAL_CENTER_GREETING = 2, // waits on the greeting, then the fee or "completely fine"
    MEDICAL_CENTER_FEE_CONFIRM = 3,
    MEDICAL_CENTER_HEAL = 4,
    MEDICAL_CENTER_DECLINED = 5,
    MEDICAL_CENTER_ALREADY_FINE = 6,
    MEDICAL_CENTER_FEE_PROMPT = 7,
    MEDICAL_CENTER_GOODBYE = 8,
    MEDICAL_CENTER_CLOSE = 10,
};

struct TMedicalCenterSequence : public TShopSequence {
    TMedicalCenterSequence(TObject *parent, TObjPlayer *player);
    virtual ~TMedicalCenterSequence();
    virtual void close_window();
    virtual void hold_player_for_service();
    void update_state();
    static void clear_window_slots();
    static void clear_slot_data();
    void open_greeting_window();
    void handle_confirm();
    void handle_window_result();
    void exec_heal();
    void show_declined();
    void show_already_healthy();
    void handle_window_input();
    TWindowBase *meseta_window; // meseta window
    TWindowMenu *yes_no_menu;   // yes or no
    TObject *counter_camera;    // 0x34: set_service_counter_camera
    void show_fee_prompt();
};

LAYOUT_ASSERT(TMedicalCenterSequence_size, sizeof(TMedicalCenterSequence) == 0x38);

// One flag per split-screen slot: set while that player uses the medical center counter.
extern s32 medical_center_slot_active_flags[4];

#endif
