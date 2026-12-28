#include "pso/effect/particle/ParticleFactory.h"
#include "types.h"
#include "pso/object/fence/TLazerFenceSw.h"
#include "pso/object/container/TObjContainerBase.h"
#include "pso/object/container/TContainerAncient01R.h"

void TContainerAncient01R::trigger_spawn(const Vec *position, s32 effect_id) {
    spawn_particle_effect(position, effect_id);
}
