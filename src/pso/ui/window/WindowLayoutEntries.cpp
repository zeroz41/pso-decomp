#include "types.h"
#include "pso/ui/window/WindowLayoutRecord.h"
#include "pso/ui/window/WindowLayoutEntries.h"
#include "pso/ui/window/WindowSpritePart.h"
#include "pso/network/TLobby.h"
#include "pso/ui/window/TWindowStatusGauge.h"
#include "pso/ui/window/TWindowStatusGaugeFeedback.h"
#include "pso/ui/window/TWindowLayoutRect.h"
#include "pso/ui/window/TWindowLayoutNumber.h"
#include "pso/ui/window/TGameListRow.h"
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
#include "pso/ui/window/ItemListRow.h"
#include "pso/ui/window/TWindowLayoutEntry.h"
#include "pso/ui/window/WindowTextEntry.h"
#include "pso/ui/window/LabelValueRow.h"
#include "pso/ui/window/HelpItemStatCompareRow.h"
#include "pso/ui/window/HelpItemRarityStarRow.h"

void init_window_layout_entries(WindowLayoutEntries *entries, const void *layout, s32 client) {
    const WindowLayoutEntriesDesc *desc = static_cast<const WindowLayoutEntriesDesc *>(layout);
    u32 cols;
    u32 rows;
    u32 *rec;
    void **out;
    WindowSpritePart *o;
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
                o = (WindowSpritePart *)(new TWindowLayoutRect(reinterpret_cast<WindowLayoutRectRecord *>(rec),
                                                               client));
                *out = o;
                rec += 20 / 4;
                break;
            case LAYOUT_RECORD_STATUS_GAUGE:
                o = (WindowSpritePart *)(new TWindowStatusGauge(reinterpret_cast<StatusGaugeLayout *>(rec), client));
                *out = o;
                rec += sizeof(StatusGaugeLayout) / 4;
                break;
            case LAYOUT_RECORD_STATUS_GAUGE_FEEDBACK:
                o = (WindowSpritePart *)(new TWindowStatusGaugeFeedback(reinterpret_cast<LayoutEntryCopyRecord *>(rec),
                                                                        client));
                *out = o;
                rec += sizeof(LayoutEntryCopyRecord) / 4;
                break;
            case LAYOUT_RECORD_TEXT:
                o = (WindowSpritePart *)(new WindowTextEntry(reinterpret_cast<TextLayoutRecord *>(rec), client));
                *out = o;
                rec += sizeof(TextLayoutRecord) / 4;
                break;
            case LAYOUT_RECORD_NUMBER:
                o = (WindowSpritePart *)(new TWindowLayoutNumber(reinterpret_cast<ValueLayoutRecord *>(rec), client));
                *out = o;
                rec += 28 / 4;
                break;
            case LAYOUT_RECORD_COUNTING_NUMBER:
                o = (WindowSpritePart *)(new TWindowLayoutCountingNumber(reinterpret_cast<ValueLayoutRecord *>(rec),
                                                                         client));
                *out = o;
                rec += 28 / 4;
                break;
            case LAYOUT_RECORD_SPRITE_PART:
                o = new WindowSpritePart(reinterpret_cast<SpritePartLayoutRecord *>(rec), client);
                *out = o;
                rec += sizeof(SpritePartLayoutRecord) / 4;
                break;
            case LAYOUT_RECORD_DIRECT_SPRITE_PART:
                o = (WindowSpritePart *)(new WindowSpritePart(reinterpret_cast<DirectSpritePartLayoutRecord *>(rec),
                                                              client));
                *out = o;
                rec += sizeof(DirectSpritePartLayoutRecord) / 4;
                break;
            case LAYOUT_RECORD_ITEM_LIST_ROW:
                o = (WindowSpritePart *)(new ItemListRow(reinterpret_cast<TypeLayoutRecord *>(rec), client));
                *out = o;
                rec += 1;
                break;
            case LAYOUT_RECORD_LABEL_VALUE_ROW:
                o = (WindowSpritePart *)(new LabelValueRow(reinterpret_cast<TypeLayoutRecord *>(rec), client));
                *out = o;
                rec += 1;
                break;
            case LAYOUT_RECORD_HELP_ITEM_RARITY_STAR_ROW:
                o = (WindowSpritePart *)(new HelpItemRarityStarRow(reinterpret_cast<PointLayoutRecord *>(rec), client));
                *out = o;
                rec += 12 / 4;
                break;
            case LAYOUT_RECORD_HELP_ITEM_STAT_COMPARE_ROW:
                o = (WindowSpritePart *)(new HelpItemStatCompareRow(reinterpret_cast<PointLayoutRecord *>(rec),
                                                                    client));
                *out = o;
                rec += 12 / 4;
                break;
            case LAYOUT_RECORD_GAME_LIST_ROW:
                o = (WindowSpritePart *)(new TGameListRow(reinterpret_cast<TypeLayoutRecord *>(rec), client));
                *out = o;
                rec += 1;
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
            delete static_cast<TWindowLayoutEntry *>(*entry);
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
        static_cast<TWindowLayoutEntry *>(*part)->update();
        part++;
    }
}

void draw_visible_window_entries(const void *, const WindowLayoutEntries *entries, WindowDrawContext *context) {
    void *const *part;
    u32 remaining;
    for (remaining = entries->count, part = entries->items; remaining != 0; remaining--, part++) {
        TWindowLayoutEntry *entry = static_cast<TWindowLayoutEntry *>(*part);
        if (!(entry->flags & 2)) {
            entry->render(context);
        }
    }
}
