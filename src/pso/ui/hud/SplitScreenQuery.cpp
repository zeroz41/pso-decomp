#include "types.h"
#include "pso/object/base/TObjCharaHelpers.h"
#include "pso/ui/hud/SplitScreenQuery.h"

s32 is_split_screen_active() {
    return is_split_screen() == 1 ? 1 : 0;
}
