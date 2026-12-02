#ifndef CRI_ADX_ADXSTREAMLOCK_H
#define CRI_ADX_ADXSTREAMLOCK_H

#include "types.h"

extern "C" {
void aix_interrupt_lock_enter(void);
}

extern "C" {
void adx_interrupt_lock_leave();
}

#endif
