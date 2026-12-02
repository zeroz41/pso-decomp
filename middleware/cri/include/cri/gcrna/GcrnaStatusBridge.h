#ifndef CRI_GCRNA_GCRNASTATUSBRIDGE_H
#define CRI_GCRNA_GCRNASTATUSBRIDGE_H

#include "types.h"
#include <cri/gcrna/GcrnaStream.h>

extern "C" {
s32 gcrna_bridge_is_ready(void);
s32 gcrna_bridge_get_status(void);
void gcrna_set_sample_bits(GcrnaStream *stream, s32 sample_bits);
}

#endif
