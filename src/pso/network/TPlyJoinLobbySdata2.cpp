#include "types.h"
#include "pso/ui/hud/TMainCursor.h"

// Data-only unit: the first two floats of TMainCursor's .sdata2 pool; TMainCursor keeps them extern.


__declspec(section ".sdata2") extern const f32 cursor_float_zero = 0.0f;

__declspec(section ".sdata2") extern const f32 lock_on_max_target_dist = 640000.0f;
