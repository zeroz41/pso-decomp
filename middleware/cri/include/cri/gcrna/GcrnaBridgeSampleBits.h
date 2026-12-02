#ifndef CRI_GCRNA_GCRNABRIDGESAMPLEBITS_H
#define CRI_GCRNA_GCRNABRIDGESAMPLEBITS_H

#include "types.h"

struct GcrnaStream;

extern "C" {
void gcrna_bridge_set_sample_bits(GcrnaStream *stream, s32 sample_bits);
}

#endif
