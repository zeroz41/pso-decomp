// CITY's (and LABO's) scene hooks in area_initializer_dispatch_table (FloorTransition.cpp): cleanup, then init.
#include "pso/map/area/AreaScene.h"
#include "pso/map/FloorArea.h"
#include "pso/map/FloorResourceCallbacks.h"
#include "pso/network/TLobby.h"
#include "pso/system/scene/AreaResourceLoad.h"
#include "pso/audio/SoundPlayback.h"
#include "pso/object/ambient/TObjLight_SceneLights.h"
#include "pso/item/shop/ShopArmorStock.h"
#include "pso/item/shop/ShopToolStock.h"
#include "pso/item/shop/ShopWeaponStock.h"
#include "pso/object/city/TObjCityAirCar_Car.h"
#include "pso/object/collision/TObjBgmColCtrl.h"
#include "pso/quest/TQuestBgmCtrl.h"
#include "pso/quest/TQuestListChallenge.h"
#include "pso/quest/TQuestListOffline.h"
#include "pso/quest/TQuestVmDownLoadServer.h"
#include "pso/system/task/TMainTask.h"
#include "pso/system/GbaDownloadRuntime.h"
#include "pso/ui/city/TCheckRoomSequence.h"
#include "pso/ui/city/TShopGetItemWindow.h"
#include "pso/map/FloorWaveEvents.h"
#include "pso/audio/SoundRequests.h"
#include "pso/ui/window/TObjBagWarnWin.h"
#include "pso/object/city/TObjCityAirCar_Ctrl.h"
#include "pso/object/city/TObjCitySeasonEventCtrl.h"
#include "pso/ui/city/JudgeItem.h"
#include "pso/audio/MusicControl.h"
#include "pso/ui/CounterTextLookup.h"

// Load and release hooks run by run_load_callback_table / call_funcs_reverse.
FloorResourceCallbacks TLobby_scene_load_callback_table[12] = {
    { create_named_lobby_object, free_singleton },
    { load_weapon_random_tables, free_weapon_random_tables },
    { load_armor_random_table, free_armor_random_table },
    { load_tool_random_rel, free_tool_random_rel },
    { load_judge_item, free_judge_item },
    { TQuestListOffline::reset_global_if_not_split_screen, TQuestListOffline::free_global },
    { reset_globals2, TQuestListChallenge::reset_globals },
    { TObjCitySeasonEventCtrl::load_resources, TObjCitySeasonEventCtrl::free_resources },
    { TCheckRoomSequence::alloc_item_buffers, TCheckRoomSequence::free_bank_item_records },
    { measure_traffic_path_lengths, free_buffer_pair_table },
    { TQuestVmDownLoadServer::reset_download_state, TQuestVmDownLoadServer::free_download_buffers },
    { gba_download_alloc_buffer, gba_download_free_buffer },
};

s32 init_city_area(void) {
    load_floor_sound_bank(get_current_floor_area());
    init_city_area_stub();
    if (load_area_resources() != 0) {
        return 0;
    }
    init_area_lights();
    init_shop_world_context();
    run_load_callback_table(TLobby_scene_load_callback_table, sizeof(TLobby_scene_load_callback_table));
    lobby_rule_settings.reset_settings_to_default();
    create_area_tasks();
    TObjBgmColCtrl::create_controller();
    if (get_current_floor_area() == AREA_PIONEER2_EP1) {
        new TObjCityAirCar_Ctrl(tl_05);
    }
    new TQuestBgmCtrl(tl_05);
    create_bag_warn_window_4p(tl_07);
    return 1;
}

void cleanup_city_area(void) {
    refresh_render_state();
    stop_audio_streams();
    cleanup_city_area_stub();
    call_funcs_reverse(TLobby_scene_load_callback_table, sizeof(TLobby_scene_load_callback_table));
    unload_current_floor_resources();
    update_current_floor();
    free_area_resources();
}
