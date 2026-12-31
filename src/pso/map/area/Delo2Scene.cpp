#include "types.h"
#include "pso/map/FloorResourceCallbacks.h"
#include "pso/map/FloorArea.h"
#include "pso/network/TLobby.h"
#include "pso/system/scene/AreaResourceLoad.h"
#include "pso/map/area/AreaScene.h"
#include "pso/audio/MusicControl.h"
#include "pso/object/base/TObjAction.h"
#include "pso/system/task/TMainTask.h"
#include "pso/render/FloorReflection.h"
#include "pso/boss/barbaray/TObjBoss7Dust.h"
#include "pso/object/ambient/TObjLight_SceneLights.h"
#include "pso/audio/SoundRequests.h"
#include "pso/map/area/Delo2Scene.h"
#include "pso/map/FloorWaveEvents.h"
#include "pso/audio/SoundPlayback.h"
#include "pso/system/scene/OfflineGameScene.h"

s32 init_scene_delo2(void) {
    load_floor_sound_bank(get_current_floor_area());
    if (load_area_resources() != 0) {
        return 0;
    }
    init_boss7_tunnel();
    init_area_lights();
    create_area_tasks();
    create_boss7_tunnel();
    debug_area_hook(0);
    play_area_music("delo2.adx");
    if (!is_split_screen()) {
        new TEffMirror(tl_particlemodel);
    }
    return 1;
}

void update_subsystems() {
    refresh_render_state();
    stop_audio_streams();
    stop_cue_stream();
    free_boss7_tunnel();
    unload_current_floor_resources();
    update_current_floor();
    free_area_resources();
}
