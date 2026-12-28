#include "types.h"
#include "pso/quest/challenge/TChallenge4P.h"
#include "pso/map/Episode.h"
#include "pso/system/GameModeQueries.h"
#include "pso/camera/TCameraCtrl.h"
#include "pso/quest/challenge/ChallengeMode.h"
#include "pso/ui/hud/TRaderMapCore.h"
#include "pso/player/TObjPlayer.h"
#include "pso/ui/TLevelSelect.h"
#include "pso/system/Difficulty.h"
#include "pso/object/base/TObjAction.h"
#include "pso/system/scene/TScene.h"
#include "pso/system/scene/OfflineGameScene.h"

int get_ult_map_flag() {
    return ult_map_flag;
}

s32 is_split_screen_active() {
    return is_split_screen() == 1 ? 1 : 0;
}

s32 get_game_play_mode(void) {
    s32 n;
    s32 r;
    if (is_challenge_mode() == 1) {
        return GAME_PLAY_MODE_CHALLENGE;
    }
    if (is_challenge_mode_active() == 1) {
        return GAME_PLAY_MODE_CHALLENGE;
    }
    n = TObjPlayer::get_player_count();
    r = GAME_PLAY_MODE_NORMAL;
    if (n > 0) {
        r = GAME_PLAY_MODE_BATTLE;
    }
    return r;
}

s32 is_challenge_quest_active(void) {
    if ((get_game_play_mode() == GAME_PLAY_MODE_CHALLENGE) && (is_quest_active() == 1)) {
        return 1;
    }
    return 0;
}

s32 is_game_quest_active() {
    if ((get_game_play_mode() == GAME_PLAY_MODE_BATTLE) && (is_quest_active() == 1)) {
        return 1;
    }
    return 0;
}

s32 get_active_view_count() {
    if (is_split_screen_active() == 1) {
        return TCameraCtrl::get_view_count();
    }
    return 1;
}

s32 is_ult_map() {
    if ((game_difficulty_selection == DIFFICULTY_ULTIMATE) && (get_episode() == EPISODE_1)) {
        return 1;
    }
    if (get_ult_map_flag()) {
        return 1;
    }
    return 0;
}
