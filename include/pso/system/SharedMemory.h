#ifndef PSO_UNK_SHAREDMEMORY_H
#define PSO_UNK_SHAREDMEMORY_H

#include "types.h"
#include <stddef.h>

#define SHARED_MEMORY_MAGIC 0x53454741 // 'SEGA'

// SharedMemory::flags
#define SHARED_MEMORY_DATA_SET 0x1
#define SHARED_MEMORY_UPLOAD_DATA_SET 0x4
#define SHARED_MEMORY_DOWNLOAD_DATA_SET 0x20
#define SHARED_MEMORY_CONNECT_PARAM_SET 0x800
#define SHARED_MEMORY_DISC_MESSAGES_SET 0x1000

// Block named "Shared Memory Connect Parameter" by the string at its start.
struct SharedMemoryConnectParam {
    u8 pad_000[4];
    char name[0xF0];
    s32 check_param;
    u8 pad_0F8[0x44];
    s8 dial_type;
    s8 pad_13D;
    u8 pad_13E[0x82];
    s16 trial_param;
    s16 pad_1C2;
    u8 pad_1C4[0x78];
    s8 modem_flag;
    s8 check_char;
    s16 modem_param;
    u8 pad_240[0x120];
    s8 check_param_360;
    u8 pad_361[0x49F];
};

// Disc error messages.
struct SharedMemoryDiscMessages {
    // Which memory card slots the network settings are looked up in: 0 both, 1 slot A, 2 slot B.
    u8 card_slot_select;
    u8 pad_001[0x8B];
    char message[5][0x100];
};

// The 0x8000 bytes kept across the reset into the next DOL while the magic is set.
struct SharedMemory {
    u32 magic;
    s32 flags;
    u32 pad_008;
    u32 upload_data_size;
    u32 download_data_size;
    u32 data_size;
    u8 pad_018[4];
    s32 connect_param_size;
    u8 pad_020[0x2000];
    u8 upload_data[0x2000];
    u8 download_data[0x2000];
    u8 data[0x800];
    u8 unk_6820[0x800];
    SharedMemoryConnectParam connect_param;
    SharedMemoryDiscMessages disc_messages;
    u8 pad_7DAC[0x254];
};

LAYOUT_ASSERT(SharedMemory_size, sizeof(SharedMemory) == 0x8000);

LAYOUT_ASSERT(SharedMemoryCheckParamOffset, offsetof(SharedMemoryConnectParam, check_param) == 0xF4);
LAYOUT_ASSERT(SharedMemoryClientFlagOffset, offsetof(SharedMemoryConnectParam, dial_type) == 0x13C);
LAYOUT_ASSERT(SharedMemoryTrialParamOffset, offsetof(SharedMemoryConnectParam, trial_param) == 0x1C0);
LAYOUT_ASSERT(SharedMemoryModemFlagOffset, offsetof(SharedMemoryConnectParam, modem_flag) == 0x23C);
LAYOUT_ASSERT(SharedMemoryModemCharOffset, offsetof(SharedMemoryConnectParam, check_char) == 0x23D);
LAYOUT_ASSERT(SharedMemoryModemParamOffset, offsetof(SharedMemoryConnectParam, modem_param) == 0x23E);
LAYOUT_ASSERT(SharedMemoryCheckParam360Offset, offsetof(SharedMemoryConnectParam, check_param_360) == 0x360);
LAYOUT_ASSERT(SharedMemoryFlagsOffset, offsetof(SharedMemory, flags) == 0x4);
LAYOUT_ASSERT(SharedMemoryConnectParamOffset, offsetof(SharedMemory, connect_param) == 0x7020);
LAYOUT_ASSERT(SharedMemoryDiscMessagesOffset, offsetof(SharedMemory, disc_messages) == 0x7820);

// Header of a DOL executable.
struct DolHeader {
    u32 text_offset[7];
    u32 data_offset[11];
    u32 text_address[7];
    u32 data_address[11];
    u32 text_size[7];
    u32 data_size[11];
    u32 bss_address;
    u32 bss_size;
    u32 entry_point;
    u8 pad_0E4[0x1C];
};

LAYOUT_ASSERT(DolHeader_size, sizeof(DolHeader) == 0x100);

// Argument of LaunchDol: the DOL to start, its loaded image, and the bytes after
// this header to keep across the reset.
struct LaunchDolContext {
    char dol_name[0x100];
    s32 dol_size;
    DolHeader *dol_image;
    s32 keep_size;
    u8 pad_10C[4];
    SharedMemory shared_memory;
};

// The disc messages of the context LaunchDol relocates to 0x80003100, which survive the reset into the next DOL.
SharedMemoryDiscMessages relocated_disc_messages
    AT_ADDRESS(0x80003100 + offsetof(LaunchDolContext, shared_memory) + offsetof(SharedMemory, disc_messages));

extern LaunchDolContext *launch_dol_context;
extern SharedMemoryDiscMessages *shared_memory_disc_messages;
extern SharedMemory *shared_memory_block;
extern SharedMemoryConnectParam *shared_memory_connect_param;

extern "C" {
extern s32 shared_memory_ready;
void LaunchDol(LaunchDolContext *context);
}

#endif
