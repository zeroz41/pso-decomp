#include "types.h"
#include "pso/ui/window/TWindowBase.h"

void TWindowBase::set_position(NJS_POINT2 *pos) {
    if ((this->target_position.x != pos->x) || (this->target_position.y != pos->y)) {
        this->target_position.x = pos->x;
        this->target_position.y = pos->y;
        this->tween_ticks = 3;
    }
}
