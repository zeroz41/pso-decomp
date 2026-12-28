#ifndef PSO_UI_WINDOW_WINDOWLAYOUTRECORD_H
#define PSO_UI_WINDOW_WINDOWLAYOUTRECORD_H

#include "types.h"

struct NJS_TEXLIST;
#include <stddef.h>
#include "pso/system/NinjaTypes.h"

// Records of a window layout table (cols, rows, then cols * rows records), read by
// init_window_layout_entries: the first word is the record type, which selects the entry
// class and the record size. Each record follows the one before it with no gap, at 4-byte steps.
// The record type: the entry class init_window_layout_entries constructs for it (and the record it reads).
enum window_layout_record_type {
    LAYOUT_RECORD_RECT = 0,                        // TWindowItemCursor
    LAYOUT_RECORD_STATUS_GAUGE = 1,                // TWindowItemBar (StatusGaugeLayout)
    LAYOUT_RECORD_STATUS_GAUGE_FEEDBACK = 2,       // TWindowItemBarDouble (LayoutEntryCopyRecord)
    LAYOUT_RECORD_TEXT = 3,                        // TWindowItemString (TextLayoutRecord)
    LAYOUT_RECORD_NUMBER = 4,                      // TWindowItemNumber (ValueLayoutRecord)
    LAYOUT_RECORD_COUNTING_NUMBER = 5,             // TWindowItemNumberAdjust (ValueLayoutRecord)
    LAYOUT_RECORD_SPRITE_PART = 6,                 // TWindowItemTexture (SpritePartLayoutRecord)
    LAYOUT_RECORD_DIRECT_SPRITE_PART = 7,          // TWindowItemTexture (DirectSpritePartLayoutRecord)
    LAYOUT_RECORD_ITEM_LIST_ROW = 8,               // TWindowItemIconLine
    LAYOUT_RECORD_LABEL_VALUE_ROW = 9,             // TWindowItemWriteMessage
    LAYOUT_RECORD_HELP_ITEM_RARITY_STAR_ROW = 10,  // TWindowItemRare (PointLayoutRecord)
    LAYOUT_RECORD_HELP_ITEM_STAT_COMPARE_ROW = 11, // TWindowItemParamItem (PointLayoutRecord)
    LAYOUT_RECORD_GAME_LIST_ROW = 12,              // TWindowItemTeamStatus
};

#pragma pack(push, 4)

// Packed layout descriptor for a gauge entry.
struct StatusGaugeLayout {
    u32 kind;
    NJS_POINT2 pos;
    f32 depth;
    u32 color;
    u32 flags;
    f32 length;
    f32 maximum;
    f32 target;
};

LAYOUT_ASSERT(StatusGaugeLayout_size, sizeof(StatusGaugeLayout) == 0x24);

// LAYOUT_RECORD_STATUS_GAUGE_FEEDBACK (0x2C bytes), read by TWindowItemBarDouble::init_layout_entry_copy.
struct LayoutEntryCopyRecord {
    StatusGaugeLayout gauge;
    u32 color_rising;
    u32 color_falling;
};

LAYOUT_ASSERT(LayoutEntryCopyRecord_size, sizeof(LayoutEntryCopyRecord) == 0x2C);

// LAYOUT_RECORD_TEXT (0x1C bytes), read by construct_text_entry.
struct TextLayoutRecord {
    s32 type;
    NJS_POINT2 pos;
    f32 depth;
    u32 color;
    s32 flags;
    const char *text;
};

// LAYOUT_RECORD_NUMBER and _COUNTING_NUMBER (0x1C bytes), read by the TWindowItemNumber and
// TWindowItemNumberAdjust constructors.
struct ValueLayoutRecord {
    s32 type;
    NJS_POINT2 pos;
    f32 depth;
    u32 color;
    s32 flags;
    s32 value;
};

// LAYOUT_RECORD_SPRITE_PART (0x30 bytes), read by TWindowItemTexture::init_part_scaled: u and v are texel
// coordinates (divided by 256).
struct SpritePartLayoutRecord {
    s32 type;
    NJS_POINT2 pos;
    NJS_POINT2 size;
    f32 u;
    f32 v;
    f32 depth;
    s32 color;
    NJS_TEXLIST **texture_list_slot;
    s32 texture;
    s32 flags;
};

// LAYOUT_RECORD_DIRECT_SPRITE_PART (0x38 bytes), with normalized texture coordinates.
struct DirectSpritePartLayoutRecord {
    s32 type;
    NJS_POINT2 pos;
    NJS_POINT2 size;
    f32 u0;
    f32 v0;
    f32 u1;
    f32 v1;
    f32 depth;
    s32 color;
    NJS_TEXLIST **texture_list_slot;
    s32 texture;
    s32 flags;
};

LAYOUT_ASSERT(SpritePartLayoutRecordSize, sizeof(SpritePartLayoutRecord) == 0x30);
LAYOUT_ASSERT(DirectSpritePartLayoutRecordSize, sizeof(DirectSpritePartLayoutRecord) == 0x38);

// LAYOUT_RECORD_ITEM_LIST_ROW, _LABEL_VALUE_ROW and _GAME_LIST_ROW (4 bytes): the entry reads nothing but the type.
struct TypeLayoutRecord {
    s32 type;
};

// LAYOUT_RECORD_HELP_ITEM_RARITY_STAR_ROW and _STAT_COMPARE_ROW (0xC bytes), read by the TWindowItemRare and
// TWindowItemParamItem constructors.
struct PointLayoutRecord {
    s32 type;
    NJS_POINT2 pos;
};

#pragma pack(pop)

// Window descriptor passed to the TWindowBase constructor and read by
// TWindowBase::init_window: layout goes to init_window_layout_entries, flags bits 1/2/0x20
// select rendering and the open sound.
struct WindowDescriptor {
    NJS_POINT2 size;
    f32 sort_depth;
    const void *layout;
    u32 flags;
};

LAYOUT_ASSERT(WindowDescriptorSize, sizeof(WindowDescriptor) == 0x14);
LAYOUT_ASSERT(WindowDescriptorLayoutOffset, offsetof(WindowDescriptor, layout) == 0xC);
LAYOUT_ASSERT(WindowDescriptorFlagsOffset, offsetof(WindowDescriptor, flags) == 0x10);

#endif
