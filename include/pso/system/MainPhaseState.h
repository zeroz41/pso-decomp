#ifndef PSO_SYSTEM_MAINPHASESTATE_H
#define PSO_SYSTEM_MAINPHASESTATE_H

#include "types.h"
#include "pso/system/MainPhase.h"

// MainPhaseState::result: why the running main phase ends. main() runs the phase's update until it is set.
enum main_phase_result {
    MAIN_PHASE_RESULT_RUNNING = 0,
    MAIN_PHASE_RESULT_REQUESTED = 1, // request_main_phase
    MAIN_PHASE_RESULT_QUEUED = 2,    // request_queued_main_phase
    MAIN_PHASE_RESULT_FALLBACK = 3,  // switch_to_fallback_main_phase
};

struct MainPhaseState {
    main_phase_id cur;
    main_phase_id next;
    main_phase_id queued_main_phase;
    main_phase_id fallback;
    main_phase_result result;
    main_phase_id prev;
};

extern "C" MainPhaseState main_phase_state;

#endif
