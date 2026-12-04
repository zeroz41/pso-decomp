#include "types.h"
#include "pso/render/ColorCopy.h"
#include "pso/render/Draw2D.h"
#include "pso/system/task/TMainTask.h"
#include "pso/ui/frontend/TAdChrMoveEffectGC.h"
#include <ginja/ModelDrawContext.h>
#include "pso/ui/charcreate/TObjCMHairMenu.h"
#include "pso/ui/chat/TWindowSubSymbolChatPartsSet.h"
#include "pso/system/NinjaTypes.h"
#include "pso/system/vector.h"
#include "pso/ui/frontend/TAdMultiPlyChrSelectGC.h"
#include "pso/system/task/TObject.h"
#include "ArrayCount.h"
#include "fused.h"

const f32 chr_move_effect_pos_table[7][2] = {
    { 28.0f, 182.0f },  { 28.0f, 225.0f },  { 28.0f, 268.0f },  { 434.0f, 182.0f },
    { 434.0f, 225.0f }, { 434.0f, 268.0f }, { 434.0f, 311.0f },
};
const u32 chr_move_effect_color_table[2] = { 0x257668FF, 0x257630FF };
const f32 chr_move_effect_size[2] = { 180.0f, 38.0f };
const char *TAdChrMoveEffectGC::class_name = "TAdChrMoveEffectGC";

struct ChrMoveEffectParamsWords {
    u32 w[8];
};

extern "C" {
void copy_effect_data__18TAdChrMoveEffectGCFPvPv(ChrMoveEffectParamsWords *dest, ChrMoveEffectParamsWords *source);
}

TAdChrMoveEffectGC *chr_move_effect_instance;

TAdChrMoveEffectGC *TAdMultiPlyChrSelectGC::get_move_effect(TObject *ad_chr_move_effect_gc) {
    if (chr_move_effect_instance == NULL) {
        chr_move_effect_instance = new TAdChrMoveEffectGC(ad_chr_move_effect_gc);
    }
    return chr_move_effect_instance;
}

TAdChrMoveEffectGC::TAdChrMoveEffectGC(TObject *parent) : TObject(parent) {
    m_name = TAdChrMoveEffectGC::class_name;
    active = 0;
}

TAdChrMoveEffectGC::~TAdChrMoveEffectGC() {
    if (chr_move_effect_instance != NULL) {
        chr_move_effect_instance = NULL;
    }
}

void TAdChrMoveEffectGC::run_task() {
    s32 i;
    f32 dx;
    f32 dy;
    f32 vx;
    f32 vy;
    s32 t;
    f32 c0;
    f32 c1;
    f32 c2;
    f32 c3;
    if (this->active == 0) {
        return;
    }
    if (++this->step < 17) {
        this->entries[this->step].flags |= 1;
    } else if (this->step > 40) {
        reset_effect_entries();
    }
    for (i = 0; i < ARRAY_COUNT(this->entries); i++) {
        if (this->entries[i].flags & 1) {
            if (this->entries[i].frame < 30) {
                dx = (this->entries[i].end.x - this->entries[i].start.x) / 14.4f;
                dy = (this->entries[i].end.y - this->entries[i].start.y) / 14.4f;
                vx = __fmadds(-dx / 30.0f, (f32)this->entries[i].frame, dx);
                vy = __fmadds(-dy / 30.0f, (f32)this->entries[i].frame, dy);
                if (this->entries[i].frame == 0) {
                    copy_vec2((&this->entries[i].current), &this->entries[i].start);
                    copy4(&this->entries[i].current_color, &this->entries[i].start_color);
                } else {
                    this->entries[i].current.x += vx;
                    this->entries[i].current.y += vy;
                    c3 = (f32)(this->entries[i].end_color.a - this->entries[i].start_color.a) / 30.0f;
                    c0 = (f32)(this->entries[i].end_color.r - this->entries[i].start_color.r) / 30.0f;
                    c1 = (f32)(this->entries[i].end_color.g - this->entries[i].start_color.g) / 30.0f;
                    c2 = (f32)(this->entries[i].end_color.b - this->entries[i].start_color.b) / 30.0f;
                    this->entries[i].current_color.a += (s32)(0.5f + c3);
                    this->entries[i].current_color.r += (s32)(0.5f + c0);
                    this->entries[i].current_color.g += (s32)(0.5f + c1);
                    this->entries[i].current_color.b += (s32)(0.5f + c2);
                }
                this->entries[i].alpha = this->entries[i].current_color.a / 5;
                this->entries[i].frame++;
            } else {
                copy_vec2((&this->entries[i].current), &this->entries[i].end);
                copy4(&this->entries[i].current_color, &this->entries[i].end_color);
                t = this->entries[i].end_color.a / 10;
                this->entries[i].alpha = (this->entries[i].alpha > t) ? this->entries[i].alpha - t : 0;
            }
        }
    }
}

#pragma push
#pragma optimization_level 1

void copy_effect_data__18TAdChrMoveEffectGCFPvPv(ChrMoveEffectParamsWords *dest, ChrMoveEffectParamsWords *source) {
    u32 b, a;
    a = source->w[0];
    b = source->w[1];
    dest->w[0] = a;
    dest->w[1] = b;
    a = source->w[2];
    b = source->w[3];
    dest->w[2] = a;
    dest->w[3] = b;
    dest->w[4] = source->w[4];
    dest->w[5] = source->w[5];
    a = source->w[6];
    b = source->w[7];
    dest->w[6] = a;
    dest->w[7] = b;
}

#pragma pop

void TAdChrMoveEffectGC::start_move_effect(ChrMoveEffectParams *params) {
    s32 i;
    for (i = 0; i < ARRAY_COUNT(entries); i++) {
        copy_effect_data__18TAdChrMoveEffectGCFPvPv((ChrMoveEffectParamsWords *)(&entries[i]),
                                                    (ChrMoveEffectParamsWords *)(params));
    }
    reset_effect_entries();
    active = 1;
}

void TAdChrMoveEffectGC::setup_move_effect_params(s32 from_index, s32 to_index) {
    ChrMoveEffectParams p;
    copy_vec2(&p.start, (void *)&chr_move_effect_pos_table[from_index]);
    copy_vec2(&p.end, (void *)&chr_move_effect_pos_table[to_index]);
    copy4(&p.start_color, (from_index < 3 ? &chr_move_effect_color_table[0] : &chr_move_effect_color_table[1]));
    copy4(&p.end_color, (to_index < 3 ? &chr_move_effect_color_table[0] : &chr_move_effect_color_table[1]));
    copy_vec2(&p.size, (void *)chr_move_effect_size);
    start_move_effect(&p);
}

void TAdChrMoveEffectGC::clear_entries() {
    s32 i;
    this->active = 0;
    for (i = 0; i < ARRAY_COUNT(this->entries); i++) {
        this->entries[i].flags &= ~1;
    }
}

void TAdChrMoveEffectGC::reset_effect_entries() {
    s32 i;
    this->step = 0;
    for (i = 0; i < ARRAY_COUNT(this->entries); i++) {
        copy_vec2(&this->entries[i].current, &this->entries[i].start);
        copy4(&this->entries[i].current_color, &this->entries[i].start_color);
        this->entries[i].alpha = this->entries[i].start_color.a;
        this->entries[i].flags = 0;
        this->entries[i].frame = 0;
    }
}

void TAdChrMoveEffectGC::render() {
    if (TMainTask::get_render_pass() != 1) {
        set_color_blending_mode(0, 8);
        set_color_blending_mode(1, 10);
        draw_entries();
        set_color_blending_mode(0, 8);
        set_color_blending_mode(1, 6);
    }
}

#pragma push
#pragma fp_contract on

void TAdChrMoveEffectGC::draw_entries() {
    NJS_POINT2 pos[4];
    NJS_POINT2COL desc;
    NJS_COLOR col[4];
    s32 i;
    RgbaBytes *src;
    if (this->active != 0) {
        for (i = 0; i < ARRAY_COUNT(this->entries); i++) {
            if (this->entries[i].flags & 1) {
                desc.p = pos;
                desc.col = col;
                desc.tex = NULL;
                desc.num = 4;
                copy_vec2(pos, &this->entries[i].current);
                src = &this->entries[i].current_color;
                copy4(&desc.col[0].color, src);
                reinterpret_cast<RgbaColor *>(&desc.col[0])->rgba.a = this->entries[i].alpha;
                desc.p[1].x = this->entries[i].current.x;
                desc.p[1].y = this->entries[i].current.y + this->entries[i].size.y;
                copy4(&desc.col[1].color, src);
                reinterpret_cast<RgbaColor *>(&desc.col[1])->rgba.a = this->entries[i].alpha;
                desc.p[2].x = this->entries[i].current.x + this->entries[i].size.x;
                desc.p[2].y = this->entries[i].current.y + this->entries[i].size.y;
                copy4(&desc.col[2].color, src);
                reinterpret_cast<RgbaColor *>(&desc.col[2])->rgba.a = this->entries[i].alpha;
                desc.p[3].x = this->entries[i].current.x + this->entries[i].size.x;
                desc.p[3].y = this->entries[i].current.y;
                copy4(&desc.col[3].color, src);
                reinterpret_cast<RgbaColor *>(&desc.col[3])->rgba.a = this->entries[i].alpha;
                draw_polygon_2d(&desc, 4, 7, FUSED_MUL_ADD(1e-05f, (f32)i, -1.01f));
            }
        }
    }
}

#pragma pop
