#ifndef PSO_BOSS_BARBARAY_TBOSS7LASERLIGHT_H
#define PSO_BOSS_BARBARAY_TBOSS7LASERLIGHT_H

#include "types.h"
#include "pso/object/ambient/PointLight.h"
#include "pso/system/task/TObject.h"
#include <dolphin/mtx.h>

struct PointLight;

extern const char *TBoss7LaserLight_name;

class TBoss7LaserLight : public TObject {
public:
    enum State { OFF, FADE_IN, ON, FADE_OUT };

    enum Request { REQUEST_NONE, REQUEST_ON, REQUEST_OFF };

    Vec *m_position;
    State m_state;
    u32 m_request;
    f32 m_color[4];
    PointLightRange m_range;
    PointLight *m_light;

    TBoss7LaserLight(TObject *parent, Vec *position);
    virtual ~TBoss7LaserLight();
    virtual void run_task();
    virtual void render();

    void turn_off();
    void turn_on();
};

LAYOUT_ASSERT(TBoss7LaserLight_size, sizeof(TBoss7LaserLight) == 0x44);

#endif
