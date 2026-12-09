#ifndef PSO_TECHNIQUE_TTECTHUNDERSTOREEFF_H
#define PSO_TECHNIQUE_TTECTHUNDERSTOREEFF_H
#include "types.h"
#include "pso/system/task/TObject.h"
#include "pso/system/vector.h"

struct TObjPlayer;

// The lightning technique charge effect (inferred from its particles and run_task):
// it follows the caster m_actor and lives while the charge flag 0x80 is set, up to
// 180 frames.

class TTecThunderStoreEff : public TObject {
public:
    TTecThunderStoreEff(TObjPlayer *actor, TObject *parent);
    virtual ~TTecThunderStoreEff();
    virtual void run_task();
    TObjPlayer *m_actor;
    Vec m_position;
    s32 m_age;
    s32 m_sound_handle;
};

LAYOUT_ASSERT(TTecThunderStoreEff_size, sizeof(TTecThunderStoreEff) == 0x34);

#endif
