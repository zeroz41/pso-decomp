#define OFFLINEGAMESCENE_CPP
#include "pso/system/scene/OfflineGameScene.h"
#include "pso/quest/TQuestManager.h"
#include "types.h"
#include "pso/ui/keyboard/SystemBootInit.h"
#include "pso/player/LocalClientId.h"
#include "pso/system/GameModeQueries.h"
#include "pso/object/switch/TSwitch.h"
#include "pso/object/warp/TObjLaboMapWarp.h"
#include "pso/network/TLobby.h"
#include "pso/map/AreaEventSet.h"
#include "pso/network/TLobbyAutoReply.h"
#include "pso/quest/challenge/ChallengeMode.h"
#include "pso/ui/keyboard/TKeyBoardControl.h"
#include "pso/npc/TNpcPlayer.h"
#include "pso/ui/hud/TRaderMapCore.h"
#include "pso/technique/TTecLuker.h"
#include "pso/object/door/TObjDoor.h"
#include "pso/system/task/TObject.h"
#include "pso/object/base/TObjCharaHelpers.h"
#include "pso/ui/frontend/TAdSinglePlyChrSelectGC.h"
#include "pso/camera/TCameraCtrl.h"
#include "pso/ui/frontend/TAdSelectGameModeGC.h"
#include "pso/network/client_id.h"
#include "pso/system/task/TMainTask.h"
#include "pso/system/main_loop.h"
#include "pso/system/vector.h"
#include "pso/ui/frontend/TAdStorySelectGC.h"
#include "pso/effect/particle/TParticleCtrl.h"
#include "pso/quest/TQuestVmDownLoadServer.h"
#include "pso/system/scene/TScene.h"
#include "pso/system/TLoadCtrl.h"
#include "pso/quest/TQuestListVM.h"
#include "pso/ui/window/TWindowSubStatusDisp.h"
#include "pso/player/TObjPlayer.h"
#include "pso/player/TObjPlayerCreate.h"
#include "pso/quest/TQuestThread.h"
#include "pso/map/FloorArea.h"
#include "pso/map/FloorResourceCallbacks.h"
#include "pso/ui/frontend/TAdMultiSelGameModeGC.h"
#include "pso/ui/frontend/MultiSelRuleReset.h"
#include "pso/quest/challenge/TChallenge4P.h"
#include "pso/ui/window/TWindowCtrlMain.h"
#include "pso/ui/window/TWindowCtrl.h"
#include "pso/enemy/BattleParamTables.h"
#include "pso/ui/keyboard/KeyboardKeyState.h"
#include "pso/object/base/TObjBase.h"
#include "pso/render/TFogCtrl.h"
#include "pso/object/ambient/TObjLight.h"
#include "pso/object/ambient/TObjLight_SceneLights.h"
#include "pso/ui/charcreate/CharacterLoadBuffer.h"
#include "pso/map/FloorWaveEvents.h"
#include "pso/item/TItem.h"
#include "pso/map/MapSetData.h"
#include "pso/ui/window/DeferredPackets.h"
#include "pso/ui/window/TWindowDD.h"
#include "pso/ui/city/TShopGetItemWindow.h"
#include "pso/ui/city/THunterGuildSeqOffline.h"
#include "pso/object/warp/TObjCityMainWarp.h"
#include "pso/ui/chat/ShortMail.h"
#include "pso/ui/window/TSnapshotFileSetup.h"
#include "pso/ui/window/TWindowSubComCard_CardSlots.h"
#include "pso/audio/SoundControlState.h"
#include "pso/network/protocol/choice_search.h"
#include "pso/player/TPlayerBattleCtrl.h"
#include "pso/object/key/TOKeyJungleMain.h"
#include "pso/network/TradeProposalCmd.h"
#include "pso/boss/derolle/TObjBoss2Tunnel.h"
#include "pso/boss/derolle/TObjBoss2Tunnel_Snapshot.h"
#include "pso/boss/olgaflow/Boss6PlayerSnapshots.h"
#include "pso/player/TPlyCharData.h"
#include "pso/player/PlayerSlots.h"
#include "pso/object/warp/ForestWarpResources.h"
#include "pso/ui/frontend/TAdChrSelPlyPlateGC.h"
#include "pso/system/scene/TSceneSora.h"
#include "pso/map/TSetManager.h"
#include "pso/ui/chat/SymbolChatPreset.h"
#include "pso/ui/font/TFontSmallTask.h"
#include "pso/system/ControllerInput.h"
#include "pso/map/FloorTransition.h"
#include "pso/player/PlayerCommands.h"
#include "pso/quest/GlobalNewDelete.h"
#include <ginja/gjSystem.h>
#include "pso/map/area/AreaScene.h"
#include "pso/quest/QuestFlagCommand.h"
#include "pso/system/MallocLoadFilePrc.h"
#include "pso/quest/QuestFloorDesignation.h"
#include "pso/system/AsyncFileRead.h"
#include "pso/object/base/ActorCollision.h"
#include "pso/object/door/TODoorJungleMain.h"
#include "pso/network/TProtocol.h"
#include "pso/quest/QuestOpcodeHandlers.h"
#include "pso/object/door/TODoorBase.h"
#include "pso/npc/NpcPartnerControl.h"
#include "pso/player/PlayerActionProvider.h"
#include "pso/effect/TObjFreezeShell.h"
#include "pso/quest/QuestStoryFlags.h"
#include "pso/quest/QuestActiveFlag.h"
#include "pso/ui/window/SmallFontText.h"
#include "pso/ui/keyboard/KeyBoardMenu.h"
#include "pso/map/MapCollisionSetup.h"
#include "pso/audio/SoundRequests.h"
#include "pso/audio/MusicControl.h"
#include "pso/map/FloorMapSelection.h"
#include "pso/ui/TCharSaveSequence.h"
#include "pso/item/FloorItemSync.h"
#include "pso/item/TItemIdCounters.h"
#include "pso/ui/hud/SplitScreenQuery.h"

// Load and release hooks of the offline game scene, in pairs: init_offline_game_scene runs
// each load front to back (run_load_callback_table), teardown_scene each release
// back to front (call_funcs_reverse).
FloorResourceCallbacks offline_game_scene_callbacks[48] = {
    { TAdSelectGameModeGC::setup_views, TAdSelectGameModeGC::call_enable_camera },
    { init_game_player_actions, release_game_player_actions },
    { init_player_shared, finalize_player_shared },
    { apply_multi_sel_rule, reset_multi_sel_rule },
    { prepare_adventure_maps, release_adventure_maps },
    { clear_story_flag_list_and_reload, clear_story_flag_list },
    { start_challenge_mode, NULL },
    { load_tombstone_resources, destroy_tombstone },
    { update_keyboard_menu, free_keyboard_soft_resources },
    { TWindowCtrlMain::reset_windows, TWindowCtrlMain::free_all_windows },
    { TWindowCtrl::close, TWindowCtrl::shutdown },
    { reset_clock_bar_pulse, clock_bar_on_floor_free_stub },
    { set_ending_callback, free_ending_callback },
    { load_keyboard_resources, free_keyboard_resources },
    { alloc_battle_param_tables, free_battle_param_tables },
    { reset_id_counters, free_id_counters },
    { init_entity_tables, clear_entity_tables },
    { init_scene_fog_system, TFogCtrl::reset },
    { load_light_entry_file, TObjLight::free_shared_data },
    { alloc_quest_download_buffer, free_chr_select_singleton },
    { load_item_data, free_forest_rel_work_buffer },
    { init_item_drop_tables, free_item_drop_tables },
    { init_item_system, free_item_system },
    { create_area_event_set_heap, free_area_event_set_heap },
    { TRaderMapCore::create_heap, TRaderMapCore::free_heap },
    { load_set_gsl_files, clear_map_set_data },
    { load_area_event_sets, (FloorResourceCallback)free_area_event_sets },
    { alloc_work_buffer, free_deferred_packet_buffer },
    { TObjFreezeShell::load_freeze_ice_resource, TObjFreezeShell::free_freeze_ice_resource },
    { load_word_select_data, TWindowDD::free_buffers },
    { init_switch_table, clear_switch_table },
    { reset_shop_stock_and_params, clear_all_shop_stock },
    { THunterGuildSeqOffline::reset_quest_result_callbacks, THunterGuildSeqOffline::unload_quest_result_callbacks },
    { TQuestThread::clear_all_floor_handlers, clear_quest_floor_handlers },
    { TObjCityMainWarp::reset, TObjCityMainWarp::free_resources },
    { clear_short_mail_on_load, clear_short_mail_on_unload },
    { reset_auto_reply_flags_callback, clear_auto_reply_flags },
    { reset_info_board_on_load, reset_info_board_on_unload },
    { init_received_guild_cards, free_received_guild_cards },
    { reset_com_card_list_callback, TLobby::reset_state },
    { clear_received_symbol_chat, symbol_chat_on_floor_free_stub },
    { reset_choice_search_data, free_choice_search_data },
    { init_char_slots, free_char_slots },
    { init_jungle_key_slots, unload_jungle_key_slots },
    { reset_trade_state_on_scene_load, reset_trade_state_on_scene_unload },
    { TObjBoss2Tunnel::reset_state, TObjBoss2Tunnel::free_resources },
    { load_bg_multi_textures, release_bg_multi_textures },
    { clear_boss6_player_snapshots, NULL },
};

s32 lbl_805D5CE0;

int split_screen_view_count = 1;

void TScene::set_scene(int scene) {
    scene_resource_index = scene;
}

void clear_ult_map() {
    ult_map_flag = 0;
}

void reset_view_count(void) {
    split_screen_view_count = 1;
}

void set_view_count(int count) {
    split_screen_view_count = count;
}

void TLobby::clear_quest_active_flag() {
    quest_active_flag = 0;
}

void init_offline_game_scene(void) {
    s32 player_count;
    s32 i;
    TObjPlayer *player_data;
    lbl_805D5CE0 = 0;
    lobby_state_flags = 0;
    set_copy_clear_color_argb(0, 0, 0);
    TKeyBoardControl::update();
    reset_controller_input_state();
    clear_area_change_pending();
    clear_resource_load_tasks();
    create_map_csn_ctrl();
    create_quad_sprites();
    TLoadCtrl::poll_default();
    TObjPlayer::send_local_player_invisible();
    set_current_floor_area(0);
    TScene::set_scene(0);
    floor_transition_state.init_range(0);
    clear_load_reset_request();
    install_phase_reset_callback();
    run_load_callback_table(offline_game_scene_callbacks, sizeof(offline_game_scene_callbacks));
    if (is_load_reset_pending()) {
        clear_load_reset_request();
        run_reset_callback();
        TLobby::clear_reset_callback();
        TLoadCtrl::cleanup_scene();
        TObjPlayer::send_local_player_visible();
        return;
    }
    TLobby::clear_reset_callback();
    quest_flag_sync_stub();
    offline_scene_init_stub_c();
    apply_char_to_players();
    offline_scene_init_stub_b();
    actor_frame_tick = 0;
    local_client_id = 0;
    designated_client_id = 0;
    offline_scene_init_stub_a();
    leader_selection.find_leader_section_id(designated_client_id);
    load_area_scene_and_init(&floor_transition_state);
    TLoadCtrl::cleanup_scene();
    main_task.begin_frame();
    main_task.run_task();
    main_task.render_screen_overlay();
    player_count = TLobby::get_registered_player_count();
    for (i = 0; i < player_count; i++) {
        player_data = TObjPlayer::get_player_data(i);
        if (player_data != NULL) {
            player_data->reset_motion_fields();
        }
    }
    TObjPlayer::send_local_player_visible();
    if (quest_area_manager != NULL) {
        new TQuestThread(quest_area_manager, 0);
    }
    if (TAdSinglePlyChrSelectGC::save_character_to_card() == 0) {
        if (is_quest_active()) {
            reset_offline_quest_game();
        } else {
            reset_offline_game();
        }
    }
    set_fallback_main_phase(MAIN_PHASE_TITLE);
    set_queued_main_phase(MAIN_PHASE_OFFLINE_GAME);
    render_tick();
}

void dispatch_offline_main_frame(void) {
    if (is_quest_active()) {
        run_offline_game_frame();
        return;
    }
    run_offline_transfer_frame();
}

void run_split_screen_frame(void) {
    s32 i;
    s8 id;
    main_task.begin_frame();
    id = TCameraCtrl::get_view_state();
    if (id >= 0) {
        TCameraCtrl::set_mode(id);
        main_task.run_task();
        forward_clear_split_screen_fog();
        TCameraCtrl::set_split_viewport(1, 0);
        main_task.render();
        if (camera_ctrl_instance != NULL) {
            camera_ctrl_instance->view_yaw[id] = camera_ctrl_instance->yaw;
            VecCopy(&camera_ctrl_instance->view_pos[id], &camera_ctrl_instance->pos);
        }
    } else {
        for (i = 0; i < TCameraCtrl::get_camera_view_count(); i++) {
            TCameraCtrl::set_mode(i);
            if (TCameraCtrl::get_active_controller() != CAMERA_MODE_SCRIPTED &&
                TCameraCtrl::get_active_controller() != CAMERA_MODE_FIXED) {
                if (i == 0) {
                    main_task.run_task();
                    draw_split_screen_hud();
                } else if (camera_ctrl_instance != NULL) {
                    camera_ctrl_instance->run_task();
                }
                TCameraCtrl::set_split_viewport(TCameraCtrl::get_camera_view_count(), i);
                forward_clear_split_screen_fog();
                main_task.render();
                TCameraCtrl::sync_split_view_slots(i, 0);
                TWindowCtrlMain::enable_display();
            } else {
                TWindowCtrlMain::disable_display();
                if (i == 0) {
                    main_task.run_task();
                }
                TCameraCtrl::set_split_viewport(1, 0);
                forward_clear_split_screen_fog();
                main_task.render();
                TCameraCtrl::sync_split_view_slots(i, 1);
                TWindowCtrlMain::disable_display();
                break;
            }
        }
    }
    TCameraCtrl::set_mode(CAMERA_VIEW_FULL_SCREEN);
    TCameraCtrl::set_fullscreen_viewport();
    main_task.render_screen_overlay();
}

void run_single_view_frame(void) {
    main_task.begin_frame();
    TCameraCtrl::set_mode(0);
    main_task.run_task();
    main_task.render_shadows();
    main_task.render();
    main_task.render_screen_overlay();
}

void run_offline_transfer_frame(void) {
    begin_gx_frame();
    update_controller_input();
    update_keyboard_input_frame();
    debug_printf("Condition E%d", enemy_condition_count * 12);
    debug_printf("Condition O%d", object_condition_count * 4);
    if (is_split_screen()) {
        run_split_screen_frame();
    } else {
        run_single_view_frame();
    }
    process_async_file_reads();
    update_sound_request_slots();
    TAdSinglePlyChrSelectGC::run_save_load_sequence();
    noop();
    take_snapshot();
    run_challenge_frame();
    if (static_cast<s8>(poll_reset_request()) != 0) {
        reset_offline_game();
    }
    if (is_ready() != 0) {
        request_main_phase(MAIN_PHASE_RESET);
    }
    if (is_area_reload_pending() != 0) {
        rebuild_area_keep_players();
        clear_area_reload_pending();
    }
    if (is_area_change_pending() != 0) {
        run_offline_area_transfer();
        clear_area_change_pending();
    }
    render_tick();
}

void run_offline_game_frame(void) {
    begin_gx_frame();
    update_controller_input();
    update_keyboard_input_frame();
    debug_printf("Condition E%d", enemy_condition_count * 12);
    debug_printf("Condition O%d", object_condition_count * 4);
    if (is_split_screen()) {
        run_split_screen_frame();
    } else {
        run_single_view_frame();
    }
    process_async_file_reads();
    update_sound_request_slots();
    TAdSinglePlyChrSelectGC::run_save_load_sequence();
    take_snapshot();
    if (static_cast<s8>(poll_reset_request()) != 0) {
        reset_offline_quest_game();
    }
    if (is_ready() != 0) {
        request_main_phase(MAIN_PHASE_RESET);
    }
    if (is_area_change_pending() != 0) {
        run_offline_area_transfer();
        clear_area_change_pending();
    }
    if (is_area_reload_pending() != 0) {
        reload_offline_area();
        clear_area_reload_pending();
    }
    render_tick();
}

void teardown_scene() {
    if (is_split_screen()) {
        TCameraCtrl::set_fullscreen_viewport();
    }
    reset_view_count();
    TAdSelectGameModeGC::enable_camera();
    stop_audio_streams();
    update_lobby_subsystems();
    reset_quest_state();
    main_task.delete_layer_children();
    main_task.resume_layers();
    (tl_su)->delete_children();
    run_area_scene_cleanup(&floor_transition_state);
    call_funcs_reverse(offline_game_scene_callbacks, sizeof(offline_game_scene_callbacks));
    clear_resource_load_tasks();
    TKeyBoardControl::update();
    render_tick();
}

void run_offline_area_transfer(void) {
    TObject holder;
    s32 i;
    TObjPlayer *p;
    s32 j;
    process_pending_resources();
    reset_controller_input_state();
    render_tick();
    render_tick();
    for (i = 0; i < TLobby::get_registered_player_count(); i++) {
        TObjPlayer *q = TObjPlayer::get_player_data(i);
        if (q != NULL) {
            q->set_parent(&holder);
        }
    }
    main_task.delete_layer_children();
    promote_area_floor(&floor_transition_state);
    TKeyBoardControl::update();
    create_map_csn_ctrl();
    create_quad_sprites();
    TLoadCtrl::start_loading(TLoadCtrl::LOADING_MODE_FLOOR);
    leader_selection.find_leader_section_id(designated_client_id);
    load_area_scene_and_init(&floor_transition_state);
    unlock_main_warp_destination(get_current_floor());
    TLoadCtrl::cleanup_scene();
    main_task.begin_frame();
    main_task.run_task();
    main_task.render_screen_overlay();
    for (j = 0; j < TLobby::get_registered_player_count(); j++) {
        p = TObjPlayer::get_player_data(j);
        if (p != NULL) {
            p->set_parent(tl_03);
            p->reset_motion_fields();
        }
    }
    TQuestThread::create_for_floor();
    if (quest_area_manager != NULL) {
        new TQuestThread(quest_area_manager, 0);
    }
}

void rebuild_area_keep_players() {
    TObject holder;
    s32 i;
    s32 j;
    TObjPlayer *p;
    process_pending_resources();
    reset_controller_input_state();
    render_tick();
    render_tick();
    TObjPlayer::refresh_player_lobby_headers();
    TObjPlayer::create_active_players();
    for (i = 0; i < TLobby::get_registered_player_count(); i++) {
        TObjPlayer *q = TObjPlayer::get_player_data(i);
        if (q != NULL) {
            q->set_parent(&holder);
        }
    }
    main_task.delete_layer_children();
    promote_area_floor(&floor_transition_state);
    save_story_select();
    select_episode(EPISODE_1);
    TKeyBoardControl::update();
    reset_quest_state();
    free_area_event_sets();
    clear_floor_population();
    TQuestThread::clear_all_floor_handlers();
    create_map_csn_ctrl();
    create_quad_sprites();
    if (is_split_screen_active() == 1) {
        switch (get_game_play_mode()) {
        case GAME_PLAY_MODE_NORMAL:
            break;
        case GAME_PLAY_MODE_CHALLENGE:
            setup_split_screen();
            break;
        case GAME_PLAY_MODE_BATTLE:
            break;
        }
    }
    TLoadCtrl::start_loading(TLoadCtrl::LOADING_MODE_QUEST);
    TQuestThread::create_by_mode();
    clear_quest_floor_designations();
    {
        TQuestThread *thread = new TQuestThread(quest_mission_manager, 0);
        thread->run_task();
    }
    set_quest_active_flag();
    reset_enemy_and_object_ids();
    setup_quest_list();
    TQuestListVM::load_vm();
    if (is_split_screen_active() == 1) {
        load_area_scene_and_init(&floor_transition_state);
    } else {
        initialize_floor_transition(&floor_transition_state, 0, 0);
        load_area_scene_and_init(&floor_transition_state);
    }
    TLoadCtrl::cleanup_scene();
    main_task.begin_frame();
    main_task.run_task();
    main_task.render_screen_overlay();
    for (j = 0; j < TLobby::get_registered_player_count(); j++) {
        p = TObjPlayer::get_player_data(j);
        if (p != NULL) {
            p->set_parent(tl_03);
            p->reset_motion_fields();
            rebuild_player_inventory(p);
            TObjPlayer::for_each_player_slot(TObjPlayer::recover_player_full);
        }
    }
    TQuestThread::create_for_floor();
}

void reload_offline_area() {
    TObject holder;
    TObjPlayer *p;
    s32 i;
    s32 j;
    process_pending_resources();
    reset_controller_input_state();
    render_tick();
    render_tick();
    recreate_split_screen_players();
    for (i = 0; i < TLobby::get_registered_player_count(); i++) {
        TObjPlayer *q = TObjPlayer::get_player_data(i);
        if (q != NULL) {
            q->set_parent(&holder);
        }
    }
    if (is_split_screen_active() == 1) {
        switch (get_game_play_mode()) {
        case GAME_PLAY_MODE_NORMAL:
            break;
        case GAME_PLAY_MODE_CHALLENGE:
            destroy_global();
            break;
        case GAME_PLAY_MODE_BATTLE:
            break;
        }
    }
    reset_quest_state();
    main_task.delete_layer_children();
    promote_area_floor(&floor_transition_state);
    restore_story_select();
    TKeyBoardControl::update();
    free_area_event_sets();
    clear_floor_population();
    randomize_offline_maps();
    create_map_csn_ctrl();
    create_quad_sprites();
    install_phase_reset_callback();
    TLoadCtrl::start_loading(TLoadCtrl::LOADING_MODE_QUEST);
    reset_enemy_and_object_ids();
    load_set_gsl_files();
    load_area_event_sets();
    load_battle_param_entry();
    initialize_floor_transition(&floor_transition_state, 0, 0);
    load_area_scene_and_init(&floor_transition_state);
    TLoadCtrl::cleanup_scene();
    if (is_load_reset_pending()) {
        clear_load_reset_request();
        TLobby::clear_reset_callback();
    }
    TLobby::clear_reset_callback();
    main_task.begin_frame();
    main_task.run_task();
    main_task.render_screen_overlay();
    for (j = 0; j < TLobby::get_registered_player_count(); j++) {
        p = TObjPlayer::get_player_data(j);
        if (p != NULL) {
            p->set_parent(tl_03);
            p->reset_motion_fields();
            rebuild_player_inventory(p);
            TObjPlayer::for_each_player_slot(TObjPlayer::recover_player_full);
        }
    }
    load_battle_param_entry();
    update_main_warp_visible_mask(CITY_MAIN_WARP_SELECT_NORMAL);
}

s32 TCameraCtrl::get_camera_no() {
    if (is_split_screen()) {
        return get_camera_mode();
    }
    return local_client_id;
}

void set_split_screen_views(int count) {
    set_view_count(count);
    TCameraCtrl::set_camera_view_count(count);
}

void TAdSelectGameModeGC::enable_camera() {
    set_view_count(1);
    TCameraCtrl::set_camera_view_count(1);
    TCameraCtrl::reset_mode();
}

#include "pso/system/scene/OfflineGameSceneHelpers.h"

void reset_quest_state() {
    TRaderMapCore::free_map_data();
    clear_switch_table();
    TTecLuker::apply_all_players();
    reset_item_id_counters();
    reset_floor_items();
    delete_npc_players();
    if (quest_mission_manager != NULL) {
        quest_mission_manager->queue_destruction();
    }
    clear_enabled_main_warps();
    THunterGuildSeqOffline::reset_quest_result_callbacks();
    TLobby::clear_quest_active_flag();
    TLobby::reset_door_state();
    TObjDoor::reset_instance();
    TLobby::set_cleanup_flag();
    TLobby::restore_warp_dest_floor();
    clear_ult_map();
}

void apply_char_to_players() {
    s32 slot;
    TPlyCharData *record;
    TPlyCharData *local_record;
    if (is_split_screen()) {
        slot = 0;
        do {
            if (is_multiplayer_character_slot_selected(slot)) {
                record = TAdSinglePlyChrSelectGC::get_char_index(slot);
                if (record != NULL) {
                    create_player_object(slot, player_control_role_base + slot, record);
                }
            }
            slot += 1;
        } while (slot < 4);
        return;
    }
    local_record = TAdSinglePlyChrSelectGC::get_char_index(local_client_id);
    if (local_record != NULL) {
        create_player_object(0, player_control_role_base, local_record);
    }
}

void recreate_split_screen_players(void) {
    if (is_split_screen_active() == 1) {
        switch (get_game_play_mode()) {
        case GAME_PLAY_MODE_CHALLENGE:
        case GAME_PLAY_MODE_BATTLE: {
            s32 i;
            for (i = 0; i < 4; i++) {
                TObjPlayer *player = get_player_by_client_id(i);
                if (player != NULL) {
                    delete player;
                }
            }
            apply_char_to_players();
            break;
        }
        }
    }
}

void offline_scene_init_stub_c(void) {}

void offline_scene_init_stub_b(void) {}

void offline_scene_init_stub_a(void) {}

void reset_offline_quest_game() {
    clear_controller_reset_request();
    reset_quest_state();
    switch_to_fallback_main_phase();
    clear_area_change_pending();
    clear_area_reload_pending();
    TLobby::clear_quest_active_flag();
}

void reset_offline_game() {
    clear_controller_reset_request();
    switch_to_fallback_main_phase();
    clear_area_change_pending();
    clear_area_reload_pending();
    TLobby::clear_quest_active_flag();
}

TPlyCharData global_character_data;
