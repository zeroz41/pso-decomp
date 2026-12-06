#ifndef PSO_UI_WINDOW_TOBJSOLOPLAYWIN_H
#define PSO_UI_WINDOW_TOBJSOLOPLAYWIN_H
#include "pso/system/task/TObject.h"
#include "types.h"

struct TWindowMessage;

// TObjSoloPlayWin::m_state, named after the handler run_task calls in each.
enum TObjSoloPlayWin_state {
    SOLO_PLAY_WIN_STATE_START_WIN_TIMER = 0,
    SOLO_PLAY_WIN_STATE_UPDATE_CLOSE_TIMER = 1,
};

class TObjSoloPlayWin : public TObject {
public:
    static const char *class_name;
    s32 m_state;
    TWindowMessage *m_result_window;
    s32 m_countdown;

    TObjSoloPlayWin(TObject *parent);
    virtual ~TObjSoloPlayWin();
    virtual void run_task();
    s32 has_at_most_one_player();
    s32 area_allows_win_timer();
    s32 can_start_win_timer();
    void open_result_window();
    void update_close_timer();
    void start_win_timer();
    static TObjSoloPlayWin *create(TObject *parent);
};

#include <stddef.h>
LAYOUT_ASSERT(SoloWinBaseSize, sizeof(TObject) == 0x1C);
LAYOUT_ASSERT(SoloWinSize, sizeof(TObjSoloPlayWin) == 0x28);
LAYOUT_ASSERT(SoloWinState, offsetof(TObjSoloPlayWin, m_state) == 0x1C);
LAYOUT_ASSERT(SoloWinWindow, offsetof(TObjSoloPlayWin, m_result_window) == 0x20);
LAYOUT_ASSERT(SoloWinCountdown, offsetof(TObjSoloPlayWin, m_countdown) == 0x24);
#endif
