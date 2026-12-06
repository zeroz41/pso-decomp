#include "pso/object/door/TODoorCave02.h"

#include "pso/system/task/TMainTask.h"
#include "pso/system/task/TObject.h"
#include "pso/effect/particle/TParticleCtrl.h"
#include "pso/network/TProtocol.h"
#include <ginja/MatrixTransforms.h>
#include "pso/render/psoLoadTexture.h"
#include "pso/network/TLobby.h"
#include "pso/boss/darkfalz/TOBoss4Rock.h"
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

const char *fs_obj_do_doa02_model_names[] = { "fs_obj_do_doa02.gj", NULL };
const char *fs_obj_do_doa02_motion_names[] = { "fs_obj_do_doa02.njm", NULL };
BmlResourceDescriptor door_cave02_resource_descriptor = {
    "bm_fs_obj_do_doa02.bml", fs_obj_do_doa02_model_names, fs_obj_do_doa02_motion_names, 1, 1,
};
// The version-2 model set.
const char *fs_obj_do_doa02_a_model_names[] = { "fs_obj_do_doa02.gj", NULL };
const char *fs_obj_do_doa02_a_motion_names[] = { "fs_obj_do_doa02.njm", NULL };
BmlResourceDescriptor door_cave02_a_resource_descriptor = {
    "bm_fs_obj_do_doa02_a.bml", fs_obj_do_doa02_a_model_names, fs_obj_do_doa02_a_motion_names, 1, 1,
};

const char *door_cave02_class_name = "TODoorCave02";

// clang-format off
static CollisionBody door_cave02_collision_body[1] = {
    { { 0.0f, 20.0f, 0.0f }, 10.0f, 20.0f, COLLISION_SHAPE_BOX, COLLISION_BODY_ENABLED | COLLISION_BODY_LOW | COLLISION_BODY_OBJECT },
};
// clang-format on

BmlResource *TODoorCave02::bml_resource;
NJS_TEXLIST **TODoorCave02::texture_lists;

TODoorCave02::TODoorCave02(TObject *parent, ObjectSetData *set_data) : TODoorBase(parent) {
    m_name = door_cave02_class_name;
    apply_object_set_data(set_data);
    model = bml_resource->models[0].model;
    texlist = bml_resource->models[0].texlist;
    motion = bml_resource->motions[0].motion;
    animation_end_frame = (f32)motion->nbFrame - 1.0f;
    animation_step = 0.5f;
    init_collision_body_parts(this, door_cave02_collision_body, 1);
    refresh_collision_body_centers();
    register_object_by_id();
    init_door_switch_binding();
    light_color.a = 1.0f;
    light_color.r = 1.0f;
    light_color.g = 1.0f;
    light_color.b = 1.0f;
}

TODoorCave02::~TODoorCave02() {
    unregister_object_by_id();
    free_collision_body_parts(this);
}

void TODoorCave02::load_resources() {
    BmlResource *resource;
    texture_lists = new NJS_TEXLIST *[2];
    if (enable_v2_features == 1 && is_ult_map()) {
        resource = new BmlResource(1, &door_cave02_a_resource_descriptor, 0, 0, NULL);
        bml_resource = resource;
        texture_lists[0] = LoadPvmFileTls("fs_obj_do_doa02r_a.gvm");
    } else {
        resource = new BmlResource(1, &door_cave02_resource_descriptor, 0, 0, NULL);
        bml_resource = resource;
        texture_lists[0] = LoadPvmFileTls("fs_obj_do_doa02r.gvm");
    }
    texture_lists[1] = bml_resource->models[0].texlist;
}

void TODoorCave02::destroy() {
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

TObjBase *TODoorCave02::create(ObjectSetData *set_data) {
    return new TODoorCave02(tl_05, set_data);
}

void TODoorCave02::render() {
    if (update_object_view_visibility(view_range, model_radius) != 0 && is_in_view_depth(30.0f)) {
        push_matrix();
        post_translate_matrix(&position.x);
        rotate_matrix_y(NULL, rotation.y);
        if ((s32)object_state == DOOR_CLOSED) {
            set_texture_list(reinterpret_cast<NJS_TEXLIST *>(texture_lists[door_flags & DOOR_FLAG_UNLOCKED]));
            draw_light(model->child);
            draw_light(model->child->sibling);
        } else {
            set_texture_list(reinterpret_cast<NJS_TEXLIST *>(texture_lists[1]));
            draw_ginja_model_with_motion(model, motion, animation_frame);
        }
        pop_matrix();
    }
}

void TODoorCave02::draw_light(NJS_OBJECT *node) {
    u32 flags;
    NJS_OBJECT *part;
    push_matrix();
    post_translate_matrix(node->pos);
    draw_ginja_model(node->model);
    begin_effect_render();
    flags = model_render_flags;
    saved_model_render_flags = flags;
    model_render_flags = flags | 0x10;
    set_constant_material(&light_color);
    push_matrix();
    part = node->child;
    post_translate_matrix(part->pos);
    draw_ginja_model(part->model);
    pop_matrix();
    push_matrix();
    part = part->sibling;
    post_translate_matrix(part->pos);
    draw_ginja_model(part->model);
    pop_matrix();
    set_constant_material(&chunk_material_color_half_alpha_f32);
    model_render_flags = saved_model_render_flags;
    end_effect_render();
    pop_matrix();
}

void TODoorCave02::update_closed() {
    if (door_flags & PULSE_RISING) {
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
    if ((door_flags & DOOR_FLAG_UNLOCKED) && is_any_player_within_radius_xz(4900.0f) == 1) {
        object_state = DOOR_OPENING;
        set_indexed_flags(0, COLLISION_BODY_IGNORE_PLAYER);
        play_sound_effect(0x42807, &position, 0, 0);
    }
}

void TODoorCave02::update_open() {
    if (door_flags & DOOR_FLAG_UNLOCKED) {
        texlist = texture_lists[1];
        if (is_any_player_within_radius_xz(10000.0f) != 1) {
            object_state = DOOR_CLOSING;
            clear_player_status_flag(0, COLLISION_BODY_IGNORE_PLAYER);
            play_sound_effect(0x42807, &position, 0, 0);
        }
    } else {
        object_state = DOOR_CLOSING;
        texlist = texture_lists[0];
        clear_player_status_flag(0, COLLISION_BODY_IGNORE_PLAYER);
        play_sound_effect(0x42807, &position, 0, 0);
    }
}

void TODoorCave02::update_demo() {}
