// MACHINE01's scene hooks in area_initializer_dispatch_table (FloorTransition.cpp): cleanup, then init.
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
#include "pso/boss/darkfalz/TBoss4DarkFalz.h"
#include "pso/camera/TCameraCtrl.h"
#include "pso/ui/keyboard/SystemBootInit.h"
#include "pso/quest/QuestStoryFlags.h"
#include "pso/map/FloorWaveEvents.h"
#include "pso/system/scene/OfflineGameScene.h"

s32 init_machine1_area(void) {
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
    if ((get_main_phase() != MAIN_PHASE_OFFLINE_GAME) || !is_quest_active()) {
        set_story_flag_or_send_quest_flag(STORY_FLAG_MINE_REACHED);
    }
    return 1;
}

void cleanup_machine1_area(void) {
    refresh_render_state();
    stop_audio_streams();
    update_current_floor();
    unload_current_floor_resources();
    free_area_resources();
}
