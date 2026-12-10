// Implements PlayerBattleScore, its ParticleCtrlHandle base and decrement_timer; they were one source file. The JP
// Trial build inlines ParticleCtrlHandle::destroy_particle and validate_ctrl into the PlayerBattleScore functions, and
// CodeWarrior inlines only bodies in the same file. Here their only callers are this file's, and they come before
// decrement_timer and the PlayerBattleScore code, not at the end where header inline copies go.
#include "types.h"
#include "pso/player/PlayerBattleScore.h"
#include "pso/player/TObjPlayer.h"
#include "pso/system/memory.h"
#include "pso/player/CountdownTimer.h"
#include "pso/effect/particle/TParticleCtrl.h"

PlayerBattleScore::PlayerBattleScore() {
    ctrl = NULL;
    TObjPlayer::reset_particle_ctrl(this);
}

PlayerBattleScore::~PlayerBattleScore() {
    destroy_particle();
}

void TObjPlayer::reset_particle_ctrl(ParticleCtrlHandle *handle) {
    handle->timer = 0;
    handle->destroy_particle();
}

void PlayerBattleScore::reset() {
    TObjPlayer::reset_particle_ctrl(this);
    kills.reset();
    deaths.reset();
    damage_taken.reset();
    damage_given.reset();
    meseta.reset();
}

s32 decrement_timer(s32 *timer) {
    *timer -= 1;
    if ((s32)*timer < 0) {
        *timer = 0;
        return 0;
    }
    return 1;
}

void ParticleCtrlHandle::destroy_particle() {
    if (validate_ctrl() != NULL) {
        ctrl->queue_destruction();
    }
}

TParticleCtrl *ParticleCtrlHandle::validate_ctrl() {
    if (ctrl != NULL && !ctrl->has_name(TParticleCtrl::class_name)) {
        ctrl = NULL;
    }
    return ctrl;
}
