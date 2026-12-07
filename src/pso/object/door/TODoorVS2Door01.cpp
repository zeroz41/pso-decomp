#include "pso/object/door/TODoorVS2Door01.h"

#include "pso/system/task/TMainTask.h"
#include "pso/system/task/TObject.h"
#include "pso/effect/particle/TParticleCtrl.h"
#include <ginja/MatrixTransforms.h>
#include "pso/render/psoLoadTexture.h"
#include "pso/boss/darkfalz/TOBoss4Rock.h"
#include <ginja/TextureState.h>
#include "pso/player/TObjPlayer.h"
#include "pso/object/base/ActorCollision.h"
#include "pso/system/BmlResource.h"
#include "pso/system/BmlResourceDescriptor.h"
#include <ginja/MatrixStack.h>
#include <ginja/GinjaMaterial.h>
#include "pso/system/SoundEffect.h"
#include <ginja/MatrixReflect.h>

const char *fs_obj_o_vs2door01l_model_names[] = { "fs_obj_o_vs2door01l.gj", NULL };
const char *fs_obj_o_vs2door01l_motion_names[] = { NULL };
BmlResourceDescriptor door_vs2door01_resource_descriptor = {
    "fs_obj_o_vs2door01l.bml", fs_obj_o_vs2door01l_model_names, fs_obj_o_vs2door01l_motion_names, 1, 0,
};

const char *door_vs2door01_class_name = "TODoorVS2Door01";

// clang-format off
static CollisionBody door_vs2door01_collision_body[1] = {
    { { 0.0f, 20.0f, 0.0f }, 10.0f, 20.0f, COLLISION_SHAPE_BOX, COLLISION_BODY_ENABLED | COLLISION_BODY_LOW | COLLISION_BODY_OBJECT },
};
// clang-format on

BmlResource *TODoorVS2Door01::bml_resource;
NJS_TEXLIST **TODoorVS2Door01::texture_lists;

TODoorVS2Door01::TODoorVS2Door01(TObject *parent, ObjectSetData *set_data) : TODoorBase(parent) {
    m_name = door_vs2door01_class_name;
    apply_object_set_data(set_data);
    model = bml_resource->models[0].model;
    texlist = texture_lists[1];
    animation_end_frame = 30.0f;
    animation_step = SLIDE_DISTANCE / animation_end_frame;
    slide_offset = 0.0f;
    init_collision_body_parts(this, door_vs2door01_collision_body, 1);
    refresh_collision_body_centers();
    register_object_by_id();
    init_door_switch_binding();
}

TODoorVS2Door01::~TODoorVS2Door01() {
    unregister_object_by_id();
    free_collision_body_parts(this);
}

void TODoorVS2Door01::load_resources() {
    BmlResource *resource = new BmlResource(1, &door_vs2door01_resource_descriptor, 0, 0, NULL);
    bml_resource = resource;
    texture_lists = new NJS_TEXLIST *[2];
    texture_lists[1] = bml_resource->models[0].texlist;
    texture_lists[0] = LoadPvmFileTls("fs_obj_o_vs2door01lr.gvm");
}

void TODoorVS2Door01::destroy() {
    if (texture_lists != NULL) {
        free_if_valid(texture_lists[0]);
        if (texture_lists != NULL) {
            delete[] texture_lists;
            texture_lists = NULL;
        }
    }
    if (bml_resource != NULL) {
        delete (BmlResource *)bml_resource;
        bml_resource = NULL;
    }
}

TObjBase *TODoorVS2Door01::create(ObjectSetData *set_data) {
    return new TODoorVS2Door01(tl_05, set_data);
}

void TODoorVS2Door01::render() {
    NJS_OBJECT *node;
    if (update_object_view_visibility(view_range, model_radius) != 0 && is_in_view_depth(30.0f)) {
        push_matrix();
        post_translate_matrix(&position.x);
        rotate_matrix_y(NULL, rotation.y);
        set_texture_list(reinterpret_cast<NJS_TEXLIST *>(texture_lists[door_flags & DOOR_FLAG_UNLOCKED]));
        node = model;
        post_translate_matrix(node->pos);
        push_matrix();
        translate_matrix(NULL, -slide_offset, 0.0f, 0.0f);
        draw_ginja_model(node->model);
        pop_matrix();
        node = node->child;
        push_matrix();
        post_translate_matrix(node->pos);
        push_matrix();
        translate_matrix(NULL, slide_offset, 0.0f, 0.0f);
        draw_ginja_model(node->model);
        pop_matrix();
        pop_matrix();
        begin_effect_render();
        node = node->child;
        push_matrix();
        post_translate_matrix(node->pos);
        push_matrix();
        translate_matrix(NULL, slide_offset, 0.0f, 0.0f);
        draw_ginja_model(node->model);
        pop_matrix();
        pop_matrix();
        node = node->sibling;
        push_matrix();
        post_translate_matrix(node->pos);
        push_matrix();
        translate_matrix(NULL, slide_offset, 0.0f, 0.0f);
        draw_ginja_model(node->model);
        pop_matrix();
        pop_matrix();
        node = model->child->sibling;
        push_matrix();
        post_translate_matrix(node->pos);
        push_matrix();
        translate_matrix(NULL, -slide_offset, 0.0f, 0.0f);
        draw_ginja_model(node->model);
        pop_matrix();
        pop_matrix();
        node = node->sibling;
        push_matrix();
        post_translate_matrix(node->pos);
        push_matrix();
        translate_matrix(NULL, -slide_offset, 0.0f, 0.0f);
        draw_ginja_model(node->model);
        pop_matrix();
        pop_matrix();
        end_effect_render();
        pop_matrix();
    }
}

s32 TODoorVS2Door01::is_in_view_depth(f32 min_radius) {
    return TObjMapObject::is_in_view_depth(min_radius) || object_state != DOOR_CLOSED;
}

void TODoorVS2Door01::update_closed() {
    if ((door_flags & DOOR_FLAG_UNLOCKED) && is_any_player_within_radius_xz(4900.0f)) {
        object_state = DOOR_OPENING;
        set_indexed_flags(0, COLLISION_BODY_IGNORE_PLAYER);
        play_sound_effect(0x4004AA0B, &position, 0, 0);
    }
}

void TODoorVS2Door01::update_opening() {
    slide_offset += animation_step;
    if (SLIDE_DISTANCE <= slide_offset) {
        slide_offset = SLIDE_DISTANCE;
        object_state = DOOR_OPEN;
    }
}

void TODoorVS2Door01::update_open() {
    if (!(door_flags & DOOR_FLAG_UNLOCKED) || !is_any_player_within_radius_xz(10000.0f)) {
        object_state = DOOR_CLOSING;
        clear_player_status_flag(0, COLLISION_BODY_IGNORE_PLAYER);
        play_sound_effect(0x4004AA0B, &position, 0, 0);
    }
}

void TODoorVS2Door01::update_closing() {
    slide_offset -= animation_step;
    if (slide_offset <= 0.0f) {
        slide_offset = 0.0f;
        object_state = DOOR_CLOSED;
    }
}

void TODoorVS2Door01::update_demo() {}
