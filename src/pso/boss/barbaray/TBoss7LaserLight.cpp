#define TOBJECT_OUT_OF_LINE_HELPERS

#include "types.h"
#include "pso/system/task/TObject.h"
#include "pso/effect/particle/TParticleCtrl.h"
#include "pso/ui/hud/TNowLoading.h"
#include "pso/object/ambient/TObjLight.h"
#include "pso/system/vector.h"
#include "pso/object/ambient/PointLight.h"

#include "pso/boss/barbaray/TBoss7DeRolLeCLaserTrail.h"
#include "pso/boss/barbaray/TBoss7LaserLight.h"

const char *TBoss7LaserLight_name = "TBoss7LaserLight";

TBoss7LaserLight::TBoss7LaserLight(TObject *parent, Vec *position) : TObject(parent) {
    m_name = TBoss7LaserLight_name;
    m_position = position;
    m_state = OFF;
    m_request = REQUEST_NONE;
    m_color[0] = 1.0f;
    m_color[1] = 1.0f;
    m_color[2] = 0.2f;
    m_color[3] = 2.0f;
    m_range[0] = 0.0f;
    m_range[1] = 0.0f;
    m_light = TObjLight::alloc_light_slot();
    if (m_light == NULL) {
        queue_destruction();
        return;
    }
    m_light->disable();
    m_light->set_color(m_color);
    m_light->set_range(m_range);
}

TBoss7LaserLight::~TBoss7LaserLight() {
    if (m_light != NULL) {
        m_light->unregister_and_free();
        m_light = NULL;
    }
}

void TBoss7LaserLight::turn_on() {
    m_request = REQUEST_ON;
}

void TBoss7LaserLight::turn_off() {
    m_request = REQUEST_OFF;
}

void TBoss7LaserLight::run_task() {
    f32 range;

    switch (m_state) {
    case OFF:
    case FADE_OUT:
        if (m_request == REQUEST_ON) {
            m_request = REQUEST_NONE;
            m_state = FADE_IN;
            m_light->enable();
        }
        break;
    case FADE_IN:
    case ON:
        if (m_request == REQUEST_OFF) {
            m_request = REQUEST_NONE;
            m_state = FADE_OUT;
        }
        break;
    }

    switch (m_state) {
    case OFF:
        break;
    case FADE_IN:
        range = m_range[0];
        range += 3.0f;
        if (range >= 60.0f) {
            range = 60.0f;
            m_state = ON;
        }
        m_range[0] = range;
        m_range[1] = 40.0f + range;
        m_light->set_range(m_range);
        m_light->set_position(m_position);
        break;
    case ON:
        m_light->set_position(m_position);
        break;
    case FADE_OUT:
        range = m_range[0];
        range -= 3.0f;
        if (range <= 0.0f) {
            range = 0.0f;
            m_state = OFF;
            m_light->disable();
        }
        m_range[0] = range;
        m_range[1] = 40.0f + range;
        m_light->set_range(m_range);
        m_light->set_position(m_position);
        break;
    }
}

void TBoss7LaserLight::render() {}

TBoss7DeRolLeCLaserTrail::TBoss7DeRolLeCLaserTrail(TObject *parent, s32 limit, s32 effect_id) : TObject(parent) {
    s32 i;
    for (i = 0; i < NUM_POINTS; i++) {
        m_points[i].x = 0.0f;
        m_points[i].y = 0.0f;
        m_points[i].z = 0.0f;
    }
    m_head = 0;
    m_cur = 0;
    m_limit = limit;
    m_effect_id = effect_id;
    m_particle = NULL;
    m_state = BARBA_RAY_LASER_TRAIL_STATE_FILLING;
}

TBoss7DeRolLeCLaserTrail::~TBoss7DeRolLeCLaserTrail() {
    if (m_particle != NULL) {
        m_particle->queue_destruction();
        m_particle = NULL;
    }
}

void TBoss7DeRolLeCLaserTrail::push_ring_point(const Vec *pos) {
    VecCopy(&m_points[m_head], pos);
    m_points[m_head].y += 5.0f;
    m_head++;
    if (m_head >= NUM_POINTS) {
        m_head = 0;
    }
}

void TBoss7DeRolLeCLaserTrail::run_task() {
    if (m_particle == NULL) {
        m_particle = (TParticleCtrl *)spawn_continuous_particle_effect_with_flags(m_points, m_effect_id,
                                                                                  PARTICLE_FLAG_ANY_DISTANCE);
        if (m_particle != NULL) {
            m_particle->enable();
        }
    } else {
        switch (m_state) {
        case BARBA_RAY_LASER_TRAIL_STATE_FILLING:
            if (m_head >= m_limit) {
                m_state = BARBA_RAY_LASER_TRAIL_STATE_REPLAYING;
                m_cur = 0;
            }
            m_particle->enable();
            break;
        case BARBA_RAY_LASER_TRAIL_STATE_REPLAYING:
            ((TParticleCtrl *)m_particle)->set_position(&m_points[m_cur]);
            m_cur++;
            if (m_cur >= NUM_POINTS) {
                m_cur = 0;
            }
            if (m_cur == m_head) {
                m_state = BARBA_RAY_LASER_TRAIL_STATE_DONE;
            }
            break;
        case BARBA_RAY_LASER_TRAIL_STATE_DONE:
            m_particle->enable();
            break;
        }
    }
}
