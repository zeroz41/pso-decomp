#ifndef PSO_OBJECT_AMBIENT_TOBJENVSOUND_H
#define PSO_OBJECT_AMBIENT_TOBJENVSOUND_H

#include "types.h"
#include "pso/object/base/TObjMotion.h"

// How an environment sound plays (EnvSoundRow::mode), named after the play_persistent_sound call each makes.
enum env_sound_mode {
    ENV_SOUND_NO_ROW = -1,       // the area has no table
    ENV_SOUND_OFF = 0,           // plays nothing
    ENV_SOUND_POSITIONAL = 1,    // at the object's position, no volume
    ENV_SOUND_VOLUME_DRIVEN = 2, // with the object's volume (flags 2)
};

// A row of an area's environment sound table (environment_sound_tables_by_area), picked by set
// parameter 0: the sound cue and how it plays (env_sound_mode).
struct EnvSoundRow {
    s32 cue;
    s32 mode;
};

struct TObjEnvSound : public TObjBase {
    TObjEnvSound(TObject *parent, ObjectSetData *set_data);
    virtual ~TObjEnvSound();
    f32 radius;        // scale.z, or 200 when that is not positive
    s32 attenuation;   // set_params[1] clamped to -127..127
    EnvSoundRow sound; // the area's table row (cue and env_sound_mode)
    virtual void render();
    virtual void run_task();
    // Whether the camera is within the given squared distance of the object.
    s32 is_within_camera_distance_sq(f32 distance_sq);
    s32 is_sound_enabled(s32 cue);
    static TObjBase *create(ObjectSetData *set_data);
};

LAYOUT_ASSERT(TObjEnvSound_size, sizeof(TObjEnvSound) == 0xA0);

#endif
