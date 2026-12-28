#include <stdlib.h>
#include <string.h>
#include <dolphin/gba.h>
#include <dolphin/os/OSInterrupt.h>
#include <dolphin/os/OSTime.h>
#include <dolphin/os/OSSerial.h>
#include <dolphin/si.h>
#include "pso/system/ResourceFile.h"
#include "pso/network/GbaJoybootState.h"
#include "pso/system/GbaDownloadRuntime.h"
#include "pso/system/GbaAramCache.h"
#include "pso/quest/QuestOpcodeHandlers.h"
#include "pso/ui/frontend/TAdWarningBaseGC.h"
#include "pso/system/date.h"
#include "pso/network/TLobby.h"
#include "pso/render/TDLGraph.h"
#include "pso/ui/Language.h"
#include "pso/system/task/TObject.h"
#include "pso/system/memory.h"
#include "ArrayCount.h"

u8 *gba_download_data_buffer;
TDLGraph *gba_download_graph;
u32 gba_download_data_size;
volatile gba_download_state_id gba_download_state;
s32 gba_joyboot_send_length;
u8 *gba_joyboot_send_buffer;
u8 gba_joyboot_status;
unsigned char gba_identifier_value;
u16 gba_identifier_slot_plus_1;
// The game code the GBA program header carries at 0xAC (gba_calc_joyboot_checksum copies it in).
const u8 joyboot_game_code[4] = { 'G', 'P', 'O', 'E' };

#include "pso/ui/frontend/TAdSinglePlyChrSelectGC.h"
GbaJoybootState gba_joyboot_states[1];

void reset_joyboot_state(GbaJoybootState *state) {
    state->probe_counter = 0;
    state->reserved_02 = 0;
    state->timeout_counter = 0;
    state->phase = GBA_JOYBOOT_PHASE_WAIT_DEVICE;
    state->device_present = 0;
}

void gba_clear_identifiers(void) {
    gba_identifier_value = 0;
    gba_identifier_slot_plus_1 = 0;
}

void gba_joyboot_set_send_buffer(u8 *buffer, s32 length) {
    GbaJoybootState *state;
    s32 i;
    gba_joyboot_send_buffer = buffer;
    gba_joyboot_send_length = length;
    gba_joyboot_status = 0;
    state = gba_joyboot_states;
    for (i = 0; i < ARRAY_COUNT(gba_joyboot_states); i++, state++) {
        reset_joyboot_state(state);
    }
    gba_download_state = GBA_DOWNLOAD_IDLE;
}

void update_gba_joyboot_transfer(void) {
    probe_gba_device();
    if (get_gba_download_state() == GBA_DOWNLOAD_TIMED_OUT) {
        gba_joyboot_states[0].phase = GBA_JOYBOOT_PHASE_WAIT_DEVICE;
    }
    switch (gba_joyboot_states[0].phase) {
    case GBA_JOYBOOT_PHASE_WAIT_DEVICE:
        if (gba_joyboot_states[0].device_present != 0) {
            gba_joyboot_states[0].phase = GBA_JOYBOOT_PHASE_PREPARE_IMAGE;
        }
        break;
    case GBA_JOYBOOT_PHASE_PREPARE_IMAGE:
        stamp_joyboot_image(gba_identifier_slot_plus_1 - 1, gba_identifier_value);
        gba_clear_identifiers();
        gba_calc_joyboot_checksum();
        gba_joyboot_states[0].phase = GBA_JOYBOOT_PHASE_START;
        break;
    case GBA_JOYBOOT_PHASE_START:
        if (gba_joyboot_states[0].device_present != 0) {
            gba_start_joyboot();
            if (get_gba_download_state() != GBA_DOWNLOAD_RETRY) {
                gba_joyboot_states[0].phase = GBA_JOYBOOT_PHASE_TRANSFER;
            }
            GbaJoybootState *q = gba_joyboot_states;
            q->timeout_counter += 1;
            if ((f32)q->timeout_counter >= 120.0f) {
                gba_joyboot_states[0].timeout_counter = 120;
                gba_download_state = GBA_DOWNLOAD_TIMED_OUT;
            }
        }
        break;
    case GBA_JOYBOOT_PHASE_TRANSFER:
        if (get_gba_download_state() != GBA_DOWNLOAD_DONE && get_gba_download_state() != GBA_DOWNLOAD_TRANSFERRING) {
            gba_joyboot_states[0].phase = GBA_JOYBOOT_PHASE_WAIT_DEVICE;
        }
        break;
    }
}

void probe_gba_device(void) {
    gba_joyboot_states[0].probe_counter += 1;
    if (SIProbe(GBA_CHAN3) == SI_GBA) {
        gba_joyboot_states[0].probe_counter = 0;
        gba_joyboot_states[0].device_present = 1;
    } else {
        if (gba_joyboot_states[0].probe_counter >= 120.0f) {
            gba_joyboot_states[0].probe_counter = 120;
            gba_joyboot_states[0].device_present = 0;
            gba_download_state = GBA_DOWNLOAD_TIMED_OUT;
        } else {
            gba_download_state = GBA_DOWNLOAD_RETRY;
        }
    }
}

s32 gba_start_joyboot() {
    if (GBAJoyBootAsync(GBA_CHAN3, 0, 4, gba_joyboot_send_buffer, gba_joyboot_send_length, &gba_joyboot_status,
                        gba_joyboot_transfer_callback) == GBA_READY) {
        gba_download_state = GBA_DOWNLOAD_TRANSFERRING;
        return 1;
    }
    gba_download_state = GBA_DOWNLOAD_RETRY;
    return 0;
}

void gba_calc_joyboot_checksum() {
    u8 *q;
    s32 i;
    u8 *data = gba_joyboot_send_buffer;
    s32 k;
    u8 c;
    for (i = 0; i < ARRAY_COUNT(joyboot_game_code); i++) {
        data[0xAC + i] = joyboot_game_code[i];
    }
    q = data + 0xA0;
    c = 0xE7;
    k = 0xA0;
    for (i = 0; i < 29; i++) {
        k++;
        c -= *q++;
    }
    data[k] = c;
}

void stamp_joyboot_image(s32 unused, s32 stamp_enabled) {
    u32 secs;
    u32 stamp[3];
    DateStamp ds;
    u8 *obj;
    SystemSaveData *st;
    memset(stamp, 0, sizeof(stamp));
    obj = gba_joyboot_send_buffer;
    st = TAdSinglePlyChrSelectGC::get_global_state();
    if (st != 0) {
        if (stamp_enabled != 0) {
            getDateStamp(&ds);
            DateToSeconds(&ds, (int *)&secs);
            secs = __fmadds(100.0f, (1.0f / 32768.0f) * rand(), secs);
            memmove(&stamp[0], &st->serial_seed, sizeof(st->serial_seed));
            memmove(&stamp[1], &secs, sizeof(secs));
            memmove(obj + 0x2C0, stamp, sizeof(st->serial_seed) + sizeof(secs));
        }
        memset(obj + 0xCC, (u8)current_language, 1);
    }
}

u8 gba_download_update_graph() {
    u8 percentp;

    if (get_gba_download_state() == GBA_DOWNLOAD_TRANSFERRING) {
        if (GBAGetProcessStatus(GBA_CHAN3, &percentp) == GBA_READY) {
            return 0;
        }
        if (gba_download_graph != NULL) {
            TDLGraph::update_graph(percentp + 1, 101);
        }
        return percentp;
    }
    return 0;
}

void gba_init(void) {
    GBAInit();
}

void gba_download_load_from_aram(s32 unused) {
    u32 data_size;

    data_size = get_aligned_aram_alloc_size();
    gba_download_data_size = data_size;
    if (data_size > GBA_JOYBOOT_PROGRAM_SIZE_MAX) {
        gba_download_data_size = 0;
        return;
    }
    if (gba_download_data_buffer != NULL) {
        TAdWarningBaseGC::load_from_aram_sync(gba_download_data_buffer);
        gba_download_data_size = TAdWarningBaseGC::get_alloc_size();
        return;
    }
    gba_download_data_size = 0;
}

void gba_download_load_file(const char *filename) {
    u32 resource_file_size;

    resource_file_size = get_resource_file_size(filename);
    gba_download_data_size = resource_file_size;
    if (resource_file_size > GBA_JOYBOOT_PROGRAM_SIZE_MAX) {
        gba_download_data_size = 0;
        return;
    }
    if (gba_download_data_buffer != NULL) {
        read_disc_file(filename, gba_download_data_buffer);
        return;
    }
    gba_download_data_size = 0;
}

void gba_joyboot_transfer_callback(s32 channel, s32 status) {
    switch (status) {
    case GBA_READY:
        gba_download_state = GBA_DOWNLOAD_DONE;
        break;
    case GBA_NOT_READY:
    case GBA_JOYBOOT_UNKNOWN_STATE:
    case GBA_JOYBOOT_ERR_INVALID:
        gba_download_state = GBA_DOWNLOAD_RETRY;
        break;
    default:
        gba_download_state = GBA_DOWNLOAD_RETRY;
        break;
    }
    GbaJoybootState *q = gba_joyboot_states;
    q->timeout_counter += 1;
    if ((f32)q->timeout_counter >= 120.0f) {
        gba_joyboot_states[0].timeout_counter = 120;
        gba_download_state = GBA_DOWNLOAD_TIMED_OUT;
    }
}

void gba_download_alloc_buffer() {
    gba_download_data_buffer = NULL;
    gba_download_data_size = 0;
    gba_download_data_buffer = static_cast<u8 *>(xmalloc(GBA_JOYBOOT_PROGRAM_SIZE_MAX));
    gba_download_data_size = 0;
}

void gba_download_free_buffer() {
    if (gba_download_data_buffer != NULL) {
        xfree(gba_download_data_buffer);
        gba_download_data_buffer = NULL;
    }
    gba_download_data_size = 0;
}

void gba_download_create_graph() {
    TDLGraph *graph;

    if (gba_download_graph == NULL) {
        graph = TDLGraph::create();
        gba_download_graph = graph;
        if (graph != NULL) {
            graph->set_graph_param(DL_GRAPH_SHOW_PERCENT);
        }
    }
}

void gba_download_destroy_graph() {
    if (gba_download_graph != NULL) {
        gba_download_graph->queue_destruction();
        gba_download_graph = NULL;
    }
    gba_joyboot_states[0].device_present = 0;
}
