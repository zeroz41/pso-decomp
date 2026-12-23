#include "types.h"
#include "pso/ui/window/WindowLayoutRecord.h"
#include "pso/ui/window/WindowLayoutEntries.h"
#include "pso/ui/window/TWindowItemTexture.h"
#include "pso/network/TLobby.h"
#include "pso/ui/window/TWindowItemBar.h"
#include "pso/ui/window/TWindowItemBarDouble.h"
#include "pso/ui/window/TWindowItemCursor.h"
#include "pso/ui/window/TWindowItemNumber.h"
#include "pso/ui/window/TWindowItemTeamStatus.h"
#include "pso/system/memory.h"
#include "pso/ui/window/TWindowBase.h"
#include "pso/ui/window/TWindowSubStatusDisp.h"
#include "pso/technique/TTecRaFoie.h"
#include "pso/ui/window/TWindowSubComCard.h"
#include "pso/ui/frontend/TAdChrMoveEffectGC.h"
#include "pso/camera/TCameraCtrl.h"
#include "pso/item/TItemData.h"
#include "pso/ui/window/TWindowCtrl.h"
#include "pso/player/TObjPlayer.h"
#include "pso/item/TItem.h"
#include "pso/map/FloorArea.h"
#include "pso/render/render_util.h"
#include "pso/ui/window/TWindowItemIconLine.h"
#include "pso/ui/window/TWindowItem.h"
#include "pso/ui/window/TWindowItemString.h"
#include "pso/ui/window/TWindowItemWriteMessage.h"
#include "pso/ui/window/TWindowItemParamItem.h"
#include "pso/ui/window/TWindowItemRare.h"

void init_window_layout_entries(WindowLayoutEntries *entries, const void *layout, s32 client) {
    const WindowLayoutEntriesDesc *desc = static_cast<const WindowLayoutEntriesDesc *>(layout);
    u32 cols;
    u32 rows;
    u32 *rec;
    void **out;
    TWindowItemTexture *o;
    if (desc == NULL) {
        entries->count = 0;
        entries->items = NULL;
        return;
    }
    rows = desc->rows;
    entries->count = desc->cols * rows;
    if (entries->count == 0) {
        entries->count = 0;
        entries->items = NULL;
        return;
    }
    entries->items = new void *[entries->count];
    out = entries->items;
    while (rows-- != 0) {
        cols = desc->cols;
        rec = const_cast<u32 *>(desc->recs);
        while (cols-- != 0) {
            switch (*rec) {
            case LAYOUT_RECORD_RECT:
                o = (TWindowItemTexture *)(new TWindowItemCursor(reinterpret_cast<WindowLayoutRectRecord *>(rec),
                                                                 client));
                *out = o;
                rec += sizeof(WindowLayoutRectRecord) / 4;
                break;
            case LAYOUT_RECORD_STATUS_GAUGE:
                o = (TWindowItemTexture *)(new TWindowItemBar(reinterpret_cast<StatusGaugeLayout *>(rec), client));
                *out = o;
                rec += sizeof(StatusGaugeLayout) / 4;
                break;
            case LAYOUT_RECORD_STATUS_GAUGE_FEEDBACK:
                o = (TWindowItemTexture *)(new TWindowItemBarDouble(reinterpret_cast<LayoutEntryCopyRecord *>(rec),
                                                                    client));
                *out = o;
                rec += sizeof(LayoutEntryCopyRecord) / 4;
                break;
            case LAYOUT_RECORD_TEXT:
                o = (TWindowItemTexture *)(new TWindowItemString(reinterpret_cast<TextLayoutRecord *>(rec), client));
                *out = o;
                rec += sizeof(TextLayoutRecord) / 4;
                break;
            case LAYOUT_RECORD_NUMBER:
                o = (TWindowItemTexture *)(new TWindowItemNumber(reinterpret_cast<ValueLayoutRecord *>(rec), client));
                *out = o;
                rec += sizeof(ValueLayoutRecord) / 4;
                break;
            case LAYOUT_RECORD_COUNTING_NUMBER:
                o = (TWindowItemTexture *)(new TWindowItemNumberAdjust(reinterpret_cast<ValueLayoutRecord *>(rec),
                                                                       client));
                *out = o;
                rec += sizeof(ValueLayoutRecord) / 4;
                break;
            case LAYOUT_RECORD_SPRITE_PART:
                o = new TWindowItemTexture(reinterpret_cast<SpritePartLayoutRecord *>(rec), client);
                *out = o;
                rec += sizeof(SpritePartLayoutRecord) / 4;
                break;
            case LAYOUT_RECORD_DIRECT_SPRITE_PART:
                o = (TWindowItemTexture *)(new TWindowItemTexture(reinterpret_cast<DirectSpritePartLayoutRecord *>(rec),
                                                                  client));
                *out = o;
                rec += sizeof(DirectSpritePartLayoutRecord) / 4;
                break;
            case LAYOUT_RECORD_ITEM_LIST_ROW:
                o = (TWindowItemTexture *)(new TWindowItemIconLine(reinterpret_cast<TypeLayoutRecord *>(rec), client));
                *out = o;
                rec += sizeof(TypeLayoutRecord) / 4;
                break;
            case LAYOUT_RECORD_LABEL_VALUE_ROW:
                o = (TWindowItemTexture *)(new TWindowItemWriteMessage(reinterpret_cast<TypeLayoutRecord *>(rec),
                                                                       client));
                *out = o;
                rec += sizeof(TypeLayoutRecord) / 4;
                break;
            case LAYOUT_RECORD_HELP_ITEM_RARITY_STAR_ROW:
                o = (TWindowItemTexture *)(new TWindowItemRare(reinterpret_cast<PointLayoutRecord *>(rec), client));
                *out = o;
                rec += sizeof(PointLayoutRecord) / 4;
                break;
            case LAYOUT_RECORD_HELP_ITEM_STAT_COMPARE_ROW:
                o = (TWindowItemTexture *)(new TWindowItemParamItem(reinterpret_cast<PointLayoutRecord *>(rec),
                                                                    client));
                *out = o;
                rec += sizeof(PointLayoutRecord) / 4;
                break;
            case LAYOUT_RECORD_GAME_LIST_ROW:
                o = (TWindowItemTexture *)(new TWindowItemTeamStatus(reinterpret_cast<TypeLayoutRecord *>(rec),
                                                                     client));
                *out = o;
                rec += sizeof(TypeLayoutRecord) / 4;
                break;
            }
            out++;
        }
    }
}

void WindowLayoutEntries::destroy_all_items() {
    void **entry;
    u32 remaining = count;
    if (remaining != 0) {
        entry = items;
        entry += remaining - 1;
        while (remaining-- != 0) {
            delete static_cast<TWindowItem *>(*entry);
            entry--;
        }
        delete[] items;
        count = 0;
        items = NULL;
    }
}

void TWindowBase::update_window_entry_list(const WindowLayoutEntries *entries) {
    void *const *part;
    u32 remaining;
    if (!(window_flags & 0x2000) && (f32)open_tick < 7.5f) {
        return;
    }
    remaining = entries->count;
    part = entries->items;
    while (remaining-- != 0) {
        static_cast<TWindowItem *>(*part)->update();
        part++;
    }
}

void draw_visible_window_entries(const void *, const WindowLayoutEntries *entries, WindowDrawContext *context) {
    void *const *part;
    u32 remaining;
    for (remaining = entries->count, part = entries->items; remaining != 0; remaining--, part++) {
        TWindowItem *entry = static_cast<TWindowItem *>(*part);
        if (!(entry->flags & 2)) {
            entry->render(context);
        }
    }
}
