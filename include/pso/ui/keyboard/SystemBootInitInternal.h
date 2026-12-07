#ifndef PSO_UI_KEYBOARD_SYSTEMBOOTINITINTERNAL_H
#define PSO_UI_KEYBOARD_SYSTEMBOOTINITINTERNAL_H

#include "types.h"
#include <ginja/gjSystem.h>

void init_adx_audio_system(void);
void init_disc_error_messages(void);

// The 512 KB scratch buffer resources are decompressed into before they are parsed.
extern u8 *resource_decompress_buffer;

enum ResourceDecompressBufferSize { RESOURCE_DECOMPRESS_BUFFER_SIZE = 0x80000 };

extern s32 sound_requests_enabled;
s32 reset_sound_request_state(void);

#endif
