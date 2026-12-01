#include "types.h"
#include <cri/gcrna/GcrnaBridgeLoop.h>
#include <cri/gcrna/GcrnaControlBridge.h>

void gcrna_bridge_set_loop_flag(GcrnaStream *stream, s32 enabled) {
    gcrna_set_loop_flag(stream, enabled);
}
