#ifndef PSO_BOSS_BARBARAY_TBOSS7LASERPTCL_H
#define PSO_BOSS_BARBARAY_TBOSS7LASERPTCL_H

#include "types.h"
#include "pso/system/task/TObject.h"
#include "pso/system/vector.h"

class TParticleCtrl;

struct TBoss7LaserPtcl : public TObject {
    TBoss7LaserPtcl(TObject *parent, Vec *origin, Vec *target);
    virtual ~TBoss7LaserPtcl();
    s32 state;
    Vec position;
    Vec direction;
    Vec displacement;
    TParticleCtrl *particles[2];
    f32 travel_distance;
    u8 pad_50[4];
    s32 yaw;

    virtual void run_task();
    s32 is_state_2();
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
