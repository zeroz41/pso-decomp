#include "types.h"
#include "pso/quest/challenge/ChallengeTaskQuery.h"
#include "pso/quest/challenge/TChallenge.h"

s32 is_challenge_task_running(void) {
    bool running = false;
    if (challenge_task != NULL && challenge_task->state == 2)
        running = true;
    return running;
}
