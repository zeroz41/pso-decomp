#ifndef CRI_ADX_ADXCACHECONTROL_H
#define CRI_ADX_ADXCACHECONTROL_H

#include "types.h"

extern "C" {
void adx_invalidate_cache(void *start, u32 length);
}

#endif
