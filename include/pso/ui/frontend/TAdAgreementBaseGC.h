#ifndef PSO_UI_FRONTEND_TADAGREEMENTBASEGC_H
#define PSO_UI_FRONTEND_TADAGREEMENTBASEGC_H

#include "types.h"

struct TWindowCallBack;
struct WindowDrawContext;
#include "pso/system/task/TObject.h"

class TAdSelectCurGC;

struct TAdAgreementBaseGC : public TObject {
    // The update_state states, named after the code each case runs.
    enum state_id {
        STATE_OPEN = 0,    // create_agreement_callback
        STATE_SELECT = 1,  // waits for the cursor's choice or B
        STATE_CLOSING = 2, // closes the window, then enters next_state
        STATE_AGREE = 3,   // on_agree
        STATE_DECLINE = 4, // on_decline
        STATE_CANCEL = 5,  // on_cancel
    };

    TAdAgreementBaseGC(TObject *parent);
    virtual ~TAdAgreementBaseGC();
    virtual void on_closing();
    virtual void on_agree();
    virtual void on_decline();
    virtual void on_cancel();
    virtual TWindowCallBack *create_agreement_callback();
    virtual void update_state();
    virtual void check_main_task_state();
    s32 state;                        // 0x1C: the update_state switch
    s32 prev_state;                   // 0x20: state when update_state began; a change restarts frames
    s32 next_state;                   // 0x24: entered when the closing state's frames run out
    s32 frames;                       // 0x28: frames spent in the closing state
    TWindowCallBack *callback_window; // 0x2C: create_agreement_callback's text window
    TAdSelectCurGC *cursor;           // 0x30: the two-entry agree/decline cursor
    u32 m_34;
    static void draw_agreement_text(TWindowCallBack *window, WindowDrawContext *frame_context);
};

LAYOUT_ASSERT(TAdAgreementBaseGC_size, sizeof(TAdAgreementBaseGC) == 0x38);

#endif
