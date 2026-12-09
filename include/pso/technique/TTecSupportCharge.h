#ifndef PSO_TECHNIQUE_TTECSUPPORTCHARGE_H
#define PSO_TECHNIQUE_TTECSUPPORTCHARGE_H
#include "types.h"
#include "pso/system/task/TObject.h"
#include "pso/system/vector.h"

struct TObjPlayer;

// Support technique charge effect: follows the casting player and spawns particles
// until the charge ends.
class TTecOtherStoreEff : public TObject {
public:
    TTecOtherStoreEff(TObjPlayer *actor, TObject *parent);
    virtual ~TTecOtherStoreEff();
    virtual void run_task();
    TObjPlayer *actor;
    Vec position;
    s32 age;
    s32 sound;
};

LAYOUT_ASSERT(TTecOtherStoreEff_size, sizeof(TTecOtherStoreEff) == 0x34);

#endif
