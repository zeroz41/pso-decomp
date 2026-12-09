#ifndef PSO_TECHNIQUE_TTECDARKSTOREEFF_H
#define PSO_TECHNIQUE_TTECDARKSTOREEFF_H
#include "types.h"
#include "pso/system/task/TObject.h"
#include <dolphin/mtx/GeoTypes.h>

class TObjPlayer;

// The dark technique charge: spawns its three particles every 10 frames at
// the caster m_actor while the charge flag 0x80 is set, up to 180 frames.
class TTecDarkStoreEff : public TObject {
public:
    TTecDarkStoreEff(TObjPlayer *actor, TObject *parent);
    virtual ~TTecDarkStoreEff();
    virtual void run_task();
    TObjPlayer *m_actor;
    Vec m_position;
    s32 m_age;
    s32 m_sound_handle;
};

LAYOUT_ASSERT(TTecDarkStoreEff_size, sizeof(TTecDarkStoreEff) == 0x34);

#endif
