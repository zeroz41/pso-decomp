#include "types.h"
#include "pso/system/MainPhaseCheck.h"
#include "pso/system/MainPhase.h"

s32 is_game_scene_phase(MainPhaseState *state) {
    u8 result = 0;
    s32 phase = state->cur;
    if (phase == MAIN_PHASE_OFFLINE_GAME || phase == MAIN_PHASE_ONLINE) {
        result = 1;
    }
    return result;
}
