#ifndef PSO_TECHNIQUE_TECHNIQUEEMITTER_H
#define PSO_TECHNIQUE_TECHNIQUEEMITTER_H

#include "types.h"
#include "pso/technique/TechniqueEmitterFlag.h"

// One particle emitter an area technique places for a band (get_technique_level_tier): the
// particle entry, flags (technique_emitter_flag, the model number in the high half) and the scale.
struct TechniqueEmitter {
    u32 entry;
    u32 flags;
    f32 scale;
};

// A band's emitters.
struct TechniqueEmitterSet {
    const TechniqueEmitter *emitters;
    u32 count;
};

#endif
