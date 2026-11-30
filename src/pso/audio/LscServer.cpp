#pragma readonly_strings on
#include "pso/audio/LscStream.h"
#include "pso/audio/LscLog.h"
#include "pso/audio/AdxStream.h"
#include "pso/audio/AdxStreamRuntime.h"
#include "pso/network/TLobby.h"
#include <string.h>
#include "pso/system/ArrayCount.h"

static char lsc_repeat_filename[0x28];

extern "C" {

// The three per-status steps are separate functions inlined into lsc_poll (CRI lsc_svr shape).
// Entry being read (status 1): follow the stream until it ends.
inline void lsc_step_read(LscStream *lsc_stream) {
    LscQueueEntry *entry;
    s32 status;
    if (lsc_stream->file_handle == 0) {
        lsc_log_printf("E0007: lsc->fp=NULL");
    } else {
        entry = &lsc_stream->entries[lsc_stream->read_index];
        status = get_adx_stream_status(lsc_stream->file_handle);
        if (status == 4) {
            lsc_stream->state = 3;
        } else if (status == 2) {
            entry->progress = get_adx_stream_file_offset(lsc_stream->file_handle);
        } else if (status == 3) {
            entry->progress = lsc_stream->file_sector_count;
            entry->status = 2;
        }
    }
}
// Entry finished (status 2): close it, step the queue, requeue it when repeating.
inline void lsc_step_end(LscStream *lsc_stream) {
    LscQueueEntry *entry;
    s32 open_mode = 0;
    s32 range_offset = 0;
    s32 range_length = 0;
    if (lsc_stream->file_handle != 0) {
        adxstm_close(lsc_stream->file_handle);
        lsc_stream->file_handle = 0;
        if ((s32)lsc_stream->repeat == 1) {
            entry = &lsc_stream->entries[lsc_stream->read_index];
            memcpy(lsc_repeat_filename, entry->filename, sizeof(lsc_repeat_filename) - 1);
            open_mode = entry->open_mode;
            range_offset = entry->range_offset;
            range_length = entry->range_length;
        }
        lsc_stream->queued_count--;
        lsc_stream->read_index = (lsc_stream->read_index + 1) % ARRAY_COUNT(lsc_stream->entries);
        if (lsc_stream->queued_count <= 0) {
            lsc_notify_queue_empty();
            lsc_stream->state = 1;
        }
        if ((s32)lsc_stream->repeat == 1) {
            lsc_enqueue_range(lsc_stream, lsc_repeat_filename, open_mode, range_offset, range_length);
        }
    }
}
// Entry waiting (status 0): open its file and start reading.
inline void lsc_step_wait(LscStream *lsc_stream) {
    LscQueueEntry *entry = &lsc_stream->entries[lsc_stream->read_index];
    if (lsc_stream->queued_count > 0) {
        if (lsc_stream->file_handle == 0) {
            lsc_stream->file_handle = ADXSTM_OpenFnameRangeExRt(entry->filename, entry->open_mode, entry->range_offset, entry->range_length, lsc_stream->stream);
            if (lsc_stream->file_handle == 0) {
                lsc_log_printf("E0004: Can not open '%s'", entry->filename);
            }
            s32 sector_count = (get_adx_stream_size(lsc_stream->file_handle) + 0x7FF) / 0x800;
            lsc_stream->read_started = 0;
            lsc_stream->file_sector_count = sector_count;
            entry->progress = 0;
        }
        if (lsc_stream->read_started == 0) {
            adxstm_set_read_range(lsc_stream->file_handle, lsc_stream->min_buffer_bytes, lsc_stream->buffer_capacity);
            seek_adx_stream_sector(lsc_stream->file_handle, 0);
            init_adx_stream_position(lsc_stream->file_handle);
            lsc_stream->read_started = 1;
        }
        entry->status = 1;
    } else if (lsc_stream->file_handle != 0) {
        lsc_log_printf("E0006: Illigal member nstm='%d' fp='%08x'h", lsc_stream->queued_count, lsc_stream->file_handle);
    }
}
void lsc_poll(LscStream *lsc_stream) {
    if ((s32)lsc_stream->paused == 1) {
        return;
    }
    if (lsc_stream->state != 2) {
        return;
    }
    if (lsc_stream->queued_count <= 0) {
        return;
    }
    if (lsc_stream->entries[lsc_stream->read_index].status == 1) {
        lsc_step_read(lsc_stream);
    }
    if (lsc_stream->entries[lsc_stream->read_index].status == 2) {
        lsc_step_end(lsc_stream);
    }
    if (lsc_stream->entries[lsc_stream->read_index].status == 0) {
        lsc_step_wait(lsc_stream);
    }
}

}
