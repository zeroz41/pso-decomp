#include "pso/effect/particle/ParticleFactory.h"
#include "pso/effect/TEffGuard.h"
#include "pso/system/vector.h"
#include "pso/system/SoundEffect.h"
#include "pso/system/task/TObject.h"
#include "pso/object/base/TObjAction.h"
const char *TEffGuard::class_name = "TEffGuard";

void TEffGuard::create(Vec *position) {
    new TEffGuard(position);
    play_sound_effect(0x4001AA00, position, 0, 0);
}

TEffGuard::TEffGuard(const Vec *initial_position) : TEffect() {
    m_name = class_name;
    VecCopy(&position, initial_position);
    state = STATE_SPAWN_PARTICLES;
}

TEffGuard::~TEffGuard() {}

void TEffGuard::run_task() {
    s32 particle;
    switch (state) {
    case STATE_SPAWN_PARTICLES:
        particle = 0;
        state = STATE_EXPIRE;
        do {
            spawn_particle_effect(&position, particle);
            particle++;
        } while (particle < 4);
        return;
    case STATE_EXPIRE:
        age++;
        if (age > 60) {
            queue_destruction();
        }
        return;
    }
}
