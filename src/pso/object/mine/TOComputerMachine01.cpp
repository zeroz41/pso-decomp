#include "types.h"
#include "pso/object/mine/TOComputerMachine01.h"
#include "pso/system/task/TMainTask.h"
#include "pso/effect/particle/TParticleCtrl.h"
#include "pso/camera/TCameraCtrl.h"
#include <ginja/TextureState.h>
#include "pso/object/base/TObjCharaHelpers.h"
#include "pso/object/base/ActorCollision.h"
#include "pso/system/BmlResourceDescriptor.h"
#include "pso/system/BmlResource.h"
#include <ginja/GinjaMaterial.h>
#include "pso/render/GinjaUvScroll.h"
#include <ginja/MatrixStack.h>
#include "pso/system/NinjaTypes.h"
#include "pso/render/NinjaUtil.h"
#include <ginja/MatrixReflect.h>
#include "ArrayCount.h"

const char *bm_fs_obj_kenkyu_com_model_names[2] = { "fs_obj_kenkyu_com.gj", NULL };
const char *bm_fs_obj_kenkyu_com_motion_names[1] = { NULL };
BmlResourceDescriptor bm_fs_obj_kenkyu_com_resource_descriptor = { "bm_fs_obj_kenkyu_com.bml",
                                                                   bm_fs_obj_kenkyu_com_model_names,
                                                                   bm_fs_obj_kenkyu_com_motion_names, 1, 0 };
CollisionBody computer_machine01_collision_body = { { 0.0f, 15.0f, 0.0f },
                                                    9.0f,
                                                    24.0f,
                                                    COLLISION_SHAPE_BOX,
                                                    COLLISION_BODY_ENABLED | COLLISION_BODY_LOW |
                                                        COLLISION_BODY_OBJECT | COLLISION_BODY_INTERACT,
                                                    { 0.0f, 0.0f, 0.0f },
                                                    0.0f };
const char *TOComputerMachine01::class_name = "TOComputerMachine01";
BmlResource *TOComputerMachine01::model_resource;
s32 TOComputerMachine01::last_scroll_frame;
GinjaModel *TOComputerMachine01::screen_meshes[4];

// The base's empty animation step (see TOQuestTalkBase.h): this TU is the
// first in link order whose vtable uses it.
void TOQuestTalkBase::animate() {}

TOComputerMachine01::TOComputerMachine01(ObjectSetData *set_data) : TOQuestTalkBase(tl_05) {
    m_name = class_name;
    apply_object_set_data(set_data);
    model = model_resource->models->model;
    texlist = model_resource->models->texlist;
    view_range = 500.0f;
    model_radius = 50.0f;
    actorFlags |= ACTOR_FLAG_OBJECT;
    init_collision_body_parts(this, &computer_machine01_collision_body, 1);
    refresh_collision_body_centers();
    register_object_by_id();
    read_set_params();
}

TOComputerMachine01::~TOComputerMachine01() {
    free_collision_body_parts(this);
    unregister_object_by_id();
}

void TOComputerMachine01::load_resources() {
    NJS_OBJECT *screen;
    BmlResource *resource = new BmlResource(1, &bm_fs_obj_kenkyu_com_resource_descriptor, 0, 0, NULL);
    model_resource = resource;
    screen = ((NJS_OBJECT *)resource->models->model)->child;
    screen_meshes[3] = screen->ginja_model;
    screen_meshes[2] = screen->sibling->ginja_model;
    screen_meshes[1] = screen->sibling->sibling->ginja_model;
    screen_meshes[0] = screen->sibling->sibling->sibling->ginja_model;
    last_scroll_frame = 0;
}

void TOComputerMachine01::unload_resources() {
    s32 i;
    last_scroll_frame = 0;
    for (i = 0; i < ARRAY_COUNT(screen_meshes); i++) {
        screen_meshes[i] = NULL;
    }
    if (model_resource != NULL) {
        delete (BmlResource *)model_resource;
        model_resource = NULL;
    }
}

TObjBase *TOComputerMachine01::create(ObjectSetData *set_data) {
    return new TOComputerMachine01(set_data);
}

void TOComputerMachine01::render() {
    NJS_OBJECT *body;
    NJS_OBJECT *screen;
    visible = update_object_view_visibility(view_range, model_radius);
    if (visible == 1) {
        if (last_scroll_frame != actor_frame_tick) {
            last_scroll_frame = actor_frame_tick;
            scroll_ginja_mesh_uvs(screen_meshes[0], 0, 2, 7, 1);
            scroll_ginja_mesh_uvs(screen_meshes[1], 0, -2, 7, 1);
            scroll_ginja_mesh_uvs(screen_meshes[2], 0, 1, 7, 1);
            scroll_ginja_mesh_uvs(screen_meshes[3], 0, -1, 7, 1);
        }
        push_matrix();
        post_translate_matrix(&position.x);
        rotate_matrix_y(NULL, rotation.y);
        set_texture_list(texlist);
        body = model;
        draw_ginja_model(body->model);
        begin_effect_render();
        screen = body->child;
        draw_ginja_model(screen->model);
        screen = screen->sibling;
        draw_ginja_model(screen->model);
        screen = screen->sibling;
        draw_ginja_model(screen->model);
        draw_ginja_model(screen->sibling->model);
        end_effect_render();
        pop_matrix();
    }
}

s32 TOComputerMachine01::update_object_view_visibility(f32 range, f32 radius) {
    if (xz_distance_squared(&position, (Vec *)&camera_ctrl_instance->pos.x) < radius * radius) {
        visibility = 1;
        return visibility;
    }
    return TObjMapObject::update_object_view_visibility(range, radius);
}
