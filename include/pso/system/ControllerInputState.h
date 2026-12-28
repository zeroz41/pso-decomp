#ifndef PSO_SYSTEM_CONTROLLERINPUTSTATE_H
#define PSO_SYSTEM_CONTROLLERINPUTSTATE_H

#include "types.h"
#include <stddef.h>

// Button bits of ControllerInputContext::buttons. map_pad_buttons (pad_button_map_table) maps the PAD bits to the
// face buttons, d-pad and triggers; update_controller_input sets the stick bits (main stick = d-pad bit << 16,
// C stick = d-pad bit << 22).
enum controller_button {
    BUTTON_B = 0x2,
    BUTTON_A = 0x4,
    BUTTON_START = 0x8,
    BUTTON_UP = 0x10,
    BUTTON_DOWN = 0x20,
    BUTTON_LEFT = 0x40,
    BUTTON_RIGHT = 0x80,
    BUTTON_Z = 0x100,
    BUTTON_Y = 0x200,
    BUTTON_X = 0x400,
    BUTTON_R = 0x10000,
    BUTTON_L = 0x20000,
    BUTTON_STICK_UP = 0x100000,
    BUTTON_STICK_DOWN = 0x200000,
    BUTTON_STICK_LEFT = 0x400000,
    BUTTON_STICK_RIGHT = 0x800000,
    BUTTON_CSTICK_UP = 0x4000000,
    BUTTON_CSTICK_DOWN = 0x8000000,
    BUTTON_CSTICK_LEFT = 0x10000000,
    BUTTON_CSTICK_RIGHT = 0x20000000,
    BUTTON_STICK_MASK = 0xF00000,    // the four main stick directions
    BUTTON_CSTICK_MASK = 0x3C000000, // the four C stick directions
};

struct ControllerInputContext {
    s32 poll_key_state();
    // Clears the buttons, triggers and sticks.
    void reset();
    // Whether a button in mask is held / went down this frame.
    s32 is_held(s32 mask);
    s32 is_pressed(s32 mask);

    u32 buttons;
    u32 not_held;        // ~buttons
    u32 pressed_buttons; // set the frame a button goes down
    u32 released;
    u16 trigger_r;
    u16 trigger_l;
    // Main analog stick, signed.
    s16 stick_x;
    s16 stick_y;
    // C stick, signed.
    s16 cstick_x;
    s16 cstick_y;
    // Stick directions: atan2 of each stick plus the camera's yaw.
    s32 stick_angle;
    s32 cstick_angle;
    f32 stick_magnitude;
    f32 cstick_magnitude;
    s16 hold_frames[14]; // frames each input_button_mask_table button has been held
    // buttons plus the stick directions as digital bits (BUTTON_STICK_* and BUTTON_CSTICK_*), and the bits of it
    // that went down this frame.
    u32 held_with_sticks;
    u32 pressed_with_sticks;
};

struct PadSlot;

struct ControllerInputState {
    PadSlot *sources[4];
    s32 source_status[4];
    ControllerInputContext controllers[4];
    ControllerInputContext keyboard;
};

LAYOUT_ASSERT(ControllerInputContext_size, sizeof(ControllerInputContext) == 0x50);
LAYOUT_ASSERT(ControllerInputContext_stick_angle_offset, offsetof(ControllerInputContext, stick_angle) == 0x1C);
LAYOUT_ASSERT(ControllerInputContext_hold_frames_offset, offsetof(ControllerInputContext, hold_frames) == 0x2C);
LAYOUT_ASSERT(ControllerInputState_keyboard_offset, offsetof(ControllerInputState, keyboard) == 0x160);
LAYOUT_ASSERT(ControllerInputState_controllers_offset, offsetof(ControllerInputState, controllers) == 0x20);
LAYOUT_ASSERT(ControllerInputState_size, sizeof(ControllerInputState) == 0x1B0);

extern ControllerInputState controller_input_state;
extern ControllerInputState controller_physical_port_bank;

inline s32 ControllerInputContext::is_held(s32 mask) {
    return (u8)((buttons & mask) != 0);
}

inline s32 ControllerInputContext::is_pressed(s32 mask) {
    return (u8)((pressed_buttons & mask) != 0);
}

#endif
