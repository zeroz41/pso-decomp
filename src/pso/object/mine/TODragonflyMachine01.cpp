#include "types.h"
#include <ginja/ChunkModelNodeCallback.h>
#include "pso/object/mine/TODragonflyMachine01.h"
#include "pso/system/BmlResource.h"
#include "pso/system/BmlResourceDescriptor.h"
#include "pso/system/NinjaTypes.h"
#include <ginja/GinjaModel.h>
#include <ginja/MatrixStack.h>
#include <ginja/ModelDrawContext.h>
#include <ginja/AngleLookup.h>
#include <ginja/MatrixTransforms.h>
#include <ginja/MatrixReflect.h>
#include "pso/object/key/TODummyKeyCave01Sound.h"
#include "pso/map/FloorArea.h"
#include "pso/npc/TObjNpcEnemy.h"
#include "pso/npc/NpcAnimationBinding.h"
#include "pso/enemy/berura/TObjEneRe7Berura.h"
#include <ginja/TextureState.h>
#include "pso/player/TObjPlayer.h"
#include "pso/system/SoundEffect.h"
#include <stdlib.h>
#include "pso/object/base/TObjCharaHelpers.h"
#include "AngleUnits.h"

const char *bm_fs_obj_mekatombo_model_names[2] = { "fs_obj_mekatombo.gj", NULL };
const char *bm_fs_obj_mekatombo_motion_names[2] = { "fs_obj_mekatombo.njm", NULL };
BmlResourceDescriptor bm_fs_obj_mekatombo_resource_descriptor = { "bm_fs_obj_mekatombo.bml",
                                                                  bm_fs_obj_mekatombo_model_names,
                                                                  bm_fs_obj_mekatombo_motion_names, 1, 1 };
TObjMotionAction dragonfly_machine_motion_actions[1] = { { MOTION_MODE_LOOP, 0, 0, 1.0f, 0 } };

const char *TODragonflyMachine01::class_name = "TODragonflyMachine01";
const NpcAnimationBinding dragonfly_machine_attack_effect_params = { NULL, dragonfly_machine_motion_actions, 0, 0, 1 };
BmlResource *TODragonflyMachine01::model_resource;
s32 TODragonflyMachine01::node_index;
s32 TODragonflyMachine01::node_yaw;

void TODummyKeyCave01Sound::play_cave01_key_sound() {
    s32 area;
    s32 area_again;

    switch (sound_kind) {
    case 1:
        play_sound_effect(0x4005281F, 0, 0, 0);
        return;
    case 2:
        play_sound_effect(0x53F06, 0, 0, 0);
        return;
    case 3:
        area = get_current_floor_area();
        if ((area != AREA_BATTLE1) && (area != AREA_BATTLE2)) {
            play_sound_effect(0x52812, 0, 0, 0);
            return;
        }
        break;
    case 4:
        area_again = get_current_floor_area();
        if ((area_again != AREA_BATTLE1) && (area_again != AREA_BATTLE2)) {
            play_sound_effect(0x52813, 0, 0, 0);
            return;
        }
        break;
    case 5:
        play_sound_effect(0x4001C112, 0, 0, 0);
        return;
    case 6:
        play_sound_effect(0x4002A60B, 0, 0, 0);
        break;
    }
}

TODragonflyMachine01::TODragonflyMachine01(ObjectSetData *set_data) {
    m_name = class_name;
    apply_object_set_data(set_data);
    model = (NJS_OBJECT *)model_resource->models->model;
    texlist = model_resource->models->texlist;
    motion = model_resource->motions->motion;
    animation_end_frame = (f32)motion->nbFrame - 1.0f;
    animation_step = 1.0f;
    view_range = 500.0f;
    model_radius = model->chunk_model->r;
    object_state = DRAGONFLY_STATE_IDLE;
    bob_rate = __fmadds(0.1f, (f32)set_params[0], 1.0f);
    bob_angle_step = DEGREES_TO_ANGLE * (360.0f / (30.0f / bob_rate));
    bob_angle = DEGREES_TO_ANGLE * (360.0f * ((1.0f / 32768.0f) * (f32)rand()));
    bob_height = __fmadds(0.1f, (f32)set_params[1], 1.0f);
    bob_offset = bob_height * sin_table_lookup(bob_angle);
    yaw_animation_state = DRAGONFLY_MACHINE_HEAD_CHOOSE;
    yaw_animation_cycles = 0;
    animation_yaw = 0;
}

TODragonflyMachine01::~TODragonflyMachine01() {}

void TODragonflyMachine01::load_resources() {
    BmlResource *resource;
    resource = new BmlResource(1, &bm_fs_obj_mekatombo_resource_descriptor, 0, 0, NULL);
    model_resource = resource;
    node_index = 0;
    node_yaw = 0;
    NpcAnimationBinding setup = dragonfly_machine_attack_effect_params;
    setup.motions = resource->motions;
    TObjNpcEnemy::register_animated_ginja(0x38, resource->models->model, resource->models->texlist, &setup, 3.0f,
                                          15.0f);
}

void TODragonflyMachine01::unload_static_data() {
    if (model_resource != NULL) {
        delete (BmlResource *)model_resource;
        model_resource = NULL;
    }
}

void *TODragonflyMachine01::create(ObjectSetData *set_data) {
    return new TODragonflyMachine01(set_data);
}

void TODragonflyMachine01::run_task() {
    bob_angle = (s32)(bob_angle + bob_angle_step);
    bob_offset = (f32)(bob_height * sin_table_lookup(bob_angle));
    if (check_demo_mode() == 1) {
        update_demo();
        return;
    }
    update_anim_phase();
    switch (object_state) {
    case DRAGONFLY_STATE_IDLE:
        update_yaw_animation();
        update_idle();
        return;
    case DRAGONFLY_STATE_WANDER:
        update_wander_flight();
        return;
    case DRAGONFLY_STATE_REST:
        update_yaw_animation();
        update_rest();
        return;
    case DRAGONFLY_STATE_FLEE:
        update_flee_flight();
        return;
    }
}

void TODragonflyMachine01::render() {
    if (update_object_view_visibility(view_range, model_radius)) {
        push_matrix();
        translate_matrix(0, 0.0f, bob_offset, 0.0f);
        post_translate_matrix(&position.x);
        switch (yaw_animation_state) {
        case DRAGONFLY_MACHINE_HEAD_SPIN_POSITIVE:
        case DRAGONFLY_MACHINE_HEAD_SPIN_NEGATIVE:
            rotate_matrix_y(NULL, rotation.y - animation_yaw);
            break;
        default:
            rotate_matrix_y(NULL, rotation.y);
            break;
        }
        set_texture_list(texlist);
        node_index = 0;
        node_yaw = animation_yaw;
        set_chunk_model_node_callback(rotate_animated_node);
        draw_ginja_model_with_motion(model, motion, animation_frame);
        set_chunk_model_node_callback(0);
        pop_matrix();
    }
}

void TODragonflyMachine01::rotate_animated_node(NJS_OBJECT *) {
    if (node_index == 6) {
        rotate_matrix_y(NULL, node_yaw);
    }
    node_index += 1;
}

void TODragonflyMachine01::update_yaw_animation() {
    s32 full_turn;
    f32 choice;
    switch (yaw_animation_state) {
    case DRAGONFLY_MACHINE_HEAD_CHOOSE:
        choice = (1.0f / 32768.0f) * (f32)rand();
        if (choice <= 0.125f)
            yaw_animation_state = DRAGONFLY_MACHINE_HEAD_SWING_POSITIVE;
        else if (choice <= 0.25f)
            yaw_animation_state = DRAGONFLY_MACHINE_HEAD_SWING_NEGATIVE;
        else if (choice <= 0.375f)
            yaw_animation_state = DRAGONFLY_MACHINE_HEAD_SPIN_POSITIVE;
        else if (choice <= 0.5f)
            yaw_animation_state = DRAGONFLY_MACHINE_HEAD_SPIN_NEGATIVE;
        else
            yaw_animation_state = DRAGONFLY_MACHINE_HEAD_RESET;
        break;
    case DRAGONFLY_MACHINE_HEAD_SWING_POSITIVE:
        animation_yaw += 0x97B;
        if (animation_yaw >= ANGLE_DEGREES(50)) {
            animation_yaw = ANGLE_DEGREES(50);
            if (++yaw_animation_cycles < 4)
                yaw_animation_state = DRAGONFLY_MACHINE_HEAD_SWING_NEGATIVE;
            else
                yaw_animation_state = DRAGONFLY_MACHINE_HEAD_RESET;
        }
        break;
    case DRAGONFLY_MACHINE_HEAD_SWING_NEGATIVE:
        animation_yaw -= 0x97B;
        if (animation_yaw <= -ANGLE_DEGREES(50)) {
            animation_yaw = -ANGLE_DEGREES(50);
            if (++yaw_animation_cycles < 4)
                yaw_animation_state = DRAGONFLY_MACHINE_HEAD_SWING_POSITIVE;
            else
                yaw_animation_state = DRAGONFLY_MACHINE_HEAD_RESET;
        }
        break;
    case DRAGONFLY_MACHINE_HEAD_SPIN_POSITIVE:
        animation_yaw += 0x97B;
        full_turn = 0xFFFF;
        if (full_turn <= animation_yaw) {
            animation_yaw = full_turn;
            if (++yaw_animation_cycles < 1)
                yaw_animation_state = DRAGONFLY_MACHINE_HEAD_SPIN_NEGATIVE;
            else
                yaw_animation_state = DRAGONFLY_MACHINE_HEAD_RESET;
        }
        break;
    case DRAGONFLY_MACHINE_HEAD_SPIN_NEGATIVE:
        animation_yaw -= 0x97B;
        if (animation_yaw <= -0xFFFF) {
            animation_yaw = -0xFFFF;
            if (++yaw_animation_cycles < 1)
                yaw_animation_state = DRAGONFLY_MACHINE_HEAD_SPIN_POSITIVE;
            else
                yaw_animation_state = DRAGONFLY_MACHINE_HEAD_RESET;
        }
        break;
    case DRAGONFLY_MACHINE_HEAD_RESET:
        yaw_animation_state = DRAGONFLY_MACHINE_HEAD_CHOOSE;
        animation_yaw = 0;
        yaw_animation_cycles = 0;
        break;
    }
}
