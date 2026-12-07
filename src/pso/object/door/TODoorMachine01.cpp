#include "pso/object/door/TODoorMachine01.h"

#include "pso/system/task/TMainTask.h"
#include "pso/system/task/TObject.h"
#include "pso/effect/particle/TParticleCtrl.h"
#include "pso/network/TProtocol.h"
#include <ginja/MatrixTransforms.h>
#include "pso/render/psoLoadTexture.h"
#include "pso/network/TLobby.h"
#include "pso/boss/darkfalz/TOBoss4Rock.h"
#include "pso/object/switch/TSwitch.h"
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

const char *fs_obj_ki_doa_model_names[] = { "fs_obj_ki_doa.gj", NULL };
const char *fs_obj_ki_doa_motion_names[] = { "fs_obj_ki_doa.njm", NULL };
BmlResourceDescriptor door_machine01_resource_descriptor = {
    "bm_fs_obj_ki_doa.bml", fs_obj_ki_doa_model_names, fs_obj_ki_doa_motion_names, 1, 1,
};
// The version-2 model set.
const char *fs_obj_ki_doa_a_model_names[] = { "fs_obj_ki_doa.gj", NULL };
const char *fs_obj_ki_doa_a_motion_names[] = { "fs_obj_ki_doa.njm", NULL };
BmlResourceDescriptor door_machine01_a_resource_descriptor = {
    "bm_fs_obj_ki_doa_a.bml", fs_obj_ki_doa_a_model_names, fs_obj_ki_doa_a_motion_names, 1, 1,
};

const char *door_machine01_class_name = "TODoorMachine01";

// clang-format off
static CollisionBody door_machine01_collision_body[1] = {
    { { 0.0f, 20.0f, 0.0f }, 10.0f, 20.0f, COLLISION_SHAPE_BOX, COLLISION_BODY_ENABLED | COLLISION_BODY_LOW | COLLISION_BODY_OBJECT },
};
// clang-format on

BmlResource *TODoorMachine01::bml_resource;
NJS_TEXLIST **TODoorMachine01::texture_lists;

TODoorMachine01::TODoorMachine01(TObject *parent, ObjectSetData *set_data) : TODoorBase(parent) {
    m_name = door_machine01_class_name;
    apply_object_set_data(set_data);
    model = bml_resource->models[0].model;
    texlist = bml_resource->models[0].texlist;
    motion = bml_resource->motions[0].motion;
    animation_end_frame = (f32)motion->nbFrame - 1.0f;
    animation_step = 0.5f;
    init_collision_body_parts(this, door_machine01_collision_body, 1);
    refresh_collision_body_centers();
    register_object_by_id();
    init_door_switch_binding();
    if (set_params[1] < 0) {
        set_params[1] = 0;
    } else if (set_params[1] > 4) {
        set_params[1] = 4;
    }
    lit_count = set_params[1];
    switch_count = 4 - lit_count;
    light_color.a = 1.0f;
    light_color.r = 1.0f;
    light_color.g = 1.0f;
    light_color.b = 1.0f;
}

TODoorMachine01::~TODoorMachine01() {
    unregister_object_by_id();
    free_collision_body_parts(this);
}

void TODoorMachine01::load_resources() {
    BmlResource *resource;
    texture_lists = new NJS_TEXLIST *[2];
    if (enable_v2_features == 1 && is_ult_map()) {
        resource = new BmlResource(1, &door_machine01_a_resource_descriptor, 0, 0, NULL);
        bml_resource = resource;
        texture_lists[0] = LoadPvmFileTls("fs_obj_ki_doa_r_a.gvm");
    } else {
        resource = new BmlResource(1, &door_machine01_resource_descriptor, 0, 0, NULL);
        bml_resource = resource;
        texture_lists[0] = LoadPvmFileTls("fs_obj_ki_doa_r.gvm");
    }
    texture_lists[1] = bml_resource->models[0].texlist;
}

void TODoorMachine01::destroy() {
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

TObjBase *TODoorMachine01::create(ObjectSetData *set_data) {
    return new TODoorMachine01(tl_05, set_data);
}

void TODoorMachine01::render() {
    NJS_OBJECT *node;
    s32 lit;
    if (update_object_view_visibility(view_range, model_radius) != 0 && is_in_view_depth(30.0f)) {
        push_matrix();
        post_translate_matrix(&position.x);
        rotate_matrix_y(NULL, rotation.y);
        if (object_state == DOOR_CLOSED) {
            node = model->child;
            lit = (door_flags >> LIGHT_LIT_SHIFT) & 1;
            set_texture_list(reinterpret_cast<NJS_TEXLIST *>(texture_lists[lit]));
            push_matrix();
            translate_matrix(0, node->pos[0], node->pos[1], node->pos[2]);
            draw_ginja_model(node->model);
            draw_switch_light(node->child, lit);
            pop_matrix();
            node = model->child->sibling;
            lit = (door_flags >> (LIGHT_LIT_SHIFT + 1)) & 1;
            set_texture_list(reinterpret_cast<NJS_TEXLIST *>(texture_lists[lit]));
            push_matrix();
            translate_matrix(0, node->pos[0], node->pos[1], node->pos[2]);
            draw_ginja_model(node->model);
            node = node->child;
            draw_switch_light(node, lit);
            node = node->sibling;
            lit = (door_flags >> (LIGHT_LIT_SHIFT + 2)) & 1;
            set_texture_list(reinterpret_cast<NJS_TEXLIST *>(texture_lists[lit]));
            draw_switch_light(node, lit);
            pop_matrix();
            node = model->child->sibling->sibling;
            lit = (door_flags >> (LIGHT_LIT_SHIFT + 3)) & 1;
            set_texture_list(reinterpret_cast<NJS_TEXLIST *>(texture_lists[lit]));
            push_matrix();
            translate_matrix(0, node->pos[0], node->pos[1], node->pos[2]);
            draw_ginja_model(node->model);
            draw_switch_light(node->child, lit);
            pop_matrix();
        } else {
            set_texture_list(reinterpret_cast<NJS_TEXLIST *>(texture_lists[1]));
            draw_ginja_model_with_motion(model, motion, animation_frame);
        }
        pop_matrix();
    }
}

void TODoorMachine01::draw_switch_light(NJS_OBJECT *node, s32 lit) {
    u32 flags;
    NJS_OBJECT *child;
    if (lit != 1) {
        flags = model_render_flags;
        saved_model_render_flags = flags;
        model_render_flags = flags | 0x10;
        set_constant_material(&light_color);
    }
    begin_effect_render();
    push_matrix();
    translate_matrix(0, node->pos[0], node->pos[1], node->pos[2]);
    draw_ginja_model(node->model);
    child = node->child;
    push_matrix();
    translate_matrix(0, child->pos[0], child->pos[1], child->pos[2]);
    draw_ginja_model(child->model);
    pop_matrix();
    pop_matrix();
    end_effect_render();
    if (lit != 1) {
        set_constant_material(&chunk_material_color_half_alpha_f32);
        model_render_flags = saved_model_render_flags;
    }
}

void TODoorMachine01::update_door_switch_state() {
    s32 i;
    s32 j;
    s32 k;
    switch (lock_mode) {
    case LOCK_UNLOCKED:
        play_door_sound();
        door_flags |= LIGHT_LIT_MASK | 1;
        lit_count = 4;
        break;
    case LOCK_SWITCH:
        door_flags &= ~LIGHT_LIT_MASK;
        if (switch_count == 1) {
            if (is_current_floor_switch_set((u16)switch_id) == 1) {
                lit_count = 4;
                door_flags |= LIGHT_LIT_MASK;
            } else {
                lit_count = 0;
            }
        } else {
            lit_count = 4 - switch_count;
            for (i = 0; i < switch_count; i++) {
                if (is_current_floor_switch_set((u16)(switch_id + i)) == 1) {
                    lit_count++;
                }
            }
            for (j = 0; j < lit_count; j++) {
                door_flags |= 1 << (j + LIGHT_LIT_SHIFT);
            }
        }
        if (lit_count == 4) {
            play_door_sound();
            door_flags |= DOOR_FLAG_UNLOCKED;
        } else {
            door_flags &= ~DOOR_FLAG_UNLOCKED;
        }
        break;
    case LOCK_SWITCH_LATCH:
        if (switch_count == 1) {
            if (is_current_floor_switch_set((u16)switch_id) == 1) {
                lit_count = 4;
                door_flags |= LIGHT_LIT_MASK;
            } else {
                lit_count = 0;
            }
        } else {
            lit_count = 4 - switch_count;
            for (k = 0; k < switch_count; k++) {
                if (is_current_floor_switch_set((u16)(switch_id + k)) == 1) {
                    lit_count++;
                    door_flags |= 1 << (k + LIGHT_LIT_SHIFT);
                }
            }
        }
        if (lit_count == 4) {
            play_door_sound();
            door_flags |= DOOR_FLAG_UNLOCKED;
        }
        break;
    default:
        door_flags &= ~(LIGHT_LIT_MASK | 1);
        break;
    }
}

void TODoorMachine01::update_closed() {
    if ((door_flags & DOOR_FLAG_UNLOCKED) && is_any_player_within_radius_xz(4900.0f) == 1) {
        object_state = DOOR_OPENING;
        set_indexed_flags(0, COLLISION_BODY_IGNORE_PLAYER);
        play_sound_effect(0x4004BC01, &position, 0, 0);
    }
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
}

void TODoorMachine01::update_open() {
    if (!(door_flags & DOOR_FLAG_UNLOCKED) || is_any_player_within_radius_xz(10000.0f) != 1) {
        object_state = DOOR_CLOSING;
        clear_player_status_flag(0, COLLISION_BODY_IGNORE_PLAYER);
        play_sound_effect(0x4004BC01, &position, 0, 0);
    }
}

void TODoorMachine01::update_demo() {}
