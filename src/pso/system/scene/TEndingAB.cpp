#include "types.h"
#include "pso/system/scene/TEndingAB.h"
#include "pso/system/scene/EndingWallTextures.h"
#include "pso/ui/frontend/TAdEndText.h"
#include "pso/system/scene/TAdEndPlayer.h"
#include "pso/ui/keyboard/SystemBootInit.h"
#include "pso/system/scene/TScene.h"
#include "pso/ui/window/TWindowSubStatusDisp.h"
#include <ginja/ScreenQuadDraw.h>
#include "pso/player/PrsTextureLoad.h"
#include "pso/render/render_util.h"
#include <ginja/TextureState.h>
#include "pso/render/GinjaTexture.h"
#include "pso/ui/TLevelSelect.h"
#include "pso/system/Difficulty.h"
#include "pso/system/scene/TEnding.h"

extern "C" {
void render_ending_ab_stub(TEndingAB *);
}

LAYOUT_ASSERT(EndingWallTextureSetSize, sizeof(EndingWallTextureSet) == 0xB0);

// Ginja's legacy entry type exposes mutable name pointers. These names are
// read-only archive lookup keys; only the texture handles are updated.
EndingWallTextureSet ending_wall_texture_sets[4] = {
    { {
          { const_cast<char *>("ed_512kabe_A"), 0, NULL },
          { const_cast<char *>("ed_512kabe_B"), 0, NULL },
          { const_cast<char *>("ed_256pict00a"), 0, NULL },
          { const_cast<char *>("ed_256pict01"), 0, NULL },
          { const_cast<char *>("ed_256pict02a"), 0, NULL },
          { const_cast<char *>("ed_256pict03a"), 0, NULL },
          { const_cast<char *>("ed_256pict04"), 0, NULL },
          { const_cast<char *>("ed_256pict05a"), 0, NULL },
          { const_cast<char *>("ed_256pict06a"), 0, NULL },
          { const_cast<char *>("ed_256pict07a"), 0, NULL },
          { const_cast<char *>("ed_256pict08"), 0, NULL },
          { const_cast<char *>("ed_256pict09"), 0, NULL },
          { const_cast<char *>("ed_256pict10a"), 0, NULL },
          { const_cast<char *>("ed_256pict11a"), 0, NULL },
      },
      { ending_wall_texture_sets[0].names, 14 } },
    { {
          { const_cast<char *>("ed_512kabe_A"), 0, NULL },
          { const_cast<char *>("ed_512kabe_B"), 0, NULL },
          { const_cast<char *>("ed_256pict00b"), 0, NULL },
          { const_cast<char *>("ed_256pict01"), 0, NULL },
          { const_cast<char *>("ed_256pict02b"), 0, NULL },
          { const_cast<char *>("ed_256pict03b"), 0, NULL },
          { const_cast<char *>("ed_256pict04"), 0, NULL },
          { const_cast<char *>("ed_256pict05b"), 0, NULL },
          { const_cast<char *>("ed_256pict06b"), 0, NULL },
          { const_cast<char *>("ed_256pict07b"), 0, NULL },
          { const_cast<char *>("ed_256pict08"), 0, NULL },
          { const_cast<char *>("ed_256pict09"), 0, NULL },
          { const_cast<char *>("ed_256pict10b"), 0, NULL },
          { const_cast<char *>("ed_256pict11b"), 0, NULL },
      },
      { ending_wall_texture_sets[1].names, 14 } },
    { {
          { const_cast<char *>("ed_512kabe_A"), 0, NULL },
          { const_cast<char *>("ed_512kabe_B"), 0, NULL },
          { const_cast<char *>("edu_256pict00"), 0, NULL },
          { const_cast<char *>("edu_256pict01"), 0, NULL },
          { const_cast<char *>("edu_256pict02"), 0, NULL },
          { const_cast<char *>("edu_256pict03"), 0, NULL },
          { const_cast<char *>("edu_256pict04"), 0, NULL },
          { const_cast<char *>("edu_256pict05"), 0, NULL },
          { const_cast<char *>("edu_256pict06"), 0, NULL },
          { const_cast<char *>("edu_256pict07"), 0, NULL },
          { const_cast<char *>("edu_256pict08"), 0, NULL },
          { const_cast<char *>("edu_256pict09"), 0, NULL },
          { const_cast<char *>("edu_256pict10"), 0, NULL },
          { const_cast<char *>("edu_256pict11"), 0, NULL },
      },
      { ending_wall_texture_sets[2].names, 14 } },
    { {
          { const_cast<char *>("ed_512kabe_A"), 0, NULL },
          { const_cast<char *>("ed_512kabe_B"), 0, NULL },
          { const_cast<char *>("edura_256pict00"), 0, NULL },
          { const_cast<char *>("edura_256pict01"), 0, NULL },
          { const_cast<char *>("edura_256pict02"), 0, NULL },
          { const_cast<char *>("edura_256pict03"), 0, NULL },
          { const_cast<char *>("edura_256pict04"), 0, NULL },
          { const_cast<char *>("edura_256pict05"), 0, NULL },
          { const_cast<char *>("edura_256pict06"), 0, NULL },
          { const_cast<char *>("edura_256pict07"), 0, NULL },
          { const_cast<char *>("edura_256pict08"), 0, NULL },
          { const_cast<char *>("edura_256pict09"), 0, NULL },
          { const_cast<char *>("edura_256pict10"), 0, NULL },
          { const_cast<char *>("edura_256pict11"), 0, NULL },
      },
      { ending_wall_texture_sets[3].names, 14 } },
};

ending_picture_state TEndingAB::fade_sequence_state;
NJS_TEXLIST *ending_ab_wall_texture_list;

const char *ending_ab_class_name = "TEndingAB";

void TEndingAB::bind_ending_wall_textures() {
    EndingWallTextureSet *base = ending_wall_texture_sets;
    NJS_TEXLIST *t;
    if (is_secret_ending_active()) {
        t = &base[3].list;
        ending_ab_wall_texture_list = t;
        bind_gvm_texture_list("ed_512kabe_AB_Secret", t);
    } else {
        switch (game_difficulty_selection) {
        case DIFFICULTY_NORMAL:
        case DIFFICULTY_HARD:
            t = &base[0].list;
            ending_ab_wall_texture_list = t;
            bind_gvm_texture_list("ed_512kabe_AB_NH", t);
            break;
        case DIFFICULTY_VERY_HARD:
            t = &base[1].list;
            ending_ab_wall_texture_list = t;
            bind_gvm_texture_list("ed_512kabe_AB_SH", t);
            break;
        case DIFFICULTY_ULTIMATE:
            t = &base[2].list;
            ending_ab_wall_texture_list = t;
            bind_gvm_texture_list("ed_512kabe_AB_UL", t);
            break;
        }
    }
}

void TEndingAB::destroy_instance() {
    if (ending_ab_wall_texture_list != NULL) {
        release_texture_list(ending_ab_wall_texture_list);
        ending_ab_wall_texture_list = NULL;
    }
}

TEndingAB::TEndingAB(TObject *parent) : TObject(parent) {
    m_name = ending_ab_class_name;
    elapsed_ticks = -1;
    fade_sequence_state = ENDING_PICTURE_STATE_OFF;
    pad_20 = 255;
    wall_index = 0;
    picture_index = 0;
    init_float_table();
    switch (get_video_standard()) {
    case VIDEO_STANDARD_NTSC:
        timing_rate = 30;
        break;
    case VIDEO_STANDARD_PAL:
        timing_rate = 25;
        break;
    }
}

TEndingAB::~TEndingAB() {}

void TEndingAB::run_task() {
    advance_fade_sequence();
}

void TEndingAB::render() {
    if (fade_sequence_state != ENDING_PICTURE_STATE_OFF) {
        set_fish_global_param();
        draw_overlay();
        render_ending_ab_stub(this);
    }
}

void TEndingAB::init_float_table() {
    quads[0].x0 = 228.0f;
    quads[0].y0 = 0.0f;
    quads[0].x1 = 640.0f;
    quads[0].y1 = 480.0f;
    quads[0].u0 = 0.1953125f;
    quads[0].v0 = 0.0f;
    quads[0].u1 = 1.0f;
    quads[0].v1 = 0.9375f;
    quads[1].x0 = 0.0f;
    quads[1].y0 = 0.0f;
    quads[1].x1 = 100.0f;
    quads[1].y1 = 480.0f;
    quads[1].u0 = 0.0f;
    quads[1].v0 = 0.0f;
    quads[1].u1 = 0.1953125f;
    quads[1].v1 = 0.9375f;
    quads[2].x0 = 228.0f;
    quads[2].y0 = 0.0f;
    quads[2].x1 = 640.0f;
    quads[2].y1 = 480.0f;
    quads[2].u0 = 0.1953125f;
    quads[2].v0 = 0.0f;
    quads[2].u1 = 1.0f;
    quads[2].v1 = 0.9375f;
    quads[3].x0 = 0.0f;
    quads[3].y0 = 0.0f;
    quads[3].x1 = 100.0f;
    quads[3].y1 = 480.0f;
    quads[3].u0 = 0.0f;
    quads[3].v0 = 0.0f;
    quads[3].u1 = 0.1953125f;
    quads[3].v1 = 0.9375f;
    quads[4].x0 = 316.0f;
    quads[4].y0 = 32.0f;
    quads[4].x1 = 616.0f;
    quads[4].y1 = 332.0f;
    quads[4].u0 = 0.0f;
    quads[4].v0 = 0.0f;
    quads[4].u1 = 1.0f;
    quads[4].v1 = 1.0f;
    quads[5].x0 = 316.0f;
    quads[5].y0 = 148.0f;
    quads[5].x1 = 616.0f;
    quads[5].y1 = 448.0f;
    quads[5].u0 = 0.0f;
    quads[5].v0 = 0.0f;
    quads[5].u1 = 1.0f;
    quads[5].v1 = 1.0f;
}

extern "C" void render_ending_ab_stub(TEndingAB *) {}

void TEndingAB::set_fish_global_param() {
    switch (game_difficulty_selection) {
    case DIFFICULTY_NORMAL:
    case DIFFICULTY_HARD:
        set_texture_list(ending_ab_wall_texture_list);
        break;
    case DIFFICULTY_VERY_HARD:
        set_texture_list(ending_ab_wall_texture_list);
        break;
    case DIFFICULTY_ULTIMATE:
        set_texture_list(ending_ab_wall_texture_list);
        break;
    }
}

void TEndingAB::draw_overlay() {
    switch (fade_sequence_state) {
    case ENDING_PICTURE_STATE_WAIT_FIRST:
    case ENDING_PICTURE_STATE_WAIT_SECOND:
        break;
    case ENDING_PICTURE_STATE_SHOW_FIRST:
        begin_screen_draw(1);
        set_draw_texture_and_color(wall_index * 2 + 2, -1);
        end_screen_draw();
        set_depth_buffer_settings_2();
        begin_screen_draw(1);
        set_draw_texture_and_color(0, -1);
        draw_textured_quad_at_depth((f32 *)&quads[0], 0.9f);
        draw_textured_quad_at_depth((f32 *)&quads[1], 0.9f);
        end_screen_draw();
        restore_saved_depth_alpha_state();
        break;
    case ENDING_PICTURE_STATE_SHOW_SECOND:
    case ENDING_PICTURE_STATE_LAST:
        begin_screen_draw(1);
        set_draw_texture_and_color(wall_index * 2 + 3, -1);
        end_screen_draw();
        set_depth_buffer_settings_2();
        begin_screen_draw(1);
        set_draw_texture_and_color(1, -1);
        draw_textured_quad_at_depth((f32 *)&quads[2], 0.9f);
        draw_textured_quad_at_depth((f32 *)&quads[3], 0.9f);
        end_screen_draw();
        restore_saved_depth_alpha_state();
        break;
    }
}

void TEndingAB::advance_fade_sequence() {
    switch (fade_sequence_state) {
    case ENDING_PICTURE_STATE_WAIT_FIRST: {
        s32 ticks = ++elapsed_ticks;
        s32 rate = timing_rate;
        if (ticks > rate * 3 - rate) {
            fade_sequence_state = ENDING_PICTURE_STATE_SHOW_FIRST;
            TAdEndPlayer::set_picture(picture_index);
            ++picture_index;
            return;
        }
        break;
    }
    case ENDING_PICTURE_STATE_SHOW_FIRST:
        if (++elapsed_ticks > timing_rate * 13) {
            fade_sequence_state = ENDING_PICTURE_STATE_WAIT_SECOND;
            return;
        }
        break;
    case ENDING_PICTURE_STATE_WAIT_SECOND: {
        s32 ticks = ++elapsed_ticks;
        s32 rate = timing_rate;
        if (ticks > rate * 14 - rate) {
            fade_sequence_state = ENDING_PICTURE_STATE_SHOW_SECOND;
            TAdEndPlayer::set_picture(picture_index);
            ++picture_index;
            return;
        }
        break;
    }
    case ENDING_PICTURE_STATE_SHOW_SECOND:
        if (++elapsed_ticks > timing_rate * 24) {
            elapsed_ticks = 0;
            fade_sequence_state = ENDING_PICTURE_STATE_WAIT_FIRST;
            if (++wall_index > 5) {
                wall_index = 5;
                fade_sequence_state = ENDING_PICTURE_STATE_LAST;
                return;
            }
        }
        break;
    case ENDING_PICTURE_STATE_LAST:
        wall_index = 5;
        break;
    }
}
