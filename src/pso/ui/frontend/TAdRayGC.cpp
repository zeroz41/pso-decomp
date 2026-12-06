#include "pso/render/GinjaTexture.h"
#include "pso/ui/frontend/TAdRayGC.h"

#include "types.h"
#include "pso/system/task/TMainTask.h"
#include "pso/ui/window/TWindowSubStatusDisp.h"
#include <ginja/TextureState.h>
#include <ginja/ModelDrawContext.h>
#include "pso/player/PrsTextureLoad.h"
#include "pso/system/task/TObject.h"
#include <ginja/ScreenQuadDraw.h>
#include "ArrayCount.h"

extern f32 TAdRayGC_ray_quad_table[4][8];
NJS_TEXLIST *TAdRayGC::ray_texture_list;

NJS_TEXNAME ray_texnames[40] = {
    { "f128_ray_left01", 0, 0 },  { "f128_ray_left02", 0, 0 },  { "f128_ray_left03", 0, 0 },
    { "f128_ray_left04", 0, 0 },  { "f128_ray_left05", 0, 0 },  { "f128_ray_left06", 0, 0 },
    { "f128_ray_left07", 0, 0 },  { "f128_ray_left08", 0, 0 },  { "f128_ray_left09", 0, 0 },
    { "f128_ray_left10", 0, 0 },  { "f128_ray_left11", 0, 0 },  { "f128_ray_left12", 0, 0 },
    { "f128_ray_left13", 0, 0 },  { "f128_ray_left14", 0, 0 },  { "f128_ray_left15", 0, 0 },
    { "f128_ray_left16", 0, 0 },  { "f128_ray_left17", 0, 0 },  { "f128_ray_left18", 0, 0 },
    { "f128_ray_left19", 0, 0 },  { "f128_ray_left20", 0, 0 },  { "f128_ray_right01", 0, 0 },
    { "f128_ray_right02", 0, 0 }, { "f128_ray_right03", 0, 0 }, { "f128_ray_right04", 0, 0 },
    { "f128_ray_right05", 0, 0 }, { "f128_ray_right06", 0, 0 }, { "f128_ray_right07", 0, 0 },
    { "f128_ray_right08", 0, 0 }, { "f128_ray_right09", 0, 0 }, { "f128_ray_right10", 0, 0 },
    { "f128_ray_right11", 0, 0 }, { "f128_ray_right12", 0, 0 }, { "f128_ray_right13", 0, 0 },
    { "f128_ray_right14", 0, 0 }, { "f128_ray_right15", 0, 0 }, { "f128_ray_right16", 0, 0 },
    { "f128_ray_right17", 0, 0 }, { "f128_ray_right18", 0, 0 }, { "f128_ray_right19", 0, 0 },
    { "f128_ray_right20", 0, 0 },
};
__declspec(section ".data") NJS_TEXLIST ray_texture_list = { ray_texnames, 40 };

f32 TAdRayGC_ray_quad_table[4][8] = {
    { 0.0f, 0.0f, 319.0f, 239.0f, 0.0f, 0.0f, 1.0f, 1.0f },
    { 0.0f, 479.0f, 319.0f, 240.0f, 0.0f, 0.0f, 1.0f, 1.0f },
    { 320.0f, 0.0f, 639.0f, 239.0f, 0.0f, 0.0f, 1.0f, 1.0f },
    { 320.0f, 479.0f, 639.0f, 240.0f, 0.0f, 0.0f, 1.0f, 1.0f },
};

const char *TAdRayGC::name = "TAdRayGC";

void register_texture_f128_ray(void) {
    TAdRayGC::ray_texture_list = &ray_texture_list;
    load_streamed_prs_texture("f128_ray", &ray_texture_list);
}

void TAdRayGC::destroy_instance() {
    if (TAdRayGC::ray_texture_list != NULL) {
        release_texture_list(TAdRayGC::ray_texture_list);
        TAdRayGC::ray_texture_list = NULL;
    }
}

TAdRayGC::TAdRayGC(TObject *parent) : TObject(parent) {
    m_name = TAdRayGC::name;
    state = RAY_STATE_LEFT;
    frames = -1;
}

TAdRayGC::~TAdRayGC() {}

void TAdRayGC::run_task() {
    frames = frames + 1;
    switch (state) {
    case RAY_STATE_LEFT:
        if (frames > 12) {
            state = RAY_STATE_BOTH;
        }
        break;
    case RAY_STATE_BOTH:
        if (frames > 18) {
            state = RAY_STATE_RIGHT;
            return;
        }
        break;
    case RAY_STATE_RIGHT:
        if (frames > 31) {
            frames = 32;
            queue_destruction();
        }
        break;
    }
}

void TAdRayGC::render() {
    if (TMainTask::get_render_pass() != 1) {
        set_color_blending_mode(0, 8);
        set_color_blending_mode(1, 10);
        switch (state) {
        case RAY_STATE_LEFT:
            draw_ray_quads(frames, -1, RAY_SIDE_LEFT);
            break;
        case RAY_STATE_BOTH:
            draw_ray_quads(frames, -1, RAY_SIDE_LEFT);
            draw_ray_quads(frames - 13, -1, RAY_SIDE_RIGHT);
            break;
        case RAY_STATE_RIGHT:
            draw_ray_quads(frames - 13, -1, RAY_SIDE_RIGHT);
            break;
        }
        set_color_blending_mode(0, 8);
        set_color_blending_mode(1, 6);
    }
}

void TAdRayGC::draw_ray_quads(s32 frame, s32 color, TAdRayGC_side side) {
    u32 texture;
    u32 i;
    switch (side) {
    case RAY_SIDE_LEFT:
        texture = frame;
        for (i = 0; i < 2; i++) {
            begin_screen_draw(1);
            set_texture_list(TAdRayGC::ray_texture_list);
            set_draw_texture_and_color(texture, color);
            draw_textured_quad_at_depth(TAdRayGC_ray_quad_table[i], 0.007142857f);
            end_screen_draw();
        }
        break;
    case RAY_SIDE_RIGHT:
        texture = frame + 20;
        for (i = 2; i < ARRAY_COUNT(TAdRayGC_ray_quad_table); i++) {
            begin_screen_draw(1);
            set_texture_list(TAdRayGC::ray_texture_list);
            set_draw_texture_and_color(texture, color);
            draw_textured_quad_at_depth(TAdRayGC_ray_quad_table[i], 0.007142857f);
            end_screen_draw();
        }
        break;
    }
}
