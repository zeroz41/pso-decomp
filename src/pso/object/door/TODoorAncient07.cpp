#include "pso/system/memory.h"
#include "pso/object/door/TODoorAncient07.h"

#include "pso/system/task/TMainTask.h"
#include "pso/system/task/TObject.h"
#include "pso/effect/particle/TParticleCtrl.h"
#include "pso/boss/darkfalz/TOBoss4Rock.h"
#include "pso/render/psoLoadTexture.h"
#include <ginja/TextureState.h>
#include "pso/player/TObjPlayer.h"
#include "pso/object/base/ActorCollision.h"
#include "pso/system/BmlResource.h"
#include "pso/system/BmlResourceDescriptor.h"
#include <ginja/GinjaMaterial.h>
#include <ginja/MatrixStack.h>
#include <ginja/ModelDrawContext.h>
#include "pso/system/NinjaTypes.h"
#include "pso/system/SoundEffect.h"
#include <ginja/MatrixReflect.h>

const char *fs_obj_door07_m_model_names[] = { "fe_obj_door07_m_2.gj", NULL };
const char *fs_obj_door07_m_motion_names[] = { "fe_obj_door07_m_2.njm", NULL };
BmlResourceDescriptor door_ancient_567_resource_descriptor = {
    "fs_obj_door07_m.bml", fs_obj_door07_m_model_names, fs_obj_door07_m_motion_names, 1, 1,
};

const char *door_ancient07_class_name = "TODoorAncient07";

// clang-format off
static CollisionBody door_ancient07_collision_body[1] = {
    { { 0.0f, 20.0f, 0.0f }, 10.0f, 20.0f, COLLISION_SHAPE_BOX, COLLISION_BODY_ENABLED | COLLISION_BODY_LOW | COLLISION_BODY_OBJECT },
};
// clang-format on

BmlResource *TODoorAncient07::bml_resource;
NJS_TEXLIST **TODoorAncient07::texture_lists;
NJS_OBJECT *TODoorAncient07::model_nodes;

TODoorAncient07::TODoorAncient07(TObject *parent, ObjectSetData *set_data) : TODoorBase(parent) {
    m_name = door_ancient07_class_name;
    apply_object_set_data(set_data);
    model = bml_resource->models[0].model;
    texlist = texture_lists[0];
    motion = bml_resource->motions[0].motion;
    animation_end_frame = (f32)motion->nbFrame - 1.0f;
    animation_step = animation_end_frame / 30.0f;
    init_collision_body_parts(this, door_ancient07_collision_body, 1);
    refresh_collision_body_centers();
    register_object_by_id();
    init_door_switch_binding();
}

TODoorAncient07::~TODoorAncient07() {
    unregister_object_by_id();
    free_collision_body_parts(this);
}

void TODoorAncient07::load_resources() {
    BmlResource *resource = new BmlResource(1, &door_ancient_567_resource_descriptor, 0, 0, NULL);
    bml_resource = resource;
    texture_lists = new NJS_TEXLIST *[2];
    texture_lists[0] = LoadPvmFileTls("fs_obj_door07_m_03_r.gvm");
    texture_lists[1] = LoadPvmFileTls("fs_obj_door07_m_03_g.gvm");
    model_nodes = new NJS_OBJECT[3];
    if (bml_resource != NULL && model_nodes != NULL) {
        copy_model_node(&model_nodes[0], bml_resource->models[0].model);
        model_nodes[0].child = NULL;
        model_nodes[0].evalflags |= NJD_EVAL_BREAK;
        copy_model_node(&model_nodes[1], bml_resource->models[0].model->child);
        model_nodes[1].sibling = NULL;
        copy_model_node(&model_nodes[2], bml_resource->models[0].model->child->sibling);
    }
}

void TODoorAncient07::destroy() {
    if (model_nodes != NULL) {
        delete[] model_nodes;
        model_nodes = NULL;
    }
    if (texture_lists != NULL) {
        free_if_valid(texture_lists[1]);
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

TObjBase *TODoorAncient07::create(ObjectSetData *set_data) {
    return new TODoorAncient07(tl_05, set_data);
}

void TODoorAncient07::update_closed() {
    if (door_flags & DOOR_FLAG_UNLOCKED) {
        texlist = texture_lists[1];
        if (is_any_player_within_radius_xz(4900.0f) == 1) {
            object_state = DOOR_OPENING;
            set_indexed_flags(0, COLLISION_BODY_IGNORE_PLAYER);
            play_sound_effect(0x4004B708, &position, 0, 0);
        }
    } else {
        texlist = texture_lists[0];
    }
}

void TODoorAncient07::update_open() {
    if (door_flags & DOOR_FLAG_UNLOCKED) {
        texlist = texture_lists[1];
        if (is_any_player_within_radius_xz(10000.0f) != 1) {
            object_state = DOOR_CLOSING;
            clear_player_status_flag(0, COLLISION_BODY_IGNORE_PLAYER);
            play_sound_effect(0x4004B708, &position, 0, 0);
        }
    } else {
        object_state = DOOR_CLOSING;
        texlist = texture_lists[0];
        clear_player_status_flag(0, COLLISION_BODY_IGNORE_PLAYER);
        play_sound_effect(0x4004B708, &position, 0, 0);
    }
}

void TODoorAncient07::render() {
    if (update_object_view_visibility(400.0f, 20.0f) != 0 && is_in_view_depth(30.0f)) {
        push_matrix();
        post_translate_matrix(&position.x);
        rotate_matrix_y(NULL, rotation.y);
        set_texture_list(texlist);
        if (motion != NULL && 0.0f != animation_frame) {
            draw_ginja_model_with_motion(model, motion, animation_frame);
        } else {
            draw_ginja_object(&model_nodes[0]);
            draw_ginja_object(&model_nodes[1]);
            begin_effect_render();
            draw_ginja_object(&model_nodes[2]);
            end_effect_render();
        }
        pop_matrix();
    }
}
