#ifndef CRI_GCRNA_GCRNABRIDGESTATUS_H
#define CRI_GCRNA_GCRNABRIDGESTATUS_H

#include "types.h"

struct GcrnaStream;

extern "C" {
s32 run_step_4430(GcrnaStream *stream, u8 *header);
}

#endif
