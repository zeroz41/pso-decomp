#include "types.h"
#include "pso/ui/window/WindowDrawContext.h"
#include "pso/system/memory.h"
#include "pso/ui/window/TWindowKeyBoardSoft.h"
#include "pso/camera/TCameraCtrl.h"
#include "pso/ui/frontend/TAdSinglePlyChrSelectGC.h"
#include "pso/ui/window/TWindowCtrlMain.h"
#include "pso/system/NinjaTypes.h"
#include "pso/object/base/TObjAction.h"
#include "pso/math/Vec2Constants.h"
#include "ArrayCount.h"
#include "fused.h"
#include "pso/system/scene/OfflineGameScene.h"

WindowDrawContext *shared_window_draw_context;
// Window offsets per player viewport for two, three and four split-screen views (view counts 2-4).
// _3p/_4p names from the camera-count switch in get_viewport_offset.
extern const NJS_POINT2 window_viewport_offset_table[2] = {
    { 0.0f, 40.0f },
    { 0.0f, 0.0f },
};
extern const NJS_POINT2 window_viewport_offset_table_3p[3] = {
    { 8.0f, 40.0f },
    { 0.0f, 40.0f },
    { 0.0f, 0.0f },
};
extern const NJS_POINT2 window_viewport_offset_table_4p[4] = {
    { 8.0f, 40.0f },
    { 0.0f, 40.0f },
    { 8.0f, 0.0f },
    { 0.0f, 0.0f },
};

void clear_shared_window_draw_context(void) {
    shared_window_draw_context = NULL;
}

void TWindowCtrlMain::free_shared_draw_context() {
    if (shared_window_draw_context != NULL) {
        delete shared_window_draw_context;
        shared_window_draw_context = NULL;
    }
}

WindowDrawContext::WindowDrawContext() {
    x = 0.0f;
    y = 0.0f;
    w = 0.0f;
    h = 0.0f;
    inner_position.x = 0.0f;
    inner_position.y = 0.0f;
    inner_w = 0.0f;
    inner_h = 0.0f;
    clip_x0 = 0.0f;
    clip_y0 = 0.0f;
    clip_x1 = 0.0f;
    clip_y1 = 0.0f;
    pivot[0] = 0.0f;
    pivot[1] = 0.0f;
    scale.x = 1.0f;
    scale.y = 1.0f;
    open_tick = 0;
    color = 0xFFFFFFFF;
    depth = 0.0f;
}

WindowDrawContext::~WindowDrawContext() {
    if (shared_window_draw_context == this) {
        shared_window_draw_context = NULL;
    }
}

WindowDrawContext *WindowDrawContext::get_or_create_instance() {
    if (shared_window_draw_context != NULL) {
        return shared_window_draw_context;
    }
    shared_window_draw_context = new WindowDrawContext();
    return shared_window_draw_context;
}

WindowDrawContext *WindowDrawContext::open_singleton(NJS_POINT2 *pos, NJS_POINT2 *size, f32 *scale, f32 depth,
                                                     u32 flags) {
    if (shared_window_draw_context == NULL) {
        return NULL;
    }
    shared_window_draw_context->init_layout(pos, size, scale, flags, depth);
    return shared_window_draw_context;
}

// The upper bounds are inclusive in the original, so each table can be read one entry past its end.
const NJS_POINT2 *WindowDrawContext::get_viewport_offset(s32 i) {
    switch (TCameraCtrl::get_camera_view_count()) {
    case 1:
        break;
    case 2:
        if (i >= 0 && i <= ARRAY_COUNT(window_viewport_offset_table_3p) - 1) {
            return &window_viewport_offset_table[i];
        }
        break;
    case 3:
        if (i >= 0 && i <= ARRAY_COUNT(window_viewport_offset_table_4p) - 1) {
            return &window_viewport_offset_table_3p[i];
        }
        break;
    case 4:
        // Also lets i == 4 through, one past the end of the table.
        if (i >= 0 && i <= 4) {
            return &window_viewport_offset_table_4p[i];
        }
        break;
    }
    return get_zero_vec2();
}

void WindowDrawContext::adjust_pos_for_split_screen(NJS_POINT2 *pos, s32 view) {
    const NJS_POINT2 *p;
    if (!is_split_screen() || view == CAMERA_VIEW_FULL_SCREEN) {
        return;
    }
    p = get_viewport_offset(view);
    pos->x += p->x + TCameraCtrl::get_split_offset_x(view);
    pos->y += p->y + TCameraCtrl::get_split_offset(view);
    pos->x /= TCameraCtrl::get_view_scale();
    pos->y /= TCameraCtrl::get_fov();
}

WindowDrawContext *WindowDrawContext::init_layout(NJS_POINT2 *pos, NJS_POINT2 *size, f32 *scale, u32 flags, f32 depth) {
    f32 mx;
    f32 my;
    s32 cam;
    f32 t;
    if (flags & 0x800) {
        mx = 0.0f;
        my = mx;
    } else {
        mx = 4.0f;
        my = 10.0f;
    }
    this->w = size->x;
    this->h = size->y;
    this->scale.x = scale[0];
    this->scale.y = scale[1];
    if (flags & 0x4000) {
        this->pivot[0] = __fmadds(0.5f, this->w, pos->x);
        this->pivot[1] = __fmadds(0.5f, this->h, pos->y);
    } else {
        t = 0.5f * this->w;
        this->pivot[0] = __fmadds(t, this->scale.x, pos->x);
        t = 0.5f * this->h;
        this->pivot[1] = __fmadds(t, this->scale.y, pos->y);
    }
    this->open_tick = 0;
    this->color = -1;
    this->depth = depth;
    if (!(flags & 0x1000) && is_split_screen()) {
        cam = TCameraCtrl::get_camera_no();
        if (cam != CAMERA_VIEW_FULL_SCREEN) {
            adjust_pos_for_split_screen((NJS_POINT2 *)pivot, cam);
            this->scale.x /= TCameraCtrl::get_view_scale();
            this->scale.y /= TCameraCtrl::get_fov();
        }
    }
    this->x = __fnmsubs(0.5f, this->w, this->pivot[0]);
    this->y = __fnmsubs(0.5f, this->h, this->pivot[1]);
    this->inner_position.x = this->x + mx;
    this->inner_position.y = this->y + my;
    this->inner_w = __fnmsubs(2.0f, mx, this->w);
    this->inner_h = __fnmsubs(2.0f, my, this->h);
    this->clip_x0 = this->x + mx;
    this->clip_y0 = this->y + my;
    this->clip_x1 = (this->x + this->w) - mx;
    this->clip_y1 = (this->y + this->h) - my;
    return shared_window_draw_context;
}

s32 WindowDrawContext::clip_and_transform_quad(TexturedQuad *quad) {
    if (clip_textured_quad(quad) == 0) {
        return 0;
    }
    transform_quad(quad);
    return 1;
}

s32 WindowDrawContext::clip_textured_quad(TexturedQuad *quad) {
    f32 sx;
    f32 sy;
    f32 d;
    if (!is_point_in_bounds(quad)) {
        return 0;
    }
    sx = (quad->u1 - quad->u0) / (quad->x1 - quad->x0);
    sy = (quad->v1 - quad->v0) / (quad->y1 - quad->y0);
    d = clip_x0 - quad->x0;
    if (d > 0.0f) {
        quad->x0 = clip_x0;
        quad->u0 = __fmadds(d, sx, quad->u0);
    }
    d = clip_y0 - quad->y0;
    if (d > 0.0f) {
        quad->y0 = clip_y0;
        quad->v0 = __fmadds(d, sy, quad->v0);
    }
    d = quad->x1 - clip_x1;
    if (d > 0.0f) {
        quad->x1 = clip_x1;
        quad->u1 = __fnmsubs(d, sx, quad->u1);
    }
    d = quad->y1 - clip_y1;
    if (d > 0.0f) {
        quad->y1 = clip_y1;
        quad->v1 = __fnmsubs(d, sy, quad->v1);
    }
    return 1;
}

s32 WindowDrawContext::is_point_in_bounds(TexturedQuad *quad) {
    if ((quad->x1 < this->clip_x0) || (quad->y1 < this->clip_y0) || (quad->x0 > this->clip_x1) ||
        (quad->y0 > this->clip_y1)) {
        return 0;
    }
    return 1;
}

void WindowDrawContext::animate_scale() {
    this->inner_position.y += 6.0f;
    this->inner_h -= 6.0f;
    this->clip_y0 += 6.0f;
}

void WindowDrawContext::shrink_clip_right() {
    this->inner_w -= 5.0f;
    this->clip_x1 -= 5.0f;
}

void WindowDrawContext::set_bounds(f32 a, f32 b, f32 c, f32 d) {
    clip_x0 = a;
    clip_y0 = b;
    clip_x1 = c;
    clip_y1 = d;
}

void WindowDrawContext::set_open_tick(s32 tick) {
    open_tick = tick;
    if (open_tick < 0) {
        f32 fade = (7.5f + open_tick) / 7.5f;
#ifndef __MWERKS__
        // The GameCube unsigned conversion returns zero for negative alpha.
        if (fade < 0.0f) {
            fade = 0.0f;
        }
#endif
        color = (static_cast<u32>(255.0f * fade) << 24) | 0x00FFFFFF;
    }
}

void WindowDrawContext::apply_closing_stretch(int ticks) {
    f32 step;
    if (ticks != 0) {
        step = 0.22222222f;
        scale.x *= __fmadds(2.3f, step * (f32)ticks, 1.0f);
        scale.y *= 1.0f - (step * (f32)ticks);
    }
}

#pragma push
#pragma fp_contract on

void WindowDrawContext::transform_quad(TexturedQuad *quad) {
    if (scale.x != 1.0f) {
        quad->x0 = FUSED_MUL_ADD(scale.x, quad->x0 - pivot[0], pivot[0]);
        quad->x1 = __fmadds(scale.x, quad->x1 - pivot[0], pivot[0]);
    }
    if (scale.y != 1.0f) {
        quad->y0 = FUSED_MUL_ADD(scale.y, quad->y0 - pivot[1], pivot[1]);
        quad->y1 = __fmadds(scale.y, quad->y1 - pivot[1], pivot[1]);
    }
}

#pragma pop

#pragma push
#pragma fp_contract on

void WindowDrawContext::scale_point_about_pivot(f32 *q) {
    if (scale.x != 1.0f) {
        q[0] = FUSED_MUL_ADD(scale.x, q[0] - pivot[0], pivot[0]);
    }
    if (scale.y != 1.0f) {
        q[1] = FUSED_MUL_ADD(scale.y, q[1] - pivot[1], pivot[1]);
    }
}

#pragma pop
