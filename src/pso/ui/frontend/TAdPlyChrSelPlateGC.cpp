#include "types.h"
#include "pso/render/RgbaColor.h"
#include "pso/render/Draw2D.h"
#include <stddef.h>
#include "pso/ui/chat/TWindowSubSymbolChatPartsSet.h"
#include "pso/ui/frontend/TAdPlyChrSelPlateGC.h"
#include "pso/ui/frontend/TAdChrSelSlotGC.h"
#include "pso/system/task/TMainTask.h"
#include <ginja/ModelDrawContext.h>
#include "pso/ui/frontend/TAdChrMoveEffectGC.h"
#include "pso/ui/charcreate/TObjCMHairMenu.h"
#include "pso/system/vector.h"
#include "ArrayCount.h"
#include "fused.h"

const char *TAdPlyChrSelPlateGC::name = "TAdPlyChrSelPlateGC";

TAdPlyChrSelPlateGC::TAdPlyChrSelPlateGC(TObject *parent, ChrSelPlateLayout *layout) : TObject(parent) {
    SelectionPlateInit *state = reinterpret_cast<SelectionPlateInit *>(this);
    s32 i;
    state->name = name;
    state->settings = layout->settings;
    state->frame = -1;
    state->count = 0;
    for (i = 0; i < ARRAY_COUNT(state->shown); ++i) {
        state->shown[i] = 0;
        state->progress[i] = 0.0f;
        state->color[i][0] = 0;
        state->color[i][1] = 0;
        state->color[i][2] = 0;
        state->color[i][3] = 0;
    }
    copy_vec2(&plate_size, layout);
    active_color = layout->color;
}

TAdPlyChrSelPlateGC::~TAdPlyChrSelPlateGC() {}

#pragma push
#pragma fp_contract on

void TAdPlyChrSelPlateGC::run_task() {
    s32 half;
    s32 m;
    u32 i;
    s32 j;
    s32 k;
    if (animation_frame < (s32)plate_count * 2 + 1) {
        animation_frame += 1;
    }
    for (i = 0; i < ARRAY_COUNT(plate_shown); i++) {
        if (plate_shown[i] != 0) {
            if (plate_shown[i] == -1) {
                plate_color[i].r = plate_color[i].g = plate_color[i].b = 0xFF;
                plate_color[i].a = 0x22;
                plate_shown[i] = 1;
            } else {
                plate_progress[i] += 255.0f;
                plate_progress[i] = (plate_progress[i] > 127.5f) ? 127.5f : plate_progress[i];
                plate_color[i].b = active_color.b;
                plate_color[i].g = active_color.g;
                plate_color[i].r = active_color.r;
                plate_color[i].a = (s32)plate_progress[i];
            }
            for (j = 0; j < ARRAY_COUNT(plate_pos); j++) {
                for (k = 0; k < 1; k++) {
                    plate_pos[j].x = target_pos[j].x;
                    plate_pos[j].y += (target_pos[j].y - target_pos[0].y) / FUSED_MUL_ADD(5.0f, (f32)k, 30.0f);
                    plate_pos[j].y = (plate_pos[j].y > target_pos[j].y) ? target_pos[j].y : plate_pos[j].y;
                }
            }
        }
    }
    if (animation_frame % 2 == 0) {
        half = animation_frame / 2;
        m = half - 1;
        if (m < (s32)plate_count && half - 1 >= 0 && m < ARRAY_COUNT(plate_shown)) {
            plate_shown[half - 1] = 1;
        }
    }
}

#pragma pop

void TAdPlyChrSelPlateGC::push_plate_position(const CharacterSlotPosition *position) {
    if ((s32)plate_count < ARRAY_COUNT(target_pos)) {
        copy_vec2(&target_pos[plate_count], const_cast<CharacterSlotPosition *>(position));
        copy_vec2(&plate_pos[plate_count], target_pos);
        plate_count += 1;
    }
}

void TAdPlyChrSelPlateGC::reset_selection_slots() {
    s32 i;
    animation_frame = -1;
    plate_count = 0;
    for (i = 0; i < ARRAY_COUNT(plate_shown); i++) {
        plate_shown[i] = 0;
        plate_progress[i] = 0.0f;
        plate_color[i].r = 0;
        plate_color[i].g = 0;
        plate_color[i].b = 0;
        plate_color[i].a = 0;
    }
}

s32 TAdPlyChrSelPlateGC::is_plate_faded_in(s32 i) {
    return plate_progress[i] >= 127.5f ? 1 : 0;
}

void TAdPlyChrSelPlateGC::render() {
    u32 i;

    if (TMainTask::get_render_pass() != 1) {
        set_color_blending_mode(0, 8);
        set_color_blending_mode(1, 10);
        for (i = 0; i < plate_count; i++) {
            if (plate_shown[i] != 0) {
                u8 *pos = (u8 *)this;
                pos += i * sizeof(NJS_POINT2);
                pos += offsetof(TAdPlyChrSelPlateGC, plate_pos);
                draw_selection_plate((NJS_POINT2 *)pos, plate_color[i], i);
            }
        }
        set_color_blending_mode(0, 8);
        set_color_blending_mode(1, 6);
    }
}

#pragma push
#pragma fp_contract on

void TAdPlyChrSelPlateGC::draw_selection_plate(NJS_POINT2 *pos, RgbaBytes color, u32 depth) {
    NJS_POINT2COL fan;
    NJS_POINT2 *xyp;
    NJS_COLOR col[4];
    NJS_POINT2 xy[4];
    f32 y;
    f32 x;

    x = pos->x;
    y = pos->y;
    fan.col = col;
    xyp = xy;
    if ((!&color && !&color) && !&color) {
    }
    fan.p = xyp;
    fan.tex = NULL;
    fan.num = 4;
    fan.p[0].x = x;
    fan.p[0].y = y;
    reinterpret_cast<RgbaColor *>(&fan.col[0])->rgba = color;
    fan.p[1].x = fan.p[0].x;
    fan.p[1].y = fan.p[0].y + plate_size.y;
    reinterpret_cast<RgbaColor *>(&fan.col[1])->rgba = color;
    fan.p[2].x = fan.p[0].x + plate_size.x;
    fan.p[2].y = fan.p[0].y + plate_size.y;
    reinterpret_cast<RgbaColor *>(&fan.col[2])->rgba = color;
    fan.p[3].x = fan.p[0].x + plate_size.x;
    fan.p[3].y = fan.p[0].y;
    reinterpret_cast<RgbaColor *>(&fan.col[3])->rgba = color;
    draw_polygon_2d(&fan, 4, 7, FUSED_MUL_ADD(0.001f, (f32)depth, -30.0f));
}

#pragma pop
