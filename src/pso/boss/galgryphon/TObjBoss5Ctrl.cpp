#include "pso/boss/galgryphon/TObjBoss5Ctrl.h"
#include "pso/boss/galgryphon/TObjBoss5PillarDemo.h"
#include "pso/system/SoundEffect.h"
#include <stdlib.h>
#include "pso/system/task/TObject.h"
#include "pso/boss/galgryphon/TObjBoss5FloorGrass.h"
#include "pso/boss/galgryphon/TObjBoss5FloorStone.h"
#include "pso/boss/galgryphon/TObjBoss5PillarCtrl.h"
#include "pso/object/base/TObjAction.h"
#include "pso/map/FloorPopulation.h"
#include "pso/system/task/TMainTask.h"
#include "fused.h"
#include "types.h"
#include "pso/boss/galgryphon/TBoss5GryphonSnarl.h"
#include "pso/boss/galgryphon/TObjBoss5Common.h"
#include "pso/network/TLobby.h"
#include "pso/object/door/TODoorFourLightSpace.h"
#include "pso/boss/DragonAttackParams.h"
#include "pso/system/NinjaTypes.h"
#include "pso/object/door/GreenDoorResource.h"
#include "pso/boss/goldragon/TBoss8Dragon.h"
#include "pso/render/CameraCapture.h"
#include <ginja/GinjaMaterial.h>
#include <ginja/MatrixStack.h>
#include "pso/player/TObjPlayer.h"
#include "pso/system/scene/TScene.h"
#include <ginja/TextureState.h>
#include "pso/system/scene/OfflineGameScene.h"

const char *TObjBoss5Ctrl::class_name = "TObjBoss5Ctrl";

TObjBoss5Ctrl *boss5_ctrl_instance;

void load_gryphon_area_objects() {
    TObjBoss5Common::load_resources();
    TObjBoss5PillarDemo::update_active_pillar();
    load_gryphon_area_objects_stub();
    TObjBoss5PillarCtrl::load_resources();
    load_pillar_demo_stub();
    boss5_ctrl_instance = NULL;
}

void free_gryphon_area_objects() {
    if (boss5_ctrl_instance != NULL) {
        boss5_ctrl_instance->queue_destruction();
        boss5_ctrl_instance = NULL;
    }
    free_pillar_demo_stub();
    TObjBoss5PillarCtrl::free_resources();
    free_gryphon_area_objects_stub();
    clear_pillar_target_refs();
    TObjBoss5Common::free_resources();
}

TObjBoss5Ctrl *TObjBoss5Ctrl::create() {
    TObjBoss5Ctrl *controller = new TObjBoss5Ctrl(tl_01);
    boss5_ctrl_instance = controller;
    return controller;
}

TObjBoss5Ctrl::TObjBoss5Ctrl(TObject *parent) : TObject(parent) {
    m_name = class_name;
    floor_grass = NULL;
    floor_stone = NULL;
    pillar_controller = NULL;
    pillar_demo = NULL;
    sound_countdown = (s16)__fmadds(60.0f, (1.0f / 32768.0f) * (f32)rand(), 90.0f);
    if (!is_room_enemy_set_cleared(get_current_floor(), 1)) {
        if (!is_split_screen()) {
            if (floor_grass == NULL) {
                floor_grass = TObjBoss5FloorGrass::create();
            }
            if (floor_stone == NULL) {
                floor_stone = TObjBoss5FloorStone::create();
            }
            if (pillar_controller == NULL) {
                pillar_controller = TObjBoss5PillarCtrl::create(this);
            }
        }
        if (pillar_demo == NULL) {
            pillar_demo = TObjBoss5PillarDemo::create();
        }
    }
}

TObjBoss5Ctrl::~TObjBoss5Ctrl() {
    if (pillar_demo != NULL) {
        pillar_demo->queue_destruction();
        pillar_demo = NULL;
    }
    if (pillar_controller != NULL) {
        pillar_controller->queue_destruction();
        pillar_controller = NULL;
    }
    if (floor_stone != NULL) {
        floor_stone->queue_destruction();
        floor_stone = NULL;
    }
    if (floor_grass != NULL) {
        floor_grass->queue_destruction();
        floor_grass = NULL;
    }
    boss5_ctrl_instance = NULL;
}

#pragma fp_contract on

void TObjBoss5Ctrl::run_task() {
    if (sound_countdown-- <= 0) {
        play_sound_effect(0x40033215, NULL, 0, 0);
        sound_countdown = (s16)FUSED_MUL_ADD(60.0f, (1.0f / 32768.0f) * (f32)rand(), 90.0f);
    }
}

#pragma fp_contract reset

void TObjBoss5Ctrl::play_pillar_sound() {
    TObjBoss5Ctrl *controller = boss5_ctrl_instance;
    if (controller != NULL && controller->pillar_demo != NULL) {
        controller->pillar_demo->play_sound_once();
    }
}

void boss5_attack_pillars_in_range(const Vec *pos, const DragonAttackParams *params) {
    TObjBoss5PillarCtrl *pillar_controller;
    if (boss5_ctrl_instance != NULL) {
        pillar_controller = boss5_ctrl_instance->pillar_controller;
        if (pillar_controller != NULL) {
            pillar_controller->trigger_pillars_in_range(pos, params);
        }
    }
}

void boss5_attack_floor_in_range(const Vec *pos, const DragonAttackParams *params) {
    TObject *floor_grass;
    TObjBoss5FloorStone *floor_stone;
    if (boss5_ctrl_instance != NULL) {
        floor_grass = boss5_ctrl_instance->floor_grass;
        if (floor_grass != NULL) {
            break_floor_grass_in_range(floor_grass, pos, params);
        }
        floor_stone = boss5_ctrl_instance->floor_stone;
        if (floor_stone != NULL) {
            floor_stone->trigger_switches_in_range(pos, params);
        }
    }
}

f32 calc_sq_offset(const DragonAttackParams *params, f32 padding) {
    f32 range = params->radius + padding;
    return range * range;
}

s32 is_within_xz_distance(const Vec *pos, const NJS_OBJECT *node, f32 range_squared) {
    f32 dx = pos->x - node->pos[0];
    f32 dz = pos->z - node->pos[2];
    return __fmadds(dx, dx, dz * dz) < range_squared;
}

void draw_shadowed_object(NJS_TEXLIST *texlist, NJS_OBJECT *object) {
    bind_shadow_map_texture();
    set_texture_list(texlist);
    push_matrix();
    draw_shadowed_node_tree(object);
    pop_matrix();
}

void draw_shadowed_node_tree(NJS_OBJECT *object) {
    if (object != NULL) {
        push_matrix();
        post_translate_matrix(object->pos);
        rotate_matrix_by_node_angles(object->ang, 1);
        scale_current_matrix(object->scl);
        if (!(object->evalflags & NJD_EVAL_HIDE) && object->model != NULL) {
            render_projected_shadow_receiver(object->pos, object->ang);
            ::draw_ginja_model(object->model);
            TScene::apply_single_screen_state();
        }
        draw_shadowed_node_tree(object->child);
        pop_matrix();
        draw_shadowed_node_tree(object->sibling);
    }
}
