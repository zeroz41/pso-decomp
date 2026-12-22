#include "pso/system/ControllerInput.h"
#include "pso/network/NetworkConnect.h"
#include <string.h>
#include "pso/system/save/CardFileInfo.h"
#include "pso/network/TGameProtocol.h"
#include "pso/network/protocol/packet_classes.h"
#include "pso/quest/TQuestTask.h"
#include "pso/ui/frontend/TAdDrawLineCtrl.h"
#include "pso/system/task/TMainTask.h"
#include "pso/ui/window/TWindowMessage.h"
#include "types.h"
#include <ginja/gjSystem.h>
#include "pso/system/scene/OnlineLobbyScene.h"
#include "pso/player/LocalClientId.h"
#include "pso/map/FloorTransition.h"
#include "pso/system/debug_print.h"
#include "pso/ui/frontend/TAdSinglePlyChrSelectGC.h"
#include "pso/ui/frontend/TAdPlayerLoadGC.h"
#include "pso/ui/frontend/TAdStorySelectGC.h"
#include "pso/system/task/TObject.h"
#include "pso/effect/particle/TParticleCtrl.h"
#include "pso/quest/TQuestVmDownLoadServer.h"
#include "pso/system/scene/TScene.h"
#include "pso/network/TLobby.h"
#include "pso/system/scene/OfflineGameScene.h"
#include "pso/map/AreaEventSet.h"
#include "pso/network/TLobbyAutoReply.h"
#include "pso/quest/challenge/ChallengeMode.h"
#include "pso/network/TProtocol.h"
#include "pso/ui/keyboard/TKeyBoardControl.h"
#include "pso/system/TLoadCtrl.h"
#include "pso/npc/TNpcPlayer.h"
#include "pso/quest/TQuestListOnline.h"
#include "pso/ui/hud/TRaderMapCore.h"
#include "pso/technique/TTecLuker.h"
#include "pso/object/collision/TObjBgmColCtrl.h"
#include "pso/object/door/TObjDoor.h"
#include "pso/ui/frontend/TAdDialingGC.h"
#include "pso/quest/TQuestThread.h"
#include "pso/map/FloorArea.h"
#include "pso/map/TSetManager.h"
#include "pso/map/FloorResourceCallbacks.h"
#include "pso/map/MapSetData.h"
#include "pso/object/switch/TSwitch.h"
#include "pso/ui/city/TShopGetItemWindow.h"
#include "pso/boss/olgaflow/Boss6PlayerSnapshots.h"
#include "pso/object/base/TObjAction.h"
#include "pso/ui/frontend/TAdSelectGameModeGC.h"
#include "pso/player/TObjPlayer.h"
#include "pso/player/TObjPlayerCreate.h"
#include "pso/ui/window/TWindowCtrlMain.h"
#include "pso/ui/window/TWindowCtrl.h"
#include "pso/enemy/BattleParamTables.h"
#include "pso/ui/keyboard/KeyboardKeyState.h"
#include "pso/object/base/TObjBase.h"
#include "pso/render/TFogCtrl.h"
#include "pso/object/ambient/TObjLight.h"
#include "pso/object/ambient/TObjLight_SceneLights.h"
#include "pso/ui/charcreate/CharacterLoadBuffer.h"
#include "pso/item/TItem.h"
#include "pso/map/FloorWaveEvents.h"
#include "pso/ui/window/DeferredPackets.h"
#include "pso/ui/window/TWindowDD.h"
#include "pso/ui/city/THunterGuildSeqOffline.h"
#include "pso/object/warp/TObjCityMainWarp.h"
#include "pso/ui/chat/ShortMail.h"
#include "pso/ui/window/TSnapshotFileSetup.h"
#include "pso/ui/window/TWindowSubComCard_CardSlots.h"
#include "pso/audio/TSeSound.h"
#include "pso/ui/chat/SymbolChatPreset.h"
#include "pso/system/byteswap.h"
#include "pso/system/main_loop.h"
#include "pso/network/protocol/choice_search.h"
#include "pso/player/TPlayerBattleCtrl.h"
#include "pso/object/key/TOKeyJungleMain.h"
#include "pso/network/TradeProposalCmd.h"
#include "pso/boss/derolle/TObjBoss2Tunnel.h"
#include "pso/boss/derolle/TObjBoss2Tunnel_Snapshot.h"
#include "pso/camera/TCameraCtrl.h"
#include "pso/ui/font/TFontSmallTask.h"
#include "pso/map/area/AreaScene.h"
#include "pso/system/MallocLoadFilePrc.h"
#include "pso/player/PlayerSlots.h"
#include "pso/network/client_id.h"
#include "pso/npc/NpcPartnerControl.h"
#include "pso/object/base/ActorCollision.h"
#include "pso/player/TPlyMotionCtrl.h"
#include "pso/ui/city/THunterGuildSeqOnlineTask.h"
#include "pso/effect/TEffFreeze.h"
#include "dolphin/base/PPCArch.h"
#include "pso/quest/QuestFlagCommand.h"
#include "pso/quest/QuestStoryFlags.h"
#include "pso/system/AsyncFileRead.h"
#include "pso/quest/QuestFloorDesignation.h"
#include "pso/object/warp/TObjLaboMapWarp.h"
#include "pso/quest/QuestActiveFlag.h"
#include "pso/ui/window/SmallFontText.h"
#include "pso/ui/keyboard/KeyBoardMenu.h"
#include "pso/map/MapCollisionSetup.h"
#include "pso/audio/SoundRequests.h"
#include "pso/audio/MusicControl.h"
#include "pso/map/FloorMapSelection.h"
#include "pso/ui/TVMSave.h"
#include "pso/item/FloorItemSync.h"
#include "pso/item/TItemIdCounters.h"
#include "pso/ui/keyboard/SystemBootInit.h"
#include "pso/ui/frontend/TAdDialingSelectGC.h"
#include "pso/ui/window/TWindowOptionCtrl.h"
#include "pso/system/SwitcherLaunch.h"
#include "pso/object/base/EntityId.h"

extern "C" {
void reload_lobby_floor_stub(void);
void online_lobby_frame_stub(void);
}

// Load and release hooks of the online lobby scene, in pairs: run_online_lobby_scene runs
// each load front to back (run_load_callback_table), cleanup_online_lobby_scene each release
// back to front (call_funcs_reverse).
FloorResourceCallbacks online_lobby_scene_callback_table[43] = {
    { TAdSelectGameModeGC::setup_views, TAdSelectGameModeGC::call_enable_camera },
    { init_game_player_actions, release_game_player_actions },
    { init_player_shared, finalize_player_shared },
    { clear_story_flag_list_and_reload, clear_story_flag_list },
    { update_keyboard_menu, free_keyboard_soft_resources },
    { set_ending_callback, free_ending_callback },
    { load_keyboard_resources, free_keyboard_resources },
    { TWindowCtrlMain::reset_windows, TWindowCtrlMain::free_all_windows },
    { TWindowCtrl::close, TWindowCtrl::shutdown },
    { reset_clock_bar_pulse, clock_bar_on_floor_free_stub },
    { alloc_battle_param_tables, free_battle_param_tables },
    { reset_id_counters, free_id_counters },
    { init_entity_tables, clear_entity_tables },
    { init_scene_fog_system, TFogCtrl::reset },
    { load_light_entry_file, TObjLight::free_shared_data },
    { alloc_quest_download_buffer, free_chr_select_singleton },
    { init_item_system, free_item_system },
    { load_item_data, free_forest_rel_work_buffer },
    { init_item_drop_tables, free_item_drop_tables },
    { create_area_event_set_heap, free_area_event_set_heap },
    { TRaderMapCore::create_heap, TRaderMapCore::free_heap },
    { alloc_work_buffer, free_deferred_packet_buffer },
    { init_switch_table, clear_switch_table },
    { TEffFreeze::load_freeze_ice_resource, TEffFreeze::free_freeze_ice_resource },
    { reset_shop_stock_and_params, clear_all_shop_stock },
    { THunterGuildSeqOffline::reset_quest_result_callbacks, THunterGuildSeqOffline::unload_quest_result_callbacks },
    { TQuestThread::clear_all_floor_handlers, clear_quest_floor_handlers },
    { TObjCityMainWarp::reset, TObjCityMainWarp::unload },
    { clear_short_mail_on_load, clear_short_mail_on_unload },
    { reset_auto_reply_flags_callback, clear_auto_reply_flags },
    { reset_info_board_on_load, reset_info_board_on_unload },
    { init_received_guild_cards, free_received_guild_cards },
    { reset_com_card_list_callback, TLobby::reset_state },
    { clear_received_symbol_chat, symbol_chat_on_floor_free_stub },
    { reset_choice_search_data, free_choice_search_data },
    { load_word_select_data, TWindowDD::free_buffers },
    { reset_globals, NULL },
    { init_char_slots, free_char_slots },
    { init_jungle_key_slots, unload_jungle_key_slots },
    { reset_trade_state_on_scene_load, reset_trade_state_on_scene_unload },
    { load_draw_line_task_resource, free_draw_line_task_resource },
    { TObjBoss2Tunnel::reset_state, TObjBoss2Tunnel::free_resources },
    { clear_boss6_player_snapshots, NULL },
};

// Area resources reloaded on a floor change and released with the lobby scene.
FloorResourceCallbacks lobby_area_reload_callbacks[9] = {
    { start_challenge_mode, NULL },
    { update_drop_item, NULL },
    { clear_floor_population, NULL },
    { load_set_gsl_files, clear_map_set_data },
    { load_area_event_sets, (FloorResourceCallback)free_area_event_sets },
    { init_switch_table, clear_switch_table },
    { reset_shop_stock_and_params, clear_all_shop_stock },
    { update_battle_params, NULL },
    { clear_boss6_player_snapshots, NULL },
};
UdpTestGameEntry lobby_udp_test_game_entries[2] = {
    { 0x9D6D3202, 0 },
    { 0x9D6D3201, 0 },
};

s16 lobby_floor_reload_pending;
int new_game_setup_flags;
connect_result online_connect_result;
s32 online_lobby_frame_counter;

void TAdDialingSelectGC::render() {}

void TAdDialingSelectGC::update_dial_image() {
    switch (this->selection) {
    case TWindowOptionCtrl::DIAL_SELECTION_NETWORK_SETUP_UNUSED:
        select_dial_image(1, 0);
        return;
    case TWindowOptionCtrl::DIAL_SELECTION_NETWORK_SETUP:
        select_dial_image(0, 0);
        return;
    case TWindowOptionCtrl::DIAL_SELECTION_LICENSE_PURCHASE_UNUSED:
        select_dial_image(1, 1);
        return;
    case TWindowOptionCtrl::DIAL_SELECTION_LICENSE_PURCHASE:
        select_dial_image(0, 1);
    case TWindowOptionCtrl::DIAL_SELECTION_NONE:
        return;
    }
}

TAdDialingGC *TAdDialingGC::get_instance(void) {
    return instance;
}

void select_game_player_actions(void) {
    ply_motion_ctrl_selector = 1;
}

void TLobby::reset_counter() {
    challenge_task_created = 0;
}

void FloorTransition::set_next_floor_index(s32 floor) {
    next_floor = floor;
}

void set_floor_transition_ready(FloorTransition *transition) {
    transition->state_flags |= 1;
}

void update_periodic_tick() {
    if (!(lobby_state_flags & LOBBY_STATE_FLAG_KEEPALIVE)) {
        return;
    }
    if ((actor_frame_tick % 900) != 0) {
        return;
    }
    if (TLobby::protocol_instance == NULL) {
        return;
    }
    TLobby::protocol_instance->send_keepalive();
}

void run_online_lobby_scene(void) {
    TLobby *lobby;
    new_game_setup_flags = 0;
    lobby_state_flags = 0;
    set_copy_clear_color_argb(0, 0, 0);
    TKeyBoardControl::update();
    quest_flag_sync_stub();
    reset_controller_input_state();
    clear_area_change_pending();
    set_fallback_main_phase(MAIN_PHASE_TITLE);
    set_queued_main_phase(MAIN_PHASE_ONLINE);
    clear_resource_load_tasks();
    create_map_csn_ctrl();
    create_quad_sprites();
    TLoadCtrl::poll_default();
    clear_load_reset_request();
    install_phase_reset_callback();
    run_load_callback_table(online_lobby_scene_callback_table, sizeof(online_lobby_scene_callback_table));
    if (is_load_reset_pending()) {
        clear_load_reset_request();
        run_reset_callback();
        TLobby::clear_reset_callback();
        TLoadCtrl::cleanup_scene();
        return;
    }
    TLobby::clear_reset_callback();
    reset_online_story_select();
    load_floor_object_set(15);
    TAdDialingGC::open();
    ((TAdDialingGC *)tl_window)->create();
    online_connect_result = init_network_and_connect();
    TAdDialingGC::set_dial_result(online_connect_result);
    TLoadCtrl::set_poll_input(0);
    while (TAdDialingGC::get_instance() != 0) {
        begin_gx_frame();
        update_controller_input();
        update_keyboard_input_frame();
        main_task.begin_frame();
        main_task.run_task();
        main_task.render();
        main_task.render_screen_overlay();
        process_async_file_reads();
        update_sound_request_slots();
        TAdSinglePlyChrSelectGC::run_save_load_sequence();
        if (static_cast<s8>(poll_reset_request()) != 0) {
            break;
        }
        render_tick();
    }
    TLoadCtrl::set_poll_input(1);
    TAdDialingGC::close();
    if (online_connect_result != CONNECT_RESULT_OK) {
        TAdSinglePlyChrSelectGC::init();
        set_queued_main_phase(MAIN_PHASE_TITLE);
        request_main_phase(MAIN_PHASE_CHAR_SELECT);
        TLoadCtrl::cleanup_scene();
    } else {
        lobby = new TLobby(tl_su);
        new TGameProtocol(tl_su);
        online_lobby_frame_stub();
        TLobby::reset_state_flags();
        if (online_lobby_check_stub() != 0) {
            load_set_gsl_files();
            floor_transition_state.init_range(0);
        } else {
            floor_transition_state.init_range(15);
            floor_transition_state.set_next_floor_index(0);
            set_current_floor_area(15);
            TScene::set_scene(0);
        }
        load_area_scene_and_init(&floor_transition_state);
        TLoadCtrl::cleanup_scene();
        TLobby::process_deferred_player_setup();
        main_task.begin_frame();
        main_task.run_task();
        main_task.render_screen_overlay();
        if (online_lobby_check_stub() != 0) {
            start_udp_test_game();
        } else {
            TLobby::run_join_lobby_connect(lobby);
        }
    }
    actor_frame_tick = 0;
    lobby_floor_reload_pending = 0;
    online_lobby_frame_counter = 0;
    render_tick();
}

void run_online_quest_frame();

void run_online_non_quest_frame();

void run_online_lobby_frame() {
    if (is_quest_active()) {
        run_online_quest_frame();
        return;
    }
    run_online_non_quest_frame();
}

void run_online_non_quest_frame() {
    s32 frame_count;
    begin_gx_frame();
    update_controller_input();
    update_keyboard_input_frame();
    main_task.begin_frame();
    main_task.run_task();
    main_task.render_shadows();
    main_task.render();
    main_task.render_screen_overlay();
    process_async_file_reads();
    update_sound_request_slots();
    TAdSinglePlyChrSelectGC::run_save_load_sequence();
    noop();
    take_snapshot();
    run_challenge_frame();
    if ((TLobby::connection_lost == 0) &&
        (poll_memcard_result((int)(s8)TAdSinglePlyChrSelectGC::get_chr_select_state()) != MEMCARD_RESULT_BUSY)) {
        if (TAdPlayerLoadGC::probe_card_slot((s8)TAdSinglePlyChrSelectGC::get_chr_select_state()) != 0) {
            online_lobby_frame_counter = 0;
        } else {
            frame_count = online_lobby_frame_counter + 1;
            online_lobby_frame_counter = frame_count;
            if (frame_count > 12) {
                TLobby::disconnect_protocol();
            }
        }
    }
    update_periodic_tick();
    if (is_area_reload_pending() != 0) {
        start_quest_mission();
        clear_area_reload_pending();
    }
    if (is_area_change_pending() != 0) {
        change_floor_reload_area();
        clear_area_change_pending();
    }
    if (is_floor_reload_pending()) {
        reload_floor_scene();
        clear_floor_reload_pending();
    }
    if (lobby_floor_reload_pending == 1) {
        reload_lobby_floor_scene();
    }
    if ((static_cast<s8>(poll_reset_request()) != 0) || ((s32)TLobby::idle_timeout_active == 1)) {
        init_chr_select();
    }
    if (is_ready() != 0) {
        TLobby::send_logout();
        request_main_phase(MAIN_PHASE_RESET);
    }
    render_tick();
}

void run_online_quest_frame() {
    s32 frame_count;
    begin_gx_frame();
    update_controller_input();
    update_keyboard_input_frame();
    main_task.begin_frame();
    main_task.run_task();
    main_task.render_shadows();
    main_task.render();
    main_task.render_screen_overlay();
    process_async_file_reads();
    update_sound_request_slots();
    TAdSinglePlyChrSelectGC::run_save_load_sequence();
    noop();
    take_snapshot();
    if ((TLobby::connection_lost == 0) &&
        (poll_memcard_result((int)(s8)TAdSinglePlyChrSelectGC::get_chr_select_state()) != MEMCARD_RESULT_BUSY)) {
        if (TAdPlayerLoadGC::probe_card_slot((s8)TAdSinglePlyChrSelectGC::get_chr_select_state()) != 0) {
            online_lobby_frame_counter = 0;
        } else {
            frame_count = online_lobby_frame_counter + 1;
            online_lobby_frame_counter = frame_count;
            if (frame_count > 12) {
                TLobby::disconnect_protocol();
            }
        }
    }
    update_periodic_tick();
    if ((static_cast<s8>(poll_reset_request()) != 0) || ((s32)TLobby::idle_timeout_active == 1)) {
        reset_to_chr_select();
    }
    if (is_ready() != 0) {
        TLobby::send_logout();
        request_main_phase(MAIN_PHASE_RESET);
    }
    if (is_area_change_pending() != 0) {
        change_floor_reload_area();
        clear_area_change_pending();
    }
    if (is_floor_reload_pending()) {
        reload_floor_scene();
        clear_floor_reload_pending();
    }
    if (is_area_reload_pending() != 0) {
        reload_lobby_floor_scene();
        clear_area_reload_pending();
    }
    render_tick();
}

void cleanup_online_lobby_scene(void) {
    s32 i;
    stop_audio_streams();
    update_lobby_subsystems();
    TLobby::send_logout();
    TLobby::free_objects();
    main_task.delete_layer_children();
    main_task.resume_layers();
    (tl_su)->delete_children();
    PPCSync();
    i = 0;
    do {
        render_tick();
        i += 1;
    } while (i < 30);
    NetworkDisconnect();
    if (online_connect_result == CONNECT_RESULT_OK) {
        run_area_scene_cleanup(&floor_transition_state);
    }
    free_single_player_chr_select();
    release_lobby_player_actions();
    call_funcs_reverse(lobby_area_reload_callbacks, sizeof(lobby_area_reload_callbacks));
    call_funcs_reverse(online_lobby_scene_callback_table, sizeof(online_lobby_scene_callback_table));
    local_client_id = 0;
    lobby_state_flags = 0;
    clear_resource_load_tasks();
    TKeyBoardControl::update();
    render_tick();
}

void change_floor_reload_area(void) {
    s32 i;
    s32 j;
    s32 r;
    void *q;
    TObjPlayer *p;
    TObject holder(NULL);
    TLobby::reset_state_flags();
    TObjPlayer::send_local_player_invisible();
    stop_audio_streams();
    process_pending_resources();
    reset_controller_input_state();
    render_tick();
    render_tick();
    leader_selection.find_leader_section_id(designated_client_id);
    for (i = 0; i < CLIENT_SLOT_COUNT; i++) {
        p = get_player_by_client_id(i);
        if (p != NULL) {
            p->set_parent(&holder);
        }
    }
    main_task.delete_layer_children();
    promote_area_floor(&floor_transition_state);
    floor_transition_state.clear_ready_flag_unless_locked();
    TKeyBoardControl::update();
    create_map_csn_ctrl();
    create_quad_sprites();
    TLoadCtrl::start_loading(TLoadCtrl::LOADING_MODE_FLOOR);
    if (new_game_setup_flags & 1) {
        new_game_setup_flags &= ~1;
        reset_enemy_and_object_ids();
        select_game_player_actions();
        copy_game_variations(game_variations[0], 128);
        install_phase_reset_callback();
        run_load_callback_table(lobby_area_reload_callbacks, sizeof(lobby_area_reload_callbacks));
        reset_item_id_counters();
        reset_floor_items();
    }
    r = load_area_scene_and_init(&floor_transition_state);
    unlock_main_warp_destination(get_current_floor());
    TLoadCtrl::cleanup_scene();
    main_task.begin_frame();
    main_task.run_task();
    main_task.render_screen_overlay();
    for (j = 0; j < CLIENT_SLOT_COUNT; j++) {
        p = get_player_by_client_id(j);
        if (p != NULL) {
            p->set_parent(tl_03);
            p->reset_motion_fields();
        }
    }
    if (r != 0) {
        reload_lobby_floor_stub();
    }
    TObjPlayer::send_local_player_visible();
    TLobby::process_deferred_player_setup();
    TQuestThread::create_for_floor();
    if (r != 0) {
        TAdSinglePlyChrSelectGC::load_character_from_card(0);
    }
    if (quest_area_manager != NULL) {
        new TQuestThread(quest_area_manager, 0);
    }
    if (is_load_reset_pending()) {
        clear_load_reset_request();
        TLobby::clear_reset_callback();
    }
    TLobby::clear_reset_callback();
}

void start_quest_mission(void) {
    s32 i;
    s32 j;
    TQuestThread *q;
    TObjPlayer *p;
    TObject holder(NULL);
    TLobby::reset_state_flags();
    TObjPlayer::send_local_player_invisible();
    stop_audio_streams();
    update_lobby_subsystems();
    process_pending_resources();
    reset_controller_input_state();
    render_tick();
    render_tick();
    leader_selection.find_leader_section_id(designated_client_id);
    for (i = 0; i < CLIENT_SLOT_COUNT; i++) {
        p = get_player_by_client_id(i);
        if (p != NULL) {
            p->set_parent(&holder);
        }
    }
    main_task.delete_layer_children();
    promote_area_floor(&floor_transition_state);
    save_story_select();
    select_episode(EPISODE_1);
    TKeyBoardControl::update();
    TLobby::free_objects();
    free_area_event_sets();
    clear_floor_population();
    TQuestThread::clear_all_floor_handlers();
    create_map_csn_ctrl();
    create_quad_sprites();
    TLoadCtrl::start_loading(TLoadCtrl::LOADING_MODE_QUEST);
    TQuestThread::create_by_mode();
    clear_quest_floor_designations();
    if (quest_mission_manager != NULL) {
        q = new TQuestThread(quest_mission_manager, 0);
        q->run_task();
    }
    setup_quest_list();
    set_quest_active_flag();
    TQuestListOnline::ensure_online_quests_loaded();
    load_area_scene_and_init(&floor_transition_state);
    unlock_main_warp_destination(get_current_floor());
    TLoadCtrl::cleanup_scene();
    main_task.begin_frame();
    main_task.run_task();
    main_task.render_screen_overlay();
    for (j = 0; j < CLIENT_SLOT_COUNT; j++) {
        p = get_player_by_client_id(j);
        if (p != NULL) {
            p->set_parent(tl_03);
            p->reset_motion_fields();
        }
    }
    TLobby::process_deferred_player_setup();
    TObjPlayer::send_local_player_visible();
    TQuestThread::create_for_floor();
}

void TLobby::free_objects() {
    TRaderMapCore::free_map_data();
    clear_switch_table();
    TTecLuker::apply_all_players();
    reset_floor_items();
    delete_npc_players();
    if (quest_mission_manager != NULL) {
        quest_mission_manager->queue_destruction();
    }
    clear_enabled_main_warps();
    THunterGuildSeqOffline::reset_quest_result_callbacks();
    clear_quest_active_flag();
    reset_door_state();
    TObjDoor::reset_instance();
    set_cleanup_flag();
    restore_warp_dest_floor();
    clear_ult_map();
}

void reload_floor_scene() {
    s32 i;
    TObjPlayer *p;
    s32 j;
    TLobby::reset_state_flags();
    TObjPlayer::send_local_player_invisible();
    stop_audio_streams();
    update_lobby_subsystems();
    TObject holder(NULL);
    process_pending_resources();
    reset_controller_input_state();
    render_tick();
    render_tick();
    for (i = 0; i < CLIENT_SLOT_COUNT; i++) {
        p = get_player_by_client_id(i);
        if (p != NULL) {
            p->set_parent(&holder);
        }
    }
    main_task.delete_layer_children();
    TKeyBoardControl::update();
    create_map_csn_ctrl();
    create_quad_sprites();
    TLoadCtrl::poll_default();
    load_floor_scene();
    init_area_lights();
    depart_floor_population();
    clear_floor_population();
    load_floor_object_set(15);
    arrive_floor_population();
    TLobby::create_tasks();
    TLoadCtrl::cleanup_scene();
    main_task.begin_frame();
    main_task.run_task();
    main_task.render_screen_overlay();
    for (j = 0; j < CLIENT_SLOT_COUNT; j++) {
        p = get_player_by_client_id(j);
        if (p != NULL) {
            p->set_parent(tl_03);
            p->reset_motion_fields();
        }
    }
    TLobby::process_deferred_player_setup();
    TObjPlayer::send_local_player_visible();
    TObjBgmColCtrl::create_controller();
}

void blocking_vsync() {
    TLoadCtrl::set_poll_input(0);
    begin_gx_frame();
    if (blocking_vsync_render_only != 0) {
        main_task.begin_frame();
        main_task.run_tl_camera_tasks();
        main_task.render();
        main_task.render_screen_overlay();
        ::debug_print("BlockingVsync");
        render_tick();
    } else {
        update_controller_input();
        update_keyboard_input_frame();
        main_task.begin_frame();
        main_task.run_task();
        main_task.render();
        main_task.render_screen_overlay();
        process_async_file_reads();
        update_sound_request_slots();
        TAdSinglePlyChrSelectGC::run_save_load_sequence();
        noop();
    }
    TLoadCtrl::set_poll_input(1);
    render_tick();
}

void send_and_handle() {
    blocking_vsync();
}

void reload_lobby_floor_scene(void) {
    TObject holder(NULL);
    TLobby::clear_game_join_handlers();
    TLobby::reset_state_flags();
    TObjPlayer::send_local_player_invisible();
    stop_audio_streams();
    process_pending_resources();
    reset_controller_input_state();
    TLobby::send_game_character();
    render_tick();
    render_tick();
    leader_selection.find_leader_section_id(designated_client_id);
    TLobby::free_objects();
    main_task.delete_layer_children();
    main_task.resume_layers();
    promote_area_floor(&floor_transition_state);
    TLobby::reset_counter();
    reset_reload_story_select();
    free_area_event_sets();
    clear_floor_population();
    TKeyBoardControl::update();
    create_map_csn_ctrl();
    create_quad_sprites();
    TLoadCtrl::start_loading(TLoadCtrl::LOADING_MODE_FLOOR);
    load_floor_object_set(15);
    initialize_floor_transition(&floor_transition_state, 15, TLobby::lobby_number);
    floor_transition_state.set_next_floor_index(0);
    set_current_floor_area(15);
    TScene::set_scene(TLobby::lobby_number);
    load_area_scene_and_init(&floor_transition_state);
    load_battle_param_entry();
    TLoadCtrl::cleanup_scene();
    main_task.begin_frame();
    main_task.run_task();
    main_task.render_screen_overlay();
    load_quest_story_flags(0);
    reload_lobby_floor_stub();
    TLobby::process_deferred_player_setup();
    TLobby::install_game_join_handlers();
    TObjPlayer::send_local_player_visible();
    TLobby::send_room_change(TLobby::lobby_number);
    init_jungle_key_slots();
    lobby_floor_reload_pending = 0;
}

void reload_lobby_floor_stub(void) {}

int online_lobby_check_stub(void) {
    return 0;
}

void UdpTestGameEntry::bswap_udp_test_header() {
    u8 *bytes = (u8 *)&address;
    ip_addr = bytes[0] + (bytes[1] << 8) + (bytes[2] << 16) + (bytes[3] << 24);
    bswap_32(&ip_addr);
}

TPlyJoinGame::TPlyJoinGame() {}

void start_udp_test_game() {
    lobby_udp_test_game_entries[0].bswap_udp_test_header();
    lobby_udp_test_game_entries[1].bswap_udp_test_header();
    TPlyJoinGame msg;
    memset(&msg, 0, sizeof(msg));
    msg.client_id = local_client_id;
    msg.leader_id = designated_client_id;
    msg.disable_udp = 0;
    msg.lobby_data[0].tag.m_tag2 = 1;
    msg.lobby_data[0].tag.m_guildcard_number = 0x013158B7;
    msg.lobby_data[0].ip_addr = lobby_udp_test_game_entries[0].ip_addr;
    msg.lobby_data[0].client_id = 0;
    strcpy(msg.lobby_data[0].name, "UDPTEST-1");
    msg.lobby_data[1].tag.m_tag2 = 1;
    msg.lobby_data[1].tag.m_guildcard_number = 0x013158B8;
    msg.lobby_data[1].ip_addr = lobby_udp_test_game_entries[1].ip_addr;
    msg.lobby_data[1].client_id = 1;
    strcpy(msg.lobby_data[1].name, "UDPTEST-2");
    TLobby::handle_game_join(msg);
    game_protocol_instance->delete_children();
    TLobby::open_udp_socket_for_player(1 - local_client_id);
}

void online_lobby_frame_stub(void) {}

void reset_to_chr_select() {
    reset_controller_input_state();
    TLobby::send_logout();
    TLobby::free_objects();
    clear_area_reload_pending();
    TLobby::clear_quest_active_flag();
    TAdSinglePlyChrSelectGC::init();
    set_queued_main_phase(MAIN_PHASE_TIME_SET);
    request_main_phase(MAIN_PHASE_CHAR_SELECT);
}

void init_chr_select() {
    clear_controller_reset_request();
    TLobby::send_logout();
    TAdSinglePlyChrSelectGC::init();
    set_queued_main_phase(MAIN_PHASE_TIME_SET);
    request_main_phase(MAIN_PHASE_CHAR_SELECT);
}

void TLobby::set_flag_and_update() {
    new_game_setup_flags = (new_game_setup_flags | 0x1);
    set_floor_transition_ready(&floor_transition_state);
}
