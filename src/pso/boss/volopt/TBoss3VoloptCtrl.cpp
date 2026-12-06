#include "types.h"
#include "pso/map/FloorPopulation.h"
#include "pso/boss/volopt/TBoss3Volopt.h"
#include "pso/boss/TBoss3VoloptMusicTrigger.h"
#include "pso/boss/volopt/TBoss3VoloptCtrl.h"
#include "pso/system/task/TMainTask.h"
#include "pso/player/TObjPlayer.h"
#include "pso/enemy/TObjEnemy.h"
#include "pso/object/base/TObjCharaHelpers.h"
#include "pso/ui/hud/TRaderMapCore.h"
#include "pso/camera/TCameraCtrl.h"
#include "pso/ui/keyboard/SystemBootInit.h"
#include "pso/audio/MusicControl.h"
#include "pso/audio/SoundRequests.h"
#include "pso/quest/QuestStoryFlags.h"
#include "pso/player/PlayerCommands.h"
#include "pso/player/PlayerSlots.h"
#include "pso/network/client_id.h"
#include "pso/ui/hud/SplitScreenQuery.h"
static const char *TBoss3VoloptCtrl_name = "TBoss3VoloptCtrl";

TBoss3VoloptCtrl::TBoss3VoloptCtrl() : TObject(tl_02) {
    m_name = TBoss3VoloptCtrl_name;
    phase = VOLOPT_CTRL_PHASE_START;
    countdown = 3;
}

TBoss3VoloptCtrl::~TBoss3VoloptCtrl() {}

void TBoss3VoloptCtrl::run_task() {
    countdown--;
    switch (phase) {
    case VOLOPT_CTRL_PHASE_START:
        phase = VOLOPT_CTRL_PHASE_COUNTDOWN;
        break;
    case VOLOPT_CTRL_PHASE_COUNTDOWN:
        if (countdown <= 0) {
            if (volopt_resources_loaded == 0) {
                TBoss3Volopt::move_to_arena(1);
                activate_camera_mode(CAMERA_MODE_FIXED);
                TObjPlayer::freeze_all_players();
                play_area_music("vol_opt2.adx");
                if (get_main_phase() != MAIN_PHASE_ONLINE) {
                    if (is_split_screen_active() == 1) {
                        unhide_room_set_objects(get_current_floor(), 0, 1);
                    } else if (get_story_flag(STORY_FLAG_RUINS_SEAL_OPEN) != 0) {
                        dispatch_state(VOLOPT_CTRL_STATE_NO_FIGHT_SEAL_OPEN);
                    } else {
                        dispatch_state(VOLOPT_CTRL_STATE_NO_FIGHT_SEAL_CLOSED);
                    }
                } else {
                    unhide_room_set_objects(get_current_floor(), 0, 1);
                }
                unhide_room_set_objects(get_current_floor(), 0, 3);
                new TBoss3VoloptMusicTrigger;
                phase = VOLOPT_CTRL_PHASE_RELEASE_PLAYERS;
                break;
            }
            phase = VOLOPT_CTRL_PHASE_DESTROY;
            break;
        }
        break;
    case VOLOPT_CTRL_PHASE_RELEASE_PLAYERS:
        restore_player_cameras();
        release_players_from_cutscene();
        queue_destruction();
        break;
    case VOLOPT_CTRL_PHASE_DESTROY:
        queue_destruction();
        break;
    }
}

void TBoss3VoloptCtrl::dispatch_state(TBoss3VoloptCtrl_state state) {
    switch (state) {
    case VOLOPT_CTRL_STATE_DEFEATED_ONLINE:
        unhide_room_set_objects(get_current_floor(), 0, 1);
        unhide_room_set_objects(get_current_floor(), 0, 3);
        return;
    case VOLOPT_CTRL_STATE_DEFEATED_SEAL_CLOSED:
        unhide_room_set_objects(get_current_floor(), 0, 3);
    case VOLOPT_CTRL_STATE_NO_FIGHT_SEAL_CLOSED:
        unhide_room_set_objects(get_current_floor(), 0, 2);
        set_wave_object_flags(get_current_floor(), 0, 2, -0x11, 0);
        return;
    case VOLOPT_CTRL_STATE_DEFEATED_SEAL_OPEN:
        unhide_room_set_objects(get_current_floor(), 0, 3);
    case VOLOPT_CTRL_STATE_NO_FIGHT_SEAL_OPEN:
        unhide_room_set_objects(get_current_floor(), 0, 2);
        return;
    case VOLOPT_CTRL_STATE_DEFEATED_SPLIT_SCREEN:
        unhide_room_set_objects(get_current_floor(), 0, 1);
        unhide_room_set_objects(get_current_floor(), 0, 3);
        return;
    }
}

TBoss3VoloptMusicTrigger::TBoss3VoloptMusicTrigger() : TObject(tl_02) {
    disallow_rendering();
}

TBoss3VoloptMusicTrigger::~TBoss3VoloptMusicTrigger() {}

void TBoss3VoloptMusicTrigger::run_task() {
    TObjPlayer *player = get_player_by_client_id(local_client_id);
    if (player != NULL && player->position.z >= 4000.0f) {
        init_music_sequencer(MUSIC_PROGRAM_ANCIENT);
        queue_destruction();
    }
}
