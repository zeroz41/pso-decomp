#ifndef PSO_UI_WINDOW_WINDOWLAYOUTCAMERA2DATA_H
#define PSO_UI_WINDOW_WINDOWLAYOUTCAMERA2DATA_H
#include "types.h"
#include "pso/system/NinjaTypes.h"

// Defined by WindowLayoutCamera2Data.cpp (interim data-only unit): no code next to it reads it, so its
// real TU is not known yet.
// Split-screen window screen positions by window id for two views, read by get_window_layout_position
// (window_layout_position_table serves the other split-screen view counts).
extern const NJS_POINT2 window_layout_position_table_two_views[92];
#endif
