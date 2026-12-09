#ifndef PSO_UI_FRONTEND_TADDIALINGSELECTGC_H
#define PSO_UI_FRONTEND_TADDIALINGSELECTGC_H
#include "types.h"
#include "pso/system/task/TObject.h"

struct TCheckMemoryCard;
struct TWindowMessage;
struct TWindowOptionCtrl;

// The scene TAdMultiChgGameModeGC creates for GAME_MODE_SCENE_DIALING_SELECT: a short list (TWindowOptionCtrl)
// whose choice picks the dial image, then the system file check and load (reading inferred).
class TAdDialingSelectGC : public TObject {
public:
    // state (an s8).
    enum state_id {
        STATE_START = 0,
        STATE_WAIT_CHOICE = 1, // until the option window finishes or a choice is made
        STATE_CLOSE_OPTION_WINDOW = 2,
        STATE_WAIT_CARD_IDLE = 3, // until the card load sequence is idle
        STATE_START_SYSTEM_FILE_CHECK = 4,
        STATE_WAIT_SYSTEM_FILE_CHECK = 5, // then verifies and loads the system file
        STATE_CHECK_SAVING = 6,           // shows TEXT_GAME_MESSAGES_SAVING if the card is still busy
        STATE_WAIT_SAVING = 7,            // until the card load sequence is idle again
        STATE_EXIT_DELAY = 8,             // a few frames, then opens the time set scene
        STATE_DONE = 9,
    };

    TAdDialingSelectGC();
    void update_dial_image();
    // render is the first virtual declared: the vtable comes out with it, ahead of run_task's
    // jump table.
    virtual void render();
    virtual void run_task();
    virtual ~TAdDialingSelectGC();
    s8 state;
    u8 pad_1d;
    s16 timer;
    // The short list choice (TWindowOptionCtrl::dial_selection_id); DIAL_SELECTION_NONE until one is made.
    s32 selection;
    TWindowOptionCtrl *option_window;
    TWindowMessage *window;
    TCheckMemoryCard *card;
};

LAYOUT_ASSERT(TAdDialingSelectGC_size, sizeof(TAdDialingSelectGC) == 0x30);

typedef struct DialingWindowPos {
    f32 a, b;
} DialingWindowPos;

// The auto-disconnect option of the client's character save record.
s32 get_auto_disconnect_option(u32 client);
s32 get_player_status_text_mode(s32 client_id);

#endif
