#ifndef PSO_OBJECT_CITY_CITYTRAFFIC_H
#define PSO_OBJECT_CITY_CITYTRAFFIC_H

#include "types.h"
#include <dolphin/mtx/GeoTypes.h>

struct Vec;

void free_buffer_pair_table(void);
void measure_traffic_path_lengths(void);
s32 sample_aircar_path_position(s32 lane, Vec *pos, f32 frame);

#endif
