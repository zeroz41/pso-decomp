#ifndef PSO_UI_FRONTEND_TADPLAYERLOADGC_MEMCARD_H
#define PSO_UI_FRONTEND_TADPLAYERLOADGC_MEMCARD_H

#include "pso/system/save/CardFileInfo.h"
#include "types.h"
#include "pso/system/save/CardSaveFile.h"
#include "pso/system/NinjaTypes.h"

struct CardWriteDate;

// The banner (96x32) and icon (32x32) are RGB5A3 textures, two bytes a texel.
enum CardSaveBannerSize { CARD_SAVE_BANNER_SIZE = 96 * 32 * 2 };

enum CardSaveIconSize { CARD_SAVE_ICON_SIZE = 32 * 32 * 2 };

// The banner and icon block build_save_file_image writes in front of a save file's data.
struct CardSaveHeader {
    char title[32];
    char comment[32];
    u8 banner[CARD_SAVE_BANNER_SIZE];
    u8 icon[CARD_SAVE_ICON_SIZE];
    s32 size;
    u32 crc;
};

LAYOUT_ASSERT(CardSaveHeader_size, sizeof(CardSaveHeader) == 0x2048);
LAYOUT_ASSERT(CardSaveHeader_crc_offset, offsetof(CardSaveHeader, crc) == 0x2044);

void free_banner_buffers(void);
s32 get_memcard_free_files(s32 chan);
s32 mount_memcard(s32 chan);
s32 start_memcard_read(s32 chan, const char *name, void *buf, u32 blocks);
s32 open_or_create_memcard_file(s32 chan, const char *name, void *buf, u32 size);
s32 start_memcard_write(s32 chan, const char *name, void *buffer, s32 blocks, CardWriteDate *date, u32 flags);
s32 init_memcard(s32, s32 chan, u8 *workArea, s32);
s32 start_memcard_format(s32 chan, s32, s32, s32, s32);

// Nothing sets the state; TChallenge and TChallenge4P skip their run_task while it is 1.
int get_card_wait_state(void);
s32 card_blocks_for_size(s32, s32, u32 size);

extern void *banner_buffers[6];

// The banner and icon image files of the save, copied whole by load_banner_files.
struct CardBannerFileNames {
    const char *p[6];
};

struct DateStamp;

u8 calc_day_in_cycle(DateStamp *date);

void fill_date_from_seconds(u32 secs, DateStamp *out);
u8 calc_day_of_week(u16 year, u8 month, u8 day);
void lobby_frame_stub(void);
void reset_system(void);
void system_reset(void);

// Draw a Ginja model posed by a blend of two motions.
void draw_ginja_motion_link(NJS_OBJECT *model, NJS_MOTION_LINK *link, f32 frame);

struct MonthStartDays {
    s32 v[12];
};

#endif
