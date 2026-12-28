// Implements PlayerBattleScore, its ParticleCtrlHandle base and decrement_timer; they were one source file. The JP
// Trial build inlines ParticleCtrlHandle::destroy_particle and validate_ctrl into the PlayerBattleScore functions, and
// CodeWarrior inlines only bodies in the same file. Here their only callers are this file's, and they come before
// decrement_timer and the PlayerBattleScore code, not at the end where header inline copies go.
#include "types.h"
#include "pso/player/PlayerBattleScore.h"
#include "pso/player/TObjPlayer.h"
#include "pso/system/memory.h"
#include "pso/effect/particle/TParticleCtrl.h"
#include "pso/object/base/TObjColli.h"
#include "pso/object/base/ActorFlags.h"
#include "ArrayCount.h"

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

// amount weighted by the slot's per-target-kind factor: the bonus weight for
// player targets (ACTOR_FLAG_PLAYER), the normal weight otherwise.
f32 damage_weight(DamageStatSlot *slot, TObject *target, s32 amount) {
    f32 v;
    f32 k = (f32)amount;

    v = slot->normal_weight;
    if (static_cast<TObjColli *>(target)->test_actor_flags(ACTOR_FLAG_PLAYER)) {
        v = slot->bonus_weight;
    }
    return k * v;
}

s32 accumulate_damage_stats(DamageStatSlot *slot, TObject *target, s32 amount) {
    f32 value;
    f32 weighted;
    value = (f32)amount;
    slot->accumulated += value;
    value = damage_weight(slot, target, amount);
    weighted = value;
    slot->total += weighted;
    return (s32)weighted;
}

PlayerSubObjectSlots::PlayerSubObjectSlots() {
    s32 i;
    for (i = 0; i < ARRAY_COUNT(pad_0); i++) {
        pad_0[i] = 0;
    }
    pad_10 = 0;
    score = 0;
}
