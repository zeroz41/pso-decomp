#include "pso/system/BmlAccessors.h"
#include "types.h"
#include "pso/object/ruins/TOMonumentAncient01.h"
#include "pso/system/task/TMainTask.h"
#include "pso/effect/particle/TParticleCtrl.h"
#include <ginja/TextureState.h>
#include "pso/object/base/ActorCollision.h"
#include "pso/system/BmlResourceDescriptor.h"
#include "pso/system/BmlResource.h"
#include <ginja/GinjaMaterial.h>
#include <ginja/MatrixStack.h>
#include <ginja/MatrixReflect.h>

const char *bm_fs_obj_o_sekihi01_model_names[4] = { "de_obj_o_sekihi01_moji.gj", "ds_obj_o_sekihi01_crystal.gj",
                                                    "fe_obj_o_sekihi01.gj", NULL };
const char *bm_fs_obj_o_sekihi01_motion_names[1] = { NULL };
BmlResourceDescriptor bm_fs_obj_o_sekihi01_resource_descriptor = { "bm_fs_obj_o_sekihi01.bml",
                                                                   bm_fs_obj_o_sekihi01_model_names,
                                                                   bm_fs_obj_o_sekihi01_motion_names, 3, 0 };
CollisionBody monument_ancient01_collision_body = { { 0.0f, 0.0f, 0.0f },
                                                    20.0f,
                                                    0.0f,
                                                    COLLISION_SHAPE_SPHERE,
                                                    COLLISION_BODY_ENABLED | COLLISION_BODY_LOW | COLLISION_BODY_OBJECT,
                                                    { 0.0f, 0.0f, 0.0f },
                                                    0.0f };
const char *TOMonumentAncient01::class_name = "TOMonumentAncient01";
BmlResource *TOMonumentAncient01::model_resource;

TOMonumentAncient01::TOMonumentAncient01(TObject *parent, ObjectSetData *set_data) : TOQuestTalkBase(parent) {
    m_name = class_name;
    apply_object_set_data(set_data);
    model = get_bml_model(model_resource, 2);
    texlist = get_bml_texlist(model_resource, 2);
    init_collision_body_parts(this, &monument_ancient01_collision_body, 1);
    refresh_collision_body_centers();
    register_object_by_id();
    read_set_params();
    view_range = 500.0f;
    model_radius = 50.0f;
}

TOMonumentAncient01::~TOMonumentAncient01() {
    unregister_object_by_id();
    free_collision_body_parts(this);
}

void TOMonumentAncient01::load_resources() {
    BmlResource *resource = new BmlResource(5, &bm_fs_obj_o_sekihi01_resource_descriptor, 0, 0, NULL);
    model_resource = resource;
}

void TOMonumentAncient01::unload_resources() {
    if (model_resource != NULL) {
        delete (BmlResource *)model_resource;
        model_resource = NULL;
    }
}

TObjBase *TOMonumentAncient01::create(ObjectSetData *set_data) {
    return new TOMonumentAncient01(tl_05, set_data);
}

void TOMonumentAncient01::render() {
    if (update_object_view_visibility(view_range, model_radius) == 1) {
        set_texture_list(texlist);
        push_matrix();
        post_translate_matrix(&position.x);
        rotate_matrix_y(NULL, rotation.y);
        draw_ginja_object(get_bml_model(model_resource, 2));
        begin_effect_render();
        draw_ginja_object(get_bml_model(model_resource, 1));
        draw_ginja_object(get_bml_model(model_resource, 0));
        end_effect_render();
        pop_matrix();
    }
}

void TOMonumentAncient01::update_demo() {}
