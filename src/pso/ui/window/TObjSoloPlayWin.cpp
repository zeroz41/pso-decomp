#include "pso/system/TextGroup.h"
#include "pso/ui/window/TObjSoloPlayWin.h"
#include "pso/ui/window/TWindowMessage.h"
#include "pso/ui/window/TWindowBase.h"
#include "pso/quest/challenge/ChallengeMode.h"
#include "pso/network/TLobby.h"
#include "pso/map/FloorArea.h"
#include "pso/system/task/TObject.h"
#include "pso/player/TObjPlayer.h"
#include "pso/object/base/TObjMotion.h"
#include "pso/object/base/TObjCharaHelpers.h"
#include "pso/ui/window/TObjBagWarnWin.h"
#include "pso/ui/window/WindowLayout.h"
#include "pso/ui/window/TWindowCtrlMain.h"
#include "pso/player/PlayerSlots.h"
#include "pso/network/client_id.h"

extern const char TObjSoloPlayWin_class_name[] = "TObjSoloPlayWin";
const char *TObjSoloPlayWin::class_name = TObjSoloPlayWin_class_name;
__declspec(section ".data") float solo_play_result_window_extent[2] = { 240.0f, 180.0f };

TObjSoloPlayWin *TObjSoloPlayWin::create(TObject *parent) {
    return new TObjSoloPlayWin(parent);
}

TObjSoloPlayWin::TObjSoloPlayWin(TObject *parent) : TObject(parent) {
    m_name = class_name;
    m_result_window = 0;
    m_state = SOLO_PLAY_WIN_STATE_START_WIN_TIMER;
}

TObjSoloPlayWin::~TObjSoloPlayWin() {}

void TObjSoloPlayWin::run_task() {
    switch (m_state) {
    case SOLO_PLAY_WIN_STATE_START_WIN_TIMER:
        start_win_timer();
        return;
    case SOLO_PLAY_WIN_STATE_UPDATE_CLOSE_TIMER:
        update_close_timer();
        return;
    }
}

void TObjSoloPlayWin::start_win_timer() {
    if (m_result_window == 0 && can_start_win_timer() && has_at_most_one_player()) {
        open_result_window();
        m_countdown = 300;
        m_state = SOLO_PLAY_WIN_STATE_UPDATE_CLOSE_TIMER;
    }
}

void TObjSoloPlayWin::update_close_timer() {
    s32 countdown = m_countdown - 1;
    m_countdown = countdown;
    if (countdown < 0) {
        if (m_result_window != 0) {
            m_result_window->close();
            m_result_window = 0;
        }
        mark_solo_play_notice_shown();
        queue_destruction();
    }
}

void TObjSoloPlayWin::open_result_window() {
    m_result_window = TWindowMessage::create((const NJS_POINT2 *)(get_window_layout_position(62)),
                                             (const f32 *)solo_play_result_window_extent, 1);
    if (m_result_window != 0) {
        m_result_window->set_depth(70200.0f);
        m_result_window->append_line((get_message_text(TEXT_GAME_MESSAGES_CHALLENGE_NEEDS_OTHER_USERS)), (int)2);
    }
}

s32 TObjSoloPlayWin::can_start_win_timer() {
    TObjPlayer *player = get_player_by_client_id(local_client_id);
    if (has_window_task_root() == 1 && area_allows_win_timer() && player != NULL &&
        !player->test_actor_flags(ACTOR_FLAG_HIDDEN)) {
        return 1;
    }
    return 0;
}

s32 TObjSoloPlayWin::area_allows_win_timer() {
    switch (get_current_floor_area()) {
    case AREA_PIONEER2_EP1:
    case AREA_DRAGON:
    case AREA_DE_ROL_LE:
    case AREA_VOL_OPT:
    case AREA_DARK_FALZ:
    case AREA_PIONEER2_EP2:
    case AREA_GAL_GRYPHON:
    case AREA_OLGA_FLOW:
    case AREA_BARBA_RAY:
    case AREA_GOL_DRAGON:
        return 0;
    }
    return 1;
}

s32 TObjSoloPlayWin::has_at_most_one_player() {
    return (count_challenge_players() <= 1) ? 1 : 0;
}
