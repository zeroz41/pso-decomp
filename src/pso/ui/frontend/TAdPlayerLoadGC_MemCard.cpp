#pragma defer_codegen off
#define PSO_SDK_COMPACT_MATH
#include "pso/ui/frontend/TAdSinglePlyChrSelectGC_CardSequence.h"
#include "pso/system/data/pso_date.h"
#include "pso/system/save/CardFileInfo.h"
#include <stdio.h>
#include <string.h>
#include <dolphin/os/OSThread.h>
#include <dolphin/card.h>
#include "pso/system/save/CardSaveFile.h"
#include "pso/system/ResourceFile.h"
#include "types.h"
#include "pso/ui/frontend/TAdPlayerLoadGC_MemCard.h"
#include "pso/system/date.h"
#include "pso/system/memory.h"
#include "pso/ui/frontend/TAdPlayerLoadGC.h"
#include "pso/ui/frontend/TAdSinglePlyChrSelectGC.h"
#include "ArrayCount.h"

#include <ginja/GinjaMaterial.h>
#include <ginja/ModelDrawCallback.h>
#include <ginja/GinjaView.h>
#include "pso/render/GinjaMotionDraw.h"
#include "dolphin/os/OSReset.h"
#include "dolphin/os/OSTime.h"
#include <dolphin/vi.h>
#undef PSO_SDK_COMPACT_MATH
#pragma inline_depth(1)
#pragma auto_inline off
#pragma dont_inline off

u32 card_slot_state_flags;
s32 lbl_805D5E34;
void *banner_file_buf;
s32 memcard_file_size;
s32 card_result_code;
int card_wait_state;
const CardBannerFileNames memory_card_banner_filenames = { { "vms_sys.tp", "vms_icon1.tp", "vms_icon2.tp",
                                                             "vms_down.tp", "vms_capt.tp", "vms_net.tp" } };
extern u8 *memcard_work_areas[];
extern CARDFileInfo memcard_file_info;
extern CARDStat memcard_file_status;

void TAdPlayerLoadGC::reset_load_state(s32 channel, u64 *serial_number) {
    *serial_number = 0;
    CARDGetSerialNo(channel, serial_number);
}

void TAdPlayerLoadGC::poll_card_load(s32 chan) {
    s32 memSize;
    s32 sectorSize;
    s32 probe_result;

    card_slot_state_flags &= ~(0x400 << chan);
    do {
        probe_result = CARDProbeEx(chan, &memSize, &sectorSize);
    } while (probe_result == CARD_RESULT_BUSY);
    if (sectorSize == 0x2000) {
        if ((probe_result == CARD_RESULT_NOCARD) || (probe_result == CARD_RESULT_WRONGDEVICE)) {
            card_result_code = MEMCARD_RESULT_UNSUPPORTED_DEVICE;
            return;
        }
        mount_memcard(chan);
    }
}

s32 TAdPlayerLoadGC::check_card_result_code(s32 channel) {
    if (channel >= CARD_NUM_CHANS) {
        return 0;
    }
    switch (CARDGetResultCode(channel)) {
    case CARD_RESULT_FATAL_ERROR:
    case CARD_RESULT_CANCELED:
    case CARD_RESULT_NOFILE:
    case CARD_RESULT_BUSY:
    case CARD_RESULT_READY:
        card_result_code = MEMCARD_RESULT_OK;
        return 1;
    case CARD_RESULT_IOERROR:
    case CARD_RESULT_NOCARD:
    case CARD_RESULT_LIMIT:
    case CARD_RESULT_NOPERM:
        card_result_code = MEMCARD_RESULT_UNSUPPORTED_DEVICE;
        return 0;
    default:
        return 1;
    }
}

s32 TAdPlayerLoadGC::probe_and_check_card(s32 channel) {
    s32 memSize;
    s32 sectorSize;
    s32 result_code;
    s32 probe_result;
    s32 check_result;
    s32 check_status;
    s32 error;
    if ((card_slot_state_flags & (0x400 << channel)) &&
        ((result_code = CARDGetResultCode(channel), ((result_code == CARD_RESULT_IOERROR) != 0)) ||
         (result_code == CARD_RESULT_WRONGDEVICE))) {
        error = MEMCARD_RESULT_DAMAGED;
        if (result_code == CARD_RESULT_WRONGDEVICE) {
            error = MEMCARD_RESULT_UNSUPPORTED_DEVICE;
        }
        card_result_code = error;
        return 0;
    }
    do {
        probe_result = CARDProbeEx(channel, &memSize, &sectorSize);
    } while (probe_result == CARD_RESULT_BUSY);
    if (probe_result == CARD_RESULT_WRONGDEVICE) {
        card_result_code = MEMCARD_RESULT_UNSUPPORTED_DEVICE;
        return 0;
    }
    if (sectorSize == 0x2000) {
        if (!(card_slot_state_flags & (4 << channel))) {
            mount_memcard(channel);
            if ((u32)TAdPlayerLoadGC::get_load_result(channel) == (u32)MEMCARD_RESULT_DAMAGED) {
                card_result_code = MEMCARD_RESULT_DAMAGED;
                return 0;
            }
        }
        check_result = CARDCheckAsync(channel, 0);
        if (check_result == 0) {
            for (;;) {
                check_status = CARDGetResultCode(channel);
                if (check_status == CARD_RESULT_BUSY) {
                    continue;
                }
                switch (check_status) {
                case CARD_RESULT_NOCARD:
                    card_result_code = MEMCARD_RESULT_NO_CARD;
                    return 0;
                case CARD_RESULT_IOERROR:
                case CARD_RESULT_FATAL_ERROR:
                    card_result_code = MEMCARD_RESULT_DAMAGED;
                    return 0;
                case CARD_RESULT_READY:
                    return 1;
                case CARD_RESULT_ENCODING:
                case CARD_RESULT_BROKEN:
                    card_result_code = MEMCARD_RESULT_CORRUPT;
                    return 1;
                }
            }
        } else {
            switch (check_result) {
            case CARD_RESULT_IOERROR:
            case CARD_RESULT_FATAL_ERROR:
                card_result_code = MEMCARD_RESULT_UNSUPPORTED_DEVICE;
                return 0;
            case CARD_RESULT_NOCARD:
                card_result_code = MEMCARD_RESULT_NO_CARD;
                return 0;
            case CARD_RESULT_READY:
                return 1;
            case CARD_RESULT_ENCODING:
            case CARD_RESULT_BROKEN:
                card_result_code = MEMCARD_RESULT_CORRUPT;
                return 1;
            }
        }
    }
    card_result_code = MEMCARD_RESULT_INCOMPATIBLE;
    return 0;
}

s32 get_memcard_free_files(s32 chan) {
    s32 freeBytes;
    s32 freeFiles;
    if (chan >= CARD_NUM_CHANS) {
        return MEMCARD_RESULT_NO_FILE;
    }
    switch (CARDFreeBlocks(chan, &freeBytes, &freeFiles)) {
    case CARD_RESULT_NOCARD:
    case CARD_RESULT_BUSY:
    case CARD_RESULT_BROKEN:
    case CARD_RESULT_FATAL_ERROR:
        break;
    case CARD_RESULT_READY:
        return freeFiles;
    }
    return 0;
}

s32 mount_memcard(s32 chan) {
    s32 memSize;
    s32 sectorSize;
    s32 result;
    s32 mounting;
    u8 *workArea;
    sectorSize = 0;
    memSize = 0;
    do {
        result = CARDProbeEx(chan, &memSize, &sectorSize);
    } while (result == CARD_RESULT_BUSY);
    if (result != CARD_RESULT_READY) {
        card_result_code = MEMCARD_RESULT_NO_CARD;
        return MEMCARD_RESULT_NO_CARD;
    }
    if (sectorSize != 0x2000) {
        card_result_code = MEMCARD_RESULT_INCOMPATIBLE;
        return MEMCARD_RESULT_NO_CARD;
    }
    mounting = 0x100 << chan;
    workArea = memcard_work_areas[chan];
    if (card_slot_state_flags & mounting) {
        card_slot_state_flags &= ~mounting;
        card_result_code = MEMCARD_RESULT_DAMAGED;
        return MEMCARD_RESULT_NO_CARD;
    }
    CARDMountAsync(chan, workArea, TAdPlayerLoadGC::unmount_card_and_clear_flags, NULL);
    do {
        result = CARDGetResultCode(chan);
    } while (result == CARD_RESULT_BUSY);
    switch (result) {
    case CARD_RESULT_FATAL_ERROR:
    case CARD_RESULT_NOCARD:
    case CARD_RESULT_WRONGDEVICE:
    case CARD_RESULT_BUSY:
        card_slot_state_flags &= ~(4 << chan);
        card_result_code = MEMCARD_RESULT_NO_CARD;
        return MEMCARD_RESULT_NO_CARD;
    case CARD_RESULT_IOERROR:
        card_slot_state_flags |= mounting;
        card_slot_state_flags &= ~(4 << chan);
        card_result_code = MEMCARD_RESULT_DAMAGED;
        return MEMCARD_RESULT_NO_CARD;
    case CARD_RESULT_BROKEN:
        card_slot_state_flags |= 4 << chan;
        card_slot_state_flags |= 1 << chan;
        if (CARDCheckAsync(chan, 0) == CARD_RESULT_READY) {
            for (;;) {
                do {
                    result = CARDGetResultCode(chan);
                } while (result == CARD_RESULT_BUSY);
                switch (result) {
                case CARD_RESULT_NOFILE:
                    break;
                case CARD_RESULT_FATAL_ERROR:
                case CARD_RESULT_IOERROR:
                case CARD_RESULT_NOCARD:
                    card_result_code = MEMCARD_RESULT_UNSUPPORTED_DEVICE;
                    card_slot_state_flags |= 0x400 << chan;
                    return MEMCARD_RESULT_UNSUPPORTED_DEVICE;
                case CARD_RESULT_BROKEN:
                case CARD_RESULT_READY:
                    card_result_code = MEMCARD_RESULT_CORRUPT;
                    return MEMCARD_RESULT_CORRUPT;
                }
            }
        }
    case CARD_RESULT_ENCODING:
        card_slot_state_flags |= 4 << chan;
        card_slot_state_flags |= 1 << chan;
        card_result_code = MEMCARD_RESULT_CORRUPT;
        return MEMCARD_RESULT_CORRUPT;
    case CARD_RESULT_READY:
        card_slot_state_flags |= 4 << chan;
        card_slot_state_flags |= 1 << chan;
        card_slot_state_flags |= 4 << chan;
    case CARD_RESULT_NOFILE:
    default:
        card_result_code = MEMCARD_RESULT_OK;
        return MEMCARD_RESULT_OK;
    }
}

void TAdPlayerLoadGC::unmount_card_and_clear_flags(s32 channel, s32) {
    s32 r = CARDUnmount(channel);
    if (r == CARD_RESULT_READY || r == CARD_RESULT_NOCARD) {
        card_slot_state_flags &= ~(4 << channel);
        card_slot_state_flags &= ~(0x10 << channel);
        card_slot_state_flags &= ~(0x40 << channel);
        card_slot_state_flags &= ~(0x100 << channel);
        card_slot_state_flags &= ~(0x400 << channel);
        card_slot_state_flags &= ~(4 << channel);
    }
}

void free_banner_buffers(void) {
    s32 i;
    if (banner_file_buf != NULL) {
        xfree(banner_file_buf);
        banner_file_buf = NULL;
    }
    for (i = 0; i < ARRAY_COUNT(banner_buffers); i++) {
        if (banner_buffers[i] != NULL) {
            xfree(banner_buffers[i]);
            banner_buffers[i] = NULL;
        }
    }
}

void TAdPlayerLoadGC::load_banner_files() {
    CardBannerFileNames names = memory_card_banner_filenames;
    const char *path = "pso_bana_f.tp";
    s32 i;
    for (i = 0; i < ARRAY_COUNT(banner_buffers); i++) {
        banner_buffers[i] = NULL;
    }
    banner_file_buf = NULL;
    banner_file_buf = xmalloc(0x1800);
    if (banner_file_buf == NULL) {
        return;
    }
    for (i = 0; i < ARRAY_COUNT(banner_buffers); i++) {
        banner_buffers[i] = xmalloc(2048);
        if (banner_buffers[i] == NULL) {
            return;
        }
    }
    if (read_disc_file(path, banner_file_buf) <= 0) {
        return;
    }
    for (i = 0; i < ARRAY_COUNT(banner_buffers); i++) {
        if (read_disc_file(names.p[i], banner_buffers[i]) <= 0) {
            return;
        }
    }
}

void release_card_banner_and_icon(CardSaveDescriptor *) {}

void set_card_banner_and_icon(CardSaveDescriptor *file, s32 index) {
    if (index < ARRAY_COUNT(banner_buffers)) {
        file->banner = banner_file_buf;
        file->icon = banner_buffers[index];
    }
}

int get_card_wait_state(void) {
    return card_wait_state;
}

s32 card_blocks_for_size(s32, s32, u32 size) {
    return (s32)(((size >> 13U) + 3) << 13) / 8192;
}

s32 TAdPlayerLoadGC::get_load_result(s32) {
    return card_result_code;
}

s32 verify_card_save_header(CardSaveDescriptor *file, void *image) {
    CardSaveHeader *h = (CardSaveHeader *)image;
    u32 crc = h->crc;
    u32 calc;
    h->crc = 0;
    calc = calc_crc32_bitwise((u8 *)h, sizeof(*h));
    h->crc = crc;
    if (calc != crc) {
        return MEMCARD_RESULT_BAD_HEADER_CRC;
    }
    file->size = h->size;
    file->data = (u8 *)image + sizeof(*h);
    return MEMCARD_RESULT_OK;
}

s32 start_memcard_write(s32 chan, const char *name, void *buf, s32 blocks, CardWriteDate *date, u32 flags) {
    u32 size;
    if (chan >= CARD_NUM_CHANS) {
        return 0;
    }
    CARDGetSectorSize(chan, &size);
    size *= blocks;
    switch (open_or_create_memcard_file(chan, name, buf, size)) {
    case CARD_RESULT_NOCARD:
        card_result_code = MEMCARD_RESULT_NO_CARD;
        return MEMCARD_RESULT_NO_CARD;
    case CARD_RESULT_BUSY:
        card_result_code = MEMCARD_RESULT_BUSY;
        return MEMCARD_RESULT_BUSY;
    case CARD_RESULT_BROKEN:
    case CARD_RESULT_NOPERM:
    case CARD_RESULT_FATAL_ERROR:
    default:
        card_result_code = MEMCARD_RESULT_CORRUPT;
        return MEMCARD_RESULT_CORRUPT;
    case CARD_RESULT_READY:
    case CARD_RESULT_EXIST:
        break;
    }
    if (static_cast<u8>(flags) != 0) {
        CARDSetAttributes(chan, memcard_file_info.fileNo, CARD_ATTR_PUBLIC | CARD_ATTR_NO_COPY | CARD_ATTR_NO_MOVE);
    }
    CARDGetStatus(chan, memcard_file_info.fileNo, &memcard_file_status);
    memcard_file_status.commentAddr = 0;
    memcard_file_status.iconAddr = 0x40;
    memcard_file_status.bannerFormat =
        (memcard_file_status.bannerFormat & ~CARD_STAT_BANNER_MASK) | CARD_STAT_BANNER_RGB5A3;
    memcard_file_status.bannerFormat &= ~CARD_STAT_ANIM_MASK;
    memcard_file_status.iconFormat = (memcard_file_status.iconFormat & ~CARD_STAT_ICON_MASK) | CARD_STAT_ICON_RGB5A3;
    memcard_file_status.iconSpeed = (memcard_file_status.iconSpeed & ~CARD_STAT_SPEED_MASK) | CARD_STAT_SPEED_SLOW;
    memcard_file_status.iconSpeed &= ~0xC;
    switch (CARDWriteAsync(&memcard_file_info, buf, memcard_file_size, 0, NULL)) {
    case CARD_RESULT_FATAL_ERROR:
    case CARD_RESULT_CANCELED:
    case CARD_RESULT_LIMIT:
    case CARD_RESULT_NOPERM:
    case CARD_RESULT_IOERROR:
    case CARD_RESULT_NOFILE:
    case CARD_RESULT_NOCARD:
        card_result_code = MEMCARD_RESULT_CORRUPT;
        return MEMCARD_RESULT_CORRUPT;
    case CARD_RESULT_BUSY:
        card_result_code = MEMCARD_RESULT_BUSY;
        return MEMCARD_RESULT_BUSY;
    case CARD_RESULT_READY:
        card_result_code = MEMCARD_RESULT_OK;
        card_slot_state_flags |= 0x10 << chan;
        return 0;
    }
    card_result_code = MEMCARD_RESULT_CORRUPT;
    return MEMCARD_RESULT_CORRUPT;
}

s32 TAdPlayerLoadGC::build_save_file_image(void *image, CardSaveDescriptor *file) {
    DateStamp ds;
    char buf[128];
    s32 size;
    CardSaveHeader *h;
    memset(buf, 0, sizeof(buf));
    h = (CardSaveHeader *)::operator new(sizeof(*h));
    memset(h->title, 0, sizeof(h->title));
    memset(h->comment, 0, sizeof(h->comment));
    strncpy(h->title, "PSO EPISODE I & II Plus", sizeof(h->title));
    getDateStamp(&ds);
    memset(buf, 0, sizeof(buf));
    if (file->omit_title_space != 0) {
        sprintf(buf, "%s", file->title);
    } else {
        sprintf(buf, "%s ", file->title);
    }
    strncpy(h->comment, buf, sizeof(h->comment));
    memcpy(h->banner, file->banner, sizeof(h->banner));
    memcpy(h->icon, file->icon, sizeof(h->icon));
    {
        s32 t = file->size;
        h->size = t;
        size = file->size;
        h->crc = 0;
        h->crc = calc_crc32_bitwise((u8 *)h, sizeof(*h));
    }
    memcpy(image, h, sizeof(*h));
    memcpy((u8 *)image + sizeof(*h), file->data, file->size);
    ::operator delete(h);
    return size / 8192 + 3;
}

s32 start_memcard_read(s32 chan, const char *name, void *buf, u32 blocks) {
    u32 size;
    CARDStat st;
    if (chan >= CARD_NUM_CHANS) {
        return 0;
    }
    switch (CARDOpen(chan, name, &memcard_file_info)) {
    case CARD_RESULT_NOCARD:
        card_result_code = MEMCARD_RESULT_NO_CARD;
        return MEMCARD_RESULT_NO_CARD;
    case CARD_RESULT_NOFILE:
        card_result_code = MEMCARD_RESULT_NO_CARD;
        return MEMCARD_RESULT_NO_FILE;
    case CARD_RESULT_BUSY:
        card_result_code = MEMCARD_RESULT_BUSY;
        return MEMCARD_RESULT_BUSY;
    case CARD_RESULT_BROKEN:
    case CARD_RESULT_NOPERM:
    case CARD_RESULT_FATAL_ERROR:
    default:
        card_result_code = MEMCARD_RESULT_CORRUPT;
        return MEMCARD_RESULT_CORRUPT;
    case CARD_RESULT_READY:
        break;
    }
    CARDGetSectorSize(chan, &size);
    if (size != 0x2000) {
        card_result_code = MEMCARD_RESULT_CORRUPT;
        return MEMCARD_RESULT_CORRUPT;
    }
    if (blocks != 0) {
        size = blocks * size;
    } else {
        CARDGetStatus(chan, memcard_file_info.fileNo, &st);
        size = st.length;
    }
    switch (CARDReadAsync(&memcard_file_info, buf, (s32)size, 0, NULL)) {
    case CARD_RESULT_NOCARD:
        card_result_code = MEMCARD_RESULT_NO_CARD;
        return MEMCARD_RESULT_NO_CARD;
    case CARD_RESULT_BUSY:
        card_result_code = MEMCARD_RESULT_BUSY;
        return MEMCARD_RESULT_BUSY;
    case CARD_RESULT_NOFILE:
        card_result_code = MEMCARD_RESULT_NO_CARD;
        return MEMCARD_RESULT_NO_FILE;
    case CARD_RESULT_READY:
        card_slot_state_flags |= 0x40 << chan;
        card_result_code = MEMCARD_RESULT_OK;
        return MEMCARD_RESULT_OK;
    case CARD_RESULT_IOERROR:
    case CARD_RESULT_LIMIT:
    case CARD_RESULT_NOPERM:
    case CARD_RESULT_CANCELED:
    case CARD_RESULT_FATAL_ERROR:
        break;
    }
    card_result_code = MEMCARD_RESULT_READ_ERROR;
    return MEMCARD_RESULT_READ_ERROR;
}

s32 poll_memcard_result(s32 chan) {
    s32 result;
    if (chan >= CARD_NUM_CHANS) {
        return 0;
    }
    result = CARDGetResultCode(chan);
    if (card_slot_state_flags & (0x10 << chan)) {
        switch (result) {
        case CARD_RESULT_BUSY:
        case CARD_RESULT_CANCELED:
            card_result_code = MEMCARD_RESULT_BUSY;
            return MEMCARD_RESULT_BUSY;
        case CARD_RESULT_IOERROR:
            card_slot_state_flags &= ~(4 << chan);
            card_result_code = MEMCARD_RESULT_DAMAGED;
            return 0;
        case CARD_RESULT_NOPERM:
        case CARD_RESULT_READY:
            card_slot_state_flags &= ~(0x10 << chan);
            CARDSetStatus(chan, memcard_file_info.fileNo, &memcard_file_status);
            CARDClose(&memcard_file_info);
            card_result_code = MEMCARD_RESULT_OK;
            return 0;
        case CARD_RESULT_FATAL_ERROR:
        case CARD_RESULT_LIMIT:
        case CARD_RESULT_NOFILE:
        case CARD_RESULT_NOCARD:
            card_result_code = MEMCARD_RESULT_OK;
            return 0;
        case CARD_RESULT_WRONGDEVICE:
            card_result_code = MEMCARD_RESULT_UNSUPPORTED_DEVICE;
            return 0;
        }
    } else if (card_slot_state_flags & (0x40 << chan)) {
        switch (result) {
        case CARD_RESULT_BUSY:
        case CARD_RESULT_CANCELED:
            return MEMCARD_RESULT_BUSY;
        case CARD_RESULT_IOERROR:
            card_slot_state_flags &= ~(4 << chan);
            card_result_code = MEMCARD_RESULT_DAMAGED;
            return MEMCARD_RESULT_BUSY;
        case CARD_RESULT_NOPERM:
        case CARD_RESULT_READY:
            card_slot_state_flags &= ~(0x40 << chan);
            CARDClose(&memcard_file_info);
            card_result_code = MEMCARD_RESULT_OK;
            return 0;
        case CARD_RESULT_FATAL_ERROR:
        case CARD_RESULT_LIMIT:
        case CARD_RESULT_NOFILE:
        case CARD_RESULT_NOCARD:
            card_result_code = MEMCARD_RESULT_OK;
            return 0;
        case CARD_RESULT_WRONGDEVICE:
            card_result_code = MEMCARD_RESULT_UNSUPPORTED_DEVICE;
            return 0;
        }
    } else {
        switch (result) {
        case CARD_RESULT_BUSY:
        case CARD_RESULT_CANCELED:
            card_result_code = MEMCARD_RESULT_BUSY;
            return MEMCARD_RESULT_BUSY;
        case CARD_RESULT_NOPERM:
        case CARD_RESULT_READY:
            card_result_code = MEMCARD_RESULT_OK;
            return 0;
        case CARD_RESULT_FATAL_ERROR:
        case CARD_RESULT_LIMIT:
        case CARD_RESULT_NOFILE:
        case CARD_RESULT_NOCARD:
            card_result_code = MEMCARD_RESULT_OK;
            return 0;
        case CARD_RESULT_IOERROR:
            card_slot_state_flags &= ~(4 << chan);
            card_result_code = MEMCARD_RESULT_DAMAGED;
            return 0;
        case CARD_RESULT_WRONGDEVICE:
            card_result_code = MEMCARD_RESULT_UNSUPPORTED_DEVICE;
            return 0;
        }
    }
    card_result_code = MEMCARD_RESULT_OK;
    return 0;
}

s32 TAdPlayerLoadGC::probe_card_slot(s32 chan) {
    s32 memSize;
    s32 sectorSize;
    s32 probe_result;
    if (chan >= CARD_NUM_CHANS) {
        return 0;
    }
    if ((card_slot_state_flags & (0x400 << chan)) && (CARDGetResultCode(chan) == CARD_RESULT_IOERROR)) {
        card_result_code = MEMCARD_RESULT_UNSUPPORTED_DEVICE;
        return 1;
    }
    do {
        probe_result = CARDProbeEx(chan, &memSize, &sectorSize);
    } while (probe_result == CARD_RESULT_BUSY);
    if (probe_result == CARD_RESULT_NOCARD) {
        card_result_code = MEMCARD_RESULT_NO_CARD;
        return 0;
    }
    if (sectorSize == 0x2000) {
        switch (probe_result) {
        case CARD_RESULT_READY:
            if (!(card_slot_state_flags & (4 << chan))) {
                if (((s32)mount_memcard(chan)) == 0) {
                    card_result_code = MEMCARD_RESULT_OK;
                    return 1;
                }
                return 1;
            }
            card_result_code = MEMCARD_RESULT_OK;
            return 1;
        }
    } else {
        card_result_code = MEMCARD_RESULT_INCOMPATIBLE;
    }
    return 1;
}

s32 TAdPlayerLoadGC::check_memcard_status(s32 chan) {
    if (chan >= CARD_NUM_CHANS) {
        card_result_code = MEMCARD_RESULT_NO_CARD;
        return MEMCARD_RESULT_NO_CARD;
    }
    if ((TAdPlayerLoadGC::probe_card_slot(chan) == 0) || (poll_memcard_result(chan) != 0) ||
        (TAdPlayerLoadGC::probe_and_check_card(chan) == 0)) {
        card_result_code = MEMCARD_RESULT_NO_CARD;
        return MEMCARD_RESULT_NO_CARD;
    }
    if (!(card_slot_state_flags & (4 << chan)) && (((s32)mount_memcard(chan)) != 0)) {
        card_result_code = MEMCARD_RESULT_NO_CARD;
        return MEMCARD_RESULT_NO_CARD;
    }
    switch (CARDCheck(chan)) {
    case CARD_RESULT_BROKEN:
    case CARD_RESULT_ENCODING:
        card_result_code = MEMCARD_RESULT_CORRUPT;
        return MEMCARD_RESULT_CORRUPT;
    case CARD_RESULT_READY:
        card_result_code = MEMCARD_RESULT_OK;
        return MEMCARD_RESULT_OK;
    default:
        card_result_code = MEMCARD_RESULT_OK;
        return MEMCARD_RESULT_OK;
    }
}

s32 TAdPlayerLoadGC::find_card_file(s32 chan, const char *name) {
    CARDStat st;
    s32 i;
    if (chan >= CARD_NUM_CHANS) {
        card_result_code = MEMCARD_RESULT_NO_FILE;
        return MEMCARD_RESULT_NO_FILE;
    }
    if (TAdPlayerLoadGC::probe_card_slot(chan) == 0 || poll_memcard_result(chan) != 0 ||
        TAdPlayerLoadGC::probe_and_check_card(chan) == 0 ||
        TAdPlayerLoadGC::check_memcard_status(chan) != MEMCARD_RESULT_OK) {
        card_result_code = MEMCARD_RESULT_NO_FILE;
        return MEMCARD_RESULT_NO_FILE;
    }
    if (!(card_slot_state_flags & (4 << chan))) {
        if (mount_memcard(chan) != 0) {
            card_result_code = MEMCARD_RESULT_NO_FILE;
            return MEMCARD_RESULT_NO_FILE;
        }
    }
    goto check;
busy:
    card_result_code = MEMCARD_RESULT_BUSY;
    return MEMCARD_RESULT_BUSY;
check:
    if (CARDGetResultCode(chan) == CARD_RESULT_BUSY) {
        goto busy;
    }
    for (i = 0; i < CARD_MAX_FILE; i++) {
        if (CARDGetStatus(chan, i, &st) == CARD_RESULT_READY && strncmp(st.fileName, name, sizeof(st.fileName)) == 0) {
            if (st.iconAddr == 0xFFFFFFFF) {
                card_result_code = MEMCARD_RESULT_FILE_CORRUPT;
                return MEMCARD_RESULT_FILE_CORRUPT;
            }
            card_result_code = MEMCARD_RESULT_OK;
            return MEMCARD_RESULT_OK;
        }
    }
    card_result_code = MEMCARD_RESULT_NO_FILE;
    return MEMCARD_RESULT_NO_FILE;
}

s32 TAdPlayerLoadGC::get_card_file_info(s32 chan, const char *name, CardFileInfo *info) {
    s32 memSize;
    s32 sectorSize;
    DateStamp date;
    CARDStat st;
    s32 r;
    s32 found;
    s32 i;
    if (chan >= CARD_NUM_CHANS) {
        card_result_code = MEMCARD_RESULT_NO_CARD;
        return MEMCARD_RESULT_NO_CARD;
    }
    do {
        r = CARDProbeEx(chan, &memSize, &sectorSize);
    } while (r == CARD_RESULT_BUSY);
    if (sectorSize != 0x2000) {
        card_result_code = MEMCARD_RESULT_INCOMPATIBLE;
        return MEMCARD_RESULT_NO_CARD;
    }
    switch (r) {
    case CARD_RESULT_NOCARD:
        card_result_code = MEMCARD_RESULT_NO_CARD;
        return MEMCARD_RESULT_NO_CARD;
    }
    switch (TAdPlayerLoadGC::check_memcard_status(chan)) {
    case MEMCARD_RESULT_BUSY:
        card_result_code = MEMCARD_RESULT_BUSY;
        return MEMCARD_RESULT_BUSY;
    case -128:
    default:
        card_result_code = MEMCARD_RESULT_CORRUPT;
        return MEMCARD_RESULT_CORRUPT;
    case MEMCARD_RESULT_OK:
        break;
    }
    switch (TAdPlayerLoadGC::find_card_file(chan, name)) {
    case MEMCARD_RESULT_NO_FILE:
        card_result_code = MEMCARD_RESULT_NO_FILE;
        return MEMCARD_RESULT_NO_FILE;
    case MEMCARD_RESULT_BUSY:
        card_result_code = MEMCARD_RESULT_BUSY;
        return MEMCARD_RESULT_BUSY;
    }
    if (!(card_slot_state_flags & (4 << chan))) {
        if (mount_memcard(chan) != 0) {
            card_result_code = MEMCARD_RESULT_NO_FILE;
            return MEMCARD_RESULT_NO_FILE;
        }
    }
    goto check;
busy:
    card_result_code = MEMCARD_RESULT_BUSY;
    return MEMCARD_RESULT_BUSY;
check:
    if (CARDGetResultCode(chan) == CARD_RESULT_BUSY) {
        goto busy;
    }
    found = 0;
    for (i = 0; i < CARD_MAX_FILE; i++) {
        if (CARDGetStatus(chan, i, &st) == CARD_RESULT_READY && strcmp(st.fileName, name) == 0) {
            found = 1;
            break;
        }
    }
    if (found != 0) {
        if (info != NULL) {
            info->length = st.length;
            info->blocks = (st.length >> 13) + 1;
            info->reserved_bytes[0] = 0;
            info->reserved_bytes[1] = 0;
            info->reserved_word = 0;
            fill_date_from_seconds(st.time, &date);
            info->date.year = date.year;
            info->date.month = date.month;
            info->date.day = date.day;
            info->date.hour = date.hour;
            info->date.minute = date.minute;
            info->date.second = date.second;
            info->date.weekday = date.weekday;
        }
        card_result_code = MEMCARD_RESULT_OK;
        return MEMCARD_RESULT_OK;
    }
    card_result_code = MEMCARD_RESULT_NO_FILE;
    return MEMCARD_RESULT_NO_FILE;
}

s32 TAdPlayerLoadGC::query_memcard_capacity(s32 channel, s32) {
    s32 free_bytes;
    s32 free_files;
    if (channel >= CARD_NUM_CHANS) {
        return MEMCARD_RESULT_NO_CARD;
    }
    if (check_memcard_status(channel) != MEMCARD_RESULT_OK) {
        card_result_code = MEMCARD_RESULT_CORRUPT;
        return MEMCARD_RESULT_CORRUPT;
    }
    switch (CARDFreeBlocks(channel, &free_bytes, &free_files)) {
    case CARD_RESULT_NOCARD:
        card_result_code = MEMCARD_RESULT_NO_CARD;
        return MEMCARD_RESULT_NO_CARD;
    case CARD_RESULT_BUSY:
        card_result_code = MEMCARD_RESULT_BUSY;
        return MEMCARD_RESULT_BUSY;
    case CARD_RESULT_READY:
        card_result_code = MEMCARD_RESULT_OK;
        return free_bytes / 8192;
    case CARD_RESULT_BROKEN:
    case CARD_RESULT_FATAL_ERROR:
        card_result_code = MEMCARD_RESULT_CORRUPT;
        return MEMCARD_RESULT_CORRUPT;
    default:
        card_result_code = MEMCARD_RESULT_CORRUPT;
        return MEMCARD_RESULT_CORRUPT;
    }
}

s32 start_memcard_format(s32 chan, s32, s32, s32, s32) {
    if (chan >= CARD_NUM_CHANS) {
        card_result_code = MEMCARD_RESULT_BUSY;
        return MEMCARD_RESULT_BUSY;
    }
    switch (CARDFormatAsync(chan, NULL)) {
    case CARD_RESULT_READY:
        card_result_code = MEMCARD_RESULT_OK;
        return MEMCARD_RESULT_OK;
    case CARD_RESULT_BUSY:
    case CARD_RESULT_NOCARD:
    case CARD_RESULT_IOERROR:
    case CARD_RESULT_FATAL_ERROR:
        break;
    }
    card_slot_state_flags |= 0x400 << chan;
    card_result_code = MEMCARD_RESULT_BUSY;
    return MEMCARD_RESULT_BUSY;
}

s32 TAdPlayerLoadGC::delete_memcard_file(s32 chan, const char *name) {
    if (chan >= CARD_NUM_CHANS) {
        card_result_code = MEMCARD_RESULT_BUSY;
        return MEMCARD_RESULT_BUSY;
    }
    switch (CARDDelete(chan, name)) {
    case CARD_RESULT_BUSY:
        card_result_code = MEMCARD_RESULT_BUSY;
        return MEMCARD_RESULT_BUSY;
    case CARD_RESULT_READY:
        card_result_code = MEMCARD_RESULT_OK;
        return MEMCARD_RESULT_OK;
    case CARD_RESULT_NOFILE:
        card_result_code = MEMCARD_RESULT_OK;
        return MEMCARD_RESULT_OK;
    default:
        card_result_code = MEMCARD_RESULT_BUSY;
        return MEMCARD_RESULT_BUSY;
    }
}

s32 init_memcard(s32, s32 chan, u8 *workArea, s32) {
    s32 i;
    card_slot_state_flags = 0;
    lbl_805D5E34 = 0;
    CARDInit();
    card_result_code = MEMCARD_RESULT_OK;
    if (chan >= CARD_NUM_CHANS) {
        card_result_code = MEMCARD_RESULT_BAD_CHANNEL;
        return MEMCARD_RESULT_BAD_CHANNEL;
    }
    for (i = 0; i < CARD_NUM_CHANS; i++) {
        memcard_work_areas[i] = workArea + i * 0xA000;
        mount_memcard(i);
    }
    card_result_code = MEMCARD_RESULT_OK;
    return MEMCARD_RESULT_OK;
}

// Opens the card file, creating it with `size` bytes when CARDOpen reports CARD_RESULT_NOFILE.
s32 open_or_create_memcard_file(s32 chan, const char *name, void *buf, u32 size) {
    char fileName[32];
    s32 result;
    memset(fileName, 0, sizeof(fileName));
    strncpy(fileName, name, sizeof(fileName));
    memcard_file_size = size;
    result = CARDOpen(chan, name, &memcard_file_info);
    switch (result) {
    case CARD_RESULT_NOCARD:
        return MEMCARD_RESULT_NO_CARD;
    case CARD_RESULT_BUSY:
        return result;
    case CARD_RESULT_READY:
        return result;
    case CARD_RESULT_FATAL_ERROR:
    case CARD_RESULT_NOPERM:
    case CARD_RESULT_BROKEN:
    case CARD_RESULT_WRONGDEVICE:
    default:
        return result;
    case CARD_RESULT_NOFILE:
        result = CARDCreate(chan, fileName, memcard_file_size, &memcard_file_info);
        switch (result) {
        case CARD_RESULT_EXIST:
            return result;
        case CARD_RESULT_NOCARD:
            return result;
        case CARD_RESULT_BUSY:
            return result;
        case CARD_RESULT_READY:
            return result;
        case CARD_RESULT_WRONGDEVICE:
        case CARD_RESULT_NOFILE:
        case CARD_RESULT_BROKEN:
        case CARD_RESULT_NOENT:
        case CARD_RESULT_INSSPACE:
        case CARD_RESULT_NAMETOOLONG:
        case CARD_RESULT_FATAL_ERROR:
        default:
            return result;
        }
    }
}

void *banner_buffers[6];
CARDFileInfo memcard_file_info;
CARDStat memcard_file_status;
u8 *memcard_work_areas[2];

extern const MonthStartDays date_month_start_days[] = { { { 0, 31, 59, 90, 120, 151, 181, 212, 243, 273, 304, 334 } } };

// Breaks a count of seconds since 2000-01-01 into a DateStamp.
void fill_date_from_seconds(u32 secs, DateStamp *out) {
    u32 days[12] = { 0, 31, 59, 90, 120, 151, 181, 212, 243, 273, 304, 334 };
    u32 leaps;
    u32 years;
    u32 yday;
    u32 total;
    u32 m;
    out->second = secs % 60;
    out->minute = (secs / 60) % 60;
    out->hour = (secs / 3600) % 24;
    total = secs / 86400;
    years = secs / 31536000;
    leaps = years + 1;
    leaps /= 4;
    yday = total % 365;
    if (leaps <= yday) {
        out->year = years + 2000;
        yday -= leaps;
    } else {
        yday += 365 - leaps;
        out->year = years + 1999;
        if (out->year % 4 == 0) {
            yday++;
        }
    }
    m = 1;
    if (out->year % 4 == 0) {
        if (yday >= days[1]) {
            for (m = 2; m < 12; m++) {
                if (yday < days[m] + 1) {
                    break;
                }
            }
        }
    } else {
        for (m = 1; m < 12; m++) {
            if (yday < days[m]) {
                break;
            }
        }
    }
    yday -= days[m - 1];
    out->month = m;
    out->day = yday + 1;
    if (out->year % 4 == 0 && out->month > 2) {
        out->day--;
    }
    out->weekday = calc_day_of_week(out->year, out->month, out->day);
    out->_pad = calc_day_in_cycle(out);
}

u8 calc_day_in_cycle(DateStamp *date) {
    u32 seconds;
    u32 cycle_seconds;
    DateToSeconds(date, (int *)&seconds);
    if (seconds >= 0x5CB417D1U) {
        cycle_seconds = seconds - 0x5CB417D1U;
        cycle_seconds = cycle_seconds % 0x26EE7FU;
    } else {
        cycle_seconds = 0x5CB417D1U - seconds;
        cycle_seconds = cycle_seconds % 0x26EE7FU;
        cycle_seconds = 0x26EE7FU - cycle_seconds;
    }
    return (u8)(cycle_seconds / 86400U);
}

u8 calc_day_of_week(u16 year, u8 month, u8 day) {
    if (month <= 2) {
        year--;
        month += 12;
    }
    return (year + (year >> 2) - 15 + (13 * month + 8) / 5 + day) % 7;
}

#pragma push
#pragma opt_propagation off

void DateToSeconds(DateStamp *ds, int *out) {
    s32 tbl[12];
    *(MonthStartDays *)tbl = *date_month_start_days;
    s32 y = ds->year - 2000;
    u32 t = y + 2;
    s32 d = (t >> 2) + y * 365;
    if ((t & 3) == 0 && ds->month <= 2) {
        d -= 1;
    }
    d += tbl[ds->month - 1];
    d += ds->day - 1;
    *out = ds->second + ((ds->minute + ((ds->hour + d * 24) * 60))) * 60;
}

#pragma pop

int getDateStamp(DateStamp *out) {
    OSCalendarTime cal;
    OSTicksToCalendarTime(OSGetTime(), &cal);
    out->year = cal.year;
    out->month = cal.mon + 1;
    out->day = cal.mday;
    out->hour = cal.hour;
    out->minute = cal.min;
    out->second = cal.sec;
    out->weekday = cal.wday;
    out->_pad = 0;
    return 1;
}

void lobby_frame_stub(void) {}

void reset_system(void) {
    VISetBlack(1);
    VIFlush();
    VIWaitForRetrace();
    OSResetSystem(OS_RESET_HOTRESET, 0, 0);
}

void system_reset(void) {
    VISetBlack(1);
    VIFlush();
    VIWaitForRetrace();
    OSResetSystem(OS_RESET_HOTRESET, 0, 1);
}

void draw_ginja_motion_link(NJS_OBJECT *model, NJS_MOTION_LINK *link, f32 frame) {
    bind_motion_blend_channels(link, frame);
    ModelDrawContext *g = model_draw_context;
    g->draw = draw_ginja_model_lists;
    prepare_ginja_model();
    render_model_tree(model);
    end_ginja_model_draw();
}
