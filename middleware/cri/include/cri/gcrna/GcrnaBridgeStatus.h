#ifndef CRI_GCRNA_GCRNABRIDGESTATUS_H
#define CRI_GCRNA_GCRNABRIDGESTATUS_H

#include "types.h"

struct GcrnaStream;

extern "C" {
// AdxtServer passes the input stream header here when its format is 2; the GameCube bridge only polls its status.
s32 gcrna_bridge_set_header(GcrnaStream *stream, u8 *header);
}

#endif
