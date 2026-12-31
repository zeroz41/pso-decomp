#include "pso/ui/window/WindowDrawContext.h"
#include "pso/render/ColorLineList.h"
#include "types.h"
#include "pso/render/Draw2D.h"
#include "pso/system/task/TObject.h"
#include "pso/ui/window/TWindowCtrlMain.h"
#include "pso/ui/window/TWindowCtrlClipOut.h"
#include "pso/ui/window/TWindowCtrlSub.h"
#include "pso/ui/window/TWindowCtrlScreen.h"
#include "pso/ui/window/TWindowBase.h"
#include "pso/effect/particle/TParticleCtrl.h"
#include "pso/camera/TCameraCtrl.h"
#include "pso/ui/window/ChatBalloonOverlap.h"
#include <ginja/ScreenQuadDraw.h>
#include <ginja/TextureState.h>
#include "pso/render/render_util.h"

#include "pso/object/base/TObjAction.h"
#include "pso/system/task/TMainTask.h"
#include "ArrayCount.h"
#include "pso/system/scene/OfflineGameScene.h"
const char *TWindowCtrlMain::class_name = "TWindowCtrlMain";
const char *TWindowCtrlScreen::class_name = "TWindowCtrlScreen";
const char *TWindowCtrlSub::class_name = "TWindowCtrlSub";
const char *TWindowCtrlClipOut::class_name = "TWindowCtrlClipOut";
s32 TWindowCtrlMain::display_flags;
TObject *TWindowCtrlMain::instance;
TObject *TWindowCtrlMain::window_task_root;
TWindowCtrlScreen *TWindowCtrlMain::screen_controller;
TWindowCtrlSub *TWindowCtrlMain::sub_controller;
TWindowCtrlClipOut *window_clip_out_instance;
f32 window_depth_order_cursor;
void draw_viewport_fill(s32 viewport_index);
WindowControlState TWindowCtrlMain::viewport_states[6];

void TWindowCtrlMain::reset_windows(void) {
    reset_all(0);
}

void TWindowCtrlMain::reset_all(s32) {
    s32 i;
    load_hud_palette_textures();
    clear_shared_window_draw_context();
    WindowDrawContext::get_or_create_instance();
    display_flags = 0;
    window_task_root = NULL;
    screen_controller = NULL;
    sub_controller = NULL;
    window_clip_out_instance = NULL;
    instance = NULL;
    window_depth_order_cursor = -1.5999999f;
    for (i = 0; i < ARRAY_COUNT(viewport_states); i++) {
        viewport_states[i].init();
    }
}

void TWindowCtrlMain::free_all_windows() {
    TObject *root = window_task_root;
    s32 i;
    window_task_root = NULL;
    if (window_clip_out_instance != NULL) {
        delete window_clip_out_instance;
        window_clip_out_instance = NULL;
    }
    if (sub_controller != NULL) {
        delete sub_controller;
        sub_controller = NULL;
    }
    if (screen_controller != NULL) {
        delete screen_controller;
        screen_controller = NULL;
    }
    for (i = ARRAY_COUNT(viewport_states) - 1; i >= 0; i--) {
        release_ptr(&TWindowCtrlMain::viewport_states[i].window_root);
    }
    if (instance != NULL) {
        delete instance;
        instance = NULL;
    }
    if (root != NULL) {
        delete root;
    }
    free_shared_draw_context();
    free_window();
}

TWindowCtrlMain::TWindowCtrlMain() : TObject(tl_fadeafter) {
    WindowControlState *e;
    s32 i;
    m_name = class_name;
    if (window_task_root == NULL) {
        window_task_root = new TObject(NULL);
    }
    if (instance == NULL) {
        instance = new TObject(window_task_root);
    }
    for (i = 0; i < ARRAY_COUNT(viewport_states); i++) {
        e = &TWindowCtrlMain::viewport_states[i];
        e->init();
        e->window_root = new TObject(window_task_root);
    }
    if (screen_controller == NULL) {
        screen_controller = new TWindowCtrlScreen(tl_window);
    }
    if (sub_controller == NULL) {
        sub_controller = new TWindowCtrlSub(tl_01);
    }
    if (window_clip_out_instance == NULL) {
        window_clip_out_instance = new TWindowCtrlClipOut(tl_clipout);
    }
}

TWindowCtrlMain::~TWindowCtrlMain() {
    TObject *root = window_task_root;
    s32 i;
    window_task_root = NULL;
    if (window_clip_out_instance != NULL) {
        delete window_clip_out_instance;
        window_clip_out_instance = NULL;
    }
    if (sub_controller != NULL) {
        delete sub_controller;
        sub_controller = NULL;
    }
    if (screen_controller != NULL) {
        delete screen_controller;
        screen_controller = NULL;
    }
    for (i = ARRAY_COUNT(viewport_states) - 1; i >= 0; i--) {
        release_ptr(&TWindowCtrlMain::viewport_states[i].window_root);
    }
    if (instance != NULL) {
        delete instance;
        instance = NULL;
    }
    if (root != NULL) {
        delete root;
    }
}

void TWindowCtrlMain::run_task() {
    update_com_card();
}

void TWindowCtrlMain::render() {
    set_default_alpha_blend();
    begin_effect_render();
    TCameraCtrl::restore_full_screen_view();
    get_main_window_root()->render_nodes();
    TCameraCtrl::restore_saved_view();
    end_effect_render();
}

void draw_viewport_fill(s32 viewport_index) {
    NJS_POINT2 verts[4];
    NJS_POINT2COL poly;
    NJS_COLOR colors[4];
    u32 color;

    color = get_window_control_state(viewport_index)->fill_color;
    if (color == 0) {
        return;
    }
    poly.p = verts;
    poly.col = colors;
    poly.tex = NULL;
    poly.num = 4;
    poly.p[0].x = 0.0f;
    poly.p[0].y = 0.0f;
    poly.col[0].color = color;
    poly.p[1].x = 640.0f;
    poly.p[1].y = 0.0f;
    poly.col[1].color = color;
    poly.p[2].x = 640.0f;
    poly.p[2].y = 480.0f;
    poly.col[2].color = color;
    poly.p[3].x = 0.0f;
    poly.p[3].y = 480.0f;
    poly.col[3].color = color;
    draw_polygon_2d(&poly, 4, 0x16, -10.0f);
}

void draw_menu_backdrop_gradients(s32 viewport_index) {
    NJS_POINT2 verts[4];
    TexturedQuad q;
    NJS_POINT2COL poly;
    NJS_COLOR colors[4];
    NJS_POINT2COL line;
    NJS_POINT2 lverts[2];
    NJS_COLOR lcolors[2];
    WindowControlState *s;
    f32 alpha;
    s32 a;
    f32 y;
    u32 c;

    s = get_window_control_state(viewport_index);
    alpha = s->backdrop_alpha;
    if (alpha <= 0.0f) {
        return;
    }
    poly.p = verts;
    poly.col = colors;
    poly.tex = NULL;
    poly.num = 4;
    colors[0].color = 0xFF000000;
    colors[1].color = 0xFF000000;
    colors[2].color = 0xFF000000;
    colors[3].color = 0xFF000000;
    verts[0].x = 0.0f;
    verts[0].y = 0.0f;
    verts[1].x = 0.5f * s->left;
    verts[1].y = 0.0f;
    verts[2].x = 0.5f * s->left;
    verts[2].y = 480.0f;
    verts[3].x = 0.0f;
    verts[3].y = 480.0f;
    draw_strip_swap_color(&poly, 4, 0x16, -10.0f);

    verts[0].x = 0.5f * s->left;
    verts[0].y = __fnmsubs(0.5f, 480.0f - s->bottom, 480.0f);
    verts[1].x = 640.0f;
    verts[1].y = __fnmsubs(0.5f, 480.0f - s->bottom, 480.0f);
    verts[2].x = 640.0f;
    verts[2].y = 480.0f;
    verts[3].x = 0.5f * s->left;
    verts[3].y = 480.0f;
    draw_strip_swap_color(&poly, 4, 0x16, -10.0f);

    colors[2].color = 0;
    colors[3].color = 0;
    verts[0].x = 0.5f * s->left;
    verts[0].y = 0.0f;
    verts[1].x = 0.5f * s->left;
    verts[1].y = __fnmsubs(0.5f, 480.0f - s->bottom, 480.0f);
    verts[2].x = s->left;
    verts[2].y = __fnmsubs(0.5f, 480.0f - s->bottom, 480.0f);
    verts[3].x = s->left;
    verts[3].y = 0.0f;
    draw_strip_swap_color(&poly, 4, 0x16, -10.0f);

    verts[0].x = 0.5f * s->left;
    verts[0].y = __fnmsubs(0.5f, 480.0f - s->bottom, 480.0f);
    verts[1].x = 640.0f;
    verts[1].y = __fnmsubs(0.5f, 480.0f - s->bottom, 480.0f);
    verts[2].x = 640.0f;
    verts[2].y = s->bottom;
    verts[3].x = 0.5f * s->left;
    verts[3].y = s->bottom;
    draw_strip_swap_color(&poly, 4, 0x16, -10.0f);

    begin_screen_draw(1);
    set_texture_list(hud_texlist);
    a = (s32)(255.0f * alpha) << 24;
    set_draw_texture_and_color(11, a | 0xFFFFFF);

    for (y = s->bottom; y > 0.0f; y -= 16.0f) {
        q.x0 = 0.0f;
        q.y0 = y - 16.0f;
        q.x1 = s->left;
        q.y1 = y;
        q.u0 = 0.07421875f;
        q.v0 = 0.93359375f;
        q.u1 = 0.13671875f;
        q.v1 = 0.99609375f;
        draw_textured_quad_at_depth(&q.x0, 0.1f);
    }
    for (y = s->bottom; y < 480.0f; y += 16.0f) {
        q.x0 = 0.0f;
        q.y0 = y;
        q.x1 = 640.0f;
        q.y1 = 16.0f + y;
        q.u0 = 0.07421875f;
        q.v0 = 0.93359375f;
        q.u1 = 0.13671875f;
        q.v1 = 0.99609375f;
        draw_textured_quad_at_depth(&q.x0, 0.1f);
    }
    q.x0 = s->left;
    q.y0 = s->bottom - 16.0f;
    q.x1 = 16.0f + s->left;
    q.y1 = s->bottom;
    q.u0 = 0.00390625f;
    q.v0 = 0.93359375f;
    q.u1 = 0.06640625f;
    q.v1 = 0.99609375f;
    draw_textured_quad_at_depth(&q.x0, 0.1f);
    end_screen_draw();

    line.p = lverts;
    line.col = lcolors;
    line.tex = NULL;
    line.num = 2;
    lcolors[1].color = lcolors[0].color = a | 0xEDFF;
    lverts[0].x = s->left;
    lverts[0].y = s->top;
    lverts[1].x = s->left;
    lverts[1].y = s->bottom - 16.0f;
    draw_color_lines(&line, 2, 4, -10.0f);
    lverts[0].x = 16.0f + s->left;
    lverts[0].y = s->bottom;
    lverts[1].x = s->right;
    lverts[1].y = s->bottom;
    draw_color_lines(&line, 2, 4, -10.0f);
}

s32 has_window_task_root(void) {
    return TWindowCtrlMain::window_task_root != NULL ? 1 : 0;
}

s32 is_window_display_enabled(void) {
    if (TWindowCtrlMain::display_flags & 1)
        return 0;
    return 1;
}

TObject *get_clip_out_window_root(void) {
    return TWindowCtrlMain::viewport_states[4].window_root;
}

TObject *get_main_window_root(void) {
    return TWindowCtrlMain::viewport_states[5].window_root;
}

TObject *get_viewport_window_root(s32 viewport_index) {
    if (is_split_screen()) {
        return TWindowCtrlMain::viewport_states[viewport_index].window_root;
    }
    return TWindowCtrlMain::viewport_states[0].window_root;
}

TObject *get_client_window_root(s32 client) {
    return get_viewport_window_root(client);
}

void TWindowCtrlMain::set_fill_color(s32 viewport_index, s32 color) {
    get_window_control_state(viewport_index)->fill_color = color;
}

s32 get_viewport_fill_color(s32 viewport_index) {
    return get_window_control_state(viewport_index)->fill_color;
}

void TWindowCtrlMain::update_fade_alphas() {
    s32 i;
    for (i = 0; i < 4; i++) {
        WindowControlState *e = &TWindowCtrlMain::viewport_states[i];
        f32 *q;
        if (e->left >= 0.1f) {
            e->backdrop_alpha += 0.09f;
        } else {
            e->backdrop_alpha -= 0.09f;
        }
        q = &e->backdrop_alpha;
        if (*q > 1.0f) {
            *q = 1.0f;
        }
        if (*q < 0.0f) {
            *q = 0.0f;
        }
    }
}

WindowControlState *get_window_control_state(s32 viewport_index) {
    if (is_split_screen()) {
        return &TWindowCtrlMain::viewport_states[viewport_index];
    }
    return TWindowCtrlMain::viewport_states;
}

void TWindowCtrlMain::set_left(f32 value, s32 viewport_index) {
    get_window_control_state(viewport_index)->left = value;
}

void TWindowCtrlMain::set_bottom(f32 value, s32 viewport_index) {
    get_window_control_state(viewport_index)->bottom = value;
}

f32 TWindowCtrlMain::get_left(s32 viewport_index) {
    return get_window_control_state(viewport_index)->left;
}

f32 TWindowCtrlMain::get_top(s32 viewport_index) {
    return get_window_control_state(viewport_index)->top;
}

f32 TWindowCtrlMain::get_right(s32 viewport_index) {
    return get_window_control_state(viewport_index)->right;
}

f32 TWindowCtrlMain::get_bottom(s32 viewport_index) {
    return get_window_control_state(viewport_index)->bottom;
}

void TWindowCtrlMain::enable_display() {
    display_flags &= ~1;
}

void TWindowCtrlMain::disable_display() {
    display_flags |= 1;
}

f32 TWindowCtrlMain::get_scale(s32 viewport) {
    return window_depth_order_cursor;
}

TWindowCtrlScreen::TWindowCtrlScreen(TObject *parent) : TObject(parent) {
    m_name = class_name;
}

TWindowCtrlScreen::~TWindowCtrlScreen() {
    TWindowCtrlMain::screen_controller = NULL;
}

void TWindowCtrlScreen::render() {
    u16 viewport_index;
    if (is_window_display_enabled()) {
        viewport_index = (s32)TCameraCtrl::get_nth_view_player_id(TCameraCtrl::get_camera_no());
        set_default_alpha_blend();
        begin_effect_render();
        TWindowCtrlMain::instance->render_nodes();
        draw_viewport_fill(viewport_index);
        TCameraCtrl::restore_full_screen_view();
        draw_menu_backdrop_gradients(viewport_index);
        get_viewport_window_root(viewport_index)->render_nodes();
        TCameraCtrl::restore_saved_view();
        end_effect_render();
    }
}

TWindowCtrlSub::TWindowCtrlSub(TObject *parent) : TObject(parent) {
    m_name = class_name;
}

TWindowCtrlSub::~TWindowCtrlSub() {
    TWindowCtrlMain::sub_controller = NULL;
}

void TWindowCtrlSub::run_task() {
    resolve_chat_balloon_overlaps();
    TWindowCtrlMain::update_fade_alphas();
    TWindowCtrlMain::window_task_root->run_tasks();
}

TWindowCtrlClipOut::TWindowCtrlClipOut(TObject *parent) : TObject(parent) {
    m_name = class_name;
}

TWindowCtrlClipOut::~TWindowCtrlClipOut() {
    window_clip_out_instance = NULL;
}

void TWindowCtrlClipOut::render() {
    if (is_window_display_enabled()) {
        set_default_alpha_blend();
        begin_effect_render();
        TCameraCtrl::restore_full_screen_view();
        get_clip_out_window_root()->render_nodes();
        TCameraCtrl::restore_saved_view();
        end_effect_render();
    }
}

void WindowControlState::init() {
    window_root = NULL;
    fill_color = 0;
    backdrop_alpha = 0.0f;
    left = 0.0f;
    top = 0.0f;
    right = 640.0f;
    bottom = 480.0f;
}

void TWindowCtrlMain::release_ptr(TObject **ptr) {
    TObject *obj = *ptr;
    if (obj) {
        delete obj;
        *ptr = NULL;
    }
}
