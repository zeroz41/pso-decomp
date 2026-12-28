#ifndef PSO_UI_CHARCREATE_CREATIONINPUT_H
#define PSO_UI_CHARCREATE_CREATIONINPUT_H

#include "types.h"

struct CreationInputState {
    s32 reserved_0;
    s32 repeat_direction;
    s32 repeat_frames;
    s32 held_buttons;
    s32 pressed_buttons;
    s32 repeated_buttons;
};

LAYOUT_ASSERT(CreationInputState_size, sizeof(CreationInputState) == 0x18);

extern CreationInputState creation_input_state;
extern const CreationInputState default_creation_input_state;

__declspec(section ".sdata2") extern const f32 creation_stick_range;
__declspec(section ".sdata2") extern const f32 creation_stick_dead_zone;
__declspec(section ".sdata2") extern const f32 creation_stick_zero;

s32 creation_buttons_held(s32 mask);
s32 creation_buttons_pressed(s32 mask);
s32 creation_direction_repeated(s32 mask);
void update_creation_direction_repeat();
void reset_creation_input_state();
void get_creation_pad_stick(s32 *angle, f32 *magnitude);

struct PadSlot;

// Physical controller currently assigned to character creation.
PadSlot *get_creation_pad(void);

#endif
