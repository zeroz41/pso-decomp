// CRI adx_fsvr.c: ADXT_ExecFsSvr, one pass of the file-system servers.
#include "types.h"
#include <cri/adx/AdxLock.h>
#include <cri/adx/AdxFsServer.h>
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

s32 adxt_fs_svr_phase;

void ADXT_ExecFsSvr(void) {
    if (adxt_fs_svr_phase == 0) {
        adx_lock();
        adxt_fs_svr_phase = 1;
        update_active_stream_reads();
        adxt_fs_svr_phase = 2;
        exec_device_servers();
        adxt_fs_svr_phase = 5;
        update_active_stream_reads();
        adxt_fs_svr_phase = 6;
        adxf_exec_server();
        adxt_fs_svr_phase = 0;
        adx_unlock();
    }
}
