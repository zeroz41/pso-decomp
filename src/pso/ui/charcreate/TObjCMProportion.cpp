#include "types.h"
#include "pso/ui/charcreate/TChCrEffCtrlPl.h"
#include "pso/ui/charcreate/CreationInput.h"
#include "pso/system/ControllerInputState.h"
#include "pso/ui/frontend/MultiChrSelectSlot.h"
#include "pso/ui/charcreate/TObjCMProportion.h"
#include <ginja/ChunkMaterialState.h>
#include "pso/ui/charcreate/TChCrCharSelect.h"
#include "pso/system/ControllerInput.h"
#include "pso/object/base/TObjAction.h"
#include "pso/ui/frontend/TAdChrSelPlyPlateGC.h"
#include "AngleUnits.h"
#include "ArrayCount.h"

PadSlot *get_creation_pad(void) {
    return controller_physical_port_bank.sources[TChCrEffCtrlPl::get_clamped_player_index()];
}

s32 TChCrEffCtrlPl::get_clamped_player_index() {
    s32 index = is_selection_confirmed();
    if (index < 0 || index > 3) {
        index = 0;
    }
    return index;
}

int should_show_controller_plate() {
    return is_multi_chr_select_slot_chosen();
}

__declspec(section ".rodata") CreationInputState default_creation_input_state = { 0 };

static s32 cm_proportion_pad_button_masks[4] = { BUTTON_UP, BUTTON_DOWN, BUTTON_LEFT, BUTTON_RIGHT };
static s32 creation_direction_priority_masks[4] = { BUTTON_UP, BUTTON_DOWN, BUTTON_LEFT, BUTTON_RIGHT };
CreationInputState creation_input_state;

s32 creation_direction_repeated(s32 mask) {
    return (u8)((creation_input_state.repeated_buttons & mask) != 0);
}

f32 TObjCMProportion::get_ratio() {
    return (f32)get_creation_pad()->trigR / 255.0f;
}

f32 TObjCMProportion::get_right_trigger_ratio() {
    return (f32)get_creation_pad()->trigL / 255.0f;
}

void get_creation_pad_stick(s32 *angle, f32 *magnitude) {
    f32 x = (f32)get_creation_pad()->stickX;
    f32 y = (f32)get_creation_pad()->stickY;
    f32 d;
    s32 ang = (s32)(RADIANS_TO_ANGLE * atan2_float(x, -y));
    d = newton_sqrtf(__fmadds(x, x, y * y)) / creation_stick_range;
    if (d > 1.0f) {
        d = 1.0f;
    }
    if (d < creation_stick_dead_zone) {
        ang = 0;
        d = creation_stick_zero;
    }
    if (angle != NULL) {
        *angle = ang;
    }
    if (magnitude != NULL) {
        *magnitude = d;
    }
}

s32 creation_buttons_held(s32 mask) {
    return (u8)((creation_input_state.held_buttons & mask) != 0);
}

s32 creation_buttons_pressed(s32 mask) {
    return (u8)((creation_input_state.pressed_buttons & mask) != 0);
}

void update_creation_direction_repeat(void) {
    s32 held = creation_input_state.held_buttons & (BUTTON_UP | BUTTON_DOWN | BUTTON_LEFT | BUTTON_RIGHT);
    s32 rest;
    s32 *p;
    creation_input_state.repeated_buttons = 0;
    if (held == 0) {
        creation_input_state.repeat_frames = 0;
        creation_input_state.repeat_direction = 0;
        creation_input_state.repeated_buttons = 0;
        return;
    }
    if (held & creation_input_state.repeat_direction) {
        creation_input_state.repeat_frames++;
        if (creation_input_state.repeat_frames == 7 || creation_input_state.repeat_frames >= 10) {
            creation_input_state.repeated_buttons = creation_input_state.repeat_direction;
            creation_input_state.repeat_frames = 7;
        }
        return;
    }
    rest = held;
    p = creation_direction_priority_masks;
    while ((rest &= ~*p) != 0) {
        p++;
    }
    creation_input_state.repeat_direction = held & *p;
    creation_input_state.repeated_buttons = creation_input_state.repeat_direction;
    creation_input_state.repeat_frames = 0;
}

void TObjCMProportion::poll_pad_buttons() {
    s32 old = creation_input_state.held_buttons;
    s32 i;
    creation_input_state.held_buttons = get_creation_pad()->held;
    if (!(creation_input_state.held_buttons & (BUTTON_UP | BUTTON_DOWN | BUTTON_LEFT | BUTTON_RIGHT))) {
        if (get_creation_pad()->stickX < -115) {
            creation_input_state.held_buttons |= BUTTON_LEFT;
        } else if (get_creation_pad()->stickX > 115) {
            creation_input_state.held_buttons |= BUTTON_RIGHT;
        } else if (get_creation_pad()->stickY < -115) {
            creation_input_state.held_buttons |= BUTTON_UP;
        } else if (get_creation_pad()->stickY > 115) {
            creation_input_state.held_buttons |= BUTTON_DOWN;
        } else {
            for (i = 0; i < ARRAY_COUNT(cm_proportion_pad_button_masks); i++) {
                if (test_previous_buttons_color(&controller_input_state.keyboard, cm_proportion_pad_button_masks[i])) {
                    creation_input_state.held_buttons |= cm_proportion_pad_button_masks[i];
                    break;
                }
            }
        }
    }
    if (!(creation_input_state.held_buttons & BUTTON_A) &&
        test_previous_buttons_color(&controller_input_state.keyboard, BUTTON_A)) {
        creation_input_state.held_buttons |= BUTTON_A;
    }
    if (!(creation_input_state.held_buttons & BUTTON_B) &&
        test_previous_buttons_color(&controller_input_state.keyboard, BUTTON_B)) {
        creation_input_state.held_buttons |= BUTTON_B;
    }
    creation_input_state.pressed_buttons = creation_input_state.held_buttons & ~old;
}

__declspec(section ".sdata2") extern const f32 creation_stick_range = 115.2f;
__declspec(section ".sdata2") extern const f32 creation_stick_dead_zone = 0.1f;
__declspec(section ".sdata2") extern const f32 creation_stick_zero = 0.0f;

void TChCrCharSelect::reset_proportions() {
    TObjCMProportion::poll_pad_buttons();
    update_creation_direction_repeat();
}

void reset_creation_input_state() {
    copy_creation_input_state(&creation_input_state, &default_creation_input_state);
}

void copy_creation_input_state(CreationInputState *dst, CreationInputState *src) {
    dst->reserved_0 = src->reserved_0;
    dst->repeat_direction = src->repeat_direction;
    dst->repeat_frames = src->repeat_frames;
    dst->held_buttons = src->held_buttons;
    dst->pressed_buttons = src->pressed_buttons;
    dst->repeated_buttons = src->repeated_buttons;
}
