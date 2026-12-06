#ifndef PSO_BOSS_BARBARAY_TBOSS7LASERPTCL_H
#define PSO_BOSS_BARBARAY_TBOSS7LASERPTCL_H

#include "types.h"
#include "pso/system/task/TObject.h"
#include "pso/system/vector.h"

class TParticleCtrl;

struct TBoss7LaserPtcl : public TObject {
    // Values of state.
    enum state_id {
        STATE_INITIAL = 0,   // from the constructor until init_laser
        STATE_EXTENDING = 1, // run_task adds to travel_distance
        STATE_FINISHED = 2,  // travel_distance reached its limit: is_finished
    };

    TBoss7LaserPtcl(TObject *parent, Vec *origin, Vec *target);
    virtual ~TBoss7LaserPtcl();
    state_id state;
    Vec position;
    Vec direction;
    Vec displacement;
    TParticleCtrl *particles[2];
    f32 travel_distance;
    u8 pad_50[4];
    s32 yaw;

    virtual void run_task();
    s32 is_finished();
    void calc_world_position(Vec *out);
    void update_position();
    void init_laser();
    // Not const: each coordinate is stored before the next is read.
    void calc_position(Vec *origin, Vec *direction);
    void destroy_particles();
    virtual void render();
    static const char *class_name;
};

void calc_laser_ray_hit_point(TBoss7LaserPtcl *laser, Vec *out);

LAYOUT_ASSERT(TBoss7LaserPtcl_size, sizeof(TBoss7LaserPtcl) == 0x58);

#endif
