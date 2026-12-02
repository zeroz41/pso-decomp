#ifndef CRI_GCRNA_GCRNABUFFERQUERY_H
#define CRI_GCRNA_GCRNABUFFERQUERY_H

#include "types.h"
#include <cri/gcrna/GcrnaStream.h>

extern "C" {
u32 get_packet_size(GcrnaStream *stream);
u32 get_available_size(GcrnaStream *stream);
}

#endif
