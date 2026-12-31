#ifndef PSO_UI_WINDOW_TWINDOWINPUTNUMBER_H
#define PSO_UI_WINDOW_TWINDOWINPUTNUMBER_H

#include "types.h"

class WindowHeading;

struct NJS_POINT2;
#include <stddef.h>
#include "pso/ui/window/TWindowBase.h"
#include "pso/ui/window/WindowLayoutRecord.h"

class TWindowItemNumber;

struct TWindowInputNumber : public TWindowBase {
    static const char *class_name;
    s32 test_keyboard_press_or_repeat(s32);
    s32 test_keyboard_pressed(s32 buttons);
    void disable_input();
    // Bit 0x10: run_task reads the digit keys with test_buttons_press_or_repeat_with_cstick.
    void set_cursor_ignores_main_stick();
    // Drops the confirmation confirm_input set and puts the title back to its open state.
    void clear_confirmed();
    void enable_input();
    void refresh_digit_entries();
    void align_digits();
    void draw_arrows(WindowDrawContext *context, TWindowItemNumber *digit, int confirmed);
    virtual void render();

    // Bits of inputFlags.
    enum input_flag_id {
        INPUT_FLAG_NO_WRAP = 0x1,         // the cursor stops at the first and the last digit
        INPUT_FLAG_CONFIRMED = 0x2,       // confirm_input: A with a value in range
        INPUT_FLAG_CANCELLED = 0x4,       // cancel: B
        INPUT_FLAG_CANCEL_DISABLED = 0x8, // B does nothing
        INPUT_FLAG_CURSOR_IGNORES_MAIN_STICK = 0x10,
        INPUT_FLAG_KEYBOARD_IGNORED = 0x20, // the keyboard tests answer 0
        INPUT_FLAG_INPUT_DISABLED = 0x40,
    };

    u16 inputFlags;
    s8 digitCount;
    s8 selectedDigit;
    s32 minimum;
    s32 maximum;
    s32 value;
    WindowHeading *heading; // the title window made by create()
    f32 scaleX;
    f32 scaleY;

    TWindowInputNumber(const NJS_POINT2 *position, s32 minimum, s32 maximum, s32 initial, s16 client);
    virtual ~TWindowInputNumber();
    void cancel();
    void confirm_input();
    void decrement_digit();
    void increment_digit();
    void move_cursor_right();
    void move_cursor_left();
    void set_value(f32 value);
    int is_confirmed();
    int is_cancelled();
    s32 get_value();
    void set_scale(f32 x, f32 y);
    void create(const char *title);
    void calc_digit_count();
    virtual void run_task();
};

LAYOUT_ASSERT(TWindowInputNumberSize, sizeof(TWindowInputNumber) == 0x7C);
LAYOUT_ASSERT(NumberFlagsOffset, offsetof(TWindowInputNumber, inputFlags) == 0x60);
LAYOUT_ASSERT(NumberMinimumOffset, offsetof(TWindowInputNumber, minimum) == 0x64);
LAYOUT_ASSERT(NumberMaximumOffset, offsetof(TWindowInputNumber, maximum) == 0x68);
LAYOUT_ASSERT(NumberInitialOffset, offsetof(TWindowInputNumber, value) == 0x6C);
LAYOUT_ASSERT(NumberScaleOffset, offsetof(TWindowInputNumber, scaleX) == 0x74);

// window_input_number_layout_entries, the layout table window_input_number_layout points at.
struct InputNumberWindowLayout {
    u32 cols;
    u32 rows;
    ValueLayoutRecord rec_0;
};

struct ArrowUV {
    f32 u, v;
};

struct ArrowUVs {
    ArrowUV uv[2];
};

inline void TWindowInputNumber::disable_input() {
    inputFlags |= INPUT_FLAG_INPUT_DISABLED;
}

inline void TWindowInputNumber::enable_input() {
    inputFlags &= ~INPUT_FLAG_INPUT_DISABLED;
}

#endif
