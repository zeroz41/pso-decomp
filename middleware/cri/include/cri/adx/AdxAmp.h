#ifndef CRI_ADX_ADXAMP_H
#define CRI_ADX_ADXAMP_H

#include "types.h"

struct AdxAmp {
    void set_packet_flags(s32 sfreq);

    u8 pad_00[0x20];
    s32 sfreq;
    u8 pad_24[0xC];
};
LAYOUT_ASSERT(AdxAmp_size, sizeof(AdxAmp) == 0x30);

extern "C" {
void adx_amp_destroy(AdxAmp *amp);
}

#endif
