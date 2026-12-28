// JUNGLE01-07's scene hooks in area_initializer_dispatch_table (FloorTransition.cpp): cleanup, then init.
#include "pso/map/area/JungleScene.h"
#include "types.h"
#include "pso/map/FloorResourceCallbacks.h"
#include "pso/player/TObjPlayer.h"
#include "pso/network/TLobby.h"
#include "pso/system/scene/AreaResourceLoad.h"
#include "pso/object/ambient/TObjMistCtrl.h"
#include "pso/audio/MusicControl.h"
#include "pso/object/base/TObjAction.h"
#include "pso/system/task/TMainTask.h"
#include "pso/ui/keyboard/SystemBootInit.h"
#include "pso/camera/TCameraCtrl.h"
#include "pso/object/ambient/TObjLight_SceneLights.h"
#include "pso/quest/QuestStoryFlags.h"
#include "pso/map/FloorWaveEvents.h"
#include "pso/audio/SoundPlayback.h"
#include "pso/system/GameModeQueries.h"
#include "pso/system/scene/OfflineGameScene.h"

s32 init_jungle_area() {
    load_floor_sound_bank(get_current_floor_area());
    if (load_area_resources() != 0) {
        return 0;
    }
    init_area_lights();
    create_area_tasks();
    if ((get_main_phase() != MAIN_PHASE_OFFLINE_GAME) || !is_quest_active()) {
        switch (((s32)get_current_floor_area())) {
        case AREA_CENTRAL_CONTROL_AREA:
            set_story_flag_or_send_quest_flag(STORY_FLAG_CENTRAL_CONTROL_AREA_REACHED);
            break;
        }
    }
    if (is_split_screen()) {
        play_area_music("j_b.adx");
    } else {
        init_music_sequencer(MUSIC_PROGRAM_JUNGLE);
    }
    if (!is_split_screen_active() && (((s32)get_current_floor_area()) == AREA_CENTRAL_CONTROL_AREA)) {
        TObjMistCtrl::create(tl_05, NULL);
    }
    return 1;
}

void cleanup_jungle_area() {
    refresh_render_state();
    stop_audio_streams();
    unload_current_floor_resources();
    update_current_floor();
    free_area_resources();
}
