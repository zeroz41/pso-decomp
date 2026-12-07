#ifndef PSO_BOSS_GALGRYPHON_TOBJBOSS5PILLAR_H
#define PSO_BOSS_GALGRYPHON_TOBJBOSS5PILLAR_H

#include "types.h"
#include "pso/system/task/TObject.h"
#include <dolphin/mtx/GeoTypes.h>

struct NJS_MOTION;
struct NJS_OBJECT;
struct TObjBoss5PillarSmoke;

// A pillar of the Gal Gryphon arena. play_sound_once starts it: models[0] then
// plays its motion once with smoke on the model's nodes; models[1] is always drawn.
struct TObjBoss5Pillar : public TObject {
    // Values of state.
    enum state_id {
        STATE_WAITING = 0,
        STATE_PLAYING = 1,
        STATE_SMOKE_SETTLING = 2,
        STATE_DONE = 3,
    };

    static const char *class_name;
    TObjBoss5Pillar(TObject *parent, Vec *pos);
    virtual ~TObjBoss5Pillar();
    virtual void run_task();
    virtual void render();
    static TObjBoss5PillarSmoke *create_smoke(TObject *parent, NJS_OBJECT *node);
    static TObjBoss5Pillar *create(Vec *pos);
    void play_sound_once();

    s32 state; // a state_id: waiting, playing the motion, smoke settling, done
    f32 frame;
    f32 frame_step;
    s32 timer; // frames spent in STATE_SMOKE_SETTLING
    Vec position;
    NJS_OBJECT *models[2];
    NJS_MOTION *motions[2]; // played on models[0] and models[1]
    TObjBoss5PillarSmoke *smoke;
};

LAYOUT_ASSERT(TObjBoss5Pillar_size, sizeof(TObjBoss5Pillar) == 0x4C);

void pillar_update_stub();
void pillar_forward_stub();

#endif
