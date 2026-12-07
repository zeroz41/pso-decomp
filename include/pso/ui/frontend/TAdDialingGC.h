#ifndef PSO_UI_FRONTEND_TADDIALINGGC_H
#define PSO_UI_FRONTEND_TADDIALINGGC_H

#include "types.h"
#include "pso/system/task/TObject.h"
#include "pso/system/NinjaTypes.h"
#include <avetcp/PppApi.h>

struct TAdDialingGC : public TObject {
    // How the connection is made (chosen in the constructor).
    enum dial_mode_id {
        DIAL_MODE_MODEM = 0,     // neither PPPoE nor a broadband adapter: dials a phone number
        DIAL_MODE_PPPOE = 1,     // is_pppoe_selected()
        DIAL_MODE_BROADBAND = 2, // has_broadband_adapter()
    };

    enum dial_step_id {
        DIAL_STEP_START = 0,      // modem: waits 90 frames, then shows the title and the guide button
        DIAL_STEP_CONNECTING = 1, // until set_dial_result() reports the connect result
        DIAL_STEP_RESULT = 2,     // shows the result message; ends on OK / cancel / reset or a button press
        DIAL_STEP_CLOSE = 3,      // queues the destruction
    };

    static void set_dial_result(s32 status);
    static TAdDialingGC *get_instance();
    static const char *name;
    static TAdDialingGC *instance;
    TAdDialingGC(TObject *parent);
    virtual ~TAdDialingGC();
    void spawn_title_screen();
    s32 is_dial_cancel_pressed();
    dial_mode_id dial_mode;
    dial_step_id dial_step;
    s32 frame;
    u32 m_28;
    NetLinkStatus link_status; // update_selection has ppp_stat fill it each frame
    u8 _pad64[0x4];
    s16 prev_selection;
    u8 pad_6A[0x32];
    s32 status_code;
    u32 wait_frames;
    u32 dial_flags;
    virtual void render();
    virtual void run_task();
    void update_dial_state();
    void update_state();
    void update_idle_dial_state();
    void update_selection();
    void update_state_display();
    void show_guide_button();
    void update();
    static void update_dialing_display(int _w0);
    void update_status_message();
    void handle_state();
    void update_status_display();
    void refresh_display();
    void init_dialog();
    void draw_dialing_status();
    void draw_if_flag_set();
    void render_if_flag_set();
    void create();
    static void close();
    static void open();
};

LAYOUT_ASSERT(TAdDialingGC_size, sizeof(TAdDialingGC) == 0xA8);

void draw_dialing_rectangle(const NJS_POINT2 *origin, const NJS_POINT2 *size);
void dialing_render_stub(TAdDialingGC *screen);
#endif
