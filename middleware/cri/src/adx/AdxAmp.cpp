// CRI adx_amp.c: the ADXAMP volume stage (ADXAMP_SetSfreq, ADXAMP_Destroy).
#include "types.h"
#include <cri/adx/AdxLock.h>
#include <string.h>
#include <cri/adx/AdxAmp.h>

void AdxAmp::set_packet_flags(s32 sfreq) {
    this->sfreq = sfreq;
}

void adx_amp_destroy(AdxAmp *amp) {
    if (amp != NULL) {
        adx_lock();
        memset(amp, 0, sizeof(AdxAmp));
        adx_unlock();
    }
}
