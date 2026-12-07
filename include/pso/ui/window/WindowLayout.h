#ifndef PSO_UI_WINDOW_WINDOWLAYOUT_H
#define PSO_UI_WINDOW_WINDOWLAYOUT_H

#include "types.h"
#include "pso/ui/window/WindowMenuFactory.h"
#include "pso/system/NinjaTypes.h"

// Window placement helpers shared by the menu windows. get_window_layout_position is defined in
// WindowLayoutOrder.cpp. It returns NJS_POINT2 *: its tables are const, but the keyboard, window and copy_vec2
// readers take NJS_POINT2 * (each stores x before it reads y).
NJS_POINT2 *get_window_layout_position(s32 idx);

// The y of a window id's screen position.
f32 get_window_layout_y(s32 idx);

#endif
