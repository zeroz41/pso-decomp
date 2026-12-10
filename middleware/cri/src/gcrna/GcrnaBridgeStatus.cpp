#include "types.h"
#include <cri/gcrna/GcrnaStatusBridge.h>
#include <cri/gcrna/GcrnaBridgeStatus.h>

s32 gcrna_bridge_set_header(GcrnaStream *stream, u8 *header) {
    gcrna_bridge_get_status();
    return 0;
}
