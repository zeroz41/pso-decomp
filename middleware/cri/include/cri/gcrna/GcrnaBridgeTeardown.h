#ifndef CRI_GCRNA_GCRNABRIDGETEARDOWN_H
#define CRI_GCRNA_GCRNABRIDGETEARDOWN_H

#include "types.h"

struct GcrnaStream;

extern "C" {
void gcrna_bridge_destroy(GcrnaStream *stream);
}

#endif
