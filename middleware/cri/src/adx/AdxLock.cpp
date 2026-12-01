// CRI adx_crs.c: the ADX critical section (ADXCRS_Unlock, ADXCRS_Lock, ADXCRS_Init).
#include "types.h"
#include <cri/adx/AdxLock.h>
#include <cri/svm/CriSvm.h>
#include "pso/network/TLobby.h"
#include <cri/lsc/LscStream.h>
#include <cri/adx/AdxStreamRuntime.h>
#include <cri/adx/AdxEncoder.h>
#include <cri/RefCountedWorkBuffer.h>
#include <cri/sj/SjMemoryBuffer.h>
#include <cri/sj/SjRingBuffer.h>
#include <cri/adx/Adxf.h>
#include <cri/cvfs/CvFs.h>


s32 init_ref_count;

void adx_unlock() {
    s32 depth;

    depth = init_ref_count - 1;
    init_ref_count = depth;
    if (depth == 0) {
        svm_unlock();
    }
}

void adx_lock() {
    if (init_ref_count == 0) {
        svm_lock();
    }
    init_ref_count += 1;
}

void reset_init_ref_count(void) {
    init_ref_count = 0;
}

