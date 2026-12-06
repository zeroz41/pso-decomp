#include "pso/system/BmlResource.h"
#include "pso/system/BmlAccessors.h"
#include "types.h"
#include "pso/object/TOBind.h"
#include <ginja/GinjaMaterial.h>
#include <ginja/MatrixStack.h>
#include <ginja/MatrixStack.h>
#include <ginja/ModelDrawContext.h>
#include "pso/system/BmlResourceLoad.h"
#include "pso/system/NinjaTypes.h"
#include "pso/object/base/TObjMotion.h"

#include "pso/effect/particle/TParticleCtrl.h"
#include <ginja/TextureState.h>
#include "pso/player/TObjPlayer.h"
#include "pso/ui/frontend/TAdSinglePlyChrSelectGC.h"

#include "pso/system/BmlResourceDescriptor.h"
#include "pso/object/base/ActorCollision.h"
#include "pso/system/task/TObject.h"
#include "pso/system/task/TMainTask.h"
#include <ginja/MatrixReflect.h>
#include "pso/quest/TQuestManager.h"
#include "pso/quest/TQuestThread.h"

__declspec(section ".data")
const char *bm_o_bind_model_names[3] = { "fe_obj_bind_moto.gj", "fs_obj_bind_laz_moto.gj", NULL };
__declspec(section ".data") const char *bm_o_bind_motion_names[2] = { "fs_obj_bind_laz_moto.njm", NULL };
BmlResourceDescriptor bm_o_bind_resource_descriptor = { "bm_o_bind.bml", bm_o_bind_model_names, bm_o_bind_motion_names,
                                                        2, 1 };
// clang-format off
CollisionBody bind_collision_body_parts[2] = {
    { { 0.0f, 20.0f, 0.0f }, 10.0f, 0.0f, COLLISION_SHAPE_SPHERE, COLLISION_BODY_ENABLED | COLLISION_BODY_LOW | COLLISION_BODY_OBJECT, { 0.0f, 0.0f, 0.0f }, 0.0f },
    { { 0.0f, 20.0f, -10.0f }, 5.0f, 10.0f, COLLISION_SHAPE_BOX, COLLISION_BODY_ENABLED | COLLISION_BODY_LOW | COLLISION_BODY_OBJECT, { 0.0f, 0.0f, 0.0f }, 0.0f },
};
// clang-format on

BmlResource *TOBind::static_model_resource;
const char *TOBind::class_name = "TOBind";

TOBind::TOBind(ObjectSetData *set_data) : TObjCollidable(tl_05) {
    m_name = class_name;
    apply_object_set_data(set_data);
    triggered = 0;
    model = get_bml_model(static_model_resource, 0);
    texlist = get_bml_texlist(static_model_resource, 0);
    animated_model = get_bml_model(static_model_resource, 1);
    animated_textures = get_bml_texlist(static_model_resource, 1);
    motion = get_bml_motion(static_model_resource, 0);
    motion_frame = 0.0f;
    motion_end_frame = static_cast<f32>(motion->nbFrame) - 1.0f;
    motion_step = 1.0f;
    init_collision_body_parts(this, bind_collision_body_parts, 2);
    refresh_collision_body_centers();
    register_object_by_id();
    actorFlags |= ACTOR_FLAG_OBJECT;
    index = set_params[0];
    if ((s32)index < 0) {
        index = 0;
    }
    draw_distance = 400.0f;
    visibility_radius = 40.0f;
}

TOBind::~TOBind() {
    this->unregister_object_by_id();
    free_collision_body_parts(this);
}

void TOBind::load_static_resource() {
    BmlResource *storage = new BmlResource(1, &bm_o_bind_resource_descriptor, 0, 0, NULL);
    static_model_resource = storage;
}

void TOBind::free_static_model() {
    if (static_model_resource != NULL) {
        delete static_model_resource;
        static_model_resource = NULL;
    }
}

TObjBase *TOBind::create(ObjectSetData *set_data) {
    return new TOBind(set_data);
}

void TOBind::render() {
    if (this->update_object_view_visibility(draw_distance, this->visibility_radius) != 0) {
        push_matrix();
        post_translate_matrix(&position.x);
        rotate_matrix_y(0, this->rotation.y);
        set_texture_list(this->texlist);
        draw_ginja_object(this->model);
        if ((s32)this->triggered != 1) {
            set_texture_list(animated_textures);
            begin_effect_render();
            draw_ginja_model_with_motion(animated_model, motion, motion_frame);
            end_effect_render();
        }
        pop_matrix();
    }
}

void TOBind::run_task() {
    if (check_demo_mode() == 1) {
        run_task_stub();
        return;
    }
    if ((s32)this->triggered != 1) {
        if (TQuestThread::get_register(quest_mission_manager, this->index) != 0) {
            this->triggered = 1;
            clear_collision_body_flags(0, COLLISION_BODY_ENABLED);
        }
        update_motion();
    }
}

void TOBind::update_motion() {
    f32 frame;
    f32 end;
    motion_frame += motion_step;
    end = this->motion_end_frame;
    frame = motion_frame;
    if (end < frame) {
        motion_frame = frame - end;
    }
}

void TOBind::run_task_stub() {}
