#ifndef PSO_TECHNIQUE_TTECGRANTSEFFRING_H
#define PSO_TECHNIQUE_TTECGRANTSEFFRING_H
#include "types.h"
#include "pso/system/NinjaTypes.h"
#include "pso/system/task/TObject.h"

// The flash TTecGrantsEff spawns every fifth frame: a ring-wave sprite that
// follows its owner entity, grows towards 1.2 and fades out.
// inferred names: owner_id, position, scale, color, frame, scale_rate.
class TTecGrantsEffRing : public TObject {
public:
    TTecGrantsEffRing(s32 owner_id, TObject *parent, Vec *pos, f32 start_scale);
    virtual ~TTecGrantsEffRing();
    virtual void render();
    virtual void run_task();
    u16 owner_id;   // find_entity_by_id'd each frame; NO_ENTITY_ID = no owner, use pos
    Vec position;   // the owner's position, copied each frame
    Vec scale;      // approaches 1.2 at scale_rate
    NJS_ARGB color; // fades to zero; the flash ends once alpha reaches 0
    s32 frame;      // ring-wave texture frame, cycles 0..6
    f32 scale_rate;
};

LAYOUT_ASSERT(TTecGrantsEffRing_size, sizeof(TTecGrantsEffRing) == 0x50);

#endif
