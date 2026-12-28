#include "pso/system/BmlAccessors.h"
#include "types.h"
#include "pso/object/lab/TOCapsuleLabo.h"
#include "pso/effect/particle/TParticleCtrl.h"
#include "pso/network/TProtocol.h"
#include "pso/system/GameModeQueries.h"
#include <ginja/TextureState.h>
#include "pso/object/base/TObjAction.h"
#include "pso/object/base/ActorCollision.h"
#include "pso/system/BmlResourceDescriptor.h"
#include "pso/system/BmlResource.h"
#include <ginja/GinjaMaterial.h>
#include <ginja/MatrixStack.h>
#include "pso/render/NinjaUtil.h"
#include <ginja/MatrixReflect.h>
#include "AngleUnits.h"
#include "pso/system/scene/OfflineGameScene.h"

const char *bm_obj_labo_infocapsule_model_names[2] = { "obj_o_labo_infocapsule.gj", NULL };
const char *bm_obj_labo_infocapsule_motion_names[1] = { NULL };
BmlResourceDescriptor bm_obj_labo_infocapsule_resource_descriptor = { "bm_obj_labo_infocapsule.bml",
                                                                      bm_obj_labo_infocapsule_model_names,
                                                                      bm_obj_labo_infocapsule_motion_names, 1, 0 };
CollisionBody capsule_labo_collision_body = { { 0.0f, 10.0f, 0.0f },
                                              3.0f,
                                              0.0f,
                                              COLLISION_SHAPE_SPHERE,
                                              COLLISION_BODY_ENABLED | COLLISION_BODY_LOW | COLLISION_BODY_OBJECT |
                                                  COLLISION_BODY_INTERACT,
                                              { 0.0f, 0.0f, 0.0f },
                                              0.0f };
const char *TOCapsuleLabo::class_name = "TOCapsuleLabo";
BmlResource *TOCapsuleLabo::model_resource;
NJS_OBJECT *TOCapsuleLabo::light_node;

// Episode II's online mode and split screen do without the capsule.
TOCapsuleLabo::TOCapsuleLabo(TObject *parent, ObjectSetData *set_data) : TOInfo(parent) {
    m_name = class_name;
    apply_object_set_data(set_data);
    model = get_bml_model(model_resource, 0);
    texlist = get_bml_texlist(model_resource, 0);
    init_collision_body_parts(&capsule_labo_collision_body, 1);
    set_collision_body_flags(0, COLLISION_BODY_IGNORE_PLAYER | COLLISION_BODY_IGNORE_ATTACK |
                                    COLLISION_BODY_NO_RESPONSE_NPC | COLLISION_BODY_NO_RESPONSE_ATTACK);
    refresh_collision_body_centers(this);
    register_object_by_id();
    read_set_params();
    view_range = 500.0f;
    model_radius = 50.0f;
    spin_angle = 0;
    if (enable_v2_features == 1 && get_game_play_mode() == GAME_PLAY_MODE_CHALLENGE) {
        queue_destruction();
    }
    if (is_split_screen() == 1) {
        queue_destruction();
    }
}

TOCapsuleLabo::~TOCapsuleLabo() {
    unregister_object_by_id();
    free_collision_body_parts();
}

void TOCapsuleLabo::animate() {
    spin_angle += ANGLE_DEGREES(3);
}

// The body, its first child the lid (turned by spin_angle) and the lid's
// child the light, drawn as an effect.
void TOCapsuleLabo::render() {
    NJS_OBJECT *body;
    NJS_OBJECT *lid;
    NJS_OBJECT *light;
    visible = update_object_view_visibility(view_range, model_radius);
    if (visible == 1) {
        set_texture_list(texlist);
        if (active == 1) {
            if (light_node != NULL) {
                light_node->evalflags &= ~NJD_EVAL_HIDE;
            }
        } else if (light_node != NULL) {
            light_node->evalflags |= NJD_EVAL_HIDE;
        }
        body = model;
        push_matrix();
        post_translate_matrix(&position.x);
        rotate_matrix_y(NULL, rotation.y);
        post_translate_matrix(body->pos);
        draw_ginja_model(body->model);
        lid = body->child;
        push_matrix();
        post_translate_matrix(lid->pos);
        rotate_matrix_y(NULL, spin_angle);
        draw_ginja_model(lid->model);
        light = lid->child;
        begin_effect_render();
        post_translate_matrix(light->pos);
        draw_ginja_object(light);
        end_effect_render();
        pop_matrix();
        pop_matrix();
    }
}

void TOCapsuleLabo::load_resources() {
    NJS_OBJECT *root;
    BmlResource *resource = new BmlResource(1, &bm_obj_labo_infocapsule_resource_descriptor, 0, 0, NULL);
    model_resource = resource;
    root = get_bml_model(resource, 0);
    if (root != NULL) {
        light_node = find_object_node(root, 3);
    }
}

void TOCapsuleLabo::unload_resources() {
    if (model_resource != NULL) {
        delete model_resource;
        model_resource = NULL;
    }
}

TObjBase *TOCapsuleLabo::create(ObjectSetData *set_data) {
    return new TOCapsuleLabo(tl_05, set_data);
}
