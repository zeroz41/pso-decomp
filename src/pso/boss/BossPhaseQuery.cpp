#include "types.h"
#include "pso/boss/BossPhaseQuery.h"
#include "pso/network/TLobby.h"
#include "pso/boss/darkfalz/TBoss4DarkFalz.h"
#include "pso/ui/TLevelSelect.h"
#include "pso/system/Difficulty.h"

int is_boss_phase_reached() {
    s32 phase;

    if (dark_falz_controller_instance == 0) {
        return 0;
    }
    phase = dark_falz_controller_instance->get_phase();
    if (game_difficulty_selection == DIFFICULTY_NORMAL) {
        return (phase >= TBoss4DarkFalz::STATE_DIE_TYPE2) ? 1 : 0;
    }
    return (phase >= TBoss4DarkFalz::STATE_DIE_TYPE3) ? 1 : 0;
}
