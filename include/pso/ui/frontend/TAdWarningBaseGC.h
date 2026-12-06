#ifndef PSO_UI_FRONTEND_TADWARNINGBASEGC_H
#define PSO_UI_FRONTEND_TADWARNINGBASEGC_H

#include "types.h"

struct TWindowMessage;
#include "pso/system/task/TObject.h"

class TWindowBase;

// The update_state states, named after the code each case runs.
enum TAdWarningBaseGC_state {
    WARNING_STATE_OPEN = 0,        // create_message_window
    WARNING_STATE_PLAY_SOUND = 1,  // plays the warning sound
    WARNING_STATE_WAIT_BUTTON = 2, // waits for A or B
    WARNING_STATE_CLOSING = 3,     // closes the window, then enters next_state
    WARNING_STATE_CLOSE = 4,       // on_close
};

struct TAdWarningBaseGC : public TObject {
    static int aram_alloc_size;
    static u32 aram_capacity;
    TAdWarningBaseGC(TObject *parent);
    virtual ~TAdWarningBaseGC();
    virtual void on_close() = 0;
    virtual const char *get_message_text() = 0; // the warning text: get_localized_text_entry
    virtual void update_state();
    virtual void render_dialog();
    TWindowMessage *create_message_window(); // creates the message window holding get_message_text's text
    s32 state;                               // 0x1C: the update_state switch
    s32 prev_state;                          // 0x20: state when update_state began; a change restarts frames
    s32 next_state;                          // 0x24: entered when the closing state's frames run out
    s32 frames;                              // 0x28: frames spent in the closing state
    TWindowBase *message_window;             // 0x2C: create_message_window's message window
    static void create();
    static void init_heap();
    static s32 load_from_aram_sync(void *buf);
    static int get_alloc_size();
    static s32 post_aram_request(void *buf, int size);
};

LAYOUT_ASSERT(TAdWarningBaseGC_size, sizeof(TAdWarningBaseGC) == 0x30);

void clear_aram_request_busy(uaddr request);

#endif
