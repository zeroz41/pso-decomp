#include "pso/object/door/TODoorCave03.h"

#include "pso/system/task/TMainTask.h"
#include "pso/system/task/TObject.h"
#include "pso/effect/particle/TParticleCtrl.h"
#include "pso/network/TProtocol.h"
#include <ginja/MatrixTransforms.h>
#include "pso/network/TLobby.h"
#include <ginja/TextureState.h>
#include "pso/player/TObjPlayer.h"
#include "pso/object/base/ActorCollision.h"
#include "pso/render/model_render_state.h"
#include "pso/system/BmlResource.h"
#include "pso/system/BmlResourceDescriptor.h"
#include "pso/render/ChunkMaterialColor.h"
#include <ginja/ChunkMaterialState.h>
#include <ginja/GinjaMaterial.h>
#include <ginja/MatrixStack.h>
#include <ginja/ModelDrawContext.h>
#include "pso/system/SoundEffect.h"
#include <ginja/MatrixReflect.h>
#include "pso/system/GameModeQueries.h"

const char *fs_obj_do_doa03_model_names[] = { "fs_obj_do_doa03.gj", NULL };
const char *fs_obj_do_doa03_motion_names[] = { "fs_obj_do_doa03.njm", NULL };
BmlResourceDescriptor door_cave03_resource_descriptor = {
    "bm_fs_obj_do_doa03.bml", fs_obj_do_doa03_model_names, fs_obj_do_doa03_motion_names, 1, 1,
};
// The version-2 model set.
const char *fs_obj_do_doa03_a_model_names[] = { "fs_obj_do_doa03.gj", NULL };
const char *fs_obj_do_doa03_a_motion_names[] = { "fs_obj_do_doa03.njm", NULL };
BmlResourceDescriptor door_cave03_a_resource_descriptor = {
    "bm_fs_obj_do_doa03_a.bml", fs_obj_do_doa03_a_model_names, fs_obj_do_doa03_a_motion_names, 1, 1,
};

const char *door_cave03_class_name = "TODoorCave03";

// clang-format off
static CollisionBody door_cave03_collision_body[1] = {
    { { 0.0f, 20.0f, 0.0f }, 10.0f, 20.0f, COLLISION_SHAPE_BOX, COLLISION_BODY_ENABLED | COLLISION_BODY_LOW | COLLISION_BODY_OBJECT },
};
// clang-format on

BmlResource *TODoorCave03::bml_resource;

TODoorCave03::TODoorCave03(TObject *parent, ObjectSetData *set_data) : TODoorBase(parent) {
    m_name = door_cave03_class_name;
    apply_object_set_data(set_data);
    model = bml_resource->models[0].model;
    texlist = bml_resource->models[0].texlist;
    init_collision_body_parts(this, door_cave03_collision_body, 1);
    refresh_collision_body_centers();
    register_object_by_id();
    init_door_switch_binding();
    light_color.a = 1.0f;
    light_color.r = 1.0f;
    light_color.g = 1.0f;
    light_color.b = 1.0f;
}

TODoorCave03::~TODoorCave03() {
    unregister_object_by_id();
    free_collision_body_parts(this);
}

void TODoorCave03::load_resources() {
    BmlResource *resource;
    if (enable_v2_features == 1 && is_ult_map()) {
        resource = new BmlResource(1, &door_cave03_a_resource_descriptor, 0, 0, NULL);
        bml_resource = resource;
        return;
    }
    resource = new BmlResource(1, &door_cave03_resource_descriptor, 0, 0, NULL);
    bml_resource = resource;
}

void TODoorCave03::destroy() {
    if (bml_resource != NULL) {
        delete (BmlResource *)bml_resource;
        bml_resource = NULL;
    }
}

TObjBase *TODoorCave03::create(ObjectSetData *set_data) {
    return new TODoorCave03(tl_05, set_data);
}

void TODoorCave03::render() {
    NJS_OBJECT *node;
    if (update_object_view_visibility(view_range, model_radius) != 0 && is_in_view_depth(30.0f)) {
        set_texture_list(texlist);
        push_matrix();
        post_translate_matrix(&position.x);
        rotate_matrix_y(NULL, rotation.y);
        node = model;
        post_translate_matrix(node->pos);
        draw_ginja_model(node->model);
        begin_effect_render();
        saved_model_render_flags = model_render_flags;
        model_render_flags |= 0x10;
        set_constant_material(&light_color);
        if (door_flags & DOOR_FLAG_UNLOCKED) {
            node = model->child->sibling;
        } else {
            node = model->child;
        }
        post_translate_matrix(node->pos);
        draw_ginja_model(node->model);
        node = node->child;
        post_translate_matrix(node->pos);
        draw_ginja_model(node->model);
        set_constant_material(&chunk_material_color_half_alpha_f32);
        model_render_flags = saved_model_render_flags;
        end_effect_render();
        pop_matrix();
    }
}

void TODoorCave03::update_closed() {
    if (door_flags & DOOR_FLAG_UNLOCKED) {
        if (is_any_player_within_radius_xz(4900.0f) == 1) {
            object_state = DOOR_OPENING;
            set_indexed_flags(0, COLLISION_BODY_IGNORE_PLAYER);
        }
    } else if (door_flags & PULSE_RISING) {
        light_color.r += 0.1f;
        if (1.0f <= light_color.r) {
            door_flags &= ~PULSE_RISING;
        }
    } else {
        light_color.r = light_color.r - 0.1f;
        if (light_color.r <= 0.0f) {
            door_flags |= PULSE_RISING;
        }
    }
}

void TODoorCave03::update_opening() {
    if (60.0f <= position.y - home_position.y) {
        position.y = 60.0f + home_position.y;
        object_state = DOOR_OPEN;
    } else {
        position.y += 1.0f;
    }
    play_persistent_sound(0x42807, this, &position, 0, 0);
}

void TODoorCave03::update_open() {
    if (door_flags & DOOR_FLAG_UNLOCKED) {
        if (is_any_player_within_radius_xz(10000.0f) != 1) {
            object_state = DOOR_CLOSING;
            clear_player_status_flag(0, COLLISION_BODY_IGNORE_PLAYER);
        }
    } else {
        object_state = DOOR_CLOSING;
        clear_player_status_flag(0, COLLISION_BODY_IGNORE_PLAYER);
    }
}

void TODoorCave03::update_closing() {
    f32 y = position.y;
    f32 closed_y = home_position.y;
    if (y - closed_y <= 0.0f) {
        position.y = closed_y;
        object_state = DOOR_CLOSED;
    } else {
        position.y = y - 1.0f;
    }
    play_persistent_sound(0x42807, this, &position, 0, 0);
}

void TODoorCave03::update_demo() {}
