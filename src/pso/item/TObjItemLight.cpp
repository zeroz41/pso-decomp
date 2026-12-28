#include "types.h"
#include "pso/item/TObjItemLight.h"

#include "pso/map/FloorPopulation.h"
#include "pso/object/base/TObjMotion.h"
#include "pso/boss/darkfalz/TBoss4Type2.h"
#include "pso/ui/hud/TNowLoading.h"
#include "pso/player/TObjPlayer.h"
#include "pso/effect/particle/TParticleCtrl.h"
#include "pso/system/task/TObject.h"
#include "pso/object/base/TObjAction.h"
#include "pso/player/PlayerSlots.h"
#include "pso/render/NinjaUtil.h"
#include "pso/object/TObjRoomId.h"
#include "pso/system/scene/TScene.h"

const char *TObjItemLight::class_name = "TObjItemLight";

TObjItemLight::TObjItemLight(TObject *parent, ObjectSetData *set_data) : TObjBase(parent) {
    m_name = class_name;
    apply_object_set_data(set_data);
    m_particle = 0;
    m_radius = scale.x;
    if (m_radius < 0.0f) {
        m_radius = 30.0f;
    }
    m_particle = spawn_particle_effect_with_rotation(&position, &rotation, 458, 0x40);
}

TObjItemLight::~TObjItemLight() {
    if (m_particle != 0) {
        TParticleCtrl::release(m_particle);
        m_particle = 0;
    }
}

void TObjItemLight::run_task() {
    s32 i;
    TObjPlayer *p;
    if (m_particle != 0) {
        m_particle->set_position(&position);
        m_particle->set_direction(&rotation);
    }
    if (is_item_light_interaction_blocked()) {
        return;
    }
    for (i = 0; i < 4; i++) {
        p = get_player_by_client_id(i);
        if (p != 0 && p->get_floor() == get_current_floor() && p->is_locally_controlled() &&
            xz_distance_squared(&p->position, &position) < m_radius * m_radius) {
            set_object_set_row_flags(SET_ROW_FINISHED);
            queue_destruction();
            return;
        }
    }
}
