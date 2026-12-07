#ifndef PSO_OBJECT_AMBIENT_TOBJENVSOUNDGLOBAL_H
#define PSO_OBJECT_AMBIENT_TOBJENVSOUNDGLOBAL_H

#include "types.h"
#include "pso/object/base/TObjMotion.h"
#include "pso/object/ambient/TObjEnvSound.h"

struct TObjEnvSoundGlobal : public TObjBase {
    TObjEnvSoundGlobal(TObject *parent, ObjectSetData *set_data);
    virtual ~TObjEnvSoundGlobal();
    f32 attenuation; // set_params[1] clamped to -127..127
    // the area's table row, cue -1 for none; mode 1 plays at its position, 2 everywhere with the attenuation
    EnvSoundRow sound;
    s32 setup_sound();
    // Copies an area table row (cue and mode) into an object's sound.
    static void copy_env_sound_row(EnvSoundRow *dst, EnvSoundRow *src);
    virtual void render();
    virtual void run_task();
    static TObjBase *create(ObjectSetData *set_data);
};

LAYOUT_ASSERT(TObjEnvSoundGlobal_size, sizeof(TObjEnvSoundGlobal) == 0x9C);

#endif
