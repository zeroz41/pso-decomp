#include "types.h"
#include "pso/system/TextGroup.h"
#include "pso/ui/city/THunterGuildSeqOffline.h"
#include "pso/ui/city/THunterGuildSeqOnline.h"
#include "pso/network/client_id.h"
#include "pso/ui/city/THunterGuildWarning.h"
#include "pso/system/task/TObject.h"
#include "pso/system/task/TMainTask.h"
#include "pso/ui/hud/TRaderMapCore.h"
#include "pso/ui/window/TWindowBase.h"
#include "pso/ui/window/TWindowMessage.h"
#include "pso/ui/window/TWindowAddition.h"
#include "pso/ui/window/TObjBagWarnWin.h"
#include "pso/camera/TCameraCtrl.h"
#include "pso/player/PlayerCommands.h"
#include "pso/system/GameModeQueries.h"
#include "pso/system/ControllerInput.h"
#include "pso/ui/window/WindowLayout.h"
#include "pso/system/ControllerInputState.h"
#define PSO_SDK_COMPACT_MATH
#include "pso/render/NinjaUtil.h"
#include "pso/ui/hud/SplitScreenQuery.h"
#undef PSO_SDK_COMPACT_MATH
#include "ArrayCount.h"

const char *hunter_guild_warning_name = "THunterGuildWarning";
THunterGuildWarning *THunterGuildWarning::instance;

#include "pso/player/TObjPlayer.h"
#include "pso/player/TPlayerBattleCtrl4P.h"

#include "pso/network/TLobby.h"
#include "pso/quest/TQuestListOnline.h"

#include "pso/ui/keyboard/SystemBootInit.h"

#include "pso/player/PlayerSlots.h"
#include "pso/ui/city/THunterGuildSeqOnlineTask.h"

void *TLobby::create_tl05_object(TObjPlayer *player) {
    return new THunterGuildSeqOnline_Server(tl_05, player);
}

void *create_lobby_object_05(TObjPlayer *player) {
    return new THunterGuildSeqOnline_Client(tl_05, player);
}

void update_guild_or_quest_phase() {
    if (get_main_phase() == MAIN_PHASE_OFFLINE_GAME) {
        clear_offline_instance_table();
        clear_guild_warning_on_quest_exit();
    }
    if (get_main_phase() == MAIN_PHASE_ONLINE) {
        init_quest_list_online_buffers();
        zero_four_slots();
        clear_online_client_instance_table();
    }
}

void update_hunter_guild_phase(void) {
    if (get_main_phase() == MAIN_PHASE_OFFLINE_GAME) {
        clear_guild_warning_on_guild_exit();
        THunterGuildSeqOffline::clear_instance_table();
    }
    if (get_main_phase() == MAIN_PHASE_ONLINE) {
        clear_slots();
        clear_slot_flags();
        release_resources();
    }
}

int is_in_hunter_guild(int client_id) {
    party_not_ready_reason_id kind;
    u16 player;
    if (get_main_phase() == MAIN_PHASE_OFFLINE_GAME) {
        if (is_split_screen_active() == 1) {
            if (get_game_play_mode() == GAME_PLAY_MODE_NORMAL) {
                return 1;
            }
            player = TCameraCtrl::get_nth_view_player_id(0);
            if (player != client_id) {
                return 1;
            }
            if (THunterGuildWarning::is_active()) {
                return 1;
            }
            kind = THunterGuildWarning::get_party_not_ready_reason(player);
            if (kind != PARTY_READY) {
                TObjPlayer *view_player = get_player_by_client_id(player);
                if (view_player != NULL) {
                    if (test_pressed_buttons_packed(
                            &controller_input_state.controllers[view_player->get_controller_port()], BUTTON_A) &&
                        !THunterGuildWarning::is_active()) {
                        switch (kind) {
                        case PARTY_NOT_READY_NO_PLAYER:
                        case PARTY_NOT_READY_MEMBERS:
                            THunterGuildWarning::create_instance(HUNTER_GUILD_WARNING_MEMBERS_NOT_READY);
                            break;
                        case PARTY_NOT_READY_CONTROLS_LOCKED:
                            THunterGuildWarning::create_instance(HUNTER_GUILD_WARNING_SYSTEM_MENU_OPEN);
                            break;
                        }
                    }
                }
                return 1;
            }
        }
        return get_offline_instance(client_id);
    }
    if (get_main_phase() == MAIN_PHASE_ONLINE) {
        if (TLobby::connection_lost != 0) {
            return 1;
        }
        if (get_online_server_instance(client_id) != 0) {
            return 1;
        }
        return get_online_client_instance(client_id) != 0 ? 1 : 0;
    }
    return 0;
}

void *handle_main_phase(TObjPlayer *player) {
    if (get_main_phase() == MAIN_PHASE_OFFLINE_GAME) {
        return THunterGuildSeqOffline::create(player);
    }
    if (get_main_phase() == MAIN_PHASE_ONLINE) {
        if ((s32)local_client_id == (s32)designated_client_id) {
            return TLobby::create_tl05_object(player);
        }
        return create_lobby_object_05(player);
    }
    return 0;
}

s32 get_guild_quest_list_stage(void) {
    if (get_main_phase() != MAIN_PHASE_ONLINE) {
        return 3;
    }
    if (designated_client_id == local_client_id) {
        switch (TQuestListOnline::get_list_state()) {
        case QUEST_LIST_ONLINE_OPEN_NONE:
            return 3;
        case QUEST_LIST_ONLINE_OPEN_CATEGORIES:
            return 1;
        case QUEST_LIST_ONLINE_OPEN_EPISODE_1:
            return 2;
        default:
            return 0;
        }
    }
    switch (get_online_client_state()) {
    case -1:
        return 3;
    default:
        return 0;
    }
}

int get_selected_quest_id() {
    return TQuestListOnline::get_selected_quest_id();
}

#pragma push
#pragma optimization_level 3

party_not_ready_reason_id THunterGuildWarning::get_party_not_ready_reason(u16 client_id) {
    TObjPlayer *self;
    party_not_ready_reason_id result;
    s32 i;
    s32 j;
    s32 k;
    self = get_player_by_client_id(client_id);
    if (self == NULL) {
        return PARTY_NOT_READY_NO_PLAYER;
    }
    result = PARTY_READY;
    for (i = 0; i < 4; i++) {
        if (client_id != i) {
            TObjPlayer *other = get_player_by_client_id(i);
            if (other != NULL && other->is_controls_locked()) {
                result = PARTY_NOT_READY_CONTROLS_LOCKED;
            }
        }
    }
    for (j = 0; j < 4; j++) {
        if (client_id != j) {
            TObjPlayer *other = get_player_by_client_id(j);
            if (other != NULL &&
                xz_distance_squared((const Vec *)&self->position.x, (const Vec *)&other->position.x) > 22500.0f) {
                result = PARTY_NOT_READY_MEMBERS;
            }
        }
    }
    for (k = 0; k < 4; k++) {
        TObjPlayer *other = get_player_by_client_id(k);
        if (other != NULL && !other->is_inactive()) {
            result = PARTY_NOT_READY_MEMBERS;
            break;
        }
    }
    return result;
}

#pragma pop

THunterGuildWarning::THunterGuildWarning(TObject *object, hunter_guild_warning_mode_id initial_mode) : TObject(object) {
    m_name = hunter_guild_warning_name;
    mode = initial_mode;
    timer = 90;
    clear_windows(this);
    open_warning_windows(mode);
    THunterGuildWarning::instance = this;
}

THunterGuildWarning::~THunterGuildWarning() {
    close_windows();
    THunterGuildWarning::instance = NULL;
}

void THunterGuildWarning::run_task() {
    switch (mode) {
    case HUNTER_GUILD_WARNING_MEMBERS_NOT_READY:
    case HUNTER_GUILD_WARNING_SYSTEM_MENU_OPEN:
        if (--timer < 0) {
            TObject::queue_destruction();
        }
        break;
    case HUNTER_GUILD_WARNING_LEADER_SELECTING:
        break;
    }
}

void clear_windows(THunterGuildWarning *warning) {
    s32 i;
    for (i = 0; i < ARRAY_COUNT(warning->windows); i++)
        warning->windows[i] = NULL;
}

// Opens the warning message windows for the local or remote players.
void THunterGuildWarning::open_warning_windows(s32) {
    f32 size[2] = { 322.0f, 120.0f };
    f32 scale[2] = { 1.0f, 1.0f };
    int text;
    s32 i;
    u16 id;

    if (TCameraCtrl::get_view_count() > 2) {
        scale[0] = 0.9f;
        scale[1] = 0.9f;
    }
    switch (mode) {
    case HUNTER_GUILD_WARNING_MEMBERS_NOT_READY:
        id = TCameraCtrl::get_nth_view_player_id(0);
        if (get_player_by_client_id(id) != NULL) {
            windows[id] = TWindowMessage::create(get_window_layout_position(49), size, 1, id);
        }
        if (windows[id] != NULL) {
            windows[id]->append_line(get_message_text(TEXT_GAME_MESSAGES_MEMBERS_NOT_READY), 0x81);
            windows[id]->set_position_xy(scale[0], scale[1]);
        }
        break;
    case HUNTER_GUILD_WARNING_SYSTEM_MENU_OPEN:
        id = TCameraCtrl::get_nth_view_player_id(0);
        if (get_player_by_client_id(id) != NULL) {
            windows[id] = TWindowMessage::create(get_window_layout_position(49), size, 1, id);
        }
        if (windows[id] != NULL) {
            windows[id]->append_line(get_message_text(TEXT_GAME_MESSAGES_SYSTEM_MENU_OPEN), 0x81);
            windows[id]->set_position_xy(scale[0], scale[1]);
        }
        break;
    case HUNTER_GUILD_WARNING_LEADER_SELECTING:
        text = TEXT_GAME_MESSAGES_LEADER_SELECTING_CHALLENGE_STAGE;
        if (get_game_play_mode() == GAME_PLAY_MODE_BATTLE) {
            text = TEXT_GAME_MESSAGES_LEADER_SELECTING_BATTLE_RULE;
        }
        id = TCameraCtrl::get_nth_view_player_id(0);
        for (i = 0; i < ARRAY_COUNT(windows); i++) {
            if (id != i) {
                if (get_player_by_client_id(i) != NULL) {
                    windows[i] = TWindowMessage::create(get_window_layout_position(49), size, 1, i);
                }
                if (windows[i] != NULL) {
                    windows[i]->append_line(get_message_text(text), 0x81);
                    windows[i]->set_position_xy(scale[0], scale[1]);
                }
            }
        }
        break;
    }
}

void THunterGuildWarning::close_windows() {
    s32 i = 0;
    do {
        if (windows[i] != NULL) {
            windows[i]->close();
            windows[i] = NULL;
        }
        i++;
    } while (i < ARRAY_COUNT(windows));
}

void clear_guild_warning_on_quest_exit(void) {
    THunterGuildWarning::instance = 0;
}

void clear_guild_warning_on_guild_exit(void) {
    THunterGuildWarning::instance = 0;
}

s32 THunterGuildWarning::is_active() {
    return (u8)((u8)(THunterGuildWarning::instance != 0));
}

void THunterGuildWarning::create_instance(hunter_guild_warning_mode_id mode) {
    if ((is_split_screen_active() == 1) && (THunterGuildWarning::instance == NULL)) {
        new THunterGuildWarning(tl_05, mode);
    }
}

void THunterGuildWarning::queue_destruction() {
    if ((is_split_screen_active() == 1) && (THunterGuildWarning::instance != NULL) &&
        THunterGuildWarning::instance->all_parents_unqueued_for_destruction()) {
        THunterGuildWarning::instance->TObject::queue_destruction();
    }
}
