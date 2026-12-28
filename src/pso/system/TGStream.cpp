#include <string.h>
#include <cri/adx/Adxf.h>
#include "pso/system/ResourceFile.h"
#include "pso/system/TGStream.h"
#include "pso/system/MallocLoadFilePrc.h"
#include "pso/system/BmlAccessors.h"
#include "pso/system/prs.h"
#include "pso/system/memory.h"
#include "pso/network/TLobby.h"
#include "pso/enemy/dd/TObjEneDD.h"
#include "pso/quest/TQuestVmDownLoadServer.h"
#include "pso/ui/frontend/TAdSinglePlyChrSelectGC.h"
#include "pso/map/FloorArea.h"
#include "pso/object/base/TObjAction.h"
#include <ginja/MemoryMove.h>
#include "pso/system/BmlResource.h"
#include "pso/system/AsyncFileRead.h"
#include "pso/system/FileExtension.h"
#include "ArrayCount.h"
#include "pso/system/scene/OfflineGameScene.h"

static const char gstream_class_name[] = "TGStream";
char *gsl_archive_path_buffer_ptr = (char *)gsl_archive_entries;
u8 *gstream_tmp_buffer;
AdxfHandle *gsl_adxf_handle;
s32 gsl_entry_count;
s32 gsl_archive_write_mode;
s32 gsl_archive_write_started;
s32 gstream_read_offset;
s32 gstream_buffer_read_offset;
s32 gstream_buffer_valid_size;
int gstream_file_size;

const char *area_gsl_filename_table[23] = { "gsl_city.gsl",
                                            "gsl_forest01.gsl",
                                            "gsl_forest02.gsl",
                                            "gsl_cave01.gsl",
                                            "gsl_cave02.gsl",
                                            "gsl_cave03.gsl",
                                            "gsl_machine01.gsl",
                                            "gsl_machine02.gsl",
                                            "gsl_ancient01.gsl",
                                            "gsl_ancient02.gsl",
                                            "gsl_ancient03.gsl",
                                            "",
                                            "",
                                            "",
                                            "",
                                            "",
                                            "gsl_versus01.gsl",
                                            "gsl_versus02.gsl",
                                            "gsl_labo.gsl",
                                            "gsl_ruins01.gsl",
                                            "gsl_ruins01.gsl",
                                            "gsl_space01.gsl",
                                            "gsl_space01.gsl" };

const char *ultimate_area_gsl_filename_table[23] = { "gsl_city.gsl",
                                                     "gsl_aforest01.gsl",
                                                     "gsl_aforest02.gsl",
                                                     "gsl_acave01.gsl",
                                                     "gsl_acave02.gsl",
                                                     "gsl_acave03.gsl",
                                                     "gsl_amachine01.gsl",
                                                     "gsl_amachine02.gsl",
                                                     "gsl_aancient01.gsl",
                                                     "gsl_aancient02.gsl",
                                                     "gsl_aancient03.gsl",
                                                     "",
                                                     "",
                                                     "",
                                                     "",
                                                     "",
                                                     "gsl_aversus01.gsl",
                                                     "gsl_aversus02.gsl",
                                                     "gsl_labo.gsl",
                                                     "gsl_aruins01.gsl",
                                                     "gsl_aruins01.gsl",
                                                     "gsl_aspace01.gsl",
                                                     "gsl_aspace01.gsl" };

const char *ep2_area_gsl_filename_table[13] = { "gsl_jungle01.gsl",
                                                "gsl_jungle02.gsl",
                                                "gsl_jungle03.gsl",
                                                "gsl_jungle04.gsl",
                                                "gsl_jungle05.gsl",
                                                "gsl_seabed01.gsl",
                                                "gsl_seabed02.gsl",
                                                "",
                                                "",
                                                "",
                                                "",
                                                "gsl_jungle06.gsl",
                                                "gsl_jungle07.gsl" };

const char *ep2_multi_area_gsl_filename_table[13] = { "gsl_jungle01_multi.gsl",
                                                      "gsl_jungle02_multi.gsl",
                                                      "gsl_jungle03_multi.gsl",
                                                      "gsl_jungle04_multi.gsl",
                                                      "gsl_jungle05_multi.gsl",
                                                      "gsl_seabed01_multi.gsl",
                                                      "gsl_seabed02_multi.gsl",
                                                      "",
                                                      "",
                                                      "",
                                                      "",
                                                      "gsl_jungle06.gsl",
                                                      "gsl_jungle07.gsl" };

void reset_gstream_globals(void) {
    gstream_tmp_buffer = NULL;
    gsl_adxf_handle = 0;
    gsl_archive_filename[0] = 0;
    gsl_archive_write_mode = 0;
    gsl_archive_write_started = 0;
    gsl_entry_count = 0;
}

void free_chr_select_stub(void) {}

TGStream::TGStream(const char *file, s32 direct_read_mode) {
    s32 size;

    adxf_handle = 0;
    archive_entry = NULL;
    reset();
    archive_entry = find_gsl_entry(file, 1);
    if (archive_entry != NULL) {
        adxf_handle = gsl_adxf_handle;
        ADXF_Seek(adxf_handle, archive_entry->archive_offset, 0);
        gstream_file_size = archive_entry->file_size;
        strncpy(name, archive_entry->name, sizeof(name));
    } else {
        size = get_disc_file_size(file);
        gstream_file_size = size;
        if (size > 0) {
            adxf_handle = ADXF_Open(file, 0);
            strncpy(name, file, sizeof(name));
        } else {
            gstream_file_size = 0;
            name[0] = 0;
        }
    }
    this->direct_read_mode = direct_read_mode;
    if (this->direct_read_mode == 0) {
        while (!tmp_buf_is_free()) {
            pump_frames();
        }
        gstream_tmp_buffer = tmp_buf_use_req(gstream_class_name);
    }
}

TGStream::~TGStream() {
    if (archive_entry == NULL) {
        ADXF_Close(adxf_handle);
    }
    if (direct_read_mode == 0) {
        tmp_buf_release(gstream_class_name);
    }
}

s32 refill_gstream_buffer(AdxfHandle *handle) {
    s32 remaining;
    s32 chunk_size;
    if (handle == NULL) {
        return 0;
    }
    if (get_gstream_buffered_bytes() == 0) {
        remaining = gstream_file_size - gstream_read_offset;
        if (remaining < (chunk_size = 0x40000)) {
            chunk_size = remaining;
        }
        if (chunk_size > 0) {
            gstream_buffer_valid_size = chunk_size;
            gstream_buffer_read_offset = 0;
            read_data_sync(handle, (chunk_size + 0x7FF) / 0x800, gstream_tmp_buffer);
        }
    }
    return get_gstream_buffered_bytes();
}

s32 get_gstream_buffered_bytes(void) {
    unsigned long unread = gstream_buffer_read_offset;
    unread = gstream_buffer_valid_size - unread;
    return (gstream_buffer_valid_size - gstream_buffer_read_offset) & (((s32)((-unread) & (~unread))) >> 31);
}

s32 TGStream::read_data(void *dst, s32 size) {
    s32 total = 0;
    s32 n;
    while (size > 0) {
        if (refill_gstream_buffer(adxf_handle) <= 0) {
            break;
        }
        if (size < get_gstream_buffered_bytes()) {
            n = size;
        } else {
            n = get_gstream_buffered_bytes();
        }
        move_data(dst, gstream_tmp_buffer + gstream_buffer_read_offset, n);
        dst = (u8 *)dst + n;
        size -= n;
        total += n;
        gstream_buffer_read_offset += n;
    }
    return total;
}

void TGStream::align_read_offset(s32 alignment) {
    gstream_buffer_read_offset = alignment * ((gstream_buffer_read_offset + alignment - 1) / alignment);
}

void read_data_sync(AdxfHandle *handle, s32 sector_count, void *destination) {
    ADXF_ReadNw(handle, sector_count, destination);
    set_read_params(&handle, sector_count, destination);
    for (;;) {
        if (ADXF_GetStat(handle) == 3) {
            break;
        }
        run_frame();
    }
    reset_read_state();
    gstream_read_offset += sector_count << 11;
}

void open_gsl_archive(const char *name) {
    GslArchiveEntry *e;
    s32 i;
    strncpy(gsl_archive_filename, name, sizeof(gsl_archive_filename));
    if (gsl_archive_write_mode == 0) {
        gsl_adxf_handle = ADXF_Open(name, 0);
        if (gsl_adxf_handle != 0) {
            TGStream::reset();
            ADXF_ReadNw(gsl_adxf_handle, 6, gsl_archive_entries);
            set_read_params(&gsl_adxf_handle, 6, gsl_archive_entries);
            for (;;) {
                if (ADXF_GetStat(gsl_adxf_handle) == 3) {
                    break;
                }
                run_frame();
            }
            reset_read_state();
            gsl_entry_count = 0;
            e = gsl_archive_entries;
            for (i = 0; i < 255; i++, e++) {
                if ((s8)e->name[0] == 0) {
                    gsl_entry_count = i;
                    return;
                }
            }
        }
    } else {
        gsl_entry_count = 0;
        gsl_archive_write_started = 1;
        *gsl_archive_path_buffer_ptr = 0;
    }
}

void close_gsl_archive(void) {
    char buf[32];
    s32 n;
    if (gsl_archive_write_mode == 0) {
        ADXF_Close(gsl_adxf_handle);
        gsl_adxf_handle = 0;
    } else {
        n = strlen(gsl_archive_path_buffer_ptr);
        if (n > 0) {
            change_file_extension(buf, gsl_archive_filename, "txt");
            on_gsl_archive_close(buf, gsl_archive_entries, n);
        }
        gsl_archive_write_started = 0;
        gsl_archive_write_mode = 0;
    }
}

GslArchiveEntry *find_gsl_entry(const char *name, s32 unused) {
    GslArchiveEntry *e;
    s32 i;
    if (gsl_adxf_handle == 0) {
        return 0;
    }
    e = gsl_archive_entries;
    for (i = 0; i < gsl_entry_count; i++, e++) {
        if (strcmp(e->name, name) == 0) {
            return e;
        }
    }
    return 0;
}

s32 TGStream::get_file_size() {
    return gstream_file_size;
}

void async_file_read_stub(void) {}

void reset_gstream_buffer(void) {
    gstream_buffer_valid_size = 0;
    gstream_buffer_read_offset = 0x40000;
}

void TGStream::reset() {
    gstream_read_offset = 0;
    reset_gstream_buffer();
}

void TGStream::read_sectors_sync(s32 sector_count, void *destination) {
    ADXF_ReadNw(adxf_handle, sector_count, destination);
    set_read_params(&adxf_handle, sector_count, destination);
    for (;;) {
        if (ADXF_GetStat(adxf_handle) == 3) {
            break;
        }
        run_frame();
    }
    reset_read_state();
    gstream_read_offset += sector_count << 11;
}

s32 TGStream::gsSctLoadFile(const char *name, void *dst) {
    TGStream stream(name, 1);
    s32 size = stream.get_file_size();
    s32 sectors;
    u8 *buf;
    if (size <= 0) {
        return -1;
    }
    sectors = (size + 0x7FF) / 0x800;
    if (stream.archive_entry != NULL && stream.archive_entry->decoded_size != 0) {
        buf = (u8 *)alloc(((stream.archive_entry->decoded_size + 0x7FF) / 0x800) << 11);
        if (buf == 0) {
            file_debug_printf("TGStream::gsSctLoadFile Malloc Failed.");
        }
        stream.read_sectors_sync(sectors, buf);
        prs_decompress_buffer(buf, dst);
        safe_free(buf);
        return stream.archive_entry->decoded_size;
    }
    stream.read_sectors_sync(sectors, dst);
    return size;
}

s32 TGStream::read_whole_file(const char *name, u8 *dst) {
    TGStream stream(name, 1);
    s32 size = stream.get_file_size();
    s32 n;
    s32 rem;
    if (size <= 0) {
        return -1;
    }
    n = size / 0x800;
    if (n > 0) {
        stream.read_sectors_sync(n, dst);
    }
    rem = size % 0x800;
    if (rem > 0) {
        stream.read_sectors_sync(1, gstream_sector_buffer);
        move_data(dst + n * 0x800, gstream_sector_buffer, rem);
    }
    return size;
}

u8 *TGStream::load_file(const char *name) {
    TGStream stream(name, 1);
    s32 size;
    s32 sectors;
    u8 *buf;

    size = stream.get_file_size();
    if (size <= 0) {
        return 0;
    }
    sectors = (size + 0x7FF) / 0x800;
    buf = (u8 *)alloc(sectors << 11);
    if (buf == 0) {
        return 0;
    }
    stream.read_sectors_sync(sectors, buf);
    return buf;
}

void load_area_gsl(void) {
    s32 current_floor_area_type = get_current_floor_area();
    if (current_floor_area_type < ARRAY_COUNT(ultimate_area_gsl_filename_table)) {
        if (TObjEneDD::check_v2_mode()) {
            open_gsl_archive(ultimate_area_gsl_filename_table[current_floor_area_type]);
        } else {
            open_gsl_archive(area_gsl_filename_table[current_floor_area_type]);
        }
    } else {
        if (is_split_screen()) {
            open_gsl_archive(ep2_multi_area_gsl_filename_table[current_floor_area_type - 23]);
        } else {
            open_gsl_archive(ep2_area_gsl_filename_table[current_floor_area_type - 23]);
        }
    }
}

s32 TGStream::get_resource_file_size(const char *filename) {
    GslArchiveEntry *e = find_gsl_entry(filename, 0);
    if (e != NULL) {
        return e->file_size;
    }
    return get_disc_file_size(filename);
}

GslArchiveEntry gsl_archive_entries[256];
char gsl_archive_filename[32];
u8 gstream_sector_buffer[0x2000];
LAYOUT_ASSERT(GslDirectoryExtent, sizeof(gsl_archive_entries) == 0x3000);
LAYOUT_ASSERT(GstreamSectorBufferExtent, sizeof(gstream_sector_buffer) == 0x2000);
