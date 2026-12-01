#ifndef PSO_AUDIO_GCRNACHANNELBRIDGE_H
#define PSO_AUDIO_GCRNACHANNELBRIDGE_H

#include "types.h"
#include <cri/gcrna/GcrnaStream.h>

extern "C" {
void gcrna_set_stream_count(GcrnaStream *stream, s32 stream_count);
}

#endif
