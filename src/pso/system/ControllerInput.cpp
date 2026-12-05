#include "types.h"
#include <dolphin/os/OSResetSW.h>
#include <dolphin/pad.h>
#include "pso/system/ControllerInput.h"
#include "pso/system/ControllerInputState.h"
#include "pso/system/main_loop.h"
#include "pso/ui/keyboard/TKeyBoardControl.h"
#include <ginja/ChunkMaterialState.h>
#include "pso/ui/keyboard/KeyboardKeyState.h"
#include "pso/player/TObjPlayer.h"
#include "pso/camera/TCameraCtrl.h"
#include "pso/system/data/pso_date.h"
#include "pso/object/base/TObjCharaHelpers.h"
#include "pso/ui/keyboard/SystemBootInit.h"
#include "AngleUnits.h"
#include "ArrayCount.h"

#pragma inline_depth(1)
#pragma auto_inline off
#pragma dont_inline off

const u32 input_button_mask_table[14] = {
    BUTTON_UP,          BUTTON_DOWN,         BUTTON_LEFT,        BUTTON_RIGHT,     BUTTON_STICK_UP,
    BUTTON_STICK_DOWN,  BUTTON_STICK_LEFT,   BUTTON_STICK_RIGHT, BUTTON_CSTICK_UP, BUTTON_CSTICK_DOWN,
    BUTTON_CSTICK_LEFT, BUTTON_CSTICK_RIGHT, BUTTON_L,           BUTTON_R,
};

s8 lbl_805D5D08;
// Set when X+B+Start is held for 15 frames or the reset button is pressed.
u8 controller_reset_requested;
s8 keyboard_reset_button_pressed;
s8 pad_recalibration_hold_frames[4];
// <dolphin/dvd.h> would pull in libc/math.h and its sqrtf statics.
extern "C" {
BOOL DVDCheckDisk();
}

// Stands in for a port with no controller: nothing held.
PadSlot controller_default_pad_state = { 0, 0, 0, 0xFFFFFFFF, 0, 0, 0, 0, 0, 0, 0, 0, { 0 }, 0 };
u32 TKeyBoardControl_key_bit_table[6] = { BUTTON_UP, BUTTON_DOWN, BUTTON_LEFT, BUTTON_RIGHT, BUTTON_A, BUTTON_B };
u32 keyboard_poll_key_codes[6] = { 94, 93, 92, 95, 97, 76 };
s32 controller_device_id_table[4] = { 0, 6, 12, 18 };

s32 controller_polling_enabled = 1;
ControllerInputState controller_input_state;
ControllerInputState controller_physical_port_bank;
u32 pad_recalibration_counters[4];

void ControllerInputContext::reset() {
    buttons = 0;
    not_held = -1;
    pressed_buttons = 0;
    released = 0;
    trigger_r = 0;
    trigger_l = 0;
    stick_x = 0;
    stick_y = 0;
    cstick_x = 0;
    cstick_y = 0;
    stick_angle = 0;
    cstick_angle = 0;
    stick_magnitude = 0.0f;
    cstick_magnitude = 0.0f;
}

s32 input_press_or_repeat(ControllerInputContext *pad, u32 mask, s32 delay, s32 period) {
    if (!mask)
        return 0;
    if (pad->pressed_with_sticks & mask)
        return 1;
    s32 result = 0;
    for (int i = 0; i < ARRAY_COUNT(input_button_mask_table); ++i) {
        if (mask & input_button_mask_table[i]) {
            const s32 elapsed = pad->hold_frames[i] - (delay + 1);
            if (elapsed >= 0 && elapsed % period == 0)
                result |= 1;
        }
    }
    return result;
}

s32 check_packed_flag_match(ControllerInputContext *pad, u32 mask, s32 delay, s32 period) {
    s32 result;
    s32 i;
    s32 elapsed;
    if (mask == 0) {
        return 0;
    }
    result = 0;
    for (i = 0; i < ARRAY_COUNT(input_button_mask_table); i++) {
        if (mask & input_button_mask_table[i]) {
            elapsed = pad->hold_frames[i] - (delay + 1);
            if (elapsed >= 0 && elapsed % period == 0) {
                result |= 1;
            }
        }
    }
    return result;
}

s32 test_buttons_press_or_repeat(ControllerInputContext *pad, s32 buttons, s32 delay, s32 period) {
    u32 mask = pack_button_mask(pad, buttons);
    return input_press_or_repeat(pad, mask, delay, period);
}

s32 test_buttons_repeat_packed(ControllerInputContext *input, s32 buttons, s32 delay, s32 period) {
    u32 mask = pack_button_mask(input, buttons);
    return check_packed_flag_match(input, mask, delay, period);
}

s32 test_buttons_press_or_repeat_color(ControllerInputContext *input, s32 buttons, s32 delay, s32 period) {
    u32 mask = all_direction_mask(input, buttons);
    return input_press_or_repeat(input, mask, delay, period);
}

s32 test_previous_buttons_packed(ControllerInputContext *pad, s32 mask) {
    return (pad->held_with_sticks & pack_button_mask(pad, mask)) != 0;
}

s32 test_previous_buttons_remapped(ControllerInputContext *pad, s32 mask) {
    return (pad->held_with_sticks & cstick_direction_mask(pad, mask)) != 0;
}

s32 test_previous_buttons_color(ControllerInputContext *pad, s32 mask) {
    return (pad->held_with_sticks & all_direction_mask(pad, mask)) != 0;
}

s32 test_pressed_buttons_packed(ControllerInputContext *pad, s32 mask) {
    return (pad->pressed_with_sticks & pack_button_mask(pad, mask)) != 0;
}

s32 test_controller_flag_4c_color(ControllerInputContext *pad, s32 mask) {
    return (pad->pressed_with_sticks & all_direction_mask(pad, mask)) != 0;
}

s32 test_flags_04_packed(ControllerInputContext *pad, s32 mask) {
    return (pad->not_held & pack_button_mask(pad, mask)) != 0;
}

s32 pack_button_mask(ControllerInputContext *pad, s32 mask) {
    return (mask & ~BUTTON_STICK_MASK) | ((mask << 22) & BUTTON_CSTICK_MASK);
}

s32 cstick_direction_mask(ControllerInputContext *pad, s32 mask) {
    return (mask & ~(BUTTON_UP | BUTTON_DOWN | BUTTON_LEFT | BUTTON_RIGHT)) | ((mask << 22) & BUTTON_CSTICK_MASK);
}

s32 all_direction_mask(ControllerInputContext *pad, s32 mask) {
    s32 bits = mask | ((mask << 16) & BUTTON_STICK_MASK);
    return bits | ((bits << 22) & BUTTON_CSTICK_MASK);
}

void update_button_hold_counters(ControllerInputContext *pad) {
    update_button_hold_counter(pad, &pad->hold_frames[0], BUTTON_UP, pad->held_with_sticks);
    update_button_hold_counter(pad, &pad->hold_frames[1], BUTTON_DOWN, pad->held_with_sticks);
    update_button_hold_counter(pad, &pad->hold_frames[2], BUTTON_LEFT, pad->held_with_sticks);
    update_button_hold_counter(pad, &pad->hold_frames[3], BUTTON_RIGHT, pad->held_with_sticks);
    update_button_hold_counter(pad, &pad->hold_frames[4], BUTTON_STICK_UP, pad->held_with_sticks);
    update_button_hold_counter(pad, &pad->hold_frames[5], BUTTON_STICK_DOWN, pad->held_with_sticks);
    update_button_hold_counter(pad, &pad->hold_frames[6], BUTTON_STICK_LEFT, pad->held_with_sticks);
    update_button_hold_counter(pad, &pad->hold_frames[7], BUTTON_STICK_RIGHT, pad->held_with_sticks);
    update_button_hold_counter(pad, &pad->hold_frames[8], BUTTON_CSTICK_UP, pad->held_with_sticks);
    update_button_hold_counter(pad, &pad->hold_frames[9], BUTTON_CSTICK_DOWN, pad->held_with_sticks);
    update_button_hold_counter(pad, &pad->hold_frames[10], BUTTON_CSTICK_LEFT, pad->held_with_sticks);
    update_button_hold_counter(pad, &pad->hold_frames[11], BUTTON_CSTICK_RIGHT, pad->held_with_sticks);
    update_button_hold_counter(pad, &pad->hold_frames[12], BUTTON_L, pad->held_with_sticks);
    update_button_hold_counter(pad, &pad->hold_frames[13], BUTTON_R, pad->held_with_sticks);
}

void update_button_hold_counter(ControllerInputContext *pad, s16 *counter, s32 mask, s32 held) {
    s16 frames = *counter;
    if (held & mask) {
        frames++;
    } else {
        frames = 0;
    }
    *counter = frames;
}

void map_main_stick_to_buttons(ControllerInputContext *pad, s16 x, s16 y, s32 previous) {
    if (y > 48) {
        set_stick_button_bits(pad, BUTTON_STICK_DOWN, previous);
    } else if (y < -48) {
        set_stick_button_bits(pad, BUTTON_STICK_UP, previous);
    }
    if (x > 48) {
        set_stick_button_bits(pad, BUTTON_STICK_RIGHT, previous);
        return;
    }
    if (x < -48) {
        set_stick_button_bits(pad, BUTTON_STICK_LEFT, previous);
    }
}

void map_c_stick_to_buttons(ControllerInputContext *pad, s16 x, s16 y, s32 previous) {
    if (y > 48) {
        set_stick_button_bits(pad, BUTTON_CSTICK_DOWN, previous);
    } else if (y < -48) {
        set_stick_button_bits(pad, BUTTON_CSTICK_UP, previous);
    }
    if (x > 48) {
        set_stick_button_bits(pad, BUTTON_CSTICK_RIGHT, previous);
        return;
    }
    if (x < -48) {
        set_stick_button_bits(pad, BUTTON_CSTICK_LEFT, previous);
    }
}

void set_stick_button_bits(ControllerInputContext *pad, u32 mask, u32 previous) {
    pad->held_with_sticks |= mask;
    if (previous & mask) {
        pad->pressed_with_sticks &= ~mask;
        return;
    }
    pad->pressed_with_sticks |= mask;
}

void accumulate_key_bits(s32 key, u32 *buttons) {
    s32 i;
    for (i = 0; i < ARRAY_COUNT(keyboard_poll_key_codes); i++) {
        if (key == (s32)keyboard_poll_key_codes[i]) {
            *buttons |= TKeyBoardControl_key_bit_table[i];
        }
    }
}

s32 ControllerInputContext::poll_key_state() {
    s32 i;
    u8 n;
    s32 j;
    buttons = 0;
    pressed_buttons = 0;
    for (i = 0; i < ARRAY_COUNT(keyboard_poll_key_codes); i++) {
        if (keyboard_read_input((u8)keyboard_poll_key_codes[i]) != 0) {
            buttons |= TKeyBoardControl_key_bit_table[i];
        }
    }
    n = hardware_keyboard_state.get_pending_count();
    for (j = 0; j < n; j++) {
        accumulate_key_bits(hardware_keyboard_state.get_pending_key(j), &pressed_buttons);
    }
    held_with_sticks = buttons;
    pressed_with_sticks = pressed_buttons;
    return 0;
}

void init_pad_state() {
    s32 i;
    for (i = 0; i < ARRAY_COUNT(pad_recalibration_counters); i++) {
        pad_recalibration_counters[i] = 0;
    }
    controller_input_state.sources[0] = get_pad_slot(0);
    controller_input_state.sources[1] = get_pad_slot(6);
    controller_input_state.sources[2] = get_pad_slot(0xC);
    controller_input_state.sources[3] = get_pad_slot(0x12);
    lbl_805D5D08 = 0;
    controller_reset_requested = 0;
    keyboard_reset_button_pressed = 0;
    for (i = 0; i < ARRAY_COUNT(pad_recalibration_hold_frames); i++) {
        pad_recalibration_hold_frames[i] = 0;
    }
    controller_polling_enabled = 1;
}

void copy_controller_input(ControllerInputContext *destination, ControllerInputContext *source) {
    ControllerInputContext *new_var;
    ControllerInputContext *new_var2;
    ControllerHoldFrameBlock *s;
    ControllerHoldFrameBlock *d;
    destination->buttons = source->buttons;
    destination->not_held = source->not_held;
    destination->pressed_buttons = source->pressed_buttons;
    destination->released = source->released;
    destination->trigger_r = source->trigger_r;
    destination->trigger_l = source->trigger_l;
    destination->stick_x = source->stick_x;
    new_var = (new_var2 = destination);
    new_var2->stick_y = source->stick_y;
    destination->cstick_x = source->cstick_x;
    new_var2->cstick_y = source->cstick_y;
    new_var->stick_angle = source->stick_angle;
    new_var2->cstick_angle = source->cstick_angle;
    destination->stick_magnitude = source->stick_magnitude;
    destination->cstick_magnitude = source->cstick_magnitude;
    s = reinterpret_cast<ControllerHoldFrameBlock *>(source->hold_frames);
    d = reinterpret_cast<ControllerHoldFrameBlock *>((new_var = new_var2)->hold_frames);
    *d = *s;
    destination->held_with_sticks = source->held_with_sticks;
    new_var->pressed_with_sticks = source->pressed_with_sticks;
}

void reset_controller_input_state(void) {
    s32 i;
    s32 j;
    ControllerInputContext *pad;

    pad = controller_input_state.controllers;
    for (i = 0; i < ARRAY_COUNT(controller_input_state.controllers); i++) {
        pad->buttons = controller_default_pad_state.held;
        pad->not_held = controller_default_pad_state.notHeld;
        pad->pressed_buttons = controller_default_pad_state.pressed;
        pad->released = controller_default_pad_state.released;
        pad->trigger_l = controller_default_pad_state.trigL;
        pad->trigger_r = controller_default_pad_state.trigR;
        pad->stick_x = controller_default_pad_state.stickX;
        pad->stick_y = controller_default_pad_state.stickY;
        pad->cstick_x = controller_default_pad_state.substickX;
        pad->cstick_y = controller_default_pad_state.substickY;
        pad->stick_angle = 0;
        pad->stick_magnitude = 0.0f;
        for (j = 0; j < ARRAY_COUNT(pad->hold_frames); j++) {
            pad->hold_frames[j] = 0;
        }
        pad->held_with_sticks = 0;
        pad->pressed_with_sticks = 0;
        pad++;
    }
    copy_controller_input(&controller_input_state.keyboard, controller_input_state.controllers);
    clear_controller_reset_request();
}

void bind_controller_devices(void) {
    PadSlot *slot;
    PadSlot **sources;
    s32 *status;
    PadSlot **bank_sources;
    s32 i;
    s32 *devices;
    s32 *bank_status;
    s32 count;
    sources = controller_input_state.sources;
    bank_sources = controller_physical_port_bank.sources;
    status = controller_input_state.source_status;
    devices = controller_device_id_table;
    bank_status = controller_physical_port_bank.source_status;
    for (i = 0; i < ARRAY_COUNT(controller_physical_port_bank.source_status); i++) {
        slot = get_pad_slot(*devices++);
        if (*slot->conn & 1) {
            *bank_sources++ = slot;
            *bank_status++ = 1;
        } else {
            *bank_sources++ = &controller_default_pad_state;
            *bank_status++ = 0;
        }
    }
    devices = controller_device_id_table;
    if (is_split_screen()) {
        for (i = 0; i < ARRAY_COUNT(controller_device_id_table); i++) {
            slot = get_pad_slot(*devices++);
            if (*slot->conn & 1) {
                *sources++ = slot;
                *status++ = 1;
            } else {
                *sources++ = &controller_default_pad_state;
                *status++ = 0;
            }
        }
    } else {
        count = 0;
        for (i = 0; i < ARRAY_COUNT(controller_device_id_table); i++) {
            slot = get_pad_slot(*devices++);
            if (slot != NULL && (*slot->conn & 1)) {
                *sources = slot;
                count++;
                sources++;
                *status++ = 1;
            }
        }
        for (; count < ARRAY_COUNT(controller_input_state.sources); count++) {
            *sources++ = &controller_default_pad_state;
            *status++ = 0;
        }
    }
}

void update_controller_input(void) {
    s32 i;
    PadSlot **sources;
    ControllerInputState *state;
    ControllerInputContext *pad;
    u32 previous;
    s32 bank;
    s32 j;
    PadSlot *slot;
    s32 stick_angle;
    s32 cstick_angle;
    f32 stick_x;
    f32 stick_y;
    f32 cstick_x;
    f32 cstick_y;
    f32 magnitude;
    if (controller_polling_enabled != 0) {
        bind_controller_devices();
        for (bank = 0; bank < 2; bank++) {
            if (bank == 0) {
                pad = controller_input_state.controllers;
                sources = controller_input_state.sources;
                state = &controller_input_state;
            } else {
                pad = controller_physical_port_bank.controllers;
                sources = controller_physical_port_bank.sources;
                state = &controller_physical_port_bank;
            }
            for (i = 0; i < ARRAY_COUNT(state->source_status); pad++, i++) {
                slot = *sources++;
                if (state->source_status[i] == 1) {
                    previous = pad->buttons;
                    pad->buttons = slot->held;
                    pad->not_held = slot->notHeld;
                    pad->pressed_buttons = slot->pressed;
                    pad->released = slot->released;
                    pad->trigger_l = slot->trigL;
                    pad->trigger_r = slot->trigR;
                    stick_x = slot->stickX;
                    pad->stick_x = stick_x;
                    stick_y = slot->stickY;
                    pad->stick_y = stick_y;
                    cstick_x = slot->substickX;
                    pad->cstick_x = cstick_x;
                    cstick_y = -slot->substickY;
                    pad->cstick_y = cstick_y;
                    if (-31.0f < stick_x && stick_x <= 31.0f) {
                        stick_x = 0.0f;
                        pad->stick_x = 0;
                    }
                    if (-31.0f < stick_y && stick_y <= 31.0f) {
                        stick_y = 0.0f;
                        pad->stick_y = 0;
                    }
                    if (-31.0f < cstick_x && cstick_x <= 31.0f) {
                        cstick_x = 0.0f;
                        pad->cstick_x = 0;
                    }
                    if (-31.0f < cstick_y && cstick_y <= 31.0f) {
                        cstick_y = 0.0f;
                        pad->cstick_y = 0;
                    }
                    magnitude = newton_sqrtf(__fmadds(stick_x, stick_x, stick_y * stick_y));
                    if (0.0f != magnitude) {
                        magnitude *= 0.0078125f;
                    }
                    if (magnitude > 1.0f) {
                        magnitude = 1.0f;
                    }
                    pad->stick_magnitude = magnitude;
                    magnitude = newton_sqrtf(__fmadds(cstick_x, cstick_x, cstick_y * cstick_y));
                    if (0.0f != magnitude) {
                        magnitude *= 0.0078125f;
                    }
                    if (magnitude > 1.0f) {
                        magnitude = 1.0f;
                    }
                    pad->cstick_magnitude = magnitude;
                    pad->buttons &= ~(BUTTON_R | BUTTON_L);
                    pad->not_held &= ~(BUTTON_R | BUTTON_L);
                    pad->pressed_buttons &= ~(BUTTON_R | BUTTON_L);
                    pad->released &= ~(BUTTON_R | BUTTON_L);
                    if (pad->trigger_r > 0x70) {
                        pad->buttons |= BUTTON_R;
                        if (!(previous & BUTTON_R)) {
                            pad->pressed_buttons |= BUTTON_R;
                        }
                    } else {
                        pad->not_held |= BUTTON_R;
                        if (previous & BUTTON_R) {
                            pad->released |= BUTTON_R;
                        }
                    }
                    if (pad->trigger_l > 0x70) {
                        pad->buttons |= BUTTON_L;
                        if (!(previous & BUTTON_L)) {
                            pad->pressed_buttons |= BUTTON_L;
                        }
                    } else {
                        pad->not_held |= BUTTON_L;
                        if (previous & BUTTON_L) {
                            pad->released |= BUTTON_L;
                        }
                    }
                    previous = pad->held_with_sticks;
                    pad->held_with_sticks = pad->buttons &= ~(BUTTON_STICK_MASK | BUTTON_CSTICK_MASK);
                    pad->pressed_with_sticks = pad->pressed_buttons &= ~(BUTTON_STICK_MASK | BUTTON_CSTICK_MASK);
                    map_main_stick_to_buttons(pad, pad->stick_x, pad->stick_y, previous);
                    map_c_stick_to_buttons(pad, pad->cstick_x, pad->cstick_y, previous);
                    if (camera_ctrl_instance != NULL) {
                        if (is_split_screen()) {
                            stick_angle = camera_ctrl_instance->view_yaw[i] +
                                          (s32)(RADIANS_TO_ANGLE * atan2_float(stick_x, stick_y));
                            cstick_angle = camera_ctrl_instance->view_yaw[i] +
                                           (s32)(RADIANS_TO_ANGLE * atan2_float(cstick_x, cstick_y));
                        } else {
                            stick_angle = camera_ctrl_instance->view_yaw[0] +
                                          (s32)(RADIANS_TO_ANGLE * atan2_float(stick_x, stick_y));
                            cstick_angle = camera_ctrl_instance->view_yaw[0] +
                                           (s32)(RADIANS_TO_ANGLE * atan2_float(cstick_x, cstick_y));
                        }
                    } else {
                        stick_angle = (s32)(RADIANS_TO_ANGLE * atan2_float(stick_x, stick_y));
                        cstick_angle = (s32)(RADIANS_TO_ANGLE * atan2_float(cstick_x, cstick_y));
                    }
                    pad->stick_angle = (u16)stick_angle;
                    pad->cstick_angle = (u16)cstick_angle;
                    update_button_hold_counters(pad);
                } else {
                    pad->buttons = controller_default_pad_state.held;
                    pad->not_held = controller_default_pad_state.notHeld;
                    pad->pressed_buttons = controller_default_pad_state.pressed;
                    pad->released = controller_default_pad_state.released;
                    pad->trigger_l = controller_default_pad_state.trigL;
                    pad->trigger_r = controller_default_pad_state.trigR;
                    pad->stick_x = controller_default_pad_state.stickX;
                    pad->stick_y = controller_default_pad_state.stickY;
                    pad->cstick_x = controller_default_pad_state.substickX;
                    pad->cstick_y = controller_default_pad_state.substickY;
                    pad->stick_angle = 0;
                    pad->stick_magnitude = 0.0f;
                    for (j = 0; j < ARRAY_COUNT(pad->hold_frames); j++) {
                        pad->hold_frames[j] = 0;
                    }
                    pad->held_with_sticks = 0;
                    pad->pressed_with_sticks = 0;
                }
            }
        }
        update_pad_recalibration();
    }
}

void update_keyboard_input_frame() {
    hardware_keyboard_state.process_key_reports();
    if (!is_split_screen()) {
        ControllerInputContext *keyboard = &controller_input_state.keyboard;
        keyboard->poll_key_state();
        update_button_hold_counters(keyboard);
    }
}

s32 keyboard_read_key_checked(u8 key) {
    return keyboard_check_and_read((s32)(key));
}

// Resets on the reset button while the disc is out; reports a pending reset unless a memory card is busy.
s32 poll_reset_request(void) {
    if ((DVDCheckDisk() == 0) && (check_reset_button() != 0)) {
        reset_system();
    }
    return (memcard_access_active != 0) ? 0 : controller_reset_requested;
}

void update_pad_recalibration(void) {
    s32 i;
    s32 j;
    u32 channels[4] = { 0x80000000, 0x40000000, 0x20000000, 0x10000000 };
    for (i = 0; i < ARRAY_COUNT(controller_input_state.controllers); i++) {
        if ((controller_input_state.controllers[i].buttons & (BUTTON_B | BUTTON_START | BUTTON_X)) ==
            (BUTTON_B | BUTTON_START | BUTTON_X)) {
            pad_recalibration_hold_frames[i]++;
            if (15.0 == (f64)pad_recalibration_hold_frames[i]) {
                controller_reset_requested = 1;
                for (j = 0; j < ARRAY_COUNT(channels); j++) {
                    PADRecalibrate(channels[j]);
                }
            } else if ((f64)pad_recalibration_hold_frames[i] > 15.0) {
                pad_recalibration_hold_frames[i] = 16;
            }
        } else {
            pad_recalibration_hold_frames[i] = 0;
        }
    }
    for (i = 0; i < ARRAY_COUNT(controller_input_state.controllers); i++) {
        if ((controller_input_state.controllers[i].buttons & (BUTTON_START | BUTTON_Y | BUTTON_X)) ==
            (BUTTON_START | BUTTON_Y | BUTTON_X)) {
            pad_recalibration_counters[i]++;
            if ((f32)pad_recalibration_counters[i] >= 9.0e1f) {
                pad_recalibration_counters[i] = 0;
                PADRecalibrate(channels[i]);
            }
        } else {
            pad_recalibration_counters[i] = 0;
        }
    }
    if (check_reset_button() != 0) {
        controller_reset_requested = 1;
        for (j = 0; j < ARRAY_COUNT(channels); j++) {
            PADRecalibrate(channels[j]);
        }
    }
}

s32 keyboard_get_ascii_key() {
    s32 shift_held;
    s32 result;
    u8 key;
    if (hardware_keyboard_state.get_pending_count() == 0) {
        return 0;
    }
    result = hardware_keyboard_state.get_pending_key(0);
    key = result;
    shift_held = hardware_keyboard_state.is_shift_held();
    if ((((s32)key) >= 0x2A) && (((s32)key) <= 0x32)) {
        return key + 7;
    }
    if ((((s32)key) >= 0x10) && (((s32)key) <= 0x29)) {
        result = key + 0x51;
        if (shift_held != 0) {
            return key + 0x31;
        }
        return result;
    }
    switch (key) {
    case 0x33:
        return '0';
    case 0x61:
        return '\r';
    case 0x4C:
        return 0x1B;
    case 0x50:
        return '\b';
    case 0x51:
        return (float)'\t';
    case 0x3C:
        result = ',';
        if (shift_held != 0) {
            return '<';
        }
        return result;
    case 0x3D:
        result = '.';
        if (shift_held != 0) {
            return '>';
        }
        return result;
    case 0x39:
        result = ';';
        if (shift_held != 0) {
            return '+';
        }
        return result;
    case 0x3A:
        result = ':';
        if (shift_held != 0) {
            return '*';
        }
        return result;
    case 0x52:
        if (shift_held != 0) {
            return '_';
        }
    default:
        result = 0;
        return result;
    }
}

StickEscapeDetector::StickEscapeDetector() {
    last_stick_angle = 0;
    last_turn_frame = 0;
    input = NULL;
}

void init_stick_escape_detector(StickEscapeDetector *detector, const ControllerInputContext *input) {
    if (input != NULL) {
        detector->input = input;
        detector->last_stick_angle = detector->input->stick_angle;
        detector->last_turn_frame = actor_frame_tick;
    }
}

s32 StickEscapeDetector::check_input_angle() {
    const ControllerInputContext *current = input;
    if (current == NULL) {
        return 0;
    }
    if (current->stick_magnitude < 0.5f) {
        return 0;
    }
    const s32 previous_angle = last_stick_angle;
    last_stick_angle = current->stick_angle;
    const u16 turn = previous_angle - last_stick_angle;
    if ((s32)turn > 0x5000 && (s32)turn < 0xB000) {
        const s32 previous_frame = last_turn_frame;
        last_turn_frame = actor_frame_tick;
        if (last_turn_frame - previous_frame < 8) {
            return 1;
        }
    }
    return 0;
}

s32 is_keyboard_key_pressed(u8 key) {
    return hardware_keyboard_state.is_key_pressed(key);
}

s32 keyboard_is_key_down(s32 key) {
    s32 i;
    s32 n;
    n = hardware_keyboard_state.get_pending_count();
    for (i = 0; i < n; i++) {
        if ((u8)key == hardware_keyboard_state.get_pending_key(i)) {
            return 1;
        }
    }
    return 0;
}

s32 keyboard_read_input(u8 key) {
    if (hardware_keyboard_state.check_input_ready()) {
        return is_keyboard_key_pressed(key);
    }
    return 0;
}

s32 keyboard_check_and_read(s32 key) {
    if (hardware_keyboard_state.check_input_ready()) {
        return keyboard_is_key_down(key);
    }
    return 0;
}

s32 is_keyboard_shift_held(void) {
    return hardware_keyboard_state.is_shift_held();
}

s32 is_keyboard_control_held(void) {
    return hardware_keyboard_state.is_control_held();
}

s32 check_reset_button() {
    if (OSGetResetButtonState() != 0) {
        keyboard_reset_button_pressed = 1;
    }
    if (keyboard_reset_button_pressed != 0) {
        if (OSGetResetButtonState() != 0) {
            return 0;
        }
        keyboard_reset_button_pressed = 0;
        return 1;
    }
    return 0;
}

s32 any_pad_input_active() {
    s32 i;
    for (i = 0; i < ARRAY_COUNT(controller_input_state.sources); i++) {
        PadSlot *slot = controller_input_state.sources[i];
        if (slot->pressed != 0 || slot->trigR >= 10 || slot->trigL >= 10 || slot->stickX >= 10 || slot->stickX <= -10 ||
            slot->stickY >= 10 || slot->stickY <= -10) {
            return 1;
        }
    }
    return 0;
}

void clear_controller_reset_request() {
    controller_reset_requested = 0;
}
