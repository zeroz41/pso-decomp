#ifndef PSO_UI_FRONTEND_TADEP3EXIST_H
#define PSO_UI_FRONTEND_TADEP3EXIST_H

#include "types.h"

struct TWindowCallBack;
struct WindowDrawContext;
#include "pso/system/task/TObject.h"

class TAdSelectCurGC;
class TAdScrollWinGC;

struct TAdEp3Exist : public TObject {
    // The run_task states, named after the code each case runs.
    enum state_id {
        STATE_OPEN = 0,                     // create_callback_window
        STATE_SELECT = 1,                   // waits for the cursor's choice or B
        STATE_CLOSING = 2,                  // closes the windows, then enters next_state
        STATE_OPEN_PPP_PASS_SCENE = 3,      // request_ppp_pass_scene
        STATE_OPEN_TIME_SET_SCENE = 4,      // request_scene_change
        STATE_OPEN_LIC_AGREEMENT_SCENE = 5, // request_game_mode_transition
    };

    static const char *name;
    TAdEp3Exist(TObject *parent);
    virtual ~TAdEp3Exist();
    static void draw_message_window(TWindowCallBack *window, WindowDrawContext *frame_context);
    virtual TWindowCallBack *create_callback_window(); // creates the message callback window
    TAdScrollWinGC *scroll_window;                     // 0x1C: the scrolling text window
    TAdSelectCurGC *cursor;                            // 0x20: the one-entry cursor
    TWindowCallBack *callback_window;                  // 0x24: create_callback_window's window
    s32 state;                                         // 0x28: the run_task switch
    s32 prev_state;                                    // 0x2C: state when run_task began; a change restarts frames
    s32 next_state;                                    // 0x30: entered when the closing state's frames run out
    s32 frames;                                        // 0x34: frames spent in the closing state
    virtual void render();
    void request_game_mode_transition();
    void request_scene_change();
    void request_ppp_pass_scene();
    void close_window();
    virtual void run_task();
};

LAYOUT_ASSERT(TAdEp3Exist_size, sizeof(TAdEp3Exist) == 0x38);
#endif
