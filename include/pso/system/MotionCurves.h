#ifndef PSO_SYSTEM_MOTIONCURVES_H
#define PSO_SYSTEM_MOTIONCURVES_H

#include "types.h"

// The two motion curves GameUtil.cpp defines (header name inferred).

// A velocity/position ramp: accelerate from v0 to peak, cruise, brake to rest over dist.
// init fills it, speed_at reads the speed and sample the distance at a time; advance samples
// the distance at t and steps t by one frame.
// TObjBoss2Tunnel (+0x68) and TObjBoss7Tunnel (+0x20) hold one as a member.
struct PiecewiseCurve {
    PiecewiseCurve();
    ~PiecewiseCurve();
    void reset_floats();
    void init(f32 accel, f32 decel, f32 dist, f32 v0, f32 peak);
    f32 speed_at(f32 time);
    f32 current_speed();
    s32 sample(f32 *out, f32 time);
    s32 advance(f32 *out);

    f32 accel;
    f32 decel;
    f32 v0;
    f32 peak;
    f32 accelEnd;
    f32 decelStart;
    f32 end;
    f32 t;
    f32 accelDist;
    f32 decelPos;
    f32 dist;
};

// A velocity ramp without a start speed or clock: accelerate to peak, cruise, brake to rest over dist
// (init fills it, sample reads it). TBoss1Dragon and TBoss8Dragon hold two
// each as members.
struct AccelerationCurve {
    AccelerationCurve();
    ~AccelerationCurve();
    void reset_coords();
    void init(f32 accel, f32 decel, f32 dist, f32 peak);
    f32 sample(f32 t);
    int check_param_threshold(f32 t);

    f32 accel;
    f32 decel;
    f32 peak;
    f32 accelEnd;
    f32 decelStart;
    f32 end;
    f32 accelDist;
    f32 decelPos;
    f32 dist;
};

#endif
