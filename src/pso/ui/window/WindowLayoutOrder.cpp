#include "types.h"
#include "pso/camera/TCameraCtrl.h"
#include "pso/ui/window/TWindowCtrlMain.h"
#include "pso/ui/window/TWindowBase.h"
#include "pso/ui/window/TWindowOptionCtrl.h"
#include "pso/ui/window/TWindowMainMenu1P.h"
#include "pso/ui/window/WindowLayoutCamera2Data.h"
#include "pso/ui/window/TWindowSubStatusDisp.h"
#include "pso/system/NinjaTypes.h"
#include "pso/object/base/TObjAction.h"
#include "pso/ui/window/WindowLayout.h"
#include "pso/system/scene/OfflineGameScene.h"

f32 TWindowBase::get_scale() {
    return sort_depth;
}

void TWindowBase::resort_window_order() {
    TObject *n;
    TObject *g;
    TObject *last;
    f32 scale;

    this->draw_depth = -1.3f;
    if (has_window_task_root() && m_prev != this) {
        g = m_up;
        if (g->m_down == this) {
            g->m_down = m_next;
            m_prev->m_next = NULL;
            if (m_next != NULL) {
                m_next->m_prev = m_prev;
            }
        } else {
            m_prev->m_next = m_next;
            if (m_next != NULL) {
                m_next->m_prev = m_prev;
            } else {
                g->m_down->m_prev = m_prev;
            }
        }
        scale = this->get_scale();
        window_depth_order_cursor += -0.3f;
        for (n = g->m_down; n != NULL; n = n->m_next) {
            TWindowBase *window = (TWindowBase *)n;
            last = n;
            if (!(scale < window->get_scale())) {
                break;
            }
            window->draw_depth += -0.3f;
        }
        if (n == NULL) {
            g->m_down->m_prev = this;
            last->m_next = this;
            m_next = NULL;
            m_prev = last;
            return;
        }
        if (n == g->m_down) {
            g->m_down = this;
        }
        m_prev = n->m_prev;
        m_next = n;
        if (n->m_prev->m_next != NULL) {
            n->m_prev->m_next = this;
        }
        n->m_prev = this;
        for (; n != NULL; n = n->m_next) {
            this->draw_depth += -0.3f;
        }
    }
}

void TWindowBase::bring_to_front() {
    TWindowBase *n;
    f32 lim;
    f32 t;
    if (has_window_task_root()) {
        this->get_scale();
        window_depth_order_cursor -= -0.3f;
        lim = this->draw_depth;
        for (n = static_cast<TWindowBase *>(m_up->m_down); n != NULL; n = static_cast<TWindowBase *>(n->m_next)) {
            t = n->draw_depth;
            if (lim > t) {
                n->draw_depth = t - (-0.3f);
            }
        }
    }
}

NJS_POINT2 *get_window_layout_position(s32 idx) {
#ifdef __MWERKS__
    // The split-screen tables end at id 91; a later id (the break-in window's 170) reads past them.
    if (is_split_screen()) {
#else
    if (is_split_screen() && idx < ARRAY_COUNT(window_layout_position_table)) {
#endif
        return const_cast<NJS_POINT2 *>((TCameraCtrl::get_camera_view_count() == 2)
                                            ? &window_layout_position_table_two_views[idx]
                                            : &window_layout_position_table[idx]);
    }
    return const_cast<NJS_POINT2 *>(&window_layout_rect_table[idx]);
}

const NJS_POINT2 *TWindowOptionCtrl::get_option_entry(int a0) {
    return &window_layout_rect_table[a0];
}

f32 get_window_layout_y(s32 idx) {
    return get_window_layout_position(idx)->y;
}
