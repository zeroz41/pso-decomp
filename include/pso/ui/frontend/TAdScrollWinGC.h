#ifndef PSO_UI_FRONTEND_TADSCROLLWINGC_H
#define PSO_UI_FRONTEND_TADSCROLLWINGC_H

#include "types.h"
#include "pso/system/task/TObject.h"
#include "pso/ui/window/WindowDrawContext.h"

struct TWindowMessageLog;

// A scrolling text window (licence and trial agreements, lobby text): a
// message log window filled with the mode's text lines, scrolled with the
// C stick, with its scroll marker drawn at the bottom right.
class TAdScrollWinGC : public TObject {
public:
    // The m_mode values: the text the window shows.
    enum mode_id {
        MODE_HUNTERS_LICENSE = 0, // TEXT_GROUP_SCROLL_WINDOW 0 (20 with a network adapter): buying a license
        MODE_LICENSE_TERMS = 1,   // TEXT_GROUP_SCROLL_WINDOW 10: the software license terms
        MODE_LOBBY_TEXT = 2,      // the text passed in, from TLobby
        MODE_TEXT = 3,            // the text passed in
    };

    // The m_state values.
    enum state_id {
        STATE_OPEN = 0,
        STATE_CLOSING = 1, // after close: destroyed once m_close_timer passes 4.5
    };

    static const char *class_name;
    TAdScrollWinGC(TObject *parent, s32 mode, const char *text);
    virtual ~TAdScrollWinGC();
    virtual void run_task();
    virtual void render();

    void render_status_value();
    s32 get_scroll_delay_for_mode();
    void close();
    void close_window();

    TexturedQuad m_marker;
    u32 m_alpha;
    TWindowMessageLog *m_window;
    u32 m_mode;
    u32 pad_48;
    s32 m_state;
    s32 m_close_timer;
};

LAYOUT_ASSERT(TAdScrollWinGC_size, sizeof(TAdScrollWinGC) == 0x54);

#endif
