#include "types.h"
#include <cri/gcrna/GcrnaStatusBridge.h>
#include <cri/gcrna/GcrnaBridgeStatus.h>

s32 run_step_4430(GcrnaStream *stream, u8 *header) {
    gcrna_bridge_get_status();
    return 0;
}
