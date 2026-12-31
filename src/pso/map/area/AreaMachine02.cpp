// MACHINE02's scene hooks in area_initializer_dispatch_table (FloorTransition.cpp): cleanup, then init.
#include "pso/map/area/AreaScene.h"
#include "pso/map/FloorArea.h"
#include "pso/map/FloorResourceCallbacks.h"
#include "pso/network/TLobby.h"
#include "pso/system/scene/AreaResourceLoad.h"
#include "pso/audio/SoundPlayback.h"
#include "pso/object/base/TObjAction.h"
#include "pso/audio/MusicControl.h"
#include "pso/audio/SoundRequests.h"
#include "pso/object/ambient/TObjLight_SceneLights.h"
#include "pso/map/FloorWaveEvents.h"
#include "pso/system/scene/OfflineGameScene.h"

s32 init_machine2_area(void) {
    load_floor_sound_bank(get_current_floor_area());
    if (load_area_resources() != 0) {
        return 0;
    }
    init_area_lights();
    create_area_tasks();
    debug_area_hook(0);
    if (is_split_screen()) {
        play_area_music("machin_b.adx");
    } else {
        init_music_sequencer(MUSIC_PROGRAM_MACHINE);
    }
    return 1;
}

void cleanup_machine2_area(void) {
    refresh_render_state();
    stop_audio_streams();
    update_current_floor();
    unload_current_floor_resources();
    free_area_resources();
}
