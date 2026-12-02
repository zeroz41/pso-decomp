#include "types.h"
#include <cri/gcrna/GcrnaBridgeReady.h>
#include <cri/gcrna/GcrnaStatusBridge.h>

s32 gcrna_bridge_stream_ready(GcrnaStream *stream) {
    return gcrna_bridge_is_ready();
}
