#include "types.h"
#include "pso/map/FloorResourceCallbacks.h"
#include "pso/map/FloorArea.h"
#include "pso/boss/olgaflow/TBoss6EmptyWarp.h"
#include "pso/network/TLobby.h"
#include "pso/system/scene/AreaResourceLoad.h"
#include "pso/audio/MusicControl.h"
#include "pso/object/base/TObjAction.h"
#include "pso/system/task/TMainTask.h"
#include "pso/render/FloorReflection.h"
#include "pso/boss/goldragon/Boss8DemoObjects.h"
#include "pso/object/ambient/TObjLight_SceneLights.h"
#include "pso/audio/SoundRequests.h"
#include "pso/map/area/Dragon2Scene.h"
#include "pso/map/FloorWaveEvents.h"
#include "pso/audio/SoundPlayback.h"
#include "pso/system/scene/OfflineGameScene.h"

s32 load_dragon2_scene(void) {
    load_floor_sound_bank(get_current_floor_area());
    if (load_area_resources() != 0) {
        return 0;
    }
    load_static_resource_callbacks();
    init_area_lights();
    create_area_tasks();
    create_boss8_demo_objects();
    play_area_music("dragon2.adx");
    return 1;
}

void update_field_state() {
    refresh_render_state();
    stop_audio_streams();
    stop_cue_stream();
    free_static_resource_callbacks();
    unload_current_floor_resources();
    update_current_floor();
    free_area_resources();
}

s32 init_particle_model() {
    load_floor_sound_bank(get_current_floor_area());
    if (load_area_resources() != 0) {
        return 0;
    }
    init_area_lights();
    create_area_tasks();
    if (!is_split_screen()) {
        new TEffMirror(tl_particlemodel);
    }
    TBoss6EmptyWarp::create();
    return 1;
}

void refresh_lobby_state() {
    refresh_render_state();
    stop_audio_streams();
    stop_cue_stream();
    unload_current_floor_resources();
    update_current_floor();
    free_area_resources();
}
