#include "types.h"
#include "pso/player/PlayerBattleScore.h"
#include "pso/player/TObjPlayer.h"
#include "pso/system/memory.h"

void PlayerBattleScore::reset() {
    TObjPlayer::reset_particle_ctrl(this);
    kills.reset();
    deaths.reset();
    damage_taken.reset();
    damage_given.reset();
    meseta.reset();
}

void TObjPlayer::reset_particle_ctrl(ParticleCtrlHandle *handle) {
    handle->timer = 0;
    handle->destroy_particle();
}

PlayerBattleScore::~PlayerBattleScore() {
    destroy_particle();
}

PlayerBattleScore::PlayerBattleScore() {
    ctrl = NULL;
    TObjPlayer::reset_particle_ctrl(this);
}
