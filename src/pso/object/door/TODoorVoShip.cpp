#include "pso/system/BmlAccessors.h"
#include "pso/object/door/TODoorVoShip.h"

#include "pso/system/task/TMainTask.h"
#include "pso/system/task/TObject.h"
#include "pso/effect/particle/TParticleCtrl.h"
#include "pso/ui/keyboard/SystemBootInit.h"
#include <ginja/TextureState.h>
#include "pso/object/base/ActorCollision.h"
#include <ginja/ChunkModelDraw.h>
#include "pso/render/model_render_state.h"
#include "pso/system/BmlResource.h"
#include "pso/system/BmlResourceDescriptor.h"
#include "pso/render/ChunkMaterialColor.h"
#include <ginja/ChunkMaterialState.h>
#include <ginja/MatrixStack.h>
#include "pso/quest/QuestStoryFlags.h"
#include <ginja/MatrixReflect.h>
#include <ginja/ProjectedStripDraw.h>

const char *fe_obj_fuuin_model_names[] = { "fe_obj_fuuin_singo_moto.nj", "fe_obj_fuuin_doa.nj", NULL };
const char *fe_obj_fuuin_motion_names[] = { "fe_obj_fuuin_doa.njm", "fe_obj_fuuin_doa.njs", NULL };
BmlResourceDescriptor door_vo_ship_resource_descriptor = {
    "bm_o_door_vo_ship.bml", fe_obj_fuuin_model_names, fe_obj_fuuin_motion_names, 2, 2,
};

const char *door_vo_ship_class_name = "TODoorVoShip";

// clang-format off
static CollisionBody door_vo_ship_collision_body[1] = {
    { { 0.0f, 20.0f, 0.0f }, 10.0f, 20.0f, COLLISION_SHAPE_BOX, COLLISION_BODY_ENABLED | COLLISION_BODY_LOW | COLLISION_BODY_OBJECT },
};
// clang-format on

BmlResource *TODoorVoShip::bml_resource;

TODoorVoShip::TODoorVoShip(TObject *parent, ObjectSetData *set_data) : TObjMapObject(parent) {
    m_name = door_vo_ship_class_name;
    apply_object_set_data(set_data);
    model = get_bml_model(bml_resource, 1);
    texlist = get_bml_texlist(bml_resource, 1);
    motion = get_bml_motion(bml_resource, 0);
    animation_end_frame = (f32)motion->nbFrame - 1.0f;
    animation_step = 1.0f;
    shape_motion = get_bml_motion(bml_resource, 1);
    light_model = get_bml_model(bml_resource, 0);
    light_texlist = get_bml_texlist(bml_resource, 0);
    init_collision_body_parts(this, door_vo_ship_collision_body, 1);
    refresh_collision_body_centers();
    register_object_by_id();
    view_range = 400.0f;
    model_radius = 200.0f;
    light_flags = SEAL_LIGHTS;
    light_color.b = 0.0f;
    light_color.g = 0.0f;
    light_color.r = 0.0f;
    light_color.a = 0.0f;
    if (get_story_flag(STORY_FLAG_FOREST_MONUMENT) != 0) {
        light_flags &= ~SEAL_LIGHT_1;
    }
    if (get_story_flag(STORY_FLAG_CAVE_MONUMENT) != 0) {
        light_flags &= ~SEAL_LIGHT_2;
    }
    if (get_story_flag(STORY_FLAG_MINE_MONUMENT) != 0) {
        light_flags &= ~SEAL_LIGHT_3;
    }
    if (get_story_flag(STORY_FLAG_RUINS_SEAL_OPEN) != 0 || get_main_phase() == MAIN_PHASE_ONLINE) {
        light_flags &= ~SEAL_LIGHTS;
        clear_player_status_flag(0, COLLISION_BODY_ENABLED);
    }
}

TODoorVoShip::~TODoorVoShip() {
    unregister_object_by_id();
    free_collision_body_parts(this);
}

void TODoorVoShip::load_shared_resource() {
    BmlResource *resource = new BmlResource(1, &door_vo_ship_resource_descriptor, 0, 0, NULL);
    bml_resource = resource;
}

void TODoorVoShip::free_static_data() {
    if (bml_resource != NULL) {
        delete (BmlResource *)bml_resource;
        bml_resource = NULL;
    }
}

TObjBase *TODoorVoShip::create(ObjectSetData *set_data) {
    return new TODoorVoShip(tl_05, set_data);
}

void TODoorVoShip::render() {
    NJS_OBJECT *node;
    if (update_object_view_visibility(view_range, model_radius) != 0 && (light_flags & SEAL_LIGHTS)) {
        push_matrix();
        post_translate_matrix(&position.x);
        rotate_matrix_y(NULL, rotation.y);
        set_texture_list(texlist);
        draw_chunk_model_with_shape_motion(model, motion, (NJS_MOTION *)shape_motion, (f32)animation_frame);
        set_texture_list(light_texlist);
        u32 flags = model_render_flags;
        saved_model_render_flags = flags;
        model_render_flags = flags | 0x20;
        set_constant_material(&light_color);
        begin_effect_render();
        node = light_model;
        push_matrix();
        post_translate_matrix(node->pos);
        node = node->child;
        if (light_flags & SEAL_LIGHT_2) {
            push_matrix();
            post_translate_matrix(node->pos);
            draw_chunk_model(node->model);
            pop_matrix();
        }
        node = node->sibling;
        if (light_flags & SEAL_LIGHT_1) {
            push_matrix();
            post_translate_matrix(node->pos);
            draw_chunk_model(node->model);
            pop_matrix();
        }
        node = node->sibling;
        if (light_flags & SEAL_LIGHT_3) {
            push_matrix();
            post_translate_matrix(node->pos);
            draw_chunk_model(node->model);
            pop_matrix();
        }
        pop_matrix();
        end_effect_render();
        set_constant_material(&chunk_material_color_half_alpha_f32);
        model_render_flags = saved_model_render_flags;
        pop_matrix();
    }
}

void TODoorVoShip::run_task() {
    if (light_flags & SEAL_LIGHTS) {
        update_anim_phase();
        if (light_flags & FADE_RISING) {
            light_color.a += 0.05f;
            if (0.0f <= light_color.a) {
                light_color.a = 0.0f;
                light_flags &= ~FADE_RISING;
            }
        } else {
            light_color.a -= 0.05f;
            if (light_color.a <= -1.0f) {
                light_color.a = -1.0f;
                light_flags |= FADE_RISING;
            }
        }
        if (get_story_flag(STORY_FLAG_FOREST_MONUMENT) != 0) {
            light_flags &= ~SEAL_LIGHT_1;
        }
        if (get_story_flag(STORY_FLAG_CAVE_MONUMENT) != 0) {
            light_flags &= ~SEAL_LIGHT_2;
        }
        if (get_story_flag(STORY_FLAG_MINE_MONUMENT) != 0) {
            light_flags &= ~SEAL_LIGHT_3;
        }
        if (get_story_flag(STORY_FLAG_RUINS_SEAL_OPEN) != 0 || get_main_phase() == MAIN_PHASE_ONLINE) {
            light_flags &= ~SEAL_LIGHTS;
            clear_player_status_flag(0, COLLISION_BODY_ENABLED);
        }
    }
}
