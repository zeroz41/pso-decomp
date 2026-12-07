#ifndef PSO_SYSTEM_GBADOWNLOADRUNTIME_H
#define PSO_SYSTEM_GBADOWNLOADRUNTIME_H

#include "types.h"

struct GbaJoybootState;

// gba_download_state, the progress of the joyboot download to the GBA: reset by gba_joyboot_set_send_buffer, RETRY
// while the GBA is not ready, TIMED_OUT after 120 failed tries, TRANSFERRING once GBAJoyBootAsync started and DONE from
// its callback.
enum gba_download_state_id {
    GBA_DOWNLOAD_IDLE = 0,
    GBA_DOWNLOAD_RETRY = 1,
    GBA_DOWNLOAD_TIMED_OUT = 2,
    GBA_DOWNLOAD_TRANSFERRING = 3,
    GBA_DOWNLOAD_DONE = 4,
};

// GbaJoybootState::phase, the steps of update_gba_joyboot_transfer.
enum gba_joyboot_phase {
    GBA_JOYBOOT_PHASE_WAIT_DEVICE = 0,
    GBA_JOYBOOT_PHASE_PREPARE_IMAGE = 1,
    GBA_JOYBOOT_PHASE_START = 2,
    GBA_JOYBOOT_PHASE_TRANSFER = 3,
};

extern u8 *gba_download_data_buffer;
extern u32 gba_download_data_size;
extern volatile gba_download_state_id gba_download_state;
extern u8 gba_identifier_value;
extern u16 gba_identifier_slot_plus_1;

void gba_init(void);
void stamp_joyboot_image(s32 unused, s32 stamp_enabled);
void probe_gba_device(void);
void gba_clear_identifiers(void);
struct GbaJoybootState;
void reset_joyboot_state(GbaJoybootState *state);

void gba_download_destroy_graph();
void gba_download_create_graph();
void gba_download_free_buffer();
void gba_download_alloc_buffer();
void gba_download_load_file(const char *filename);
// Copies the image cached in ARAM into gba_download_data_buffer; gba_download_data_size stays 0 when the image
// is over 256 KB or there is no buffer. Its argument is not read.
void gba_download_load_from_aram(s32 unused);
u8 gba_download_update_graph();
void gba_calc_joyboot_checksum();
s32 gba_start_joyboot();
void gba_joyboot_set_send_buffer(u8 *buffer, s32 length);

struct JoybootStampRecord {
    u32 a;
    u32 b;
    u32 c;
};

#endif
