#ifndef PSO_SYSTEM_TGSTREAM_H
#define PSO_SYSTEM_TGSTREAM_H

struct AdxfHandle;

#include "pso/system/GslArchive.h"
#include <stddef.h>

// A disc or GSL-archive file opened for streaming reads. Stack objects: the
// ctor opens the file (from the loaded GSL archive when the name is found there),
// the dtor closes it.
class TGStream {
public:
    TGStream(const char *name, s32 direct_read_mode);
    ~TGStream();

    static s32 get_resource_file_size(const char *filename);
    static u8 *load_file(const char *name);
    static s32 read_whole_file(const char *name, u8 *dst);
    static s32 gsSctLoadFile(const char *name, void *dst);
    void read_sectors_sync(s32 sector_count, void *destination);
    static void reset();
    s32 get_file_size();
    void align_read_offset(s32 alignment);
    s32 read_data(void *destination, s32 byte_count);

    char name[32];
    AdxfHandle *adxf_handle;
    s32 direct_read_mode;
    GslArchiveEntry *archive_entry;
};

LAYOUT_ASSERT(TGStreamExtent, sizeof(TGStream) == 0x2C);
LAYOUT_ASSERT(TGStreamHandleOffset, offsetof(TGStream, adxf_handle) == 0x20);
LAYOUT_ASSERT(TGStreamReadModeOffset, offsetof(TGStream, direct_read_mode) == 0x24);
LAYOUT_ASSERT(TGStreamEntryOffset, offsetof(TGStream, archive_entry) == 0x28);

void reset_gstream_buffer(void);
void async_file_read_stub(void);
void load_area_gsl(void);
void free_chr_select_stub(void);
s32 get_gstream_buffered_bytes(void);
s32 refill_gstream_buffer(AdxfHandle *adxf_handle);
void reset_gstream_globals(void);
extern u8 gstream_sector_buffer[0x2000];

void close_gsl_archive(void);
void open_gsl_archive(const char *name);
void read_data_sync(AdxfHandle *handle, s32 sector_count, void *destination);

#endif
