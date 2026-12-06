#include "types.h"
#include "pso/render/render_util.h"
#include <stdlib.h>
#include "pso/system/task/TMainTask.h"
#include "pso/effect/particle/TParticleCtrl.h"
#include "pso/network/TProtocol.h"
#include "pso/map/FloorArea.h"
#include <ginja/MatrixTransforms.h>
#include "pso/system/GameModeQueries.h"
#include "pso/object/ruins/TOMonumentAncient02.h"
#include "pso/system/SoundEffect.h"
#include "pso/ui/hud/TRaderMapCore.h"
#include <ginja/TextureState.h>
#include "pso/object/base/ActorCollision.h"
#include "pso/player/PlayerCommands.h"
#include "pso/render/model_render_state.h"
#include "pso/system/BmlResource.h"
#include "pso/render/ChunkMaterialColor.h"
#include <ginja/ChunkMaterialState.h>
#include <ginja/GinjaMaterial.h>
#include <ginja/MatrixStack.h>
#include "pso/system/NinjaTypes.h"
#include <ginja/MatrixReflect.h>
#include "pso/render/MaterialColorFade.h"
#include <ginja/MatrixStack.h>
#include "pso/object/base/TObjMotion.h"
#include "pso/object/base/TObjMapObject.h"
#include "pso/system/BmlResourceDescriptor.h"
#include "pso/quest/QuestStoryFlags.h"
#include "pso/boss/darkfalz/TBoss4Type2.h"
#include "pso/object/key/TOKey.h"
#include "pso/object/key/TOKeyAncient01.h"
#include "pso/player/TObjPlayer.h"
#include "pso/object/base/TObjCharaHelpers.h"
#include "pso/player/PlayerSlots.h"
#include "pso/quest/QuestFloorDesignation.h"
#include "pso/ui/hud/SplitScreenQuery.h"

// One monument model per area: Cave 1 (default), Cave 2 and Mine 2.
const char *bm_fs_obj_o_monument01_model_names[] = { "fs_obj_o_monument01.gj", NULL };
const char *bm_fs_obj_o_monument01_motion_names[] = { NULL };
BmlResourceDescriptor bm_fs_obj_o_monument01_resource_descriptor = {
    "bm_fs_obj_o_monument01.bml", bm_fs_obj_o_monument01_model_names, bm_fs_obj_o_monument01_motion_names, 1, 0,
};
const char *bm_fs_obj_o_monument02_model_names[] = { "fs_obj_o_monument02.gj", NULL };
const char *bm_fs_obj_o_monument02_motion_names[] = { NULL };
BmlResourceDescriptor bm_fs_obj_o_monument02_resource_descriptor = {
    "bm_fs_obj_o_monument02.bml", bm_fs_obj_o_monument02_model_names, bm_fs_obj_o_monument02_motion_names, 1, 0,
};
const char *bm_fs_obj_o_monument03_model_names[] = { "fs_obj_o_monument03.gj", NULL };
const char *bm_fs_obj_o_monument03_motion_names[] = { NULL };
BmlResourceDescriptor bm_fs_obj_o_monument03_resource_descriptor = {
    "bm_fs_obj_o_monument03.bml", bm_fs_obj_o_monument03_model_names, bm_fs_obj_o_monument03_motion_names, 1, 0,
};
// clang-format off
CollisionBody monument_ancient02_collision_parts[] = {
    { { 0.0f, 10.0f, 0.0f }, 20.0f, 0.0f, COLLISION_SHAPE_SPHERE, COLLISION_BODY_ENABLED | COLLISION_BODY_LOW | COLLISION_BODY_OBJECT | COLLISION_BODY_INTERACT, { 0.0f, 0.0f, 0.0f }, 0.0f },
};
// clang-format on
const char *monument_ancient02_class_name = "TOMonumentAncient02";
BmlResource *monument_ancient02_bml_resource;

TOMonumentAncient02::TOMonumentAncient02(TObject *parent, ObjectSetData *set_data) : TObjMapObject(parent) {
    s32 area;
    m_name = monument_ancient02_class_name;
    apply_object_set_data(set_data);
    model = monument_ancient02_bml_resource->models[0].model;
    texlist = monument_ancient02_bml_resource->models[0].texlist;
    init_collision_body_parts(this, monument_ancient02_collision_parts, 1);
    refresh_collision_body_centers();
    register_object_by_id();
    area = get_current_floor_area();
    switch (area) {
    default:
        story_flag = STORY_FLAG_FOREST_MONUMENT;
        sound_id = 0x4C119;
        break;
    case AREA_CAVE2:
        story_flag = STORY_FLAG_CAVE_MONUMENT;
        sound_id = 0x44116;
        break;
    case AREA_MINE2:
        story_flag = STORY_FLAG_MINE_MONUMENT;
        sound_id = 0x4004C10F;
        break;
    }
    object_state = MONUMENT_ANCIENT02_START;
    activated = 0;
    brightening = 0;
    cursor_action.set_use();
    view_range = 500.0f;
    model_radius = 50.0f;
    light_color.a = 0.0f;
    light_color.r = 0.0f;
    light_color.g = 0.0f;
    light_color.b = 0.0f;
    effect = create_particle_emitter(&position, 127);
    in_view = 1;
    if (enable_v2_features == 1) {
        if (get_game_play_mode() == GAME_PLAY_MODE_CHALLENGE) {
            queue_destruction();
        }
    }
}

TOMonumentAncient02::~TOMonumentAncient02() {
    TParticleCtrl::release(effect);
    unregister_object_by_id();
    free_collision_body_parts(this);
}

void TOMonumentAncient02::load_resources() {
    BmlResource *resource;
    switch (get_current_floor_area()) {
    default:
        resource = new BmlResource(5, &bm_fs_obj_o_monument01_resource_descriptor, 0, 0, NULL);
        monument_ancient02_bml_resource = resource;
        break;
    case AREA_CAVE2:
        resource = new BmlResource(5, &bm_fs_obj_o_monument02_resource_descriptor, 0, 0, NULL);
        monument_ancient02_bml_resource = resource;
        break;
    case AREA_MINE2:
        resource = new BmlResource(5, &bm_fs_obj_o_monument03_resource_descriptor, 0, 0, NULL);
        monument_ancient02_bml_resource = resource;
        break;
    }
}

void TOMonumentAncient02::free_shared_data() {
    if (monument_ancient02_bml_resource != NULL) {
        delete monument_ancient02_bml_resource;
        monument_ancient02_bml_resource = NULL;
    }
}

void *TOMonumentAncient02::create(ObjectSetData *set_data) {
    return new TOMonumentAncient02(tl_05, set_data);
}

void TOMonumentAncient02::render() {
    NJS_OBJECT *node;
    in_view = update_object_view_visibility(view_range, model_radius);
    if (in_view == 1) {
        push_matrix();
        if (activated == 1) {
            scale.x = __fmsubs(0.1f, (1.0f / 32768.0f) * (f32)rand(), 0.05f);
            scale.z = __fmsubs(0.1f, (1.0f / 32768.0f) * (f32)rand(), 0.05f);
            post_translate_matrix(&scale.x);
        }
        post_translate_matrix(&position.x);
        rotate_matrix_y(NULL, rotation.y);
        set_texture_list(texlist);
        node = model;
        post_translate_matrix(node->pos);
        draw_ginja_model(node->model);
        if (activated == 1) {
            if (brightening != 0) {
                light_color.a += 0.05f;
                if (0.0f <= light_color.a) {
                    light_color.a = 0.0f;
                    brightening = 0;
                }
            } else {
                light_color.a -= 0.05f;
                if (light_color.a <= -1.0f) {
                    light_color.a = -1.0f;
                    brightening = 1;
                }
            }
            node = node->child;
            push_matrix();
            translate_matrix(0, node->pos[0], node->pos[1], node->pos[2]);
            begin_effect_render();
            saved_model_render_flags = model_render_flags;
            model_render_flags |= 0x20;
            set_constant_material(&light_color);
            draw_ginja_model(node->model);
            set_constant_material(&chunk_material_color_half_alpha_f32);
            model_render_flags = saved_model_render_flags;
            end_effect_render();
            pop_matrix();
        }
        pop_matrix();
    }
}

void TOMonumentAncient02::run_task() {
    switch (object_state) {
    default:
        object_state = MONUMENT_ANCIENT02_WAITING;
        if (effect != NULL) {
            effect->enable();
        }
        return;
    case MONUMENT_ANCIENT02_WAITING:
        if ((is_split_screen_active() != 1) && (in_view == 1)) {
            submit_cursor_candidate(this, -1);
        }
        if (effect != NULL) {
            effect->enable();
            return;
        }
        break;
    case MONUMENT_ANCIENT02_ACTIVATED:
        play_persistent_sound(sound_id, this, &position, 0, 0);
        break;
    }
}

void TOMonumentAncient02::interact(u16 client) {
    QuestObjectEntry state;
    TObjPlayer *player;
    switch (object_state) {
    case MONUMENT_ANCIENT02_WAITING:
        player = get_player_by_client_id(client);
        if (player != NULL) {
            object_state = MONUMENT_ANCIENT02_ACTIVATED;
            player->start_camera_pan(0xC, calc_angle_to(&player->position, &position));
            if (access_object_saved_state(&state, 1) != 0) {
                state.flags = object_state;
                access_object_saved_state(&state, 0);
                send_object_state_update(&state);
            }
        }
        break;
    }
}

// Restores the saved state: MONUMENT_ANCIENT02_ACTIVATED replays its main-phase step. Once
// all three monuments' story flags are set, it sets STORY_FLAG_RUINS_SEAL_OPEN.
void TOMonumentAncient02::apply_saved_state(QuestObjectEntry *state, s32) {
    object_state = state->flags;
    switch (object_state) {
    case MONUMENT_ANCIENT02_ACTIVATED:
        set_story_flag_or_send_quest_flag(story_flag);
        activated = 1;
        break;
    default:
        if (get_story_flag(story_flag) != 0) {
            object_state = MONUMENT_ANCIENT02_ACTIVATED;
            activated = 1;
        }
        break;
    }
    if (get_story_flag(STORY_FLAG_FOREST_MONUMENT) != 0 && get_story_flag(STORY_FLAG_CAVE_MONUMENT) != 0 &&
        get_story_flag(STORY_FLAG_MINE_MONUMENT) != 0) {
        set_story_flag_or_send_quest_flag(STORY_FLAG_RUINS_SEAL_OPEN);
    }
    access_object_saved_state(state, 0);
}
