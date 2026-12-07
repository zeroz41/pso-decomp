#include "pso/system/BmlResource.h"
#include "pso/object/base/TObjCollidable.h"
#include "pso/object/base/ActorCollision.h"
#include "pso/system/BmlAccessors.h"
#include "pso/render/GinjaMaterialTextureSlot.h"
#include "types.h"
#include "pso/object/TObjDoaEx01.h"
#include "pso/object/base/TObjMapObject.h"
#include "pso/object/base/TObjMotion.h"
#include <ginja/TextureState.h>

#include "pso/player/TObjPlayer.h"
#include "pso/ui/frontend/TAdSinglePlyChrSelectGC.h"
#include "pso/render/MaterialColorFade.h"
#include <ginja/ChunkMaterialState.h>
#include <ginja/GinjaMaterial.h>
#include <ginja/MatrixStack.h>
#include "pso/object/door/TObjDoorJung.h"
#include "pso/effect/particle/TParticleCtrl.h"
#include "pso/object/door/TODoorBase.h"
#include "pso/system/BmlResourceDescriptor.h"
#include "pso/object/door/TODoorAncient01.h"
#include "pso/map/FloorArea.h"
#include "pso/system/SoundEffect.h"
#include "pso/object/base/TObjCharaHelpers.h"
#include "pso/system/task/TMainTask.h"
#include <ginja/MatrixReflect.h>
#include <ginja/MatrixStack.h>
#include "pso/render/render_util.h"
#include "pso/render/model_render_state.h"
#include <ginja/ModelDrawContext.h>

__declspec(section ".data") const char *fs_obj_ex_doa01_model_names[2] = { "fs_obj_ex_doa01.gj", NULL };
__declspec(section ".data") const char *fs_obj_ex_doa01_motion_names[2] = { "fs_obj_ex_doa01.njm", NULL };
BmlResourceDescriptor doa_ex01_resource_descriptor = { "fs_obj_ex_doa01.bml", fs_obj_ex_doa01_model_names,
                                                       fs_obj_ex_doa01_motion_names, 1, 1 };
CollisionBody doa_ex01_collision_body_parts = { { 0.0f, 20.0f, -5.0f },
                                                10.0f,
                                                20.0f,
                                                COLLISION_SHAPE_BOX,
                                                COLLISION_BODY_ENABLED | COLLISION_BODY_LOW | COLLISION_BODY_OBJECT,
                                                { 0.0f, 0.0f, 0.0f },
                                                0.0f };
const char *doa_ex01_name = "TObjDoaEx01";

BmlResource *doa_ex01_resource_bundle;
NJS_OBJECT *doa_ex01_alpha_model_node;
NJS_OBJECT *doa_ex01_alpha_model_sibling;

void TObjDoaEx01::load_resources() {
    BmlResource *resource;
    NJS_OBJECT *alpha_node;
    resource = new BmlResource(1, &doa_ex01_resource_descriptor, 0, 0, NULL);
    doa_ex01_resource_bundle = resource;
    alpha_node = get_bml_model(resource, 0)->child->sibling->child->child;
    doa_ex01_alpha_model_node = alpha_node;
    doa_ex01_alpha_model_sibling = alpha_node->sibling;
}

void TObjDoaEx01::free_resource() {
    if (doa_ex01_resource_bundle != NULL) {
        delete doa_ex01_resource_bundle;
        doa_ex01_resource_bundle = NULL;
    }
}

TObjBase *TObjDoaEx01::create(ObjectSetData *set_data) {
    return new TObjDoaEx01(tl_05, set_data);
}

TObjDoaEx01::TObjDoaEx01(TObject *parent, ObjectSetData *placement) : TODoorBase(parent) {
    m_name = doa_ex01_name;
    apply_object_set_data(placement);
    init_door_switch_binding();
    init_collision_body_parts(this, &doa_ex01_collision_body_parts, 1);
    refresh_collision_body_centers();
    register_object_by_id();
    this->animation_frame = 0.0f;
    this->animation_step = 0.5f;
    this->animation_end_frame = (f32)get_bml_motion(doa_ex01_resource_bundle, 0)->nbFrame;
    this->door_flags = 0x100001;
    this->glow_color.a = 1.0f;
    this->glow_color.r = 1.0f;
    this->glow_color.g = 1.0f;
    this->glow_color.b = 1.0f;
}

TObjDoaEx01::~TObjDoaEx01() {
    this->unregister_object_by_id();
    free_collision_body_parts(this);
}

void TObjDoaEx01::render() {
    if (this->door_flags & DOOR_FLAG_UNLOCKED) {
        draw_model();
        return;
    }
    try_open();
}

void TObjDoaEx01::draw_model() {
    f32 animation_frame;
    NJS_OBJECT *model;
    if (this->update_object_view_visibility(400.0f, 20.0f) != 0) {
        set_ginja_model_texture_slot(doa_ex01_alpha_model_node->ginja_model, 0);
        set_ginja_model_texture_slot(doa_ex01_alpha_model_sibling->ginja_model, 0);
        model = get_bml_model(doa_ex01_resource_bundle, 0);
        set_texture_list(get_bml_texlist(doa_ex01_resource_bundle, 0));
        push_matrix();
        post_translate_matrix(&this->position.x);
        rotate_matrix_y(0, (this->rotation.y));
        animation_frame = this->animation_frame;
        if (animation_frame > 0.0f) {
            draw_ginja_model_with_motion(get_bml_model(doa_ex01_resource_bundle, 0),
                                         get_bml_motion(doa_ex01_resource_bundle, 0), animation_frame);
        } else {
            this->draw_object_tree(model);
        }
        pop_matrix();
    }
}

void TObjDoaEx01::try_open() {
    NJS_OBJECT *bml_model;

    bml_model = get_bml_model(doa_ex01_resource_bundle, 0);
    if (this->update_object_view_visibility(400.0f, 20.0f) != 0) {
        set_ginja_model_texture_slot(doa_ex01_alpha_model_node->ginja_model, 1);
        set_ginja_model_texture_slot(doa_ex01_alpha_model_sibling->ginja_model, 1);
        set_texture_list(get_bml_texlist(doa_ex01_resource_bundle, 0));
        push_matrix();
        post_translate_matrix(&this->position.x);
        rotate_matrix_y(0, this->rotation.y);
        this->draw_object_tree(bml_model);
        pop_matrix();
    }
}

void TObjDoaEx01::draw_object_tree(NJS_OBJECT *obj) {
    u32 flags = obj->evalflags;
    push_matrix();
    if (!(flags & 1)) {
        post_translate_matrix(obj->pos);
    }
    if (!(flags & 2)) {
        rotate_matrix_by_node_angles(obj->ang, flags & 0x20);
    }
    if (!(flags & 4)) {
        scale_current_matrix(obj->scl);
    }
    if (!(flags & 8) && obj->model != 0) {
        if (obj == doa_ex01_alpha_model_node || obj == doa_ex01_alpha_model_sibling) {
            begin_effect_render();
            saved_model_render_flags = model_render_flags;
            model_render_flags = model_render_flags | 0x10;
            set_constant_material(&glow_color);
            draw_ginja_model(obj->model);
            set_constant_material(&chunk_material_color_half_alpha_f32);
            model_render_flags = saved_model_render_flags;
            end_effect_render();
        } else {
            draw_ginja_model(obj->model);
        }
    }
    if (obj->child != 0) {
        draw_object_tree(obj->child);
    }
    pop_matrix();
    if (obj->sibling != 0) {
        draw_object_tree(obj->sibling);
    }
}

void TObjDoaEx01::update_closed() {
    if (door_flags & DOOR_FLAG_UNLOCKED) {
        if (is_any_player_within_radius_xz(4900.0f) == 1) {
            this->object_state = DOOR_OPENING;
            set_indexed_flags(0, COLLISION_BODY_IGNORE_PLAYER);
            switch (get_current_floor_area()) {
            case AREA_VR_TEMPLE_ALPHA:
            case AREA_VR_TEMPLE_BETA:
                play_sound_effect(0x4BF0B, &position, 0, 0);
                break;
            case AREA_VR_SPACESHIP_ALPHA:
            case AREA_VR_SPACESHIP_BETA:
                play_sound_effect(0x4004AA0B, &position, 0, 0);
                break;
            default:
                play_sound_effect(0x4004AA0B, &position, 0, 0);
                break;
            }
        }
    } else if (door_flags & 0x100000) {
        glow_color.r += 0.1f;
        if (1.0f <= glow_color.r) {
            door_flags &= ~0x100000;
        }
    } else {
        glow_color.r -= 0.1f;
        if (glow_color.r <= 0.0f) {
            door_flags |= 0x100000;
        }
    }
}

void TObjDoaEx01::update_opening() {
    this->animation_frame += this->animation_step;
    if (this->animation_frame > this->animation_end_frame - 1.0f) {
        this->animation_frame = this->animation_end_frame - 1.0f;
        this->object_state = DOOR_OPEN;
    }
}

void TObjDoaEx01::update_open() {
    if (door_flags & DOOR_FLAG_UNLOCKED) {
        if (!is_any_player_within_radius_xz(10000.0f)) {
            this->object_state = DOOR_CLOSING;
            switch (get_current_floor_area()) {
            case AREA_VR_TEMPLE_ALPHA:
            case AREA_VR_TEMPLE_BETA:
                play_sound_effect(0x4BF0B, &position, 0, 0);
                break;
            case AREA_VR_SPACESHIP_ALPHA:
            case AREA_VR_SPACESHIP_BETA:
                play_sound_effect(0x4004AA0B, &position, 0, 0);
                break;
            default:
                play_sound_effect(0x4004AA0B, &position, 0, 0);
                break;
            }
        }
    } else {
        this->object_state = DOOR_CLOSING;
        switch (get_current_floor_area()) {
        case AREA_VR_TEMPLE_ALPHA:
        case AREA_VR_TEMPLE_BETA:
            play_sound_effect(0x4BF0B, &position, 0, 0);
            break;
        case AREA_VR_SPACESHIP_ALPHA:
        case AREA_VR_SPACESHIP_BETA:
            play_sound_effect(0x4004AA0B, &position, 0, 0);
            break;
        default:
            play_sound_effect(0x4004AA0B, &position, 0, 0);
            break;
        }
    }
}

#pragma push
#pragma opt_common_subs off
#pragma opt_propagation off

void TObjDoaEx01::update_closing() {
    this->animation_frame = (f32)(this->animation_frame - this->animation_step);
    if (this->animation_frame < 0.0f) {
        this->animation_frame = 0.0f;
        this->object_state = DOOR_CLOSED;
        clear_player_status_flag(0, COLLISION_BODY_IGNORE_PLAYER);
    }
}

#pragma pop
