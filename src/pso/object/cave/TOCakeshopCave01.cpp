#include "types.h"
#include <stdlib.h>
#include "pso/system/task/TMainTask.h"
#include "pso/effect/particle/TParticleCtrl.h"
#include "pso/object/cave/TOCakeshopCave01.h"
#include <ginja/TextureState.h>
#include "pso/object/base/ActorCollision.h"
#include "pso/system/BmlResource.h"
#include "pso/system/BmlResourceDescriptor.h"
#include <ginja/GinjaMaterial.h>
#include <ginja/MatrixOps.h>
#include <ginja/MatrixStack.h>
#include "pso/system/NinjaTypes.h"
#include <ginja/MatrixReflect.h>
#include "ArrayCount.h"

const char *bm_fs_obj_cakeya_model_names[] = { "fs_obj_cakeya.gj", NULL };
const char *bm_fs_obj_cakeya_motion_names[] = { NULL };
BmlResourceDescriptor bm_fs_obj_cakeya_resource_descriptor = {
    "bm_fs_obj_cakeya.bml", bm_fs_obj_cakeya_model_names, bm_fs_obj_cakeya_motion_names, 1, 0,
};
// clang-format off
CollisionBody cakeshop_cave01_collision_body_part[] = {
    { { 0.0f, 22.5f, 0.0f }, 15.0f, 35.0f, COLLISION_SHAPE_BOX, COLLISION_BODY_ENABLED | COLLISION_BODY_LOW | COLLISION_BODY_OBJECT, { 0.0f, 0.0f, 0.0f }, 0.0f },
};
// clang-format on
const char *TOCakeshopCave01_class_name = "TOCakeshopCave01";
BmlResource *cakeshop_cave01_model_resource;

TOCakeshopCave01::TOCakeshopCave01(ObjectSetData *set_data) : TObjMapObject(tl_05) {
    s32 i;
    m_name = TOCakeshopCave01_class_name;
    apply_object_set_data(set_data);
    model = cakeshop_cave01_model_resource->models[0].model;
    texlist = cakeshop_cave01_model_resource->models[0].texlist;
    view_range = 500.0f;
    model_radius = 60.0f;
    actorFlags |= ACTOR_FLAG_OBJECT;
    init_collision_body_parts(this, cakeshop_cave01_collision_body_part, 1);
    refresh_collision_body_centers();
    register_object_by_id();
    for (i = 0; i < ARRAY_COUNT(blink_fade); i++) {
        blink_fade[i] = 0.0f;
        blink_state[i] = CAKESHOP_BLINK_LIT;
    }
}

TOCakeshopCave01::~TOCakeshopCave01() {
    free_collision_body_parts(this);
    unregister_object_by_id();
}

void TOCakeshopCave01::load_shared_resource() {
    BmlResource *resource = new BmlResource(1, &bm_fs_obj_cakeya_resource_descriptor, 0, 0, NULL);
    cakeshop_cave01_model_resource = resource;
}

void TOCakeshopCave01::release_static_resource() {
    if (cakeshop_cave01_model_resource != NULL) {
        delete cakeshop_cave01_model_resource;
        cakeshop_cave01_model_resource = NULL;
    }
}

void *TOCakeshopCave01::create(ObjectSetData *set_data) {
    return new TOCakeshopCave01(set_data);
}

void TOCakeshopCave01::render() {
    NJS_OBJECT *node;
    s32 i;
    if (update_object_view_visibility(view_range, model_radius) != 0) {
        push_matrix();
        post_translate_matrix(&position.x);
        rotate_matrix_y(NULL, rotation.y);
        set_texture_list(texlist);
        node = model;
        post_translate_matrix(node->pos);
        draw_ginja_model(node->model);
        node = node->child;
        begin_effect_render();
        for (i = 0; i < ARRAY_COUNT(blink_fade); i++) {
            if (blink_fade[i] < 0.0f) {
                push_matrix();
                post_translate_matrix(node->pos);
                scale_matrix(NULL, 1.0f - blink_fade[i], 1.0f - blink_fade[i], 0.0f);
                draw_ginja_model(node->model);
                pop_matrix();
            }
            node = node->sibling;
        }
        end_effect_render();
        pop_matrix();
    }
}

void TOCakeshopCave01::run_task() {
    int i;
    for (i = 0; i < ARRAY_COUNT(blink_state); i++) {
        update_blink_state(i);
    }
}

// Each of the eight lights fades out at random, stays off a while, then
// comes back.
void TOCakeshopCave01::update_blink_state(s32 index) {
    switch (blink_state[index]) {
    default:
        blink_fade[index] += 0.05f;
        if ((1.0f / 32768.0f) * (f32)rand() < blink_fade[index]) {
            blink_state[index] = CAKESHOP_BLINK_FADE_OUT;
            blink_fade[index] = 0.0f;
        }
        break;
    case CAKESHOP_BLINK_FADE_OUT:
        blink_fade[index] -= 0.05f;
        if (blink_fade[index] <= -1.0f) {
            blink_state[index] = CAKESHOP_BLINK_FADE_IN;
            blink_fade[index] = -1.0f;
        }
        break;
    case CAKESHOP_BLINK_FADE_IN:
        blink_fade[index] += 0.05f;
        if (0.0f < blink_fade[index]) {
            blink_state[index] = CAKESHOP_BLINK_LIT;
        }
        break;
    }
}
