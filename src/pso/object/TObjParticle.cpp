#include "pso/object/TObjParticle.h"
#include "pso/effect/particle/TParticleCtrl.h"
#include "pso/system/vector.h"
#include "pso/render/NinjaUtil.h"
#include "pso/map/FloorArea.h"
#include "pso/camera/TCameraCtrl.h"
#include "pso/system/task/TMainTask.h"
#include "pso/object/base/TObjCharaHelpers.h"
#include "ArrayCount.h"

extern "C" {
extern const char particle_class_name_string[] = "TObjParticle";
const char *obj_particle_class_name = particle_class_name_string;
}

TObjBase *TObjParticle::create(ObjectSetData *set_data) {
    if (is_split_screen()) {
        return NULL;
    }
    return new TObjParticle(tl_05, set_data);
}

TObjParticle::TObjParticle(TObject *parent, ObjectSetData *set_data) : TObjBase(parent) {
    u32 i;
    s32 entry;
    u16 flags;
    u16 base;
    s32 continuous_flags = 0;
    m_name = obj_particle_class_name;
    VecCopy(&position, &set_data->position);
    copy_xyz(&rotation, &set_data->rotation);
    VecCopy(&scale, &set_data->scale);
    for (i = 0; i < ARRAY_COUNT(set_params); i++) {
        set_params[i] = set_data->set_params[i];
    }
    particle_id = (s32)set_data->scale.x;
    emitter = NULL;
    entry = (s32)scale.x;
    if (entry < 0) {
        entry = 0;
    }
    if (scale.z < 0.0f) {
        base = 2;
        if (set_params[0] == 1) {
            base = 66;
        }
        flags = base;
        if (set_params[1] == 1) {
            flags = base | 0x2000;
        }
        emitter = (TParticleCtrl *)spawn_particle_effect_with_rotation(&position, &rotation, entry, flags);
    } else if ((s32)scale.z == 2) {
        flags = 8;
        if (set_params[0] == 1) {
            flags = 0x48;
        }
        if (set_params[1] == 1) {
            flags |= 0x2000;
        }
        emitter = (TParticleCtrl *)spawn_particle_effect_with_rotation(&position, &rotation, entry, flags);
    } else if ((s32)scale.z == 3) {
        flags = 4;
        if (set_params[0] == 1) {
            flags = 0x44;
        }
        if (set_params[1] == 1) {
            flags |= 0x2000;
        }
        emitter = (TParticleCtrl *)spawn_particle_effect_with_rotation(&position, &rotation, entry, flags);
    } else {
        if (set_params[0] == 1) {
            continuous_flags = 0x40;
        }
        if (set_params[1] == 1) {
            continuous_flags = (continuous_flags | 0x2000) & 0xFFFF;
        }
        if (set_params[0] == 1 || set_params[1] == 1) {
            emitter =
                (TParticleCtrl *)spawn_particle_effect_with_rotation(&position, &rotation, entry, continuous_flags);
        } else {
            emitter = (TParticleCtrl *)spawn_continuous_particle_with_direction(&position, &rotation, entry);
        }
    }
    disallow_rendering();
}

TObjParticle::~TObjParticle() {
    if (emitter != NULL) {
        emitter->queue_destruction();
        emitter = NULL;
    }
    mask_object_set_row_flags(-3);
}

void TObjParticle::run_task() {
    f32 distance_limit;
    if (((get_current_floor_area() == AREA_DARK_FALZ) || (set_params[0] == 1)) && (set_params[2] != 1)) {
        distance_limit = 2250000.0f;
    } else {
        distance_limit = 160000.0f;
    }
    if ((set_params[2] == 1) && (set_params[0] == 1)) {
        distance_limit = 100000000.0f;
    }
    if (xyz_distance_squared(&position, (const Vec *)&camera_ctrl_instance->pos.x) > distance_limit) {
        queue_destruction();
        return;
    }
    if (emitter != NULL) {
        emitter->set_position(&position);
        emitter->set_direction(&rotation);
    }
}

void TObjParticle::render() {
    if (all_parents_unqueued_for_destruction()) {
        if (emitter == NULL) {
            return;
        }
    }
}
