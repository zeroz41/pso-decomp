// BOSS02's scene hooks in area_initializer_dispatch_table (FloorTransition.cpp): cleanup, then init.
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
#include "pso/boss/derolle/TObjBoss2Dust.h"
#include "pso/map/FloorWaveEvents.h"

// Load and release hooks run by run_load_callback_table / call_funcs_reverse.
FloorResourceCallbacks boss2_tunnel_callbacks[1] = {
    { init_boss2_tunnel, free_boss2_tunnel },
};

void debug_area_hook(s32 _w0) {}

s32 init_boss2_area(void) {
    load_floor_sound_bank(get_current_floor_area());
    if (load_area_resources() != 0) {
        return 0;
    }
    run_load_callback_table(boss2_tunnel_callbacks, sizeof(boss2_tunnel_callbacks));
    init_area_lights();
    create_area_tasks();
    create_boss2_tunnel();
    debug_area_hook(0);
    play_area_music("delo.adx");
    return 1;
}

void cleanup_boss2_area(void) {
    refresh_render_state();
    stop_audio_streams();
    call_funcs_reverse(boss2_tunnel_callbacks, sizeof(boss2_tunnel_callbacks));
    unload_current_floor_resources();
    update_current_floor();
    free_area_resources();
}
