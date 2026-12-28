#ifndef PSO_OBJECT_AMBIENT_TOBJENVSOUNDGLOBAL_H
#define PSO_OBJECT_AMBIENT_TOBJENVSOUNDGLOBAL_H

#include "types.h"
#include "pso/object/base/TObjMotion.h"
#include "pso/object/ambient/TObjEnvSound.h"

struct TObjEnvSoundGlobal : public TObjBase {
    TObjEnvSoundGlobal(TObject *parent, ObjectSetData *set_data);
    virtual ~TObjEnvSoundGlobal();
    f32 volume; // set_params[1] clamped to -127..127
    // the area's table row, cue -1 for none; mode 1 plays at its position, 2 everywhere at its volume
    EnvSoundRow sound;
    s32 setup_sound();
    virtual void render();
    virtual void run_task();
    static TObjBase *create(ObjectSetData *set_data);
};

LAYOUT_ASSERT(TObjEnvSoundGlobal_size, sizeof(TObjEnvSoundGlobal) == 0x9C);

#endif
