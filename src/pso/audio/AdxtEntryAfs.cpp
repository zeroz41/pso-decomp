#define PSO_SDK_COMPACT_MATH
#include <dolphin/os/OSThread.h>
#include "pso/audio/AdxError.h"
#include "pso/audio/Adxf.h"
#include "pso/audio/AdxLock.h"
#include "pso/audio/AdxtEntryAfs.h"
#include "pso/network/TLobby.h"
#undef PSO_SDK_COMPACT_MATH
#include <string.h>
#include "pso/audio/AdxEncoder.h"
#include "pso/audio/AdxStreamRuntime.h"
#include "pso/audio/AdxtInternal.h"
#include "pso/audio/LscStream.h"

#include "types.h"

#pragma readonly_strings on

extern "C" {
u8 adx_stream_ring_buffer_storage[0x40];
u8 adx_stream_ring_buffer[0x400];

void adxt_encode_into_input(AdxtPlayer *player, s32 channels, s32 sample_rate, s32 total_samples) {
    SjRingBuffer *arr[2];
    SjChunk b1;
    SjChunk b2;
    SjRingBuffer *src;
    SjRingBuffer *dst;
    AdxEncoder *enc;
    adx_encoder_pool_init();
    src = sj_ring_buffer_create(adx_stream_ring_buffer, sizeof(adx_stream_ring_buffer), 0);
    // The game declares each 32-byte half of the storage as a 1024-byte ring.
    arr[0] = sj_ring_buffer_create(adx_stream_ring_buffer_storage, 1024, 0);
    arr[1] = sj_ring_buffer_create(adx_stream_ring_buffer_storage + 32, 1024, 0);
    dst = player->input_sj;
    enc = adx_encoder_create(2, arr, src);
    adx_encoder_set_input_info(enc, channels, sample_rate, total_samples);
    adx_encoder_start(enc);
    adx_encoder_exec_server();
    src->interface->get_chunk(src, 1, sizeof(adx_stream_ring_buffer), &b1);
    if (b1.size == 0) {
        for (;;) {
        }
    }
    dst->interface->get_chunk(dst, 0, b1.size, &b2);
    if (b2.size < b1.size) {
        for (;;) {
        }
    }
    memcpy(b2.data, b1.data, b1.size);
    src->interface->put_chunk(src, 0, &b1);
    dst->interface->put_chunk(dst, 1, &b2);
    adx_encoder_end_input(enc);
    adx_encoder_destroy(enc);
    src->interface->destroy(src);
    arr[1]->interface->destroy(arr[1]);
    arr[0]->interface->destroy(arr[0]);
    adx_encoder_pool_finish();
}

s32 get_stream_queued_count(AdxtPlayer *player) {
    return lsc_get_queued_stream_count(player->lsc_stream);
}

s32 adxt_entry_count;

void adxt_start_seamless(AdxtPlayer *player) {
    LscStream *lsc;
    lsc = player->lsc_stream;
    adxt_stop_decoding(player);
    adx_lock();
    start_stream_playback(player, player->input_ring);
    player->input_sj->interface->reset(player->input_sj);
    player->source_type = 4;
    lsc_set_min_buffer_bytes(lsc, player->min_sectors << 0xB);
    lsc_start(lsc);
    player->sync_mode_flag = 1;
    adx_unlock();
}
}
static const char adxt_entry_afs_error_message[] = "E0071301 ADXT_EntryAfs: can't entry ";
extern char music_stream_afs_filename_buffer[];
void ADXT_EntryAfs(AdxtPlayer *player, s32 partition_id, s32 file_id) {
    char buf[16];
    s32 a;
    s32 b;
    s32 c;
    LscStream *h;
    h = player->lsc_stream;
    if (ADXF_GetFnameRangeEx(partition_id, file_id, music_stream_afs_filename_buffer, &a, &b, &c) == 0) {
        lsc_enqueue_range(h, music_stream_afs_filename_buffer, a, b, c);
        return;
    }
    adxerr_format_id_pair(partition_id, file_id, buf, 0x10);
    adxerr_report_pair(adxt_entry_afs_error_message, buf);
}


void adxt_entry_count_decrement(void) {
    adxt_entry_count -= 1;
}

void adxt_entry_count_increment(void) {
    adxt_entry_count += 1;
}


char music_stream_afs_filename_buffer[0x120];
