#include "pso/ui/frontend/TAdChrSelSlotGC.h"
#include "pso/ui/window/TWindowBase.h"
#include <ginja/ScreenQuadDraw.h>
#include "pso/player/PrsTextureLoad.h"
#include <ginja/ModelDrawContext.h>
#include "pso/render/render_util.h"

#include "types.h"
#include "pso/system/NinjaTypes.h"
#include "pso/system/task/TObject.h"

NJS_TEXNAME chr_sel_slot_texnames_eng[1] = { { "f256_slot_eng", 0, 0 } };
__declspec(section ".data") NJS_TEXLIST chr_sel_slot_texlist_eng = { chr_sel_slot_texnames_eng, 1 };
NJS_TEXNAME chr_sel_slot_texnames[1] = { { "f256_slot", 0, 0 } };
__declspec(section ".data") NJS_TEXLIST chr_sel_slot_texlist = { chr_sel_slot_texnames, 1 };
const char *TAdChrSelSlotGC::name = "TAdChrSelSlotGC";
/* per current_language: texture archive and texture list */
const char *const chr_sel_slot_resource_name_table[5] = { "f256_slot", "f256_slot_eng", "f256_slot_eng",
                                                          "f256_slot_eng", "f256_slot_eng" };
NJS_TEXLIST *const chr_sel_slot_texlist_table[6] = { &chr_sel_slot_texlist,     &chr_sel_slot_texlist_eng,
                                                     &chr_sel_slot_texlist_eng, &chr_sel_slot_texlist_eng,
                                                     &chr_sel_slot_texlist_eng, NULL };

#pragma inline_depth(1)
#pragma auto_inline off
#pragma dont_inline off
#include <stddef.h>
#include "pso/ui/frontend/TAdMcSelectGC.h"
#include "pso/system/task/TMainTask.h"
#include "pso/network/TLobby.h"
#include "pso/ui/window/TWindowSubStatusDisp.h"
#include "pso/ui/chat/TWindowSubSymbolChatPartsSet.h"
#include <ginja/TextureState.h>
#include "pso/system/vector.h"
#include "pso/render/GinjaTexture.h"
#include "pso/ui/keyboard/KeyBoardMenu.h"
#include "ArrayCount.h"
#include "fused.h"

NJS_TEXLIST *chr_sel_slot_texlist_current;
f32 char_select_slot_quad_width, char_select_slot_quad_height;
extern const s32 current_language;

void load_chr_sel_slot_texture() {
    update_menu_cursor();
    ChrSelSlotNames names = *(const ChrSelSlotNames *)chr_sel_slot_resource_name_table;
    ChrSelSlotTexlists lists = *(const ChrSelSlotTexlists *)chr_sel_slot_texlist_table;
    NJS_TEXLIST *list = lists.v[current_language];
    chr_sel_slot_texlist_current = list;
    load_streamed_prs_texture(names.v[current_language], list);
}

void free_chr_sel_slot_texture() {
    if (chr_sel_slot_texlist_current != NULL) {
        release_texture_list(chr_sel_slot_texlist_current);
        chr_sel_slot_texlist_current = NULL;
    }
}

#pragma push
#pragma fp_contract on

TAdChrSelSlotGC::TAdChrSelSlotGC(TObject *object) : TObject((object)) {
    u32 i;
    u32 j;
    u32 k;
    f32 t;
    m_name = TAdChrSelSlotGC::name;
    frame = -1;
    enabled = 1;
    for (i = 0; i < ARRAY_COUNT(colors); i++) {
        colors[i] = 0;
        alpha[i] = 0;
    }
    for (j = 0; j < 2; j++) {
        visible[j] = 0;
        quads[j].u0 = 0.0f;
        t = 32.0f * (f32)j;
        quads[j].v0 = t / 256.0f;
        quads[j].u1 = 174.0f / 256.0f;
        quads[j].v1 = (32.0f + t) / 256.0f;
    }
    for (k = 0; k < 3; k++) {
        visible[k + 2] = 0;
        quads[k + 2].u0 = 0.0f;
        quads[k + 2].v0 = FUSED_MUL_ADD(24.0f, (f32)k, 64.0f) / 256.0f;
        quads[k + 2].u1 = 174.0f / 256.0f;
        quads[k + 2].v1 = FUSED_MUL_ADD(24.0f, k + 1, 64.0f) / 256.0f;
    }
}

#pragma pop

TAdChrSelSlotGC::~TAdChrSelSlotGC() {}

void TAdChrSelSlotGC::run_task() {
    ++frame;
    for (u32 i = 0; i < ARRAY_COUNT(quads); ++i) {
        if (i < 2) {
            char_select_slot_quad_width = 174.0f;
            char_select_slot_quad_height = 32.0f;
        } else {
            char_select_slot_quad_width = 174.0f;
            char_select_slot_quad_height = 24.0f;
        }
        quads[i].left = positions[i].x;
        quads[i].top = positions[i].y;
        quads[i].right = positions[i].x + char_select_slot_quad_width;
        quads[i].bottom = positions[i].y + char_select_slot_quad_height;
        if (visible[i]) {
            alpha[i] += 22;
            alpha[i] = alpha[i] > 255 ? 255 : alpha[i];
            colors[i] = (alpha[i] << 24) | 0x00FFFFFF;
        } else {
            alpha[i] = 0;
            colors[i] = (alpha[i] << 24) | 0x00FFFFFF;
        }
    }
}

void TAdChrSelSlotGC::init_slot(s32 slot, const CharacterSlotPosition *position) {
    visible[slot] = 1;
    copy_vec2(&positions[slot], (void *)position);
    quads[slot].left = positions[slot].x;
    quads[slot].top = positions[slot].y;
    quads[slot].right = 174.0f + positions[slot].x;
    quads[slot].bottom = 32.0f + positions[slot].y;
    alpha[slot] = 0;
}

void TAdChrSelSlotGC::hide_slot(s32 i) {
    visible[i] = 0;
}

void TAdChrSelSlotGC::init_slot_entry(s32 slot, const CharacterSlotPosition *position) {
    visible[slot + 2] = 1;
    copy_vec2(&positions[slot + 2], (void *)position);
    quads[slot + 2].left = positions[slot + 2].x;
    quads[slot + 2].top = positions[slot + 2].y;
    quads[slot + 2].right = 174.0f + positions[slot + 2].x;
    quads[slot + 2].bottom = 24.0f + positions[slot + 2].y;
    alpha[slot + 2] = 0;
}

void TAdChrSelSlotGC::hide_slot_entry(s32 i) {
    visible[i + 2] = 0;
}

void TAdChrSelSlotGC::reset_all_slots() {
    hide_slot(0);
    hide_slot(1);
    hide_slot_entry(0);
    hide_slot_entry(1);
    hide_slot_entry(2);
}

void TAdChrSelSlotGC::render() {
    if ((s32)this->enabled == 1) {
        if (TMainTask::get_render_pass() == 1) {
            return;
        }
    } else {
        if ((s32)this->defer_render() != 0) {
            return;
        }
        set_depth_buffer_settings_2();
    }
    set_color_blending_mode(0, 8);
    set_color_blending_mode(1, 10);
    draw_slot_icons();
    set_color_blending_mode(0, 8);
    set_color_blending_mode(1, 6);
    if ((s32)this->enabled == 0) {
        restore_saved_depth_alpha_state();
    }
}

void TAdChrSelSlotGC::draw_slot_icons() {
    u32 i;
    for (i = 0; i < ARRAY_COUNT(visible); i++) {
        if (visible[i] != 0) {
            begin_screen_draw(1);
            set_texture_list(chr_sel_slot_texlist_current);
            set_draw_texture_and_color(0, colors[i]);
            draw_textured_quad_at_depth((f32 *)&quads[i], 0.1f);
            end_screen_draw();
        }
    }
}
