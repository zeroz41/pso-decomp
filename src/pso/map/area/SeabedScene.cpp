// SEABED01/02's scene hooks in area_initializer_dispatch_table (FloorTransition.cpp): cleanup, then init.
#include "pso/map/area/SeabedScene.h"
#include "types.h"
#include "pso/map/FloorResourceCallbacks.h"
#include "pso/player/TObjPlayer.h"
#include "pso/network/TLobby.h"
#include "pso/system/scene/AreaResourceLoad.h"
#include "pso/audio/MusicControl.h"
#include "pso/object/base/TObjAction.h"
#include "pso/system/task/TMainTask.h"
#include "pso/render/FloorReflection.h"
#include "pso/ui/keyboard/SystemBootInit.h"
#include "pso/camera/TCameraCtrl.h"
#include "pso/map/area/AreaScene.h"
#include "pso/object/ambient/TObjLight_SceneLights.h"
#include "pso/quest/QuestStoryFlags.h"
#include "pso/map/FloorWaveEvents.h"
#include "pso/audio/SoundPlayback.h"
#include "pso/system/scene/OfflineGameScene.h"

s32 init_seabed_area() {
    floor_area area;

    load_floor_sound_bank(get_current_floor_area());
    if (load_area_resources() != 0) {
        return 0;
    }
    init_area_lights();
    if (!is_split_screen()) {
        new TEffMirror(tl_particlemodel);
    }
    create_area_tasks();
    debug_area_hook(0);
    if (is_split_screen()) {
        play_area_music("w_b.adx");
    } else {
        init_music_sequencer(MUSIC_PROGRAM_SEABED);
    }
    if ((get_main_phase() != MAIN_PHASE_OFFLINE_GAME) || !is_quest_active()) {
        area = get_current_floor_area();
        switch (area) {
        case AREA_SEABED_UPPER:
            set_story_flag_or_send_quest_flag(STORY_FLAG_SEABED_UPPER_REACHED);
            break;
        case AREA_SEABED_LOWER:
            set_story_flag_or_send_quest_flag(STORY_FLAG_SEABED_LOWER_REACHED);
            break;
        }
    }
    return 1;
}

void cleanup_seabed_area() {
    refresh_render_state();
    stop_audio_streams();
    unload_current_floor_resources();
    update_current_floor();
    free_area_resources();
}
