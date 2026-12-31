#include <dolphin/os/OSThread.h>
#include <cri/adx/AdxError.h>
#include <cri/adx/AdxLock.h>
#include <cri/sj/SjMemoryBuffer.h>
#include <cri/adx/AdxStreamRuntime.h>
#include <cri/adx/AdxmThreadStorage.h>
#include <cri/adx/AdxtInternal.h>
#include <cri/lsc/LscStream.h>

#include "types.h"
#include "ByteOrder.h"
#include <cri/svm/CriSvm.h>

void ADXT_StartMemIdx(AdxtPlayer *player, u8 *table_data, s32 entry_index) {
    SjObject *sj;
    stop_audio_stream(player);
    if (entry_index >= pso_read_be32(&((AdxtMemTableEntry *)table_data)[0].length) || entry_index < 0) {
        return;
    }
    adx_lock();
    sj = sj_memory_buffer_create(table_data + pso_read_be32(&((AdxtMemTableEntry *)(table_data + (entry_index + 1) * sizeof(AdxtMemTableEntry)))->offset), 0x40000000);
    if (sj == 0) {
        adx_unlock();
        adxerr_report("E8101207: can't create sj (ADXT_StartMemIdx)");
        return;
    }
    start_stream_playback(player, sj);
    player->source_type = 2;
    player->sync_mode_flag = 0;
    adx_unlock();
}

void ADXT_StartFname(AdxtPlayer *player, const char *name) {
    stop_audio_stream(player);
    adx_lock();
    if ((player->stream_file = ADXSTM_OpenFnameEx(name, player->input_ring)) == 0) {
        adx_unlock();
        adxerr_report_pair("E8101205 ADXT_StartFname: can't open ", name);
        player->error_code = -1;
        player->stat = 6;
    } else {
        configure_audio_stream_output(player);
        player->sync_mode_flag = 0;
        adx_unlock();
    }
}

