#ifndef PSO_BOSS_OLGAFLOW_TBOSS6THANKS_H
#define PSO_BOSS_OLGAFLOW_TBOSS6THANKS_H
#include "types.h"
#include "pso/system/task/TObject.h"

struct NJS_OBJECT;
struct NJS_TEXLIST;
struct NJS_MOTION;
class TParticleCtrl;

// Field and function names shared with its twin TBoss4Thanks (darkfalz) where the bodies line up.
struct TBoss6Thanks : public TObject {
    // run_task's states, as TBoss4Thanks::state_id: it waits for a player to come near (wait_for_player), then for the second
    // motion to start (wait_for_second_motion), then fades out once the first motion is back (update_fade_out) and
    // destroys itself.
    enum state_id {
        STATE_WAIT_PLAYER = 0,
        STATE_WAIT_MOTION = 1,
        STATE_FADE_OUT = 2,
    };

    TBoss6Thanks(TObject *parent);
    virtual ~TBoss6Thanks();
    state_id state;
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
    // Tests STORY_FLAG_OLGA_FLOW_THANKS_READY, the earned flag.
    static s32 is_thanks_ready();
    // STORY_FLAG_OLGA_FLOW_THANKS_SHOWN, set by the destructor (mark_thanks_shown) once the thanks were shown.
    static s32 was_thanks_shown();
    static void mark_thanks_shown();
    static void set_thanks_ready();
    void update_particle_emitters();
    void destroy_effects();
    void clear_particle_emitters();
    int is_player_near();
    void update_fade_out();
    void wait_for_second_motion();
    void wait_for_player();
    static void *create();
    static s32 is_thanks_pending();
    static s32 try_set_thanks_ready();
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

s32 is_boss6_thanks_ready(void);

#endif
