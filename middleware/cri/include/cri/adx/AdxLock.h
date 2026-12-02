#ifndef CRI_ADX_ADXLOCK_H
#define CRI_ADX_ADXLOCK_H

#include "types.h"

// --- C functions defined in AdxLock.cpp ---
extern "C" {
void reset_init_ref_count(void);
}
// --- end of C functions

extern "C" {
void adx_unlock();
void adx_lock();
}

#endif
