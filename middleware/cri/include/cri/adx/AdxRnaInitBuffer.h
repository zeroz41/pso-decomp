#ifndef CRI_ADX_ADXRNAINITBUFFER_H
#define CRI_ADX_ADXRNAINITBUFFER_H

#include "types.h"

extern "C" {
void adx_rna_set_buffer_storage(u8 *buffer, u32 size, s32 count);
}

#endif
