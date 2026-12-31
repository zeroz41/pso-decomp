#ifndef PSO_UI_KEYBOARD_TKEYBOARDCONTROL_H
#define PSO_UI_KEYBOARD_TKEYBOARDCONTROL_H

#include "types.h"
#include "pso/system/task/TObject.h"

struct NJS_POINT2;
#include "pso/ui/window/TWindowKeyBoardBase.h"
struct TWindowKeyBoardHard;
struct TWindowKeyBoardSoft;

struct TKeyBoardControl : public TObject {
    TKeyBoardControl(TObject *parent, u32 width, u32 lines, u8 mode, s32 client);
    virtual ~TKeyBoardControl();
    virtual void render();
    virtual void run_task();
    u16 flags;
    s16 client_index;
    TWindowKeyBoardBase *m_base;
    TWindowKeyBoardHard *m_hard;
    TWindowKeyBoardSoft *m_soft;
    void hide();
    void show();
    void show_window_frame();
    void set_soft_cursor_ignores_main_stick();
    s32 get_cursor_position();
    void set_depth(f32 depth);
    void set_position(NJS_POINT2 *pos);
    // Not const: x is stored before y is read.
    void set_soft_position(NJS_POINT2 *point);
    void set_hard_position(NJS_POINT2 *point);
    void set_sub_position(NJS_POINT2 *point);
    void set_text(const char *s);
    char *realloc_buffer();
    int is_cancelled();
    int is_confirmed();
    static void update();
    void clear_keyboard_confirmed();

    void reject_blank_composer_text() {
        TWindowKeyBoardBase *keyboard = m_base;
        if (keyboard != NULL) {
            keyboard->reject_blank_text();
        }
    }
};

LAYOUT_ASSERT(TKeyBoardControl_size, sizeof(TKeyBoardControl) == 0x2C);

#endif
