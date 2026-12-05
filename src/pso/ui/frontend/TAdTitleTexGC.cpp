#include "pso/ui/frontend/TAdTitleTexGC.h"
#include <ginja/GinjaMaterialState.h>
#include "pso/ui/keyboard/KeyBoardMenu.h"
#include "pso/ui/MenuText.h"
#include "pso/object/warp/TObjWarpString.h"
#include <ginja/ScreenQuadDraw.h>
#include "pso/ui/window/TWindowSubStatusDisp.h"
#include <ginja/TextureState.h>
#include "types.h"
#include "pso/system/task/TMainTask.h"
#include "pso/system/NinjaTypes.h"
#include "pso/ui/charcreate/TObjCMAssignMenu.h"
#include "pso/network/TLobby.h"
#include "pso/render/GinjaTexture.h"
#include "pso/player/PrsTextureLoad.h"
#include "pso/ui/Language.h"
#include "ArrayCount.h"
#include "pso/system/TextGroup.h"

// The player texture list loaded for the title: the Japanese build's, and the English one the other
// languages share (the loader below picks one by current_language).
static NJS_TEXNAME player_tex_eng_texture_names[1] = {
    // inferred: from the file name
    { "f256_player_tex_eng", 0, 0 },
};

static NJS_TEXLIST player_tex_eng_texture_list = { player_tex_eng_texture_names, 1 }; // inferred

static NJS_TEXNAME player_tex_texture_names[1] = {
    // inferred: from the file name
    { "f256_player_tex", 0, 0 },
};

static NJS_TEXLIST player_tex_texture_list = { player_tex_texture_names, 1 }; // inferred

const char *TAdTitleTexGC::name = "TAdTitleTexGC";

NJS_TEXLIST *player_tex_texture_list_ptr;

void load_player_tex_texture() {
    if (player_tex_texture_list_ptr != NULL) {
        return;
    }
    update_menu_cursor();
    NJS_TEXLIST *lists[LANGUAGE_COUNT] = {
        &player_tex_texture_list,     &player_tex_eng_texture_list, &player_tex_eng_texture_list,
        &player_tex_eng_texture_list, &player_tex_eng_texture_list,
    };
    const char *files[LANGUAGE_COUNT] = {
        "f256_player_tex", "f256_player_tex_eng", "f256_player_tex_eng", "f256_player_tex_eng", "f256_player_tex_eng",
    };
    NJS_TEXLIST *list = lists[current_language];
    player_tex_texture_list_ptr = list;
    load_streamed_prs_texture(files[current_language], list);
}

void free_player_tex_texture() {
    if (player_tex_texture_list_ptr != NULL) {
        release_texture_list(player_tex_texture_list_ptr);
        player_tex_texture_list_ptr = NULL;
    }
}

TAdTitleTexGC::TAdTitleTexGC(TObject *parent) : TObject(parent) {
    m_name = TAdTitleTexGC::name;
    alpha = 51;
    frames = -1;
    rects[0].u1 = 0.8203125f;
    rects[0].v1 = 0.3828125f;
    rects[0].u0 = 0.7421875f;
    rects[0].v0 = 0.3046875f;
    rects[1].u0 = 0.828125f;
    rects[1].v0 = 0.3046875f;
    rects[1].u1 = 0.90625f;
    rects[1].v1 = 0.3828125f;
    rest_pos[0].x = 205.0f;
    rest_pos[0].y = 421.0f;
    rest_pos[1].x = 348.0f;
    rest_pos[1].y = 421.0f;
    rest_pos[2].x = 432.0f;
    rest_pos[2].y = 421.0f;
}

TAdTitleTexGC::~TAdTitleTexGC() {}

void TAdTitleTexGC::run_task() {
    u32 faded;

    if (frames < 20) {
        frames = frames + 1;
    }
    if (alpha < 0xFFU) {
        alpha = alpha + 0xC;
    }
    faded = alpha;
    alpha = (faded <= 0xFFU) ? faded : 0xFFU;
    update_title_tex_positions();
}

void TAdTitleTexGC::update_title_tex_positions() {
    NJS_POINT2 sp[3];
    s32 i;
    for (i = 0; i < ARRAY_COUNT(sp); i++) {
        s32 t = 20 - frames;
        sp[i].x = ((640.0f - rest_pos[i].x) * (f32)(t * t)) / 400.0f;
        sp[i].y = 0.0f;
        rects[i].x0 = rest_pos[i].x + sp[i].x;
        rects[i].y0 = rest_pos[i].y + sp[i].y;
        rects[i].x1 = 20.0f + rects[i].x0;
        rects[i].y1 = 20.0f + rects[i].y0;
    }
}

void TAdTitleTexGC::render() {
    if (TMainTask::get_render_pass() != 1) {
        render_status_pair((alpha << 24) | 0xFF0000 | 0xFFFF);
        draw_status_texts((alpha << 24) | 0xFF0000 | 0xFFFF,
                          (u8 *)(get_localized_text_entry(TEXT_GROUP_CANCEL_CONFIRM, TEXT_CANCEL_CONFIRM_CANCEL)),
                          (u8 *)(get_localized_text_entry(TEXT_GROUP_CANCEL_CONFIRM, TEXT_CANCEL_CONFIRM_CONFIRM)));
    }
}

void TAdTitleTexGC::render_status_pair(s32 color) {
    begin_screen_draw(1);
    set_texture_list(player_tex_texture_list_ptr);
    set_draw_texture_and_color(0, color);
    draw_textured_quad_at_depth(&rects[0].x0, 0.1f);
    end_screen_draw();
    begin_screen_draw(1);
    set_texture_list(player_tex_texture_list_ptr);
    set_draw_texture_and_color(0, color);
    draw_textured_quad_at_depth(&rects[1].x0, 0.1f);
    end_screen_draw();
}

#pragma push
#pragma opt_common_subs off

void TAdTitleTexGC::draw_status_texts(s32 color, u8 *text, u8 *label) {
    draw_menu_text(22.0f + rects[0].x0, 1.0f + rects[0].y0, (const char *)text, color);
    draw_menu_text(22.0f + rects[1].x0, 1.0f + rects[1].y0, (const char *)label, color);
}

#pragma pop
