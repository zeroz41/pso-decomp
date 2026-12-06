#include "types.h"
#include "pso/ui/window/TWindowBase.h"
#include "pso/ui/keyboard/KeyBoardMenu.h"
#include "pso/ui/frontend/TAdChrSelPlyPlateGC.h"
#include "pso/ui/chat/ChatLogText.h"
#include "pso/ui/window/TWindowMessage.h"
#include "pso/ui/window/TWindowMessageLog.h"
#include "pso/ui/frontend/TAdScrollWinGC.h"
#include "pso/network/TLobby.h"
#include "pso/system/task/TMainTask.h"
#include <ginja/ModelDrawContext.h>
#include "pso/network/NetworkSettings.h"
#include <ginja/ScreenQuadDraw.h>
#include "pso/ui/window/TWindowSubStatusDisp.h"
#include "pso/object/base/TObjMotion.h"
#include <ginja/TextureState.h>
#include "pso/system/task/TObject.h"
#include "pso/system/ControllerInputState.h"
#include "pso/system/TextGroup.h"

NJS_TEXLIST *scroll_win_texture_handle;

TAdScrollWinGC::TAdScrollWinGC(TObject *parent, s32 mode, const char *text) : TObject(parent) {
    static const f32 pos[2] = { 44.0f, 131.0f };
    static const f32 size[2] = { 552.0f, 220.0f };
    s32 base;
    s32 i;
    m_name = TAdScrollWinGC::class_name;
    scroll_win_texture_handle = get_player_tex_texture_list();
    m_alpha = 0;
    m_window = NULL;
    m_mode = mode;
    pad_48 = 0;
    m_state = SCROLL_WIN_STATE_OPEN;
    m_close_timer = 0;
    base = get_scroll_delay_for_mode();
    m_window = create_message_log_window((const NJS_POINT2 *)pos, size, 0);
    switch (m_mode) {
    case SCROLL_WIN_MODE_HUNTERS_LICENSE:
    case SCROLL_WIN_MODE_LICENSE_TERMS:
        for (i = 0; i < 10; i++) {
            m_window->TWindowMessage::append_line(get_localized_text_entry(TEXT_GROUP_SCROLL_WINDOW, base + i), 1);
        }
        break;
    case SCROLL_WIN_MODE_LOBBY_TEXT:
    case SCROLL_WIN_MODE_TEXT:
        m_window->TWindowMessage::append_line(text, 1);
        break;
    }
    m_window->complete_reveal();
    m_window->update_scroll_position();
    m_window->reset_scroll();
    m_marker.u0 = 0.71875f;
    m_marker.v0 = 0.4765625f;
    m_marker.u1 = 1.0f;
    m_marker.v1 = 0.5546875f;
}

const char *TAdScrollWinGC::class_name = "TAdScrollWinGC";

TAdScrollWinGC::~TAdScrollWinGC() {
    if (m_window != NULL) {
        m_window->queue_destruction();
        m_window = NULL;
    }
    clear_chat_log();
}

void TAdScrollWinGC::run_task() {
    s32 d;
    switch (m_state) {
    case SCROLL_WIN_STATE_OPEN:
        break;
    case SCROLL_WIN_STATE_CLOSING:
        if (++m_close_timer > 4.5f) {
            queue_destruction();
            return;
        }
        break;
    }
    m_alpha += 0xC;
    m_alpha = m_alpha > 0xFF ? 0xFF : m_alpha;
    m_marker.x0 = 531.0f;
    m_marker.y0 = 353.0f;
    m_marker.x1 = 603.0f;
    m_marker.y1 = 373.0f;
    d = controller_physical_port_bank.controllers[0].cstick_y;
    if (d < 0) {
        d += 25;
        if (m_window != NULL) {
            m_window->add_pending_scroll(0.3f * d);
        }
    }
    if (d > 0 && m_window != NULL) {
        m_window->advance_scroll(0.3f * (d - 25));
    }
}

void TAdScrollWinGC::close_window() {
    if (m_window != NULL) {
        m_window->close();
        m_window = NULL;
    }
}

void TAdScrollWinGC::close() {
    close_window();
    m_state = SCROLL_WIN_STATE_CLOSING;
}

s32 TAdScrollWinGC::get_scroll_delay_for_mode() {
    s32 r = 0;
    switch (m_mode) {
    case SCROLL_WIN_MODE_HUNTERS_LICENSE:
        if (has_network_adapter(NETWORK_ADAPTER_MODE_BROADBAND) != 0) {
            r = 20;
        } else {
            r = 0;
        }
        break;
    case SCROLL_WIN_MODE_LICENSE_TERMS:
        r = 10;
        break;
    case SCROLL_WIN_MODE_LOBBY_TEXT:
        r = -1;
        break;
    }
    return r;
}

void TAdScrollWinGC::render() {
    if (TMainTask::get_render_pass() != 1) {
        set_color_blending_mode(0, 8);
        set_color_blending_mode(1, 10);
        render_status_value();
        set_color_blending_mode(0, 8);
        set_color_blending_mode(1, 6);
    }
}

void TAdScrollWinGC::render_status_value() {
    begin_screen_draw(1);
    set_texture_list(scroll_win_texture_handle);
    set_draw_texture_and_color(0, ((m_alpha << 24) | 0xFF0000 | 0xFFFF));
    draw_textured_quad_at_depth(&m_marker.x0, 0.1f);
    end_screen_draw();
}
