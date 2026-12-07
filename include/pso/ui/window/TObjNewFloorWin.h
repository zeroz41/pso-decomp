#ifndef PSO_UI_WINDOW_TOBJNEWFLOORWIN_H
#define PSO_UI_WINDOW_TOBJNEWFLOORWIN_H

#include "pso/system/task/TObject.h"
#include "types.h"

struct TWindowMenu;

class TObjNewFloorWin : public TObject {
public:
    // state, named after what run_task does in each.
    enum state_id {
        STATE_WAIT_OPEN = 0, // waits for the window task root, then open_window
        STATE_OPEN = 1,
        STATE_CLOSED = 2, // window closed, destroyed when close_timer runs out
    };

    TObjNewFloorWin(TObject *object, s32 client_id);
    virtual ~TObjNewFloorWin();
    static const char *class_name;
    virtual void run_task();

public:
    void open_window();

    s32 state;
    TWindowMenu *window;
    s32 open_timer;  // 450 frames to wait for the window task root
    s32 close_timer; // 150 frames shown; the window closes at 60
    char title[32];  // "%s %02d" floor label
    s32 client;      // create_window_menu's client_id, -1 outside split screen
};

LAYOUT_ASSERT(TObjNewFloorWin_size, sizeof(TObjNewFloorWin) == 0x50);

void close_current_window(void);
TObjNewFloorWin *create_new_floor_windows(TObject *parent);

#endif
