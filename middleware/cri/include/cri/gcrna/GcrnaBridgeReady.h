#ifndef CRI_GCRNA_GCRNABRIDGEREADY_H
#define CRI_GCRNA_GCRNABRIDGEREADY_H

#include "types.h"

struct GcrnaStream;

extern "C" {
s32 gcrna_bridge_stream_ready(GcrnaStream *stream);
}

#endif
