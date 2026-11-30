// Built with -inline off,deferred: the functions are generated in reverse source order, so
// they are defined here from the last one in .text to the first.
#include "types.h"
#include "pso/system/task/TObject.h"
#include "pso/system/task/TMainTask.h"
#include "pso/ui/chat/TWindowSubSymbolChatPartsSet.h"
#include "pso/ui/frontend/TAdSubPlyItemGC.h"
#include "pso/ui/font/MenuFontGlyphs.h"
#include <string.h>
#include <stdio.h>
#include "pso/system/vector.h"
#include "pso/ui/MenuText.h"
#include "pso/system/ArrayCount.h"

const char *TAdSubPlyItemGC::name = "TAdSubPlyItemGC";


u8 level_text_buffer[0x40];

#pragma push
#pragma opt_common_subs off
TAdSubPlyItemGC::TAdSubPlyItemGC(TObject *parent) : TObject(parent) {
    u32 i;
    m_name = TAdSubPlyItemGC::name;
    for (i = 0; i < ARRAY_COUNT(alpha); i++) {
        alpha[i] = 0;
        visible[i] = 0;
        memset(names[i], 0, sizeof(names[i]));
        levels[i] = 0;
    }
}
#pragma pop

TAdSubPlyItemGC::~TAdSubPlyItemGC() {}

void TAdSubPlyItemGC::run_task() {
    u32 i;
    for (i = 0; i < ARRAY_COUNT(level_pos); i++) {
        level_pos[i].x = (180.0f + name_pos[i].x) - (f32)calc_text_width((char *)format_level_text(levels[i]));
        level_pos[i].y = 20.0f + name_pos[i].y;
        if (visible[i] != 0) {
            alpha[i] += 0xB;
            alpha[i] = (alpha[i] > 0xFF) ? 0xFF : alpha[i];
        }
    }
}

void TAdSubPlyItemGC::set_entry_text(PlayerSlotLabel *e) {
    s32 i = e->slot;
    strncpy(names[i], e->name, sizeof(names[i]) - 1);
    levels[i] = e->level;
    copy_vec2(&name_pos[i], &e->position);
    level_pos[i].x = (180.0f + name_pos[i].x) -
                           (f32)calc_text_width((char *)format_level_text(levels[i]));
    level_pos[i].y = 20.0f + name_pos[i].y;
    alpha[i] = 0;
    visible[i] = 1;
}

void TAdSubPlyItemGC::hide_all_entries() {
    s32 i;
    for (i = 0; i < ARRAY_COUNT(visible); i++) {
        visible[i] = 0;
    }
}

u8 *TAdSubPlyItemGC::format_level_text(int level) {
    memset(level_text_buffer, 0, sizeof(level_text_buffer));
    sprintf((char *)level_text_buffer, "LV%d", level);
    return level_text_buffer;
}

void TAdSubPlyItemGC::render() {
    u32 i;
    NJS_POINT2 *pos;
    if (TMainTask::get_render_pass() != 1) {
        for (i = 0; i < ARRAY_COUNT(name_pos); i++) {
            if (visible[i] != 0 && names[i][0] != 0) {
                pos = name_pos;
                draw_menu_text_scaled(1.0f + pos[i].x, name_pos[i].y, 0.39f,
                        names[i], (alpha[i] << 24) | 0x111111);
                draw_menu_text_scaled(pos[i].x, pos[i].y, 0.4f,
                        names[i], (alpha[i] << 24) | 0xFFFFFF);
                if (levels[i] != 0) {
                    draw_menu_text_scaled(1.0f + level_pos[i].x, level_pos[i].y, 0.39f,
                        (const char *)format_level_text(levels[i]), (alpha[i] << 24) | 0x111111);
                    draw_menu_text_scaled(level_pos[i].x, level_pos[i].y, 0.4f,
                        (const char *)format_level_text(levels[i]), (alpha[i] << 24) | 0xFFFFFF);
                }
            }
        }
    }
}
