#pragma defer_codegen off
#include "types.h"
#include "pso/ui/window/TWindowBase.h"
#include "pso/ui/keyboard/KeyBoardMenu.h"
#include "pso/system/memory.h"
#include "pso/network/TLobby.h"
#include "pso/system/task/TObject.h"
#include "pso/quest/TQuestVmDownLoadServer.h"
#include "pso/ui/window/TWindowSubStatusDisp.h"
#include "pso/ui/window/TWindowCheckBox.h"
#include "pso/ui/window/TWindowSubTradeMain.h"
#include "pso/ui/frontend/TAdVIConfigGC.h"
#include <string.h>
#include "pso/system/vector.h"
#include "pso/player/PlayerSlots.h"
#include "pso/ui/window/WindowLayout.h"
#include "pso/network/client_id.h"
#include "pso/system/ControllerInput.h"
#include "pso/ui/TLogo.h"
#include <ginja/gjSystem.h>
#include "pso/system/ControllerInputState.h"
#define PSO_SDK_COMPACT_MATH
#include <dolphin/gx/GXFrameBuffer.h>
#include <dolphin/os/OSRtc.h>
#include <dolphin/vi.h>
#undef PSO_SDK_COMPACT_MATH
#include "pso/object/base/TObjCharaHelpers.h"
#include "pso/player/TObjPlayer.h"
#include "pso/render/NinjaUtil.h"
#include "pso/player/PlayerCommands.h"
#include "ArrayCount.h"
#include "pso/system/TextGroup.h"

// The entity id of the first player whose bit is clear in confirmed_mask & in_range_mask, or 0.
s32 WarpPartyCheck::find_active_player() {
    u32 present_mask;
    s32 client;
    TObjPlayer *player;

    if (all_in_range != 0) {
        present_mask = confirmed_mask & in_range_mask;
        for (client = 0; client < 4; client++) {
            if (!((present_mask >> client) & 1) && (player = get_player_by_client_id(client)) != NULL) {
                return player->get_entity_id();
            }
        }
    }
    return (u16)0;
}

// Ticks the names of the players on this floor within the radius init() set (in the
// window open_player_names_window made) and records which of them are in range.
void update_players_in_range(WarpPartyCheck *check) {
    TObjPlayer *player;
    s32 i;
    check->all_in_range = 1;
    check->any_in_range = 0;
    check->in_range_mask = 0;
    if (check->win != NULL) {
        i = 0;
        do {
            player = get_player_by_client_id(i);
            if (player != NULL) {
                if ((get_current_floor() == player->get_floor()) &&
                    (xz_distance_squared(&player->position, &check->center) <= check->radius_sq)) {
                    check->win->advance_matching_entries(1, i);
                    check->in_range_mask |= 1 << i;
                    check->any_in_range = 1;
                } else {
                    check->win->advance_matching_entries(0, i);
                    check->in_range_mask &= ~(1 << i);
                    check->all_in_range = 0;
                }
            } else {
                check->win->advance_matching_entries(0, i);
            }
            i += 1;
        } while (i < 4);
    }
    if (check->all_in_range == 0) {
        check->confirmed_mask = check->in_range_mask;
    }
}

s32 logo_clear_flag = 1;
const char *TAdVIConfigGC::class_name = "TAdVIConfigGC";
__declspec(section ".data") NJS_POINT2 player_names_window_pos = { 229.0f, 104.0f };

void WarpPartyCheck::open_player_names_window() {
    s32 i;
    TObjPlayer *p;
    if (win != 0) {
        win->close();
        win = 0;
    }
    win = create_check_box_window_on_layer(get_window_layout_position(90), &player_names_window_pos,
                                           (s32)local_client_id);
    if (win != 0) {
        win->disable_input();
        win->set_close_flag();
        for (i = 0; i < ARRAY_COUNT(names); i++) {
            p = get_player_by_client_id(i);
            if (p != NULL) {
                strncpy(names[i], p->appearance.name, sizeof(names[i]) - 1);
                names[i][sizeof(names[i]) - 1] = 0;
                win->dispatch_without_flags(names[i], i);
            } else {
                names[i][0] = 0;
                win->dispatch_without_flags(names[i], i);
            }
        }
    }
}

s32 WarpPartyCheck::get_all_in_range() {
    return all_in_range;
}

void WarpPartyCheck::update_visibility() {
    s32 count;
    count = count_members();
    if (member_count != count) {
        member_count = count;
        open_player_names_window();
    }
    update_players_in_range(this);
    if (win != NULL) {
        if (any_in_range != 0) {
            win->clear_update_suspension();
            win->allow_rendering();
            return;
        }
        win->suspend_update();
        win->disallow_rendering();
    }
}

WarpPartyCheck::~WarpPartyCheck() {
    if (win != NULL) {
        win->clear_update_suspension();
        win->allow_rendering();
        win->close();
        win = NULL;
    }
}

WarpPartyCheck::WarpPartyCheck(const Vec *position, f32 radius) {
    VecCopy(&center, position);
    radius_sq = radius * radius;
    win = NULL;
    memset(names, 0, sizeof(names));
    member_count = count_members();
    all_in_range = 0;
    any_in_range = 0;
    open_player_names_window();
    confirmed_mask = 0;
}

void TAdVIConfigGC::render() {
    render_dialog();
}

void TAdVIConfigGC::mark_answered() {
    this->answered = 1;
    logo_clear_flag = 0;
}

void TAdVIConfigGC::enable_progressive_mode() {
    OSSetProgressiveMode(OS_PROGRESSIVE_MODE_ON);
    active_gx_render_mode = &GXNtsc480Prog;
    VIConfigure(&GXNtsc480Prog);
    VIFlush();
    VIWaitForRetrace();
    VIWaitForRetrace();
}

void TAdVIConfigGC::disable_progressive_mode() {
    OSSetProgressiveMode(OS_PROGRESSIVE_MODE_OFF);
}

const char *TAdVIConfigGC::get_message_text() {
    return get_localized_text_entry(TEXT_GROUP_VIDEO_MODE, TEXT_VIDEO_MODE_PROGRESSIVE_MODE_PROMPT);
}

void TAdVIConfigGC::on_cancel() {
    disable_progressive_mode();
    mark_answered();
}

void TAdVIConfigGC::on_accept() {
    if (VIGetDTVStatus() != 0) {
        enable_progressive_mode();
    }
    mark_answered();
}

void TAdVIConfigGC::run_task() {
    run_dialog();
}

TAdVIConfigGC::~TAdVIConfigGC() {}

TAdVIConfigGC::TAdVIConfigGC(TObject *parent) : TAdYesNoBaseGC(parent) {
    m_name = TAdVIConfigGC::class_name;
    set_default_choice(0);
    answered = 0;
}

// Sits between the TAdVIConfigGC constructor and the TAdYesNoBaseGC::on_yes_chosen/9 copies that end this unit.
s32 TLogo::check_progressive_ready() {
    if (VIGetDTVStatus() == 0U) {
        TAdVIConfigGC::disable_progressive_mode();
        return 0;
    }
    if ((OSGetProgressiveMode() != OS_PROGRESSIVE_MODE_ON) &&
        !test_previous_buttons_packed(&controller_physical_port_bank.controllers[0], BUTTON_B)) {
        TAdVIConfigGC::disable_progressive_mode();
        return 0;
    }
    return 1;
}
