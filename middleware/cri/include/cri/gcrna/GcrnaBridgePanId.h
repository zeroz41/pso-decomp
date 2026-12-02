#ifndef CRI_GCRNA_GCRNABRIDGEPANID_H
#define CRI_GCRNA_GCRNABRIDGEPANID_H

#include "types.h"

struct GcrnaStream;

extern "C" {
void gcrna_bridge_set_pan_id(GcrnaStream *stream, s32 total_samples);
}

#endif
