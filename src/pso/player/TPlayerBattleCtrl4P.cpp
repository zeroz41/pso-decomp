#include "pso/system/TScreenFadeOut.h"
#include "pso/effect/TDuelEffectCtrl.h"
#include "pso/quest/TQuestManager.h"
#include "pso/system/CharacterSaveRecordLookup.h"
#include "pso/ui/window/TWindowDuelResult.h"
#include "pso/map/TSetEvtDestroy.h"
#include "pso/ui/window/WindowMenuFactory.h"
#include "pso/player/TPlayerBattleCtrl.h"
#include "pso/player/TBattleMusicGainTask.h"
#include "pso/audio/SoundRequests.h"
#include "pso/network/BattleModeDataCmd.h"
#include "pso/player/PlayerTrapCounts.h"
#include "pso/ui/window/TWindowBase.h"
#include "pso/item/TItem.h"
#include "types.h"
#include <string.h>
#include <stdlib.h>
#include <stdio.h>
#include "pso/player/TPlayerBattleCtrl4P.h"
#include "pso/quest/BattleRules.h"
#include "pso/network/TLobby.h"
#include "pso/player/TDelayedAreaMusic.h"
#include "pso/object/trap/TOMineTrap.h"
#include "pso/ui/window/TWindowCtrl.h"
#include "pso/player/TObjPlayer.h"
#include "pso/camera/TCameraCtrl.h"
#include "pso/ui/frontend/TAdSinglePlyChrSelectGC.h"
#include "pso/player/TBattleProximitySound.h"
#include "pso/quest/TQuestThread.h"
#include "pso/map/FloorArea.h"
#include "pso/ui/window/TWindowMessage.h"
#include "pso/ui/window/TWindowMenu.h"
#include "pso/ui/city/TCheckRoomSequence.h"
#include "pso/ui/city/THunterGuildSeqOffline.h"
#include "pso/ui/window/TWindowSubComCard.h"
#include "pso/system/task/TObject.h"
#include "pso/system/task/TMainTask.h"
#include "pso/player/PlayerCommands.h"
#include "pso/system/ControllerInputState.h"
#include "pso/ui/Language.h"
#include "pso/object/base/TObjMotion.h"

#include "pso/object/container/TObjContainerBase.h"
#include "pso/system/ControllerInput.h"
#include "pso/ui/hud/TRaderMapCore.h"
#include "pso/object/base/TObjBase.h"
#include "pso/player/PlayerSlots.h"
#include "pso/network/client_id.h"
#include "pso/camera/TCameraCtrl.h"
#include "pso/map/area/AreaScene.h"
#include "pso/boss/volopt/TObjVoloptCage.h"
#include "pso/object/base/TObjCharaHelpers.h"
#include "pso/ui/frontend/TAdSinglePlyChrSelectGC_CardSequence.h"
#include "pso/map/FloorPopulation.h"
#include "pso/ui/keyboard/SystemBootInit.h"
#include "pso/ui/window/WindowLayout.h"
#include <dolphin/os/OSTime.h>
#include "pso/quest/QuestOpcodeHandlers.h"
#include "pso/item/FloorItemSync.h"
#include "pso/object/TDeadSpot.h"
#include "pso/ui/window/TWindowComCardFollower.h"
#include "pso/render/ScreenSpriteDraw.h"
#include "pso/audio/MusicControl.h"
#include "pso/object/base/EntityId.h"
#include "ArrayCount.h"

TPlayerBattleCtrl4P *TPlayerBattleCtrl4P::instance;
extern const char *TPlayerBattleCtrl4P_player_name_formats[];
s32 TPlayerBattleCtrl4P::reload_ready;
BattleRanking split_screen_battle_rankings[4];
char team_matchup_message_buffer[256];
typedef void (TPlayerBattleCtrl4P::*BattleAction)();
s32 lbl_805D6AB0;
// Japanese text (shift-JIS)
const char *TPlayerBattleCtrl4P::japanese_messages[7] = {
    "\x82\xE0\x82\xA4\x88\xEA\x93\x78\x81\x41\x93\xAF\x82\xB6\x83\x8B\x81\x5B\x83\x8B\x82\xC5\n\x8C\x88\x93\xAC\x82\xF0"
    "\x8D\x73\x82\xA2\x82\xDC\x82\xB7\x82\xA9\x81\x48", // もう一度、同じルールで 決闘を行いますか？
    "\x82\xCD\x82\xA2",                                 // はい
    "\x82\xA2\x82\xA2\x82\xA6",                         // いいえ
    "\x8F\x49\x97\xB9\x82\xB7\x82\xE9",                 // 終了する
    "\x91\xBC\x82\xCC\x90\x6C\x82\xC6\x82\xCC\x89\xF1\x90\xFC\x82\xAA\n\x82\xAB\x82\xEA\x82\xDC\x82\xB5\x82\xBD\n\x8E"
    "\x8E\x8D\x87\x8C\x8B\x89\xCA\x82\xCD\x96\xB3\x8C\xF8\x82\xC6\x82\xB5\x82\xDC\x82\xB7\n\n\x83\x72\x83\x57\x83\x85"
    "\x83\x41\x83\x8B\x83\x8D\x83\x72\x81\x5B\x82\xD6\n\x93\x5D\x91\x97\x82\xB5\x82\xDC\x82\xB7\x81\x42\nPress start "
    "button.", // 他の人との回線が きれました 試合結果は無効とします  ビジュアルロビーへ 転送します。 Press start button.
    "\x91\xBC\x82\xCC\x90\x6C\x82\xC6\x82\xCC\x89\xF1\x90\xFC\x82\xAA\n\x82\xAB\x82\xEA\x82\xDC\x82\xB5\x82\xBD\n\n\x83"
    "\x72\x83\x57\x83\x85\x83\x41\x83\x8B\x83\x8D\x83\x72\x81\x5B\x82\xD6\n\x93\x5D\x91\x97\x82\xB5\x82\xDC\x82\xB7\x81"
    "\x42\nPress start button.", // 他の人との回線が きれました  ビジュアルロビーへ 転送します。 Press start button.
    "\x8D\xA1\x89\xF1\x82\xCD\x83\x60\x81\x5B\x83\x80\x90\xED\x82\xC5\x82\xB7\x81\x42\n\x82\x60\x83\x60\x81\x5B\x83\x80"
    "\n  %s\n  %s\n\x82\x61\x83\x60\x81\x5B\x83\x80\n  %s\n  %s\n", // 今回はチーム戦です。 Ａチーム   %s   %s Ｂチーム   %s   %s
};
const char *TPlayerBattleCtrl4P::english_messages[7] = {
    "Do you want to \nfight the same\nrules?",
    "Yes",
    "No",
    "Exit",
    "I'm sorry that you \nweren't able to do \nit. Please try again.\n\nTransporting to the \nvisual lobby.\nPress "
    "start button.",
    "I'm sorry that you \nweren't able to do \nit. Please try again.\n\nTransporting to the \nvisual lobby.\nPress "
    "start button.",
    "Team battle ok.\nA-TEAM\n  %s\n  %s\nB-TEAM\n  %s\n  %s\n",
};

const char *TPlayerBattleCtrl4P::class_name = "TPlayerBattleCtrl4P";

void TPlayerBattleCtrl4P::init_instance_with_text(BattleRules *rules, const char *text) {
    if (instance == NULL) {
        new TPlayerBattleCtrl4P(tl_00);
    }
    if (instance != NULL) {
        strncpy(instance->intro_text, text, sizeof(instance->intro_text));
        instance->rule_data = rules;
    }
}

TPlayerBattleCtrl4P::TPlayerBattleCtrl4P(TObject *parent) : TObject(parent) {
    s32 i;
    const char **p;

    m_name = class_name;
    set_split_screen_battle_phase(BATTLE_4P_PHASE_INITIALIZE);
    this->intro_window = 0;
    this->menu_window = 0;
    clear_player_windows();
    p = english_messages;
    if (current_language == LANGUAGE_JAPANESE) {
        p = japanese_messages;
    }
    this->message_table = p;
    for (i = 0; i < 4; i++) {
        TObjPlayer *pl = get_player_by_client_id(i);
        if (pl != NULL) {
            pl->export_character_data(TAdSinglePlyChrSelectGC::get_char_index((u32)i));
        }
    }
    instance = this;
    this->rule_data = 0;
}

TPlayerBattleCtrl4P::~TPlayerBattleCtrl4P() {
    if (intro_window != NULL) {
        intro_window->close();
        intro_window = NULL;
    }
    if (menu_window != NULL) {
        menu_window->close();
        menu_window = NULL;
    }
    close_player_windows();
    instance = 0;
}

void TPlayerBattleCtrl4P::run_task() {
    static BattleAction tbl[BATTLE_4P_PHASE_COUNT] = {
        &TPlayerBattleCtrl4P::initialize_battle,   &TPlayerBattleCtrl4P::update_intro_phase,
        &TPlayerBattleCtrl4P::update_battle_phase, &TPlayerBattleCtrl4P::update_results_phase,
        &TPlayerBattleCtrl4P::update_return_phase, &TPlayerBattleCtrl4P::update_reload_phase
    };
    (this->*tbl[phase])();
}

void TPlayerBattleCtrl4P::initialize_battle() {
    init_battle();
    set_split_screen_battle_phase(BATTLE_4P_PHASE_INTRO);
}

void TPlayerBattleCtrl4P::update_intro_phase() {
    static BattleAction tbl[BATTLE_4P_INTRO_STEP_COUNT] = {
        &TPlayerBattleCtrl4P::open_intro_window,           &TPlayerBattleCtrl4P::show_intro_text,
        &TPlayerBattleCtrl4P::wait_for_intro_text,         &TPlayerBattleCtrl4P::show_team_matchup,
        &TPlayerBattleCtrl4P::wait_for_team_matchup,       &TPlayerBattleCtrl4P::begin_ready_wait,
        &TPlayerBattleCtrl4P::update_ready_wait,           &TPlayerBattleCtrl4P::wait_for_start_countdown,
        &TPlayerBattleCtrl4P::close_intro_and_start_battle
    };
    (this->*tbl[phase_state])();
}

void TPlayerBattleCtrl4P::update_battle_phase() {
    static BattleAction tbl[BATTLE_4P_BATTLE_STEP_COUNT] = { &TPlayerBattleCtrl4P::start_battle,
                                                             &TPlayerBattleCtrl4P::update_battle_time_and_rankings };
    (this->*tbl[phase_state])();
}

void TPlayerBattleCtrl4P::update_results_phase() {
    static BattleAction tbl[BATTLE_4P_RESULTS_STEP_COUNT] = { &TPlayerBattleCtrl4P::begin_battle_results,
                                                              &TPlayerBattleCtrl4P::wait_after_battle_end,
                                                              &TPlayerBattleCtrl4P::wait_before_recording_results,
                                                              &TPlayerBattleCtrl4P::open_result_windows,
                                                              &TPlayerBattleCtrl4P::wait_for_result_window_close,
                                                              &TPlayerBattleCtrl4P::update_rematch_menu,
                                                              &TPlayerBattleCtrl4P::close_rematch_menu,
                                                              &TPlayerBattleCtrl4P::wait_for_rematch_menu_button,
                                                              &TPlayerBattleCtrl4P::record_battle_results_after_delay,
                                                              &TPlayerBattleCtrl4P::close_battle_results };
    (this->*tbl[phase_state])();
}

void TPlayerBattleCtrl4P::update_return_phase() {
    static BattleAction tbl[BATTLE_4P_RETURN_STEP_COUNT] = { &TPlayerBattleCtrl4P::return_to_hunters_guild,
                                                             &TPlayerBattleCtrl4P::idle_return_step1,
                                                             &TPlayerBattleCtrl4P::idle_return_step2 };
    (this->*tbl[phase_state])();
}

void TPlayerBattleCtrl4P::update_reload_phase() {
    static BattleAction tbl[BATTLE_4P_RELOAD_STEP_COUNT] = { &TPlayerBattleCtrl4P::begin_battle_reload,
                                                             &TPlayerBattleCtrl4P::begin_battle_reload_fade,
                                                             &TPlayerBattleCtrl4P::finish_battle_reload,
                                                             &TPlayerBattleCtrl4P::idle_reload_done };
    (this->*tbl[phase_state])();
}

const char *TPlayerBattleCtrl4P_player_name_formats[4] = {
    "1st",
    "2nd",
    "3rd",
    "4th",
};

void TPlayerBattleCtrl4P::open_intro_window() {
    if (this->intro_window == NULL) {
        BattleIntroWindowSize size = { 328.0f, 166.0f };
        this->intro_window = TWindowMessage::create(get_window_layout_position(82), (const f32 *)(&size), 1);
    }
    lbl_805D6AB0 = 0;
    set_phase_state(BATTLE_4P_SHOW_INTRO_TEXT);
}

void TPlayerBattleCtrl4P::show_intro_text() {
    if (this->intro_window != NULL) {
        this->intro_window->append_line(intro_text, 0x80);
    }
    this->frame_timer = 240;
    set_phase_state(BATTLE_4P_WAIT_FOR_INTRO_TEXT);
}

void TPlayerBattleCtrl4P::wait_for_intro_text() {
    if (--frame_timer <= 0) {
        if (lobby_rule_settings.get_is_teams() == 1) {
            set_phase_state(BATTLE_4P_SHOW_TEAM_MATCHUP);
            return;
        }
        set_phase_state(BATTLE_4P_BEGIN_READY_WAIT);
    }
}

void TPlayerBattleCtrl4P::show_team_matchup() {
    BattleTeamTotals cnt = { 0, 0 };
    char names[4][16];
    s32 i;
    s32 team;
    TObjPlayer *p;
    for (i = 0; i < ARRAY_COUNT(names); i++) {
        names[i][0] = 0;
    }
    for (i = 0; i < ARRAY_COUNT(player_teams); i++) {
        p = get_player_by_client_id(i);
        if (p != NULL) {
            team = player_teams[i] != 1 ? 1 : 0;
            if (cnt.team[team] < 2) {
                strncpy(names[team * 2 + cnt.team[team]], p->get_name(), sizeof(names[0]));
                cnt.team[team]++;
            }
        }
    }
    sprintf(team_matchup_message_buffer, message_table[6], names[0], names[1], names[2], names[3]);
    intro_window->append_line(team_matchup_message_buffer, 0x80);
    frame_timer = 240;
    set_phase_state(BATTLE_4P_WAIT_FOR_TEAM_MATCHUP);
}

void TPlayerBattleCtrl4P::wait_for_team_matchup() {
    if (--frame_timer <= 0) {
        set_phase_state(BATTLE_4P_BEGIN_READY_WAIT);
    }
}

void TPlayerBattleCtrl4P::begin_ready_wait() {
    ready_timer = 900;
    set_phase_state(BATTLE_4P_UPDATE_READY_WAIT);
}

void TPlayerBattleCtrl4P::update_ready_wait() {
    ready_timer = (ready_timer - 1);
    if (check_all_players_flag() || ((s32)ready_timer >= 0)) {
        if (this->intro_window != NULL) {
            this->intro_window->close();
            this->intro_window = 0U;
            new TDuelEffectCtrl(this, DUEL_EFFECT_START_COUNTDOWN);
            frame_timer = 150;
            set_phase_state(BATTLE_4P_WAIT_FOR_START_COUNTDOWN);
        }
    }
}

void TPlayerBattleCtrl4P::wait_for_start_countdown() {
    if (--frame_timer <= 0) {
        set_phase_state(BATTLE_4P_CLOSE_INTRO_AND_START_BATTLE);
    }
}

void TPlayerBattleCtrl4P::close_intro_and_start_battle() {
    TWindowMessage *intro_window = this->intro_window;
    if (intro_window != 0U) {
        intro_window->close();
        this->intro_window = 0U;
    }
    set_split_screen_battle_phase(BATTLE_4P_PHASE_BATTLE);
}

void TPlayerBattleCtrl4P::start_battle() {
    start_duel();
    set_phase_state(BATTLE_4P_UPDATE_BATTLE_TIME_AND_RANKINGS);
}

void TPlayerBattleCtrl4P::update_battle_time_and_rankings() {
    s32 secs;
    s32 r;
    secs = OSTicksToSeconds(OSGetTime() - battle_start_ticks);
    r = battle_duration - secs;
    remaining_seconds = r > 0 ? r : 0;
    TWindowCtrl::set_timer_window_time(remaining_seconds);
    if (remaining_seconds == 0) {
        set_split_screen_battle_phase(BATTLE_4P_PHASE_RESULTS);
        return;
    }
    if (is_battle_decided()) {
        if (--result_confirm_timer <= 0) {
            set_split_screen_battle_phase(BATTLE_4P_PHASE_RESULTS);
        }
    } else {
        result_confirm_timer = 300;
    }
    update_timed_events(secs);
    if (--player_refresh_timer <= 0) {
        update_player_alive_flags();
        player_refresh_timer = 90;
    }
    calculate_rankings();
}

void TPlayerBattleCtrl4P::begin_battle_results() {
    s32 i;
    TObjPlayer *p;
    update();
    new TDuelEffectCtrl(this, DUEL_EFFECT_END);
    frame_timer = 30;
    TWindowCtrl::close_timer_window();
    for (i = 0; i < 4; i++) {
        hold_player(i, 1);
    }
    for (i = 0; i < 4; i++) {
        p = get_player_by_client_id(i);
        if (p != NULL) {
            p->protection.set_frames(3600);
        }
    }
    update_all_players();
    set_phase_state(BATTLE_4P_WAIT_AFTER_BATTLE_END);
}

void TPlayerBattleCtrl4P::wait_after_battle_end() {
    update_all_players();
    if (--frame_timer <= 0) {
        frame_timer = 90;
        set_phase_state(BATTLE_4P_WAIT_BEFORE_RECORDING_RESULTS);
    }
}

void TPlayerBattleCtrl4P::wait_before_recording_results() {
    update_all_players();
    if (--frame_timer <= 0) {
        ready_timer = 30;
        set_phase_state(BATTLE_4P_RECORD_BATTLE_RESULTS_AFTER_DELAY);
    }
}

void TPlayerBattleCtrl4P::open_result_windows() {
    s32 i;
    TObjPlayer *player;

    close_player_windows();
    create_result_windows();
    for (i = 0; i < 4; i++) {
        player = get_player_by_client_id(i);
        if (player != NULL) {
            if (!player->check_player_flag1()) {
                hold_player(i, 1);
            }
            player->release_attached_resource();
        }
    }
    set_phase_state(BATTLE_4P_WAIT_FOR_RESULT_WINDOW_CLOSE);
}

void TPlayerBattleCtrl4P::wait_for_result_window_close() {
    if (close_windows_on_button() != 0) {
        close_player_windows();
        update_players();
        set_phase_state(BATTLE_4P_UPDATE_REMATCH_MENU);
    }
}

void TPlayerBattleCtrl4P::update_rematch_menu() {
    static const BattleIntroWindowSize size = { 216.0f, 84.0f };
    if (!TWindowCtrl::has_player_active_menu(local_client_id)) {
        if (intro_window == NULL) {
            intro_window = TWindowMessage::create(get_window_layout_position(83), (const f32 *)(&size), 1);
            if (intro_window != NULL) {
                intro_window->append_line(message_table[0], 0x80);
            }
        }
        if (menu_window == NULL) {
            menu_window = create_window_menu_default(get_window_layout_position(84), 2);
            menu_window->add_text_entry(message_table[1], 6, BATTLE_REMATCH_YES);
            menu_window->add_text_entry(message_table[3], 6, BATTLE_REMATCH_EXIT);
            menu_window->calc_window_size();
            menu_window->align_menu_entry_positions();
            menu_window->set_ready_flag();
        }
        if (menu_window != NULL) {
            if (menu_window->is_decided()) {
                switch (menu_window->get_selected_value()) {
                case BATTLE_REMATCH_YES:
                    shuffle_order();
                    break;
                case BATTLE_REMATCH_NO:
                    break;
                case BATTLE_REMATCH_EXIT:
                    set_split_screen_battle_phase(BATTLE_4P_PHASE_RETURN);
                    break;
                }
            } else {
                menu_window->is_cancelled();
            }
        }
    }
}

void TPlayerBattleCtrl4P::close_rematch_menu() {
    s32 i;
    TObjPlayer *player;

    if (intro_window != NULL) {
        intro_window->close();
        intro_window = NULL;
    }
    if (menu_window != NULL) {
        menu_window->close();
        menu_window = NULL;
    }
    for (i = 0; i < 4; i++) {
        player = get_player_by_client_id(i);
        if (player != NULL && player->check_player_flag1()) {
            release_player(i, 1);
        }
    }
    set_phase_state(BATTLE_4P_WAIT_FOR_REMATCH_MENU_BUTTON);
}

void TPlayerBattleCtrl4P::wait_for_rematch_menu_button() {
    TObjPlayer *player = get_player_by_client_id(local_client_id);
    if ((player != NULL) && !player->is_controls_locked() &&
        test_pressed_buttons_packed(&controller_input_state.controllers[0], BUTTON_B | BUTTON_A)) {
        set_phase_state(BATTLE_4P_UPDATE_REMATCH_MENU);
    }
}

void TPlayerBattleCtrl4P::record_battle_results_after_delay() {
    update_all_players();
    ready_timer--;
    if ((set_state() != 0) || ((s32)ready_timer <= 0)) {
        reset_score_counters();
        calculate_rankings();
        record_results();
        if ((s32)split_screen_battle_rankings[0].client_id == (s32)local_client_id) {
            notify_lobby("win.adx", 150);
        } else {
            notify_lobby("lose.adx", 150);
        }
        set_phase_state(BATTLE_4P_OPEN_RESULT_WINDOWS);
    }
}

void TPlayerBattleCtrl4P::close_battle_results() {
    s32 i;
    TObjBase *p;
    if (intro_window != NULL) {
        intro_window->close();
        intro_window = NULL;
    }
    if (menu_window != NULL) {
        menu_window->close();
        menu_window = NULL;
    }
    close_player_windows();
    for (i = 0; i < 4; i++) {
        p = get_player_by_client_id(i);
        if (p != 0) {
            obj_clear_flag30_20000(p);
        }
    }
    TWindowCtrl::close_timer_window();
    for (i = 0; i < 4; i++) {
        hold_player(i, 1);
    }
}

void TPlayerBattleCtrl4P::begin_battle_reload() {
    s32 i;
    TObjPlayer *player;

    i = 0;
    do {
        player = get_player_by_client_id(i);
        if (player != NULL) {
            send_impose_hold(player, -1);
        }
        i += 1;
    } while (i < 4);
    frame_timer = 15;
    set_phase_state(BATTLE_4P_BEGIN_BATTLE_RELOAD_FADE);
}

void TPlayerBattleCtrl4P::begin_battle_reload_fade() {
    if (--this->frame_timer <= 0) {
        destroy_current_floor_objects();
        reset_map();
        if (quest_mission_manager != NULL) {
            TQuestThread::clear_buffer(quest_mission_manager);
        }
        stop_audio_streams();
        reload_ready = 0;
        init_fadeout_state(TPlayerBattleCtrl4P::init);
        set_phase_state(BATTLE_4P_FINISH_BATTLE_RELOAD);
    }
}

void TPlayerBattleCtrl4P::finish_battle_reload() {
    if (reload_ready != 0) {
        reset_players();
        TLobby::set_fade_params(TPlayerBattleCtrl4P::reset_ctrl_to_default);
        set_phase_state(BATTLE_4P_IDLE_RELOAD_DONE);
    }
}

void TPlayerBattleCtrl4P::idle_reload_done() {}

void TPlayerBattleCtrl4P::return_to_hunters_guild() {
    new TScreenFadeOut(tl_00, TPlayerBattleCtrl4P::reset_random_enemies_mode);
    queue_destruction();
}

void TPlayerBattleCtrl4P::reset_random_enemies_mode(TObject *) {
    TLobby::clear_counter();
    quest_source = QUEST_SOURCE_NONE;
    set_keyboard_input_flag();
    lobby_rule_settings.reset_settings_to_default();
}

void TPlayerBattleCtrl4P::idle_return_step1() {}

void TPlayerBattleCtrl4P::idle_return_step2() {}

void TPlayerBattleCtrl4P::init_battle() {
    s32 j;
    s32 i;
    TObjPlayer *p;
    battle_duration = get_time_limit();
    TWindowCtrl::create_alt_timer();
    TWindowCtrl::set_timer_window_time(battle_duration);
    TOMineTrap::destroy_matching_traps();
    this->apply_rule_configuration(1);
    for (i = 0; i < 4; i++) {
        hold_player(i, 1);
        p = get_player_by_client_id(i);
        if (p != 0) {
            obj_set_flag_20000(p);
            p->battle_score.damage_given.reset();
            p->battle_score.damage_taken.reset();
            p->battle_score.kills.reset();
            p->battle_score.deaths.reset();
            p->battle_score.meseta.reset();
            p->battle_score.slots.set_score(0);
        }
    }
    player_refresh_timer = 90;
    calculate_rankings();
    for (j = 0; j < ARRAY_COUNT(player_active); j++) {
        player_active[j] = 1;
    }
}

void TPlayerBattleCtrl4P::start_duel() {
    s32 i;
    s32 j;
    TObjBase *p;
    const char *name;
    s32 st;
    start_duel_stub_a(4);
    start_duel_stub_b();
    battle_start_ticks = OSGetTime();
    for (i = 0; i < 4; i++) {
        release_player(i, 1);
        p = get_player_by_client_id(i);
        if (p != 0) {
            obj_clear_flag30_20000(p);
        }
    }
    this->reset_score_counters();
    name = get_current_floor_area() == AREA_BATTLE1 ? "duel1.adx" : "duel2.adx";
    new TDelayedAreaMusic(this, name, 45);
    for (j = 0; j < ARRAY_COUNT(timed_event_flags); j++) {
        timed_event_flags[j] = 1;
        if (battle_event_second_table[j] == 0) {
            timed_event_flags[j] = 0;
        }
    }
    battle_ctrl_default = battle_ctrl_default_value;
}

void TPlayerBattleCtrl4P::update() {
    s32 i;
    s32 j;
    TObjPlayer *player;

    refresh_alive_flags();
    i = 0;
    do {
        TObjPlayer *p = get_player_by_client_id(i);
        if (p != NULL) {
            obj_set_flag_20000(p);
        }
        i += 1;
    } while (i < 4);
    queue_destroy_event_descendants(tl_01);
    TQuestThread::destroy_all_in(tl_00);
    mark_floor_enemies_dead();
    destroy_floor_decoration_objects();
    j = 0;
    do {
        player = get_player_by_client_id(j);
        if (player != NULL) {
            player->trap_counts.clear();
        }
        j += 1;
    } while (j < 4);
}

void TPlayerBattleCtrl4P::shuffle_order() {
    s32 order[4];
    s32 i;
    s32 a;
    s32 b;
    s32 t;
    for (i = 0; i < ARRAY_COUNT(order); i++) {
        order[i] = i;
    }
    for (i = 0; i < 30; i++) {
        a = (s32)((f32)ARRAY_COUNT(order) * ((1.0f / 32768.0f) * (f32)rand()));
        b = (s32)((f32)ARRAY_COUNT(order) * ((1.0f / 32768.0f) * (f32)rand()));
        if (a != b) {
            t = order[a];
            order[a] = order[b];
            order[b] = t;
        }
    }
    for (i = 0; i < ARRAY_COUNT(player_order); i++) {
        player_order[i] = order[i];
    }
    if (this->intro_window != NULL) {
        this->intro_window->close();
        this->intro_window = NULL;
    }
    if (this->menu_window != NULL) {
        ((TWindowBase *)this->menu_window)->close();
        this->menu_window = NULL;
    }
    close_player_windows();
    set_split_screen_battle_phase(BATTLE_4P_PHASE_RELOAD);
}

void TPlayerBattleCtrl4P::reset_players() {
    s32 i;
    TObjPlayer *p;
    init_scene_objects();
    for (i = 0; i < 4; i++) {
        p = reinterpret_cast<TObjPlayer *>(get_player_by_client_id(i));
        if (p != 0) {
            p->send_selected_spawn_position(player_order[p->get_entity_id()]);
            reset_cameras_to_actor(p, 0);
        }
    }
    destroy_dead_spots(tl_05);
    TBattleProximitySound::destroy();
}

void TPlayerBattleCtrl4P::destroy_dead_spots(TObject *parent) {
    TObject *child = parent->m_down;
    TObject *cur;
    while (parent->m_down != NULL && child != NULL) {
        cur = child;
        child = cur->m_next;
        if (cur->check_value_equals(dead_spot_class_name)) {
            cur->queue_destruction();
        } else {
            destroy_dead_spots(cur);
        }
    }
}

void TPlayerBattleCtrl4P::update_all_players() {
    s32 i;
    TObjPlayer *p;

    i = 0;
    do {
        if ((p = get_player_by_client_id(i)) != NULL) {
            p->release_attached_resource();
        }
        i += 1;
    } while (i < 4);
}

void TPlayerBattleCtrl4P::set_split_screen_battle_phase(s32 phase) {
    this->phase = phase;
    this->phase_state = 0;
}

void TPlayerBattleCtrl4P::set_phase_state(s32 state) {
    this->phase_state = state;
}

s32 TPlayerBattleCtrl4P::get_time_limit() {
    return rule_data->time_limit * 60;
}

#pragma push

#pragma opt_lifetimes off

void TPlayerBattleCtrl4P::apply_rule_configuration(s32 use_rules) {
    s32 w;
    s32 i;
    s32 flag;
    s32 t;
    s32 j;
    TObjPlayer *p;
    lobby_rule_settings.reset_settings_to_default();
    if (use_rules != 0) {
        lobby_rule_settings.set_tech_disk_mode(rule_data->tech_disk_mode);
        lobby_rule_settings.set_weapon_and_armor_mode(rule_data->weapon_and_armor_mode);
        lobby_rule_settings.set_mag_mode(rule_data->mag_mode);
        lobby_rule_settings.set_tool_mode(rule_data->tool_mode);
        lobby_rule_settings.set_trap_mode(rule_data->trap_mode);
        lobby_rule_settings.set_unused_F817(rule_data->unused_F817);
        lobby_rule_settings.set_respawn_mode(rule_data->respawn_mode);
        lobby_rule_settings.set_replace_char(rule_data->replace_char);
        lobby_rule_settings.set_drop_weapon(rule_data->drop_weapon);
        lobby_rule_settings.set_hide_target_reticle(rule_data->hide_target_reticle);
        lobby_rule_settings.set_meseta_mode(rule_data->meseta_mode);
        lobby_rule_settings.set_death_level_up(rule_data->death_level_up);
        for (i = 0; i < ARRAY_COUNT(rule_data->trap_counts); i++) {
            lobby_rule_settings.set_rule_slot_clamped(rule_data->trap_counts[i], i);
        }
        lobby_rule_settings.set_enable_sonar(rule_data->enable_sonar);
        lobby_rule_settings.set_sonar_count(rule_data->sonar_count);
        lobby_rule_settings.set_forbid_scape_dolls(rule_data->forbid_scape_dolls);
        lobby_rule_settings.set_lives((u8)rule_data->lives);
        lobby_rule_settings.set_max_tech_level((u8)rule_data->max_tech_level);
        lobby_rule_settings.set_char_level((s16)rule_data->char_level);
        lobby_rule_settings.set_time_limit(rule_data->time_limit);
        lobby_rule_settings.set_death_tech_level_up((u8)rule_data->death_tech_level_up);
        flag = 0;
        if ((((s32)rule_data->is_teams) == 1) && (TLobby::get_game_mode() == 4)) {
            t = 1;
            for (j = 0; j < ARRAY_COUNT(player_teams); j++) {
                p = get_player_by_client_id(j);
                if (p != 0) {
                    t = 1 - t;
                    w = 2;
                    if (t != 0) {
                        w = 1;
                    }
                    s32 &team = player_teams[j];
                    team = w;
                    p->pk_state.set_team(team);
                } else {
                    player_teams[j] = -1;
                }
            }
            flag = 1;
        }
        lobby_rule_settings.set_is_teams((u8)(flag != 0));
        for (j = 0; j < 4; j++) {
            p = get_player_by_client_id(j);
            if (p != 0) {
                p->battle_score.damage_given.set_bonus_weight(battle_player_give_damage_score);
                p->battle_score.damage_given.set_normal_weight(battle_enemy_give_damage_score);
                p->battle_score.damage_taken.set_bonus_weight(battle_player_take_damage_score);
                p->battle_score.damage_taken.set_normal_weight(battle_enemy_take_damage_score);
                p->battle_score.kills.set_bonus_weight(battle_player_kill_score);
                p->battle_score.kills.set_normal_weight(battle_enemy_kill_score);
                p->battle_score.deaths.set_bonus_weight(battle_player_death_score);
                p->battle_score.deaths.set_normal_weight(battle_enemy_death_score);
                p->battle_score.meseta.set_bonus_weight(battle_meseta_score);
                p->battle_score.meseta.set_normal_weight(battle_meseta_score);
            }
        }
        lobby_rule_settings.set_section_id(1);
    }
    for (j = 0; j < 4; j++) {
        if (get_player_by_client_id(j) != NULL) {
            apply_battle_rules_to_players();
        }
    }
}

#pragma pop

void TPlayerBattleCtrl4P::hold_player(u16 client_id, s32 hold_input) {
    s32 id;
    TObjPlayer *player;

    id = client_id;
    player = get_player_by_client_id(id);
    if (player != NULL) {
        send_impose_hold(player, -1);
    }
    if (hold_input != 0) {
        TWindowCtrl::begin_client_keyboard_hold(id);
        request_active_window_close();
        TWindowCtrl::suppress_slot(id);
    }
}

s32 TPlayerBattleCtrl4P::calculate_rankings() {
    s32 n;
    s32 i;
    s32 j;
    TObjPlayer *p;
    s32 rank;
    s32 m;
    s32 k;
    for (k = 0; k < ARRAY_COUNT(split_screen_battle_rankings); k++) {
        split_screen_battle_rankings[k].client_id = NO_ENTITY_ID;
        split_screen_battle_rankings[k].place = 0;
        split_screen_battle_rankings[k].score = 0;
    }
    n = 0;
    if (lobby_rule_settings.get_is_teams() == 1) {
        BattleTeamTotals team = { 0, 0 };
        for (k = 0; k < 4; k++) {
            p = get_player_by_client_id(k);
            if (p != 0) {
                s32 t = p->pk_state.get_team() != 1 ? 1 : 0;
                team.team[t] += p->battle_score.slots.get_score();
            }
        }
        for (k = 0; k < 4; k++) {
            p = get_player_by_client_id(k);
            if (p != 0) {
                split_screen_battle_rankings[n].client_id = p->get_entity_id();
                split_screen_battle_rankings[n].score = team.team[p->pk_state.get_team() != 1 ? 1 : 0];
                n++;
            }
        }
    } else {
        for (k = 0; k < 4; k++) {
            p = get_player_by_client_id(k);
            if (p != 0) {
                split_screen_battle_rankings[n].client_id = p->get_entity_id();
                split_screen_battle_rankings[n].score = p->battle_score.slots.get_score();
                n++;
            }
        }
        if (n <= 1) {
            return 0;
        }
    }
    for (i = 0; i < n - 1; i++) {
        if (split_screen_battle_rankings[i].client_id != NO_ENTITY_ID) {
            for (j = i + 1; j < n; j++) {
                if (split_screen_battle_rankings[j].client_id != NO_ENTITY_ID &&
                    split_screen_battle_rankings[i].score < split_screen_battle_rankings[j].score) {
                    BattleRanking tmp = split_screen_battle_rankings[i];
                    copy_battle_ranking(&split_screen_battle_rankings[i], &split_screen_battle_rankings[j]);
                    copy_battle_ranking(&split_screen_battle_rankings[j], &tmp);
                }
            }
        }
    }
    rank = 0;
    for (m = 0; m < n; m++) {
        split_screen_battle_rankings[m].place = rank;
        if (m < n - 1 && split_screen_battle_rankings[m].score != split_screen_battle_rankings[m + 1].score) {
            rank = m + 1;
        }
    }
    return 1;
}

s32 TPlayerBattleCtrl4P::check_all_players_flag() {
    s32 client_id;
    TObjPlayer *player;

    for (client_id = 0; client_id < 4; client_id++) {
        player = get_player_by_client_id(client_id);
        if (player != NULL && player->test_actor_flags(ACTOR_FLAG_HIDDEN)) {
            return 0;
        }
    }
    return 1;
}

void TPlayerBattleCtrl4P::release_player(u16 client_id, s32 release_input) {
    TObjPlayer *player;
    if ((player = get_player_by_client_id(client_id)) != NULL) {
        send_release_hold(player);
    }
    if (release_input != 0) {
        TWindowCtrl::end_client_keyboard_hold(client_id);
        TWindowCtrl::clear_flag();
        TWindowCtrl::unsuppress_slot(client_id);
    }
}

s32 TPlayerBattleCtrl4P::is_battle_decided() {
    s32 count = 0;
    s32 i = 0;
    s32 ok;
    s32 team;
    TObjPlayer *p;
    BattleTeamTotals seen = { 0, 0 };
    do {
        p = get_player_by_client_id(i);
        if (p != NULL) {
            ok = 1;
            if (player_active[i] == 0) {
                ok = 0;
            } else if (p->actorFlags & ACTOR_FLAG_DEAD) {
                if (lobby_rule_settings.get_respawn_mode() == RESPAWN_MODE_FORBID) {
                    ok = 0;
                } else if (lobby_rule_settings.get_respawn_mode() == RESPAWN_MODE_LIMIT_LIVES &&
                           p->battle_score.get_timer() == 0) {
                    ok = 0;
                }
            }
            if (ok != 0) {
                count++;
                if (lobby_rule_settings.get_is_teams() == 1) {
                    team = p->pk_state.get_team() - 1;
                    if (team >= 0 && team < 2) {
                        seen.team[team] = 1;
                    }
                }
            }
        }
        i++;
    } while (i < ARRAY_COUNT(player_active));
    if (lobby_rule_settings.get_is_teams() == 1 && (seen.team[0] == 0 || seen.team[1] == 0)) {
        return (u8)(1);
    }
    return (u8)(count <= 1);
}

void TPlayerBattleCtrl4P::update_timed_events(s32 frames) {
    s32 i;
    switch (timed_event_state) {
    case BATTLE_TIMED_EVENT_WAIT:
        if (local_client_id == designated_client_id) {
            for (i = 0; i < ARRAY_COUNT(timed_event_flags); i++) {
                if (timed_event_flags[i] != 0 && frames / 60 == battle_event_second_table[i]) {
                    timed_event_flags[i] = 0;
                    request_timed_event();
                }
            }
        }
        break;
    case BATTLE_TIMED_EVENT_COLLECT_SCORES:
        set_state();
        break;
    case BATTLE_TIMED_EVENT_SHOW_SCORES:
        start_match();
        break;
    }
}

void TPlayerBattleCtrl4P::request_timed_event() {
    timed_event_state = BATTLE_TIMED_EVENT_COLLECT_SCORES;
}

// start_match loads each of its strings with its own lis/addi (no pooled .rodata base).
#pragma pool_data off

void TPlayerBattleCtrl4P::start_match() {
    char buf[64];
    BattleRanking *e;
    s32 i;
    TObjPlayer *p;
    reset_score_counters();
    calculate_rankings();
    TWindowCtrl::append_message_all("SCORE", 512);
    for (i = 0; i < ARRAY_COUNT(split_screen_battle_rankings); i++) {
        e = &split_screen_battle_rankings[i];
        p = get_player_by_client_id(e->client_id);
        if (p != 0) {
            sprintf(buf, "%s %s", TPlayerBattleCtrl4P_player_name_formats[e->place], p->get_name());
            TWindowCtrl::append_message_all(buf, 512);
        }
    }
    notify_lobby("start.adx", 60);
}

#pragma pool_data reset

void TPlayerBattleCtrl4P::update_players() {
    s32 i;
    TObjPlayer *player;

    i = 0;
    do {
        player = get_player_by_client_id(i);
        if ((player != NULL) && (player->actorFlags & ACTOR_FLAG_DEAD)) {
            player->resurrect();
        }
        i += 1;
    } while (i < 4);
}

s32 TPlayerBattleCtrl4P::set_state() {
    this->timed_event_state = BATTLE_TIMED_EVENT_SHOW_SCORES;
    return 1;
}

void TPlayerBattleCtrl4P::record_results() {
    CharacterSaveRecord *record;
    BattleRanking *rankings;
    s32 i;
    s32 off;
    BattleRanking *entry;
    i = 0;
    rankings = split_screen_battle_rankings;
    off = 0;
    do {
        entry = (BattleRanking *)((u8 *)rankings + off);
        if (get_player_by_client_id(entry->client_id) != NULL) {
            record = get_character_save_record(entry->client_id);
            if (record != NULL) {
                s16 place = entry->place;
                if (!are_split_screen_battle_players_tied()) {
                    switch (place) {
                    case 0: {
                        s32 count = record->split_screen_battle.place_counts[0] + 1;
                        s32 lim = 0xFFFF;
                        if (count < lim)
                            lim = count;
                        record->split_screen_battle.place_counts[0] = lim;
                    } break;
                    case 1: {
                        s32 count = record->split_screen_battle.place_counts[1] + 1;
                        s32 lim = 0xFFFF;
                        if (count < lim)
                            lim = count;
                        record->split_screen_battle.place_counts[1] = lim;
                    } break;
                    case 2: {
                        s32 count = record->split_screen_battle.place_counts[2] + 1;
                        s32 lim = 0xFFFF;
                        if (count < lim)
                            lim = count;
                        record->split_screen_battle.place_counts[2] = lim;
                    } break;
                    case 3: {
                        s32 count = record->split_screen_battle.place_counts[3] + 1;
                        s32 lim = 0xFFFF;
                        if (count < lim)
                            lim = count;
                        record->split_screen_battle.place_counts[3] = lim;
                    } break;
                    }
                }
                {
                    s32 count = record->split_screen_battle.disconnect_count - 1;
                    record->split_screen_battle.disconnect_count = count > 0 ? count : 0;
                }
            }
        }
        i++;
        off += sizeof(BattleRanking);
    } while (i < 4);
    save_active_character_to_card();
}

void TPlayerBattleCtrl4P::reset_score_counters() {
    this->timed_event_state = BATTLE_TIMED_EVENT_WAIT;
    battle_team_report_count = 0;
}

void TPlayerBattleCtrl4P::notify_lobby(const char *file, s32 duration) {
    play_cue_stream_file(file);
    show_duel_result_window(-50, duration);
}

void TPlayerBattleCtrl4P::reset_phase() {
    set_split_screen_battle_phase(BATTLE_4P_PHASE_INITIALIZE);
}

void TPlayerBattleCtrl4P::init() {
    recreate_all_players();
    advance_item_system_generation();
    reload_ready = 1;
}

void TPlayerBattleCtrl4P::reset_ctrl_to_default() {
    TPlayerBattleCtrl4P *ctrl = instance;
    if (ctrl != NULL) {
        ctrl->reset_phase();
    }
}

void TPlayerBattleCtrl4P::refresh_alive_flags() {
    update_player_alive_flags();
}

void TPlayerBattleCtrl4P::update_player_alive_flags() {
    s32 i;
    TObjPlayer *e;
    s32 v;
    for (i = 0; i < ARRAY_COUNT(player_active); i++) {
        e = get_player_by_client_id(i);
        if (e != NULL) {
            calc_battle_score(e);
            v = 1;
            if (e->actorFlags & ACTOR_FLAG_DEAD) {
                if (lobby_rule_settings.get_respawn_mode() == RESPAWN_MODE_FORBID) {
                    v = 0;
                } else if (lobby_rule_settings.get_respawn_mode() == RESPAWN_MODE_LIMIT_LIVES &&
                           e->battle_score.get_timer() == 0) {
                    v = 0;
                }
            }
            player_active[i] = v;
        }
    }
}

s32 TPlayerBattleCtrl4P::calc_battle_score(TObjPlayer *player) {
    f32 score;
    s32 total;

    score = (f32)player->battle_score.damage_given.get_total();
    score -= (f32)player->battle_score.damage_taken.get_total();
    score += (f32)player->battle_score.kills.get_total();
    score -= (f32)player->battle_score.deaths.get_total();
    score += (f32)player->get_actor_meseta() * player->battle_score.meseta.get_bonus_weight();
    total = (s32)score;
    player->battle_score.slots.set_score(total);
    return total;
}

s32 are_split_screen_battle_players_tied(void) {
    BattleRanking *e;
    s32 result;
    s32 i;
    result = 1;
    for (i = 0; i < ARRAY_COUNT(split_screen_battle_rankings); i++) {
        e = &split_screen_battle_rankings[i];
        if (get_player_by_client_id(e->client_id) != NULL && e->place != 0) {
            result = 0;
            break;
        }
    }
    return result;
}

BattleRanking *get_split_screen_battle_rankings(void) {
    return split_screen_battle_rankings;
}

s32 TPlayerBattleCtrl4P::is_battle_mode_active() {
    TPlayerBattleCtrl4P *ctrl = instance;
    if (ctrl != 0) {
        return ctrl->phase == BATTLE_4P_PHASE_INTRO || ctrl->phase == BATTLE_4P_PHASE_BATTLE;
    }
    return 0;
}

void TPlayerBattleCtrl4P::clear_player_windows() {
    s32 i;
    for (i = 0; i < ARRAY_COUNT(player_windows); i++) {
        player_windows[i] = 0;
    }
}

void TPlayerBattleCtrl4P::create_result_windows() {
    for (s32 i = 0; i < ARRAY_COUNT(player_windows); i++) {
        if (get_player_by_client_id(i) != 0) {
            player_windows[i] = new TWindowDuelResult(i);
        }
    }
}

void TPlayerBattleCtrl4P::close_player_windows() {
    s32 i;
    for (i = 0; i < ARRAY_COUNT(player_windows); i++) {
        if (player_windows[i] != 0) {
            player_windows[i]->close();
            player_windows[i] = 0;
        }
    }
}

s32 TPlayerBattleCtrl4P::close_windows_on_button() {
    s32 r = 1;
    s32 i;
    TObjPlayer *p;
    for (i = 0; i < ARRAY_COUNT(player_windows); i++) {
        if ((p = get_player_by_client_id(i)) != NULL) {
            if (player_windows[i] != NULL) {
                if (test_pressed_buttons_packed(&controller_input_state.controllers[p->get_controller_port()],
                                                BUTTON_B)) {
                    player_windows[i]->close();
                    player_windows[i] = 0;
                } else {
                    r = 0;
                }
            }
        }
    }
    return r;
}
