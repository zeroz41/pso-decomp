#include "pso/render/NinjaUtil.h"
#include "pso/render/psoLoadTexture.h"
#include "pso/system/BmlResource.h"
#include "pso/system/BmlAccessors.h"
#include "pso/render/GinjaMaterialTextureSlot.h"
#include <ginja/ChunkMaterialState.h>
#include "pso/object/door/TObjDoor.h"
#include "pso/system/NinjaTypes.h"
#include "types.h"
#include "pso/render/TFadeBase.h"
#include "pso/system/vector.h"
#include "pso/object/door/TObjDoorJung.h"
#include "pso/object/base/TObjMotion.h"
#include "pso/system/BmlResourceDescriptor.h"
#include "pso/effect/particle/TParticleCtrl.h"
#include <ginja/TextureState.h>
#include "pso/player/TObjPlayer.h"
#include "pso/ui/frontend/TAdSinglePlyChrSelectGC.h"
#include <ginja/MatrixReflect.h>
#include <ginja/AngleLookup.h>
#include <ginja/MatrixStack.h>
#include <ginja/GinjaMaterial.h>
#include <ginja/ModelDrawContext.h>
#include "pso/system/task/TObject.h"
#include "pso/system/task/TMainTask.h"
#include "pso/object/switch/TSwitch.h"
#include "pso/camera/TCameraCtrl.h"
#include "pso/system/SoundEffect.h"
#include "pso/render/model_render_state.h"
#include "pso/object/base/ActorCollision.h"
#include "pso/ui/hud/TRaderMapCore.h"
#include "fused.h"
#include "pso/object/base/TObjAction.h"
#include "pso/player/PlayerSlots.h"
#include <ginja/GinjaDrawUtil.h>
#include "pso/object/base/EntityId.h"
#include "pso/system/scene/TScene.h"

struct BmlResource;
struct NJS_TEXLIST;

const char *fe_obj_doa_kanban_model_names[6] = {
    "fe_obj_doa_kanban.gj",        "fs_obj_doa_shingo_omote.gj", "fs_obj_doa_shingo_ura.gj",
    "taiki_fe_obj_doa_laz_oya.gj", "taiki_fe_obj_doa_oya.gj",    NULL,
};
const char *fe_obj_doa_kanban_motion_names[3] = { "fe_obj_doa_oya.njm", "taiki_fe_obj_doa_laz_oya.njm", NULL };
BmlResourceDescriptor door_resource_descriptor = {
    "fe_obj_doa_kanban.bml", fe_obj_doa_kanban_model_names, fe_obj_doa_kanban_motion_names, 5, 2,
};
CollisionBody TObjDoor::collision_desc = { { 0.0f, 0.0f, 0.0f }, 10.0f, 40.0f, 1, 0x10003, { 0.0f, 0.0f, 0.0f }, 0.0f };
/* label colour (a, r, g, b) per door id */
NJS_ARGB TObjDoor::label_color_table[10] = {
    { 1.0f, 0.8235294f, 0.09803922f, 0.09803922f }, { 1.0f, 0.09803922f, 0.09803922f, 0.8235294f },
    { 1.0f, 0.8235294f, 0.8235294f, 0.09803922f },  { 1.0f, 0.09803922f, 0.8235294f, 0.8235294f },
    { 1.0f, 0.8235294f, 0.09803922f, 0.8235294f },  { 1.0f, 0.8235294f, 0.5019608f, 0.09803922f },
    { 1.0f, 0.09803922f, 0.5019608f, 0.8235294f },  { 1.0f, 0.7058824f, 0.9019608f, 0.09803922f },
    { 1.0f, 0.8235294f, 0.09803922f, 0.39215687f }, { 1.0f, 1.0f, 1.0f, 1.0f },
};
const char *TObjDoor::name = "TObjDoor";

NJS_MOTION *TObjDoor::motion_table[2];
DoorModelSet TObjDoor::model_resource_ptrs;

NJS_TEXLIST *TObjDoor::resource_param;
BmlResource *door_resource_handle;
s32 door_masterkey_on;

TObjBase *TObjDoorJung::create(ObjectSetData *set_data) {
    return new TObjDoorJung(tl_05, set_data);
}

void TObjDoor::load_resources() {
    BmlResource *p = new BmlResource(5, &door_resource_descriptor, 0, 0, NULL);
    door_resource_handle = p;
    resource_param = LoadPvmFileTls("fe_obj_door.gvm");
    model_resource_ptrs.body = get_bml_model(door_resource_handle, 4);
    model_resource_ptrs.laser = get_bml_model(door_resource_handle, 3);
    model_resource_ptrs.sign = get_bml_model(door_resource_handle, 0);
    model_resource_ptrs.signal_front = get_bml_model(door_resource_handle, 1);
    model_resource_ptrs.signal_back = get_bml_model(door_resource_handle, 2);
    motion_table[0] = get_bml_motion(door_resource_handle, 0);
    motion_table[1] = get_bml_motion(door_resource_handle, 1);
}

void TObjDoor::free_resources() {
    free_if_valid(resource_param);
    resource_param = NULL;
    if (door_resource_handle != NULL) {
        delete door_resource_handle;
        door_resource_handle = NULL;
    }
}

TObjBase *TObjDoor::create(ObjectSetData *set_data) {
    return new TObjDoor(tl_05, set_data);
}

TObjDoor::TObjDoor(TObject *parent, ObjectSetData *set_data) : TObjColli(parent) {
    this->m_name = name;
    apply_object_set_data(set_data);
    this->state = STATE_LOCKED;
    this->accentFrame = 0.0f;
    this->frame = 0.0f;
    this->behavior = 1;
    this->cameraMode = this->set_params[2] % 2;
    this->cameraTicks = 80;
    this->glow = 0.0f;
    this->phase = 0;
    this->switchId = (u8)this->set_params[0];
    this->label = (u8)((u32)this->set_params[0] >> 8) % 10;
    if (this->cameraMode < CAMERA_NONE) {
        this->cameraMode = CAMERA_NONE;
    }
    if (this->cameraMode > CAMERA_PENDING) {
        this->cameraMode = CAMERA_PENDING;
    }
    init_collision_body_parts(&collision_desc, 1);
    this->actorFlags |= ACTOR_FLAG_OBJECT;
    register_object_by_id();
}

TObjDoor::~TObjDoor() {
    this->unregister_object_by_id();
    free_collision_body_parts();
}

void TObjDoor::run_task() {
    static void (TObjDoor::*update_fns[STATE_STATE_COUNT])() = {
        &TObjDoor::update_locked_pulse, &TObjDoor::update_anim,         &TObjDoor::draw_closed_glow,
        &TObjDoor::update_closing,      &TObjDoor::update_opening_glow, &TObjDoor::update_open,
    };
    state_id saved = this->state;
    if (door_masterkey_on != 0) {
        this->state = STATE_LOCKED;
        set_collision_body_flags(0, COLLISION_BODY_ENABLED);
    } else {
        update_state();
    }
    (this->*update_fns[this->state])();
    if (this->state == STATE_LOCKED) {
        minimap_render_gate(&this->position, 0xFFFF0000, this->rotation.y, 0, 0);
    } else {
        minimap_render_gate(&this->position, 0xFF00FF00, this->rotation.y, 0, 0);
    }
    if (door_masterkey_on != 0) {
        this->state = saved;
    }
}

void TObjDoor::update_state() {
    Vec target, camera_position;
    switch (this->state) {
    case STATE_LOCKED:
        if (is_current_floor_switch_set((u16)this->switchId) == 1) {
            if (door_masterkey_on == 0)
                this->accentFrame = 0.0f;
            if (this->cameraMode == CAMERA_NONE)
                this->state = STATE_CLOSED;
            else
                this->state = STATE_UNLOCK_CAMERA;
        }
        set_collision_body_flags(0, COLLISION_BODY_ENABLED);
        return;
    case STATE_UNLOCK_CAMERA:
        if (this->cameraMode == CAMERA_PENDING && activate_camera_mode(CAMERA_MODE_FIXED) != 0) {
            VecCopy(&target, &this->position);
            // The set entry's scale holds the unlock camera's position.
            VecCopy(&camera_position, &this->scale);
            set_active_camera_pose(&camera_position, &target);
            this->cameraMode = CAMERA_ACTIVE;
        }
        if (this->cameraMode == CAMERA_ACTIVE) {
            s32 ticks = this->cameraTicks - 1;
            this->cameraTicks = ticks;
            if (ticks == 0) {
                restore_player_cameras();
                this->state = STATE_CLOSED;
                return;
            }
        }
        if (this->cameraTicks > 60) {
            this->accentFrame += 2.0f;
            if (this->accentFrame > (motion_table[1]->nbFrame - 1))
                this->accentFrame = 0.0f;
        }
        return;
    case STATE_CLOSED:
        set_collision_body_flags(0, COLLISION_BODY_ENABLED);
        if (check_player_door_proximity(0, 70.0f)) {
            this->frame = 0.0f;
            this->state = STATE_OPENING;
            clear_collision_body_flags(0, COLLISION_BODY_ENABLED);
        }
        break;
    case STATE_OPENING:
        play_persistent_sound(0x49e08, this, &this->position, 0, 0);
        this->frame += 1.8f;
        if (this->frame > (motion_table[0]->nbFrame - 1)) {
            this->frame = (motion_table[0]->nbFrame - 1);
            this->state = STATE_OPEN;
        }
        break;
    case STATE_CLOSING:
        play_persistent_sound(0x49e08, this, &this->position, 0, 0);
        this->frame -= 1.8f;
        if (this->frame < 0.0f) {
            this->frame = 0.0f;
            this->state = STATE_CLOSED;
        }
        break;
    case STATE_OPEN:
        clear_collision_body_flags(0, COLLISION_BODY_ENABLED);
        if (check_player_door_proximity(1, 100.0f)) {
            this->state = STATE_CLOSING;
            set_collision_body_flags(0, COLLISION_BODY_ENABLED);
        }
        break;
    }
}

void TObjDoor::render() {
    static void (TObjDoor::*draw_fns[STATE_STATE_COUNT])() = {
        &TObjDoor::draw_locked,  &TObjDoor::update_timer, &TObjDoor::draw_closed,
        &TObjDoor::draw_closing, &TObjDoor::draw_opening, &TObjDoor::draw_model,
    };
    state_id saved = this->state;
    if (door_masterkey_on != 0) {
        this->state = STATE_LOCKED;
    }
    if (this->state == STATE_LOCKED || this->state == STATE_CLOSED) {
        if (is_visible(700.0f, 250.0f)) {
            (this->*draw_fns[this->state])();
        }
    } else if (update_object_view_visibility(700.0f, 250.0f) != 0) {
        (this->*draw_fns[this->state])();
    }
    if (door_masterkey_on != 0) {
        this->state = saved;
    }
}

s32 TObjDoor::is_visible(f32 far_dist, f32 near_dist) {
    f32 screen[2];
    f32 dist = xyz_distance_squared(&this->position, &camera_ctrl_instance->pos);
    if (dist > far_dist * far_dist) {
        return 0;
    }
    if (dist < near_dist * near_dist) {
        return 1;
    }
    project_world_to_screen(NULL, &this->position, screen);
    if (-near_dist <= screen[0] && screen[0] <= 640.0f + near_dist) {
        return 1;
    }
    return 0;
}

void TObjDoor::update_locked_pulse() {
    this->accentFrame += 2.0f;
    if (this->accentFrame > motion_table[1]->nbFrame - 1)
        this->accentFrame = 0.0f;
    this->phase += 768;
    this->glow = __fmadds(0.2f, sin_table_lookup(this->phase), 0.4f);
}

#pragma fp_contract on

void TObjDoor::update_anim() {
    this->phase += 768;
    this->glow = FUSED_MUL_ADD(0.2f, sin_table_lookup(this->phase), 0.4f);
}

#pragma fp_contract reset

void TObjDoor::draw_closed_glow() {
    this->frame += 1.5f;
    if (this->frame > motion_table[0]->nbFrame - 1)
        this->frame = 0.0f;
    this->glow += 0.05f;
    if (this->glow > 0.5f)
        this->glow = 0.5f;
}

void TObjDoor::update_closing() {}

void TObjDoor::update_opening_glow() {
    this->glow -= 0.05f;
    if (this->glow < 0.0f) {
        this->glow = 0.0f;
    }
}

void TObjDoor::update_open() {}

void TObjDoor::draw_locked() {
    set_texture_list(resource_param);
    push_matrix();
    post_translate_matrix(&this->position.x);
    rotate_matrix_y(0, this->rotation.y);
    draw_ginja_object(model_resource_ptrs.body);
    begin_effect_render();
    draw_ginja_model_with_motion(model_resource_ptrs.laser, motion_table[1], this->accentFrame);
    saved_model_render_flags = model_render_flags;
    model_render_flags |= 0x10;
    NJS_ARGB color = label_color_table[this->label];
    color.a = this->glow;
    set_constant_material(&color);
    DoorModelSet *g0 = &model_resource_ptrs;
    set_ginja_model_texture_slot(g0->sign->ginja_model, (u16)this->label);
    draw_ginja_object(g0->sign);
    model_render_flags = saved_model_render_flags;
    DoorModelSet *g1 = &model_resource_ptrs;
    set_ginja_model_texture_slot(g1->signal_front->ginja_model, 11);
    DoorModelSet *g2 = &model_resource_ptrs;
    set_ginja_model_texture_slot(g2->signal_back->ginja_model, 11);
    draw_ginja_object(g1->signal_front);
    draw_ginja_object(g2->signal_back);
    end_effect_render();
    pop_matrix();
}

void TObjDoor::update_timer() {
    if (this->cameraTicks < 60) {
        draw_closed();
        return;
    }
    draw_locked();
}

void TObjDoor::draw_closed() {
    set_texture_list(resource_param);
    push_matrix();
    post_translate_matrix(&this->position.x);
    rotate_matrix_y(0, this->rotation.y);
    draw_ginja_object(model_resource_ptrs.body);
    begin_effect_render();
    saved_model_render_flags = model_render_flags;
    model_render_flags |= 0x10;
    NJS_ARGB color = label_color_table[this->label];
    color.a = this->glow;
    set_constant_material(&color);
    DoorModelSet *g0 = &model_resource_ptrs;
    set_ginja_model_texture_slot(g0->sign->ginja_model, (u16)this->label);
    draw_ginja_object(g0->sign);
    model_render_flags = saved_model_render_flags;
    DoorModelSet *g1 = &model_resource_ptrs;
    set_ginja_model_texture_slot(g1->signal_front->ginja_model, 10);
    DoorModelSet *g2 = &model_resource_ptrs;
    set_ginja_model_texture_slot(g2->signal_back->ginja_model, 10);
    draw_ginja_object(g1->signal_front);
    draw_ginja_object(g2->signal_back);
    end_effect_render();
    pop_matrix();
}

void TObjDoor::draw_closing() {
    set_texture_list(resource_param);
    push_matrix();
    post_translate_matrix(&this->position.x);
    rotate_matrix_y(0, this->rotation.y);
    draw_ginja_model_with_motion(model_resource_ptrs.body, motion_table[0], this->frame);
    begin_effect_render();
    DoorModelSet *g1 = &model_resource_ptrs;
    set_ginja_model_texture_slot(g1->signal_front->ginja_model, 10);
    DoorModelSet *g2 = &model_resource_ptrs;
    set_ginja_model_texture_slot(g2->signal_back->ginja_model, 10);
    draw_ginja_object(g1->signal_front);
    draw_ginja_object(g2->signal_back);
    end_effect_render();
    pop_matrix();
}

void TObjDoor::draw_opening() {
    set_texture_list(resource_param);
    push_matrix();
    post_translate_matrix(&this->position.x);
    rotate_matrix_y(0, this->rotation.y);
    draw_ginja_model_with_motion(model_resource_ptrs.body, motion_table[0], this->frame);
    begin_effect_render();
    saved_model_render_flags = model_render_flags;
    model_render_flags |= 0x10;
    NJS_ARGB color = label_color_table[this->label];
    color.a = this->glow;
    set_constant_material(&color);
    DoorModelSet *g0 = &model_resource_ptrs;
    set_ginja_model_texture_slot(g0->sign->ginja_model, (u16)this->label);
    draw_ginja_object(g0->sign);
    model_render_flags = saved_model_render_flags;
    DoorModelSet *g1 = &model_resource_ptrs;
    set_ginja_model_texture_slot(g1->signal_front->ginja_model, 10);
    DoorModelSet *g2 = &model_resource_ptrs;
    set_ginja_model_texture_slot(g2->signal_back->ginja_model, 10);
    draw_ginja_object(g1->signal_front);
    draw_ginja_object(g2->signal_back);
    end_effect_render();
    pop_matrix();
}

void TObjDoor::draw_model() {
    set_texture_list(resource_param);
    push_matrix();
    post_translate_matrix(&this->position.x);
    rotate_matrix_y(0, this->rotation.y);
    draw_ginja_model_with_motion(model_resource_ptrs.body, motion_table[0], this->frame);
    begin_effect_render();
    DoorModelSet *g1 = &model_resource_ptrs;
    set_ginja_model_texture_slot(g1->signal_front->ginja_model, 10);
    DoorModelSet *g2 = &model_resource_ptrs;
    set_ginja_model_texture_slot(g2->signal_back->ginja_model, 10);
    draw_ginja_object(g1->signal_front);
    draw_ginja_object(g2->signal_back);
    end_effect_render();
    pop_matrix();
}

s32 TObjDoor::check_player_door_proximity(s32 expect_clear, f32 radius) {
    TObjPlayer *p;
    s32 i;
    s32 j;
    TObjPlayer *q;
    if (expect_clear == 1) {
        for (i = 0; i < CLIENT_SLOT_COUNT; i++) {
            p = get_player_by_client_id(i);
            if (p != NULL) {
                if (p->get_floor() == get_current_floor() && xyz_distance(&position, &p->position) < radius) {
                    return 0;
                }
            }
        }
        return 1;
    } else if (expect_clear == 0) {
        for (j = 0; j < CLIENT_SLOT_COUNT; j++) {
            q = get_player_by_client_id(j);
            if (q != NULL) {
                if (q->get_floor() == get_current_floor() && xyz_distance(&position, &q->position) < radius) {
                    return 1;
                }
            }
        }
        return 0;
    }
    return 0;
}
