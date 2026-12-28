// VERSUS02's (and RUINS01/02's) scene hooks in area_initializer_dispatch_table (FloorTransition.cpp): cleanup, then init.
#include "pso/map/area/AreaScene.h"
#include "pso/map/Episode.h"
#include "pso/map/FloorArea.h"
#include "pso/map/FloorResourceCallbacks.h"
#include "pso/network/TLobby.h"
#include "pso/system/scene/AreaResourceLoad.h"
#include "pso/audio/SoundPlayback.h"
#include "pso/object/base/TObjAction.h"
#include "pso/audio/MusicControl.h"
#include "pso/audio/SoundRequests.h"
#include "pso/object/ambient/TObjLight_SceneLights.h"
#include "pso/boss/darkfalz/TBoss4DarkFalz.h"
#include "pso/camera/TCameraCtrl.h"
#include "pso/ui/keyboard/SystemBootInit.h"
#include "pso/quest/QuestStoryFlags.h"
#include "pso/map/FloorWaveEvents.h"
#include "pso/system/scene/OfflineGameScene.h"

s32 init_temple_area(void) {
    load_floor_sound_bank(get_current_floor_area());
    if (load_area_resources() != 0) {
        return 0;
    }
    init_area_lights();
    create_area_tasks();
    if ((get_main_phase() != MAIN_PHASE_OFFLINE_GAME) || !is_quest_active()) {
        switch (get_current_floor_area()) {
        case AREA_VR_TEMPLE_BETA:
            set_story_flag_or_send_quest_flag(STORY_FLAG_VR_TEMPLE_BETA_REACHED);
            break;
        }
    }
    debug_area_hook(0);
    if (is_split_screen()) {
        play_area_music("r_b.adx");
    } else if (get_episode() == EPISODE_2) {
        init_music_sequencer(MUSIC_PROGRAM_RUIN);
    }
    return 1;
}

void cleanup_temple_area(void) {
    refresh_render_state();
    stop_audio_streams();
    unload_current_floor_resources();
    update_current_floor();
    free_area_resources();
}
