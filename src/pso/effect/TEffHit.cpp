#include "pso/effect/particle/ParticleFactory.h"
#include "pso/effect/TEffHit.h"
#include "pso/system/vector.h"
#include "pso/system/task/TObject.h"
#include "pso/object/base/TObjAction.h"
const char *TEffHit::class_name = "TEffHit";

void TEffHit::create(const Vec *position) {
    new TEffHit(position);
}

TEffHit::TEffHit(const Vec *initial_position) : TEffect() {
    m_name = class_name;
    VecCopy(&position, initial_position);
    state = STATE_SPAWN_PARTICLES;
}

TEffHit::~TEffHit() {}

void TEffHit::run_task() {
    Vec shifted_position;
    s32 particle;
    switch (state) {
    case STATE_SPAWN_PARTICLES:
        particle = 0;
        state = STATE_EXPIRE;
        do {
            if (particle == 2) {
                shifted_position.x = position.x;
                shifted_position.y = position.y - 15.0f;
                shifted_position.z = position.z;
                spawn_particle_effect(&shifted_position, particle + 4);
            } else if (particle == 3) {
                spawn_particle_effect(&position, 13);
            } else {
                spawn_particle_effect(&position, particle + 4);
            }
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
