#include "types.h"
#include "pso/object/ruins/TOCapsuleAncient01.h"
#include "pso/effect/particle/TParticleCtrl.h"
#include "pso/network/TProtocol.h"
#include <ginja/MatrixTransforms.h>
#include "pso/system/GameModeQueries.h"
#include <ginja/TextureState.h>
#include "pso/object/base/TObjAction.h"
#include "pso/object/base/ActorCollision.h"
#include "pso/system/BmlResourceDescriptor.h"
#include "pso/system/BmlResource.h"
#include <ginja/GinjaMaterial.h>
#include <ginja/MatrixStack.h>
#include "pso/system/NinjaTypes.h"
#include <ginja/MatrixReflect.h>
#include "AngleUnits.h"
#include "pso/system/scene/OfflineGameScene.h"

const char *bm_fe_obj_o_capsule01_model_names[2] = { "fe_obj_o_capsule01.gj", NULL };
const char *bm_fe_obj_o_capsule01_motion_names[1] = { NULL };
BmlResourceDescriptor bm_fe_obj_o_capsule01_resource_descriptor = { "bm_fe_obj_o_capsule01.bml",
                                                                    bm_fe_obj_o_capsule01_model_names,
                                                                    bm_fe_obj_o_capsule01_motion_names, 1, 0 };
CollisionBody capsule_ancient01_collision_body = { { 0.0f, 0.0f, 0.0f },
                                                   3.0f,
                                                   0.0f,
                                                   COLLISION_SHAPE_SPHERE,
                                                   COLLISION_BODY_ENABLED | COLLISION_BODY_LOW | COLLISION_BODY_OBJECT |
                                                       COLLISION_BODY_INTERACT,
                                                   { 0.0f, 0.0f, 0.0f },
                                                   0.0f };
const char *TOCapsuleAncient01::class_name = "TOCapsuleAncient01";
BmlResource *TOCapsuleAncient01::model_resource;

void TOCapsuleAncient01::animate() {
    spin_angle += ANGLE_DEGREES(3);
}

// Episode II's online mode and split screen do without the capsule.
TOCapsuleAncient01::TOCapsuleAncient01(TObject *parent, ObjectSetData *set_data) : TOInfo(parent) {
    m_name = class_name;
    apply_object_set_data(set_data);
    model = model_resource->models->model;
    texlist = model_resource->models->texlist;
    init_collision_body_parts(&capsule_ancient01_collision_body, 1);
    set_collision_body_flags(0, COLLISION_BODY_IGNORE_PLAYER | COLLISION_BODY_IGNORE_ATTACK |
                                    COLLISION_BODY_NO_RESPONSE_NPC | COLLISION_BODY_NO_RESPONSE_ATTACK);
    refresh_collision_body_centers(this);
    register_object_by_id();
    read_set_params();
    view_range = 500.0f;
    model_radius = 10.0f;
    spin_angle = 0;
    if (enable_v2_features == 1 && get_game_play_mode() == GAME_PLAY_MODE_CHALLENGE) {
        queue_destruction();
    }
    if (is_split_screen() == 1) {
        queue_destruction();
    }
}

TOCapsuleAncient01::~TOCapsuleAncient01() {
    unregister_object_by_id();
    free_collision_body_parts();
}

void TOCapsuleAncient01::load_resources() {
    BmlResource *resource = new BmlResource(1, &bm_fe_obj_o_capsule01_resource_descriptor, 0, 0, NULL);
    model_resource = resource;
}

void TOCapsuleAncient01::unload_resources() {
    if (model_resource != NULL) {
        delete model_resource;
        model_resource = NULL;
    }
}

TObjBase *TOCapsuleAncient01::create(ObjectSetData *set_data) {
    return new TOCapsuleAncient01(tl_05, set_data);
}

// The body, then (while active) its first child, the lid, turned by
// spin_angle and drawn as an effect.
void TOCapsuleAncient01::render() {
    NJS_OBJECT *body;
    NJS_OBJECT *lid;
    visible = update_object_view_visibility(view_range, model_radius);
    if (visible == 1) {
        push_matrix();
        post_translate_matrix(&position.x);
        rotate_matrix_y(NULL, rotation.y);
        set_texture_list(texlist);
        body = model;
        translate_matrix(0, body->pos[0], body->pos[1], body->pos[2]);
        draw_ginja_model(body->model);
        if (active == 1) {
            begin_effect_render();
            lid = body->child;
            push_matrix();
            translate_matrix(0, lid->pos[0], lid->pos[1], lid->pos[2]);
            rotate_matrix_y(NULL, spin_angle);
            draw_ginja_model(lid->model);
            pop_matrix();
            end_effect_render();
        }
        pop_matrix();
    }
}
