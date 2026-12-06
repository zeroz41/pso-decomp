#ifndef PSO_TECHNIQUE_TECHNIQUEEMITTERFLAG_H
#define PSO_TECHNIQUE_TECHNIQUEEMITTERFLAG_H

// Bits of the flags of a technique's particle rows (TechniqueEmitterSourceRow, TechniqueEmitter,
// GrantsEffectEntry). Each technique reads only some of them.
enum technique_emitter_flag {
    TECHNIQUE_EMITTER_BACKWARD = 0x1,      // emitted facing back along the cast (Foie, Barta)
    TECHNIQUE_EMITTER_FORWARD = 0x2,       // emitted facing along the cast
    TECHNIQUE_EMITTER_OFFSET = 0x4,        // kept at the technique's offset point turned by its heading (Megid)
    TECHNIQUE_EMITTER_AT_BASE = 0x10,      // spawned at the burst's own position, not above it (Rafoie)
    TECHNIQUE_EMITTER_MODEL = 0x20,        // gets a technique model attached
    TECHNIQUE_EMITTER_SCALED = 0x40,       // scaled by the row's scale
    TECHNIQUE_EMITTER_LOWERED = 0x800,     // placed below the technique's position (Gibarta)
    TECHNIQUE_EMITTER_REFRACTION = 0x1000, // spawned with PARTICLE_FLAG_REFRACTION
};

// The high half of the flags: the number of the technique_effect_bml model a TECHNIQUE_EMITTER_MODEL row attaches.
#define TECHNIQUE_EMITTER_MODEL_NUMBER_SHIFT 16
#define TECHNIQUE_EMITTER_MODEL_NUMBER(n)    ((n) << TECHNIQUE_EMITTER_MODEL_NUMBER_SHIFT)

#endif
