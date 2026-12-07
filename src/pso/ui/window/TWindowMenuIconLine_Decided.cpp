#include "types.h"
#include "pso/ui/window/TWindowMenuIconLine.h"
#include "pso/ui/window/TWindowSubItem.h"
#include "pso/ui/window/TWindowSubStatusDisp.h"
#include "pso/ui/window/HeadingEntry.h"

void TWindowMenuIconLine::clear_decided() {
    this->state_flags &= ~0x2;
    if (this->status_display != NULL) {
        this->status_display->set_state(HEADING_STATE_ACTIVE);
    }
}
