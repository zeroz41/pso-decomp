#ifndef PSO_UI_FRONTEND_TADMULTISAVEGC_H
#define PSO_UI_FRONTEND_TADMULTISAVEGC_H

#include "types.h"
#include "pso/system/task/TObject.h"

class TWindowBase;
struct TWindowMenu;
struct TWindowMessage;
struct TWindowSubComCardList;

// The run_task steps, named after the code each case runs (nothing sets step 9).
enum TAdMultiSaveGC_state {
    MULTI_SAVE_STATE_NO_CARD = 0,             // closes the windows, waits for a card in slot A
    MULTI_SAVE_STATE_CHECK_CARD = 1,          // check_memcard_status
    MULTI_SAVE_STATE_LOAD_SAVE = 2,           // verify_system_file, load_save_from_card
    MULTI_SAVE_STATE_LOAD_ERROR = 3,          // the retry menu: save again or leave
    MULTI_SAVE_STATE_WRITE_SAVE = 4,          // write_encrypted_save
    MULTI_SAVE_STATE_WAIT_WRITE_SAVE = 5,     // waits for the card sequence
    MULTI_SAVE_STATE_SAVE_CHARACTER = 6,      // begin_character_card_save
    MULTI_SAVE_STATE_WAIT_SAVE_CHARACTER = 7, // waits for the card sequence, closes saving_window
    MULTI_SAVE_STATE_FADE_OUT = 8,            // TScreenFadeOut, then queue_destruction
};

struct TAdMultiSaveGC : public TObject {
    static const char *class_name;
    TAdMultiSaveGC(TObject *parent);
    virtual ~TAdMultiSaveGC();
    virtual void render();
    virtual void run_task();
    u32 m_state; // TAdMultiSaveGC_state: run_task step
    // Window names inferred from the run_task step that opens each one.
    TWindowBase *no_card_window;     // MULTI_SAVE_STATE_NO_CARD: slot A probe fails
    TWindowBase *card_status_window; // MULTI_SAVE_STATE_CHECK_CARD: card status check fails
    TWindowBase *saving_window;      // MULTI_SAVE_STATE_WRITE_SAVE: opened after write_encrypted_save
    TWindowBase *load_error_window;  // MULTI_SAVE_STATE_LOAD_SAVE: system file or save load fails
    TWindowMenu *retry_menu;         // MULTI_SAVE_STATE_LOAD_ERROR: 1 leaves (FADE_OUT), 0 retries (NO_CARD)
    static void queue_destruction(TObject *fade);
    TWindowSubComCardList *create_save_or_exit_menu();
    TWindowMessage *create_saving_message();
    TWindowMessage *create_card_status_message();
    TWindowMessage *create_load_error_message();
    TWindowMessage *create_no_card_message();
};

LAYOUT_ASSERT(TAdMultiSaveGC_size, sizeof(TAdMultiSaveGC) == 0x34);

#endif
