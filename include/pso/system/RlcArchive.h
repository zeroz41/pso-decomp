#ifndef PSO_SYSTEM_RLC_ARCHIVE_H
#define PSO_SYSTEM_RLC_ARCHIVE_H

#include "types.h"

// RLC stores header and directory words in big-endian byte order.
struct RlcDirectoryEntry {
    s8 offset_be[4];
    s8 size_be[4];

    u32 get_size();
    u32 get_offset();
    u32 read_be32(const s8 *bytes);
};

struct RlcHeader {
    u8 pad_00[0x10];
    s8 chunk_count_be[4];
    s8 directory_offset_be[4];
    u8 pad_18[8];

    u32 get_directory_offset();
    u32 get_chunk_count();
    u32 read_be32(const s8 *bytes);
};

LAYOUT_ASSERT(RlcDirectoryEntry_size, sizeof(RlcDirectoryEntry) == 8);
LAYOUT_ASSERT(RlcHeader_size, sizeof(RlcHeader) == 0x20);

// RlcArchive::error: the file has no size (init), reading it failed (open_stream), no file name was given
// (start_capture), the buffer could not be allocated (alloc_buffer), or the header is not set (get_chunk_count).
enum RlcArchive_error {
    RLC_ARCHIVE_ERROR_NONE = 0,
    RLC_ARCHIVE_ERROR_NO_SIZE = 1,
    RLC_ARCHIVE_ERROR_READ_FAILED = 2,
    RLC_ARCHIVE_ERROR_NO_FILE = 3,
    RLC_ARCHIVE_ERROR_NO_MEMORY = 4,
    RLC_ARCHIVE_ERROR_NO_HEADER = 7,
};

// An RLC archive read whole from a disc file (name inferred from its RlcHeader/RlcDirectoryEntry reads and
// TGStream::read_whole_file); the player motion data is loaded into player_motion_archive. Its vtable
// holds only the destructor. CW places the vptr after the members
// declared before the first virtual, here at 0x3C.
class RlcArchive {
public:
    RlcHeader *header;            // 0x00 the archive header, at the start of buffer
    RlcDirectoryEntry *directory; // 0x04 buffer + the header's directory offset
    u8 *buffer;                   // 0x08 allocated file image
    s32 file_size;                // 0x0C
    u8 pad_10[0x4];
    s32 loaded;             // 0x14 set once start_capture has read the file
    RlcArchive_error error; // 0x18 set by set_mode
    char name[32];          // 0x1C the file name, cut to 31 characters

    RlcArchive();
    virtual ~RlcArchive();
    s32 get_chunk_count();
    void set_directory_pointer();
    void set_header_pointer();
    void store_capture_filename(const char *file);
    void free_buffer();
    s32 alloc_buffer();
    s32 open_stream(const char *file);
    s32 init(const char *file);
    void reset();
    void update_both();
    s32 start_capture(const char *file);
    void set_mode(RlcArchive_error v);
    s32 get_buffer_size();
    s32 has_resource_size();
    RlcHeader *get_header();
    u8 *get_buffer();
};

LAYOUT_ASSERT(RlcArchive_size, sizeof(RlcArchive) == 0x40);

#endif
