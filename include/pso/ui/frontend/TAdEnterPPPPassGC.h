#ifndef PSO_UI_FRONTEND_TADENTERPPPPASSGC_H
#define PSO_UI_FRONTEND_TADENTERPPPPASSGC_H

#include "types.h"
#include "pso/ui/frontend/TAdEnterBaseGC.h"

struct TAdEnterPPPPassGC : public TAdEnterBaseGC {
    static const char *name;
    TAdEnterPPPPassGC(TObject *parent);
    virtual ~TAdEnterPPPPassGC();
    virtual void render();
    virtual void run_task();
    void open_keyboard_window();
    void update_password_input();
    void request_transition();
    void forward_chg_game_mode();
    void close_windows_and_advance();
    static void set_password(const char *password);
    s32 text_length;
};

LAYOUT_ASSERT(TAdEnterPPPPassGC_size, sizeof(TAdEnterPPPPassGC) == 0x44);

// The PPP password set_password keeps when the line is not PPPoE over the broadband adapter.
extern char ppp_password_buffer[32];

#endif
