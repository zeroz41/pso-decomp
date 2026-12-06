// Emit the follower vtable before the status-icon jump table.

#include "pso/ui/window/WindowSpritePart.h"
#include "types.h"
#include "pso/system/NinjaTypes.h"
#include "pso/system/task/TObject.h"
#include "pso/math/Vec2Constants.h"
#include "pso/ui/window/TWindowBase.h"
#include "pso/ui/window/TWindowComCard.h"
#include "pso/ui/window/TWindowComCardFollower.h"
#include "pso/ui/window/TWindowCtrl.h"
#include "pso/ui/chat/TWindowChat.h"
#include "pso/ui/window/TWindowDD.h"
#include "pso/ui/window/TWindowTradeRequest.h"
#include "pso/ui/window/WindowLayoutEntries.h"
#include "pso/object/base/AttackKind.h"

ComCardFollowerLayout com_card_follower_layout_entries = {
    1,
    1,
    { LAYOUT_RECORD_SPRITE_PART, { 0.0f, 0.0f }, { 32.0f, 28.0f }, 0.0f, 0.0f, 0.5f, -1, &hud_texlist, 1, 4 },
};

WindowDescriptor com_card_follower_window_descriptor = {
    { 32.0f, 28.0f },
    70050.0f,
    &com_card_follower_layout_entries,
    0x82B,
};

void request_active_window_close(void) {
    if ((TWindowCtrl::instance != NULL) && (TWindowCtrl::instance->chat_window != NULL)) {
        TWindowCtrl::instance->chat_window->set_flag1e_bit8();
    }
}

void TWindowTradeRequest::close_request_window() {
    short_mail_flags &= 0xFFFFFFF7;
    TWindowCtrl *controller = reinterpret_cast<TWindowCtrl *>(TWindowCtrl::instance);
    if (controller != NULL) {
        TWindowTradeRequest *request = controller->trade_request;
        if (request != NULL) {
            request->queue_destruction();
            reinterpret_cast<TWindowCtrl *>(TWindowCtrl::instance)->trade_request = NULL;
        }
    }
}

TWindowComCardFollower::TWindowComCardFollower(TWindowBase *parent, NJS_POINT2 *ofs, s32 col, s32 mode, s32 client)
    : TWindowBase((u8 *)&com_card_follower_window_descriptor, (s16)client, (u8 *)get_zero_vec2()) {
    parent_window = parent;
    offset.x = ofs->x;
    offset.y = ofs->y;
    card_column = col;
    help_mode = mode;
    target_position[0] = __fmadds(16.0f, (f32)card_column, parent_window->frame_position[0] + offset.x);
    target_position[1] = parent_window->frame_position[1] + offset.y;
    save_position();
    static_cast<WindowSpritePart *>(get_array_entry(0))->set_help_mode(mode);
}

TWindowComCardFollower::~TWindowComCardFollower() {}

void TWindowComCardFollower::run_task() {
    target_position[1] = parent_window->frame_position[1] + offset.y;
    frame_position[1] = target_position[1];
    update_window();
    update_fade();
    update_window_entry_list(&entry_list);
}

void TWindowComCardFollower::render() {
    WindowDrawContext *context = draw_default_entry();
    draw_visible_window_entries(this, &entry_list, context);
}

void TWindowComCardFollower::set_column(s32 column) {
    if (card_column != column) {
        card_column = column;
        target_position[0] = __fmadds(16.0f, (f32)card_column, parent_window->frame_position[0] + offset.x);
        tween_ticks = 15;
    }
}

void TWindowComCardFollower::set_selected_index(s32 value) {
    if (help_mode != value) {
        help_mode = value;
        static_cast<WindowSpritePart *>(get_array_entry(0))->set_help_mode(help_mode);
    }
}

status_effect_icon_id get_status_effect_icon_index(u32 status) {
    switch (status) {
    case ATTACK_KIND_THUNDER:
        return STATUS_EFFECT_ICON_THUNDER;
    case ATTACK_KIND_SHIFTA:
        return STATUS_EFFECT_ICON_SHIFTA;
    case ATTACK_KIND_DEBAND:
        return STATUS_EFFECT_ICON_DEBAND;
    case ATTACK_KIND_JELLEN:
        return STATUS_EFFECT_ICON_JELLEN;
    case ATTACK_KIND_ZALURE:
        return STATUS_EFFECT_ICON_ZALURE;
    case ATTACK_KIND_POISON:
        return STATUS_EFFECT_ICON_POISON;
    case ATTACK_KIND_PARALYSIS:
        return STATUS_EFFECT_ICON_PARALYSIS;
    case ATTACK_KIND_SLOW:
        return STATUS_EFFECT_ICON_SLOW;
    case ATTACK_KIND_CONFUSE:
        return STATUS_EFFECT_ICON_CONFUSE;
    case ATTACK_KIND_ICE:
        return STATUS_EFFECT_ICON_ICE;
    default:
        return STATUS_EFFECT_ICON_NONE;
    }
}
