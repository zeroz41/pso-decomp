#include "pso/map/FloorResourceCallbacks.h"
#include "pso/network/TLobby_Session.h"
#include "pso/ui/window/TWindowCtrl.h"
#include "pso/ui/window/TWindowCtrlMain.h"
#include "pso/system/TFadeCtrl.h"
#include "pso/ui/city/THunterGuildSeqOnlineTask.h"
#include "pso/object/lobby/LobbyGoGoBall.h"
#include "pso/object/lobby/TGoGoBallGame.h"
#include "pso/map/TSetManager.h"
#include "pso/network/TLobby.h"
#include "pso/system/scene/AreaResourceLoad.h"
#include "pso/network/TProtocol.h"
#include "pso/object/lobby/TLobbyEventTheme.h"
#include "pso/quest/TQuestColCtrl.h"
#include "pso/ui/hud/TRaderMapCore.h"
#include "pso/system/scene/TScene.h"
#include "pso/system/scene/TSceneSora.h"
#include "pso/object/switch/TSwitch.h"
#include "pso/player/TEffFrameBufTask.h"
#include "pso/map/FloorArea.h"

#include "types.h"
#include "pso/object/base/TObjAction.h"
#include "pso/ui/keyboard/SystemBootInit.h"
#include "pso/camera/TCameraCtrl.h"
#include "pso/camera/TCamPath.h"
#include "pso/npc/TObjNpcEnemy.h"
#include "pso/render/reflection.h"
#include "pso/object/TObjControl.h"
#include "pso/network/LegacyEnemyKill.h"
#include "pso/effect/particle/TParticleCtrl.h"
#include "pso/render/TFogCtrl.h"
#include "pso/npc/NpcPartnerControl.h"
#include "pso/npc/TObjEvtPlayer.h"
#include "pso/render/CameraCapture.h"
#include "pso/effect/TEffIndirectCtrl.h"
#include "pso/network/TradeProposalCmd.h"
#include "pso/render/TEffParticleModelListCtrl.h"
#include "pso/enemy/BattleParamTables.h"
#include "pso/ui/keyboard/KeyboardKeyState.h"
#include "pso/ui/window/TWindowSubGameEnd.h"
#include "pso/effect/TIndirectEffectDrawTask.h"
#include "pso/object/TObjSinBoard.h"
#include "pso/object/switch/TOChatSensor.h"
#include "pso/ui/chat/TSymbolChatCapture.h"
#include "pso/technique/TTecCtrl.h"
#include "pso/player/PhotonBlastResults.h"
#include "pso/ui/window/TWindowReturnCity.h"
#include "pso/camera/TCineCtrl.h"
#include "pso/system/MallocLoadFilePrc.h"
#include "pso/ui/frontend/TAdTitleTexGC.h"
#include "pso/map/area/AreaScene.h"
#include "pso/system/TGStream.h"
#include "pso/network/protocol/packet_classes.h"
#include "pso/map/FloorWaveEvents.h"
#include "pso/technique/TTecLuker.h"
#include "pso/object/quest/TObjQuestCol.h"
#include "pso/item/item_create.h"
#include "pso/system/scene/OfflineGameScene.h"

// Session resources, loaded front to back by run_area_load_tables and released
// back to front by free_area_resources (load, release pairs).
FloorResourceCallbacks session_resource_callbacks[29] = {
    { TCameraCtrl::reset_view_state, TCameraCtrl::reset },
    { TCameraCtrl::init_default_view, TCameraCtrl::reset_default_view },
    { reset_npc_enemy_anims_on_floor_load, forward_npc_enemy },
    { create_reflection_target, destroy_reflection_target },
    { init_camera_render_target, free_camera_render_target },
    { TScene::load_current_floor, TScene::free_scene_resources },
    { TSceneSora::load_sky_resources, TSceneSora::release_sky_scene },
    { TRaderMapCore::load_map_resources, TRaderMapCore::unload_floor_map },
    { setup_floor_decorations, clear_floor_flags_and_depart },
    { clear_area_seed_if_offline, object_control_on_floor_free_stub },
    { clear_legacy_enemy_kill_flags, release_legacy_enemy_kill_flags },
    { load_particle_entry_resources, TParticleCtrl::free_all },
    { TFogCtrl::update_fog_entries, TFogCtrl::release_fog_entries },
    { init_partner_dialogue, release_partner_dialogue },
    { reset_npc_proximity_target_on_floor_load, reset_npc_proximity_target_on_floor_free },
    { reset_quest_collision_ids_on_floor_load, reset_quest_collision_ids_on_floor_free },
    { reset_and_init_capture_texture, reset_and_release_capture_texture },
    { init_shadow_map_texture, release_shadow_map_texture },
    { load_indirect_dat, TEffIndirectCtrl::free_all },
    { close_trade_request_on_floor_load, close_trade_request_on_floor_unload },
    { clear_particle_model_list_on_floor_load, clear_particle_model_list_on_floor_free },
    { KeyboardKeyState::reset_global_keys_b, KeyboardKeyState::reset_global_keys_a },
    { clear_game_end_window_on_floor_load, clear_game_end_window_on_floor_free },
    { TIndirectEffectDrawTask::clear_instance_on_floor_load, TIndirectEffectDrawTask::clear_instance_on_floor_free },
    { clear_signboard_texture_buffer_pointer, free_global_buffer },
    { chat_sensor_on_floor_load, chat_sensor_on_floor_free },
    { symbol_chat_capture_on_floor_load, symbol_chat_capture_on_floor_free },
    { reset_return_city_scan_on_floor_load, return_city_on_floor_free },
    { TTecLuker::reset_visit_counts_on_floor_load, TTecLuker::reset_visit_counts_on_floor_free },
};

// Field-only resources: loaded and released only outside Pioneer 2 and the lobby.
FloorResourceCallbacks field_resource_callbacks[4] = {
    { load_technique_resources, free_technique_resources },
    { load_photon_blast_resources, release_photon_blast_resources },
    { load_camera_banks, free_camera_banks },
    { update_battle_params, NULL },
};

void reset_quest_collision_ids_on_floor_free(void) {
    quest_collision_next_id = 0;
}

void reset_quest_collision_ids_on_floor_load(void) {
    quest_collision_next_id = 0;
}

void abort_area_load() {
    clear_load_reset_request();
    run_reset_callback();
    clear_reset_callback();
}

s32 load_area_resources() {
    install_phase_reset_callback();
    if (run_area_load_tables() == 0) {
        abort_area_load();
        return 1;
    }
    load_area_gsl();
    if (run_current_floor_initialize_callbacks() == 0) {
        close_gsl_archive();
        abort_area_load();
        return 1;
    }
    if (load_current_floor_resources() == 0) {
        close_gsl_archive();
        abort_area_load();
        return 1;
    }
    close_gsl_archive();
    if (is_load_reset_pending()) {
        abort_area_load();
        return 1;
    }
    clear_reset_callback();
    return 0;
}

s32 run_area_load_tables() {
    s32 second_result;
    s32 first_result = run_load_callback_table(session_resource_callbacks, sizeof(session_resource_callbacks));
    if (first_result == 0) {
        return first_result;
    }
    if ((get_current_floor_area() != AREA_PIONEER2_EP1) && (get_current_floor_area() != AREA_LOBBY) &&
        (get_current_floor_area() != AREA_PIONEER2_EP2)) {
        second_result = run_load_callback_table(field_resource_callbacks, sizeof(field_resource_callbacks));
        if (second_result == 0) {
            return second_result;
        }
    }
    if (get_current_floor_area() == AREA_LOBBY) {
        load_obj_lobby_main();
        load_lobby_textures();
        load_player_tex_texture();
    }
    return 1;
}

void free_area_resources() {
    if (get_current_floor_area() == AREA_LOBBY) {
        free_player_tex_texture();
        free_lobby_textures();
        free_obj_lobby_main();
    }
    if ((get_current_floor_area() != AREA_PIONEER2_EP1) && (get_current_floor_area() != AREA_LOBBY) &&
        (get_current_floor_area() != AREA_PIONEER2_EP2)) {
        call_funcs_reverse(field_resource_callbacks, sizeof(field_resource_callbacks));
    }
    call_funcs_reverse(session_resource_callbacks, sizeof(session_resource_callbacks));
}

void create_area_tasks() {
    create_area_fog_ctrl();
    if (!is_split_screen()) {
        new TEffFrameBufTask(tl_particlemodel, 1);
        new TEffFrameBufTask(tl_particlemodel, 0);
        new TEffParticleModelListCtrl(tl_particlemodel);
        new TIndirectEffectDrawTask(tl_particlemodel);
    }
    cleanup_game_objects();
    TScene::create();
    TSceneSora::create_instance();
    TSetManager::create();
    activate_triggered_floor_events();
    new TWindowCtrlMain();
    new TWindowCtrl(tl_00);
    new TFadeCtrl(tl_fade);
    begin_fade_in_from_black(0);
    new TCineCtrl(tl_00);
    TRaderMapCore::create();
    restore_floor_telepipes();
    new TNpcPartnerSpawner(tl_06);
    new TSwitch(tl_00);
    TQuestColCtrl::init();
    if (get_current_floor_area() == AREA_LOBBY) {
        TLobbyEventTheme::create();
    }
    if ((get_current_floor_area() == AREA_LOBBY) && is_scene_ready()) {
        TGoGoBallGame::create();
    }
    if ((get_main_phase() == MAIN_PHASE_ONLINE) &&
        ((get_current_floor_area() == AREA_PIONEER2_EP1) || (get_current_floor_area() == AREA_PIONEER2_EP2))) {
        new THunterGuildSeqOnlineTask(tl_01);
    }
    new TTecCtrl(tl_01);
}
