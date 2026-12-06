#include "pso/system/RlcArchive.h"
#include "types.h"
#include "pso/system/memory.h"
#include "pso/ui/window/TWindowSnapShot.h"
#include "pso/system/TGStream.h"
#include "pso/network/TLobby.h"
#include <string.h>
#include "pso/boss/darkfalz/TOBoss4Rock.h"

int get_rlc_directory_entry_size() {
    return 8;
}

void PlayerMotionAramEntry::set_aram_addr(s32 v) {
    aram_addr = v;
}

void PlayerMotionAramEntry::set_size(s32 v) {
    size = v;
}

s32 RlcArchive::has_resource_size() {
    return (u8)(file_size != 0);
}

s32 RlcArchive::get_buffer_size() {
    return file_size;
}

void RlcArchive::set_mode(RlcArchive_error v) {
    error = v;
}

int get_rlc_header_size() {
    return 32;
}

s32 RlcArchive::start_capture(const char *file) {
    if (file == NULL) {
        set_mode(RLC_ARCHIVE_ERROR_NO_FILE);
        return 0;
    }
    if (init(file) == 0) {
        return 0;
    }
    if (alloc_buffer() == 0) {
        return 0;
    }
    if (open_stream(file) == 0) {
        return 0;
    }
    set_header_pointer();
    set_directory_pointer();
    store_capture_filename(file);
    loaded = 1;
    return 1;
}

void RlcArchive::update_both() {
    free_buffer();
    reset();
}

RlcArchive::RlcArchive() {
    reset();
}

RlcArchive::~RlcArchive() {}

void RlcArchive::reset() {
    header = 0;
    directory = 0;
    memset(name, 0, sizeof(name));
    buffer = 0;
    file_size = 0;
    loaded = 0;
    error = RLC_ARCHIVE_ERROR_NONE;
}

s32 RlcArchive::init(const char *file) {
    file_size = TGStream::get_resource_file_size(file);
    if (!has_resource_size()) {
        set_mode(RLC_ARCHIVE_ERROR_NO_SIZE);
        return 0;
    }
    return 1;
}

s32 RlcArchive::open_stream(const char *file) {
    file_size = TGStream::read_whole_file(file, buffer);
    if (!has_resource_size()) {
        set_mode(RLC_ARCHIVE_ERROR_READ_FAILED);
        free_buffer();
        return 0;
    }
    return 1;
}

s32 RlcArchive::alloc_buffer() {
    buffer = new u8[get_buffer_size()];
    if (buffer == 0) {
        set_mode(RLC_ARCHIVE_ERROR_NO_MEMORY);
        return 0;
    }
    return 1;
}

void RlcArchive::free_buffer() {
    if (buffer != NULL) {
        delete[] buffer;
        buffer = 0;
    }
}

void RlcArchive::store_capture_filename(const char *file) {
    if ((s32)strlen(file) > (s32)(sizeof(name) - 1)) {
        strncpy(name, file, sizeof(name) - 1);
        name[sizeof(name) - 1] = 0;
        return;
    }
    strcpy(name, file);
}

void RlcArchive::set_header_pointer() {
    header = (RlcHeader *)buffer;
}

void RlcArchive::set_directory_pointer() {
    directory = (RlcDirectoryEntry *)(buffer + header->get_directory_offset());
}

s32 RlcArchive::get_chunk_count() {
    if (header == NULL) {
        set_mode(RLC_ARCHIVE_ERROR_NO_HEADER);
        return -1;
    }
    return header->get_chunk_count();
}

u32 RlcHeader::read_be32(const s8 *bytes) {
    u32 value;
    u32 hi;
    s8 b3;
    s8 b2;
    s8 b1;
    s8 b0;

    b0 = bytes[0];
    b1 = bytes[1];
    if (bytes && bytes) {
    }
    hi = (b1 << 16) & 0xFF0000;
    value = (b0 << 24) | hi;
    b2 = bytes[2];
    b3 = bytes[3];
    if (bytes && bytes) {
    }
    value |= (b2 << 8) & 0xFF00;
    value |= b3 & 0xFF;
    return value;
}

u32 RlcHeader::get_chunk_count() {
    return read_be32(chunk_count_be);
}

u32 RlcHeader::get_directory_offset() {
    return read_be32(directory_offset_be);
}

u32 RlcDirectoryEntry::read_be32(const s8 *bytes) {
    u32 value;
    u32 hi;
    s8 b3;
    s8 b2;
    s8 b1;
    s8 b0;

    b0 = bytes[0];
    b1 = bytes[1];
    if (bytes && bytes) {
    }
    hi = (b1 << 16) & 0xFF0000;
    value = (b0 << 24) | hi;
    b2 = bytes[2];
    b3 = bytes[3];
    if (bytes && bytes) {
    }
    value |= (b2 << 8) & 0xFF00;
    value |= b3 & 0xFF;
    return value;
}

u32 RlcDirectoryEntry::get_offset() {
    return read_be32(offset_be);
}

u32 RlcDirectoryEntry::get_size() {
    return read_be32(size_be);
}
