#ifndef PSO_BOSS_OLGAFLOW_TBOSS6THANKS_H
#define PSO_BOSS_OLGAFLOW_TBOSS6THANKS_H
#include "types.h"
#include "pso/system/task/TObject.h"

struct NJS_OBJECT;
struct NJS_TEXLIST;
struct NJS_MOTION;
class TParticleCtrl;

// run_task's states. WAIT_FOR_PLAYER waits for a player to come near and queues motion 1,
// START_MOTION waits until it plays and FADE_OUT fades the model out once it has ended, then destroys it.
enum TBoss6Thanks_state {
    BOSS6_THANKS_STATE_WAIT_FOR_PLAYER = 0,
    BOSS6_THANKS_STATE_START_MOTION = 1,
    BOSS6_THANKS_STATE_FADE_OUT = 2,
};

// Field and function names shared with its twin TBoss4Thanks (darkfalz) where the bodies line up.
struct TBoss6Thanks : public TObject {
    TBoss6Thanks(TObject *parent);
    virtual ~TBoss6Thanks();
    TBoss6Thanks_state state;
    s32 current_motion;
    s32 next_motion;
    f32 frame0;
    f32 frame1;
    f32 opacity;
    s32 fade_frame; // update_fade_out counts it to 120
    NJS_OBJECT *model0;
    NJS_OBJECT *model1;
    NJS_TEXLIST *texture0;
    NJS_TEXLIST *texture1;
    NJS_MOTION *motions[2];
    NJS_MOTION *motion1;
    TParticleCtrl *particle_emitters[4];
    virtual void run_task();
    virtual void render();
    // int: the body widens a bool (clrlwi) and its callers test r3 with a plain cmpwi.
    static s32 check_ship_door();
    // Story flag 154, set by the destructor (mark_thanks_shown) once the thanks were shown;
    // check_ship_door tests flag 152, the earned flag. int return for the same reason.
    static s32 was_thanks_shown();
    static void mark_thanks_shown();
    static void dispatch_darkfalz_phase();
    void update_particle_emitters();
    void destroy_effects();
    void clear_particle_emitters();
    int is_player_near();
    void update_fade_out();
    void advance_thanks_state();
    void mark_done();
    static void *create();
    static s32 is_ship_door_ready();
    static s32 try_dispatch_darkfalz_phase();
    static const char *class_name;
};

LAYOUT_ASSERT(TBoss6Thanks_size, sizeof(TBoss6Thanks) == 0x64);

// Particle effect id and the fade_frame range in which update_particle_emitters keeps it.
struct Boss6ThanksEmitter {
    s32 id;
    s32 first_frame;
    s32 last_frame;
};

s32 any_player_has_listed_equipment(void);

// Takes no argument: the body calls check_ship_door() without setting r3.
s32 is_boss6_ship_door_open(void);

#endif
