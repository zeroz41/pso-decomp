#ifndef CRI_GCRNA_GCRNABRIDGELOOP_H
#define CRI_GCRNA_GCRNABRIDGELOOP_H

#include "types.h"

struct GcrnaStream;

extern "C" {
void gcrna_bridge_set_loop_flag(GcrnaStream *stream, s32 enabled);
}

#endif
