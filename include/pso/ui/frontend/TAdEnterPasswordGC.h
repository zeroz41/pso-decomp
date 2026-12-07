#ifndef PSO_UI_FRONTEND_TADENTERPASSWORDGC_H
#define PSO_UI_FRONTEND_TADENTERPASSWORDGC_H

#include "types.h"
#include "pso/ui/frontend/TAdEnterBaseGC.h"

struct TAdEnterPasswordGCInputBuffer {
    char value;
    u8 remaining[8];
};

struct TAdEnterPasswordGC : public TAdEnterBaseGC {
    static TAdEnterPasswordGCInputBuffer input_buffer;
    static const char *class_name;
    TAdEnterPasswordGC(TObject *parent);
    virtual ~TAdEnterPasswordGC();
    virtual void render();
    virtual void run_task();
    void open_keyboard_window();
    void update_password_input();
    void request_transition();
    void open_sn_ak_pass_confirm();
    void close_window_and_destroy();
    static void set_password(const char *password);
    s32 len; // strlen of the keyboard buffer (update_password_input)
};

LAYOUT_ASSERT(TAdEnterPasswordGC_size, sizeof(TAdEnterPasswordGC) == 0x44);

// TAdEnterPasswordGC::input_buffer: layout known from its uses only.

#endif
