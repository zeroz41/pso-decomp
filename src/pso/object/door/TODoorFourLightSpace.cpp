#include "pso/object/switch/TSwitch.h"
#include "types.h"
#include "pso/object/base/TObjCollidable.h"
#include "pso/object/door/TODoorFourLightRuins.h"
#include "pso/object/door/TODoorFourLightSpace.h"
#include "pso/object/door/TODoorFourLightBase.h"
#include "pso/render/NinjaUtil.h"
#include "pso/object/base/TObjMapObject.h"
#include "pso/object/base/TObjMotion.h"
#include "pso/object/door/TODoorBase.h"
#include <ginja/TextureState.h>

#include "pso/effect/particle/TParticleCtrl.h"
#include "pso/object/door/GreenDoorResource.h"

#include "pso/object/door/TODoorAncient01.h"
#include "pso/ui/hud/TRaderMapCore.h"
#include "pso/object/seabed/TObjSeabedSuisoBrakable.h"
#include "pso/player/TObjPlayer.h"
#include "pso/system/BmlResourceDescriptor.h"
#include <ginja/MatrixReflect.h>
#include <ginja/MatrixStack.h>
#include <ginja/GinjaMaterial.h>
#include "pso/ui/keyboard/SystemBootInit.h"
#include <ginja/ModelDrawContext.h>
#include <ginja/MatrixStack.h>
#include "pso/object/base/ActorCollision.h"
#include "pso/quest/QuestFloorDesignation.h"
#include "pso/ui/hud/SplitScreenQuery.h"
#include "ArrayCount.h"

#pragma inline_depth(1)
#pragma auto_inline off
#pragma dont_inline off

__declspec(section ".data") const char *bm_obj_door_ruins_model_names[2] = { "obj_o_vs2door02l.gj", NULL };
__declspec(section ".data") const char *bm_obj_door_ruins_motion_names[2] = { "obj_o_vs2door02l.njm", NULL };
BmlResourceDescriptor bm_obj_door_ruins_resource_descriptor = { "bm_obj_door_ruins.bml", bm_obj_door_ruins_model_names,
                                                                bm_obj_door_ruins_motion_names, 1, 1 };
__declspec(section ".data") const char *bm_obj_door_space_model_names[2] = { "fs_obj_ex_doa02.gj", NULL };
__declspec(section ".data") const char *bm_obj_door_space_motion_names[2] = { "fs_obj_ex_doa02.njm", NULL };
BmlResourceDescriptor bm_obj_door_space_resource_descriptor = { "bm_obj_door_space.bml", bm_obj_door_space_model_names,
                                                                bm_obj_door_space_motion_names, 1, 1 };

CollisionBody door_four_light_collision_body_params = { { 0.0f, 20.0f, 0.0f },
                                                        10.0f,
                                                        20.0f,
                                                        COLLISION_SHAPE_BOX,
                                                        COLLISION_BODY_ENABLED | COLLISION_BODY_LOW |
                                                            COLLISION_BODY_OBJECT,
                                                        { 0.0f, 0.0f, 0.0f },
                                                        0.0f };

const char *door_four_light_ruins_class_name = "TODoorFourLightRuins";
const FourLightNodeTable door_four_light_ruins_index_table = { 3, 4, 6, 8, 2, 5, 7, 9 };
const char *door_four_light_space_class_name = "TODoorFourLightSpace";
const FourLightNodeTable door_four_light_space_index_table = { 4, 6, 8, 10, 5, 7, 9, 11 };

#pragma push
#pragma inline_depth(1)
#pragma auto_inline off
#pragma dont_inline off

TODoorFourLightRuins::TODoorFourLightRuins(TObject *parent, ObjectSetData *set_data) : TODoorBase(parent) {
    s32 i;
    m_name = door_four_light_ruins_class_name;
    apply_object_set_data(set_data);
    init_door_switch_binding();
    init_collision_body_parts(this, &door_four_light_collision_body_params, 1);
    refresh_collision_body_centers();
    register_object_by_id();
    this->model_tree = get_green_door_model(0);
    this->texlist = get_green_door_texlist(0);
    motion = get_green_door_motion(0);
    this->animation_end_frame = (f32)motion->nbFrame - 1.0f;
    this->animation_step = 0.5f;
    {
        FourLightNodeTable t = door_four_light_ruins_index_table;
        for (i = 0; i < ARRAY_COUNT(this->light_nodes); i++) {
            this->light_nodes[i] = find_object_node(this->model_tree, t.node[i]);
        }
    }
}

#pragma pop

TODoorFourLightRuins::~TODoorFourLightRuins() {
    this->unregister_object_by_id();
    free_collision_body_parts(this);
}

void TODoorFourLightRuins::render() {
    s32 cc;

    if ((this->update_object_view_visibility(this->view_range, this->model_radius) == 1) &&
        (this->is_in_view_depth(30.0f) == 1)) {
        switch (this->object_state) {
        case DOOR_OPENING:
        case DOOR_CLOSING:
            push_matrix();
            set_texture_list(get_green_door_textures());
            post_translate_matrix(&this->position.x);
            rotate_matrix_y(0, this->rotation.y);
            draw_ginja_model_with_motion(this->model_tree, this->motion, this->animation_frame);
            pop_matrix();
            return;
        case DOOR_OPEN:
            push_matrix();
            set_texture_list(get_green_door_textures());
            post_translate_matrix(&this->position.x);
            rotate_matrix_y(0, this->rotation.y);
            draw_ginja_model_with_motion(this->model_tree, this->motion, this->animation_end_frame);
            pop_matrix();
            return;
        case DOOR_CLOSED:
            cc = this->lock_mode;
            if ((cc == LOCK_SWITCH) || (cc == LOCK_SWITCH_LATCH)) {
                draw_model_and_lights();
                return;
            }
            push_matrix();
            set_texture_list(get_green_door_textures());
            post_translate_matrix(&this->position.x);
            rotate_matrix_y(0, this->rotation.y);
            draw_ginja_object(this->model_tree);
            pop_matrix();
            break;
        }
    }
}

void TODoorFourLightRuins::draw_model_and_lights() {
    s32 lit[4];
    NJS_OBJECT **lamp;
    NJS_OBJECT **glow;
    for (s32 k = 0; k < ARRAY_COUNT(lit); k++) {
        lit[k] = 1;
    }
    if (!(this->door_flags & DOOR_FLAG_UNLOCKED)) {
        s32 j;
        for (j = 0; j < this->set_params[1]; j++) {
            if (is_current_floor_switch_set((u16)(this->switch_id + j)) == 1) {
                lit[j] = 1;
            } else {
                lit[j] = 0;
            }
        }
    }
    lamp = &this->light_nodes[0];
    glow = &this->light_nodes[4];
    {
        NJS_OBJECT *body = this->model_tree;
        push_matrix();
        set_texture_list(this->texlist);
        post_translate_matrix(&this->position.x);
        rotate_matrix_y(0, this->rotation.y);
        draw_ginja_model(body->model);
        draw_ginja_model(body->child->model);
    }
    begin_effect_render();
    for (s32 i = 0; i < ARRAY_COUNT(lit); i++) {
        if (lit[i] == 1) {
            set_texture_list(get_green_door_textures());
        } else {
            set_texture_list(this->texlist);
        }
        if (*lamp != 0) {
            push_matrix();
            post_translate_matrix((*lamp)->pos);
            draw_ginja_model((*lamp)->model);
            pop_matrix();
        }
        if (*glow != 0) {
            push_matrix();
            post_translate_matrix((*glow)->pos);
            draw_ginja_model((*glow)->model);
            pop_matrix();
        }
        lamp++;
        glow++;
    }
    end_effect_render();
    pop_matrix();
}

void TODoorFourLightRuins::update_door_switch_state() {
    QuestObjectEntry saved_state;
    s32 off;
    s32 i;
    s32 off2;
    s32 j;
    switch (this->lock_mode) {
    case LOCK_UNLOCKED:
        this->play_door_sound();
        this->door_flags |= DOOR_FLAG_UNLOCKED;
        break;
    case LOCK_SWITCH:
        off = 0;
        for (i = 0; i < this->set_params[1]; i++) {
            if (!is_current_floor_switch_set((u16)(this->switch_id + i))) {
                off = 1;
            }
        }
        if (off != 0) {
            this->door_flags &= ~DOOR_FLAG_UNLOCKED;
        } else {
            this->play_door_sound();
            this->door_flags |= DOOR_FLAG_UNLOCKED;
        }
        break;
    case LOCK_SWITCH_LATCH:
        if (this->door_flags & DOOR_FLAG_UNLOCKED) {
            break;
        }
        off2 = 0;
        for (j = 0; j < this->set_params[1]; j++) {
            if (!is_current_floor_switch_set((u16)(this->switch_id + j))) {
                off2 = 1;
            }
        }
        if (off2 != 0) {
            this->door_flags &= ~DOOR_FLAG_UNLOCKED;
        } else {
            this->play_door_sound();
            this->door_flags |= DOOR_FLAG_UNLOCKED;
        }
        if (off2 == 0 && this->set_entry != 0 && this->access_object_saved_state(&saved_state, 1) == 1) {
            saved_state.flags = 1;
            this->send_object_state_update(&saved_state);
            this->access_object_saved_state(&saved_state, 0);
        }
        break;
    default:
        this->door_flags &= ~DOOR_FLAG_UNLOCKED;
        break;
    }
}

void TODoorFourLightRuins::apply_saved_state(QuestObjectEntry *state, s32) {
    if (state->flags == 1) {
        this->door_flags = (s32)(this->door_flags | DOOR_FLAG_UNLOCKED);
    }
}

s32 TODoorFourLightRuins::init_door_switch_binding() {
    s32 switch_id;

    this->switch_id = (s32)this->set_params[0];
    switch_id = this->switch_id;
    if (switch_id > 256) {
        this->lock_mode = LOCK_LOCKED;
    } else if (switch_id < 0) {
        this->lock_mode = LOCK_UNLOCKED;
    } else if ((s32)this->set_params[2] < 0) {
        if ((get_main_phase() == MAIN_PHASE_ONLINE) || (is_split_screen_active() == 1)) {
            this->lock_mode = LOCK_SWITCH_LATCH;
        } else {
            this->lock_mode = LOCK_SWITCH;
        }
    } else {
        this->lock_mode = LOCK_SWITCH;
    }
    return this->switch_id;
}

TODoorFourLightSpace::TODoorFourLightSpace(TObject *parent, ObjectSetData *set_data) : TODoorBase(parent) {
    s32 i;
    m_name = door_four_light_space_class_name;
    apply_object_set_data(set_data);
    init_door_switch_binding();
    init_collision_body_parts(this, &door_four_light_collision_body_params, 1);
    refresh_collision_body_centers();
    register_object_by_id();
    this->model_tree = get_green_door_model(0);
    this->texlist = get_green_door_texlist(0);
    motion = get_green_door_motion(0);
    this->animation_end_frame = (f32)motion->nbFrame - 1.0f;
    this->animation_step = 0.5f;
    {
        FourLightNodeTable t = door_four_light_space_index_table;
        for (i = 0; i < ARRAY_COUNT(light_nodes); i++) {
            light_nodes[i] = find_object_node(this->model_tree, t.node[i]);
        }
    }
}

TODoorFourLightSpace::~TODoorFourLightSpace() {
    this->unregister_object_by_id();
    free_collision_body_parts(this);
}

void TODoorFourLightSpace::render() {
    s32 cc;

    if ((this->update_object_view_visibility(this->view_range, this->model_radius) == 1) &&
        (this->is_in_view_depth(30.0f) == 1)) {
        switch (this->object_state) {
        case DOOR_OPENING:
        case DOOR_CLOSING:
            push_matrix();
            set_texture_list(get_green_door_textures());
            post_translate_matrix(&this->position.x);
            rotate_matrix_y(0, this->rotation.y);
            draw_ginja_model_with_motion(this->model_tree, this->motion, this->animation_frame);
            pop_matrix();
            return;
        case DOOR_OPEN:
            push_matrix();
            set_texture_list(get_green_door_textures());
            post_translate_matrix(&this->position.x);
            rotate_matrix_y(0, this->rotation.y);
            draw_ginja_model_with_motion(this->model_tree, this->motion, this->animation_end_frame);
            pop_matrix();
            return;
        case DOOR_CLOSED:
            cc = this->lock_mode;
            if ((cc == LOCK_SWITCH) || (cc == LOCK_SWITCH_LATCH)) {
                draw_lights();
                return;
            }
            push_matrix();
            set_texture_list(get_green_door_textures());
            post_translate_matrix(&this->position.x);
            rotate_matrix_y(0, this->rotation.y);
            draw_ginja_object(this->model_tree);
            pop_matrix();
            break;
        }
    }
}

void TODoorFourLightSpace::draw_lights() {
    s32 flags[4];
    s32 i;
    NJS_OBJECT *mdl;
    NJS_OBJECT **pa;
    NJS_OBJECT **pb;
    for (i = 0; i < ARRAY_COUNT(flags); i++) {
        flags[i] = 1;
    }
    if (!(this->door_flags & DOOR_FLAG_UNLOCKED)) {
        s32 j;
        for (j = 0; j < this->set_params[1]; j++) {
            if (is_current_floor_switch_set((u16)(this->switch_id + j)) == 1) {
                flags[j] = 1;
            } else {
                flags[j] = 0;
            }
        }
    }
    mdl = model_tree;
    pa = &light_nodes[0];
    pb = &light_nodes[4];
    push_matrix();
    set_texture_list(this->texlist);
    post_translate_matrix(&this->position.x);
    rotate_matrix_y(0, this->rotation.y);
    post_translate_matrix(mdl->pos);
    push_matrix();
    post_translate_matrix(mdl->child->pos);
    draw_ginja_model(mdl->child->model);
    pop_matrix();
    post_translate_matrix(mdl->child->sibling->pos);
    draw_ginja_model(mdl->child->sibling->model);
    post_translate_matrix(mdl->child->sibling->child->pos);
    draw_ginja_model(mdl->child->sibling->child->model);
    begin_effect_render();
    i = 0;
    do {
        if (flags[i] == 1) {
            set_texture_list(get_green_door_textures());
        } else {
            set_texture_list(this->texlist);
        }
        if (*pa != NULL) {
            push_matrix();
            post_translate_matrix((*pa)->pos);
            draw_ginja_model((*pa)->model);
            pop_matrix();
        }
        if (*pb != NULL) {
            push_matrix();
            post_translate_matrix((*pb)->pos);
            draw_ginja_model((*pb)->model);
            pop_matrix();
        }
        i++;
        pa++;
        pb++;
    } while (i < ARRAY_COUNT(flags));
    end_effect_render();
    pop_matrix();
}

void TODoorFourLightSpace::update_door_switch_state() {
    QuestObjectEntry saved_state;
    s32 fail;
    s32 i;
    switch (this->lock_mode) {
    case LOCK_UNLOCKED:
        this->play_door_sound();
        this->door_flags |= DOOR_FLAG_UNLOCKED;
        break;
    case LOCK_SWITCH:
        fail = 0;
        for (i = 0; i < this->set_params[1]; i++) {
            if (!is_current_floor_switch_set((u16)(this->switch_id + i))) {
                fail = 1;
            }
        }
        if (fail != 0) {
            this->door_flags &= ~DOOR_FLAG_UNLOCKED;
        } else {
            this->play_door_sound();
            this->door_flags |= DOOR_FLAG_UNLOCKED;
        }
        break;
    case LOCK_SWITCH_LATCH:
        if (!(this->door_flags & DOOR_FLAG_UNLOCKED)) {
            s32 bad;
            s32 j;
            bad = 0;
            for (j = 0; j < this->set_params[1]; j++) {
                if (!is_current_floor_switch_set((u16)(this->switch_id + j))) {
                    bad = 1;
                }
            }
            if (bad == 0) {
                this->play_door_sound();
                this->door_flags |= DOOR_FLAG_UNLOCKED;
            } else {
                this->door_flags &= ~DOOR_FLAG_UNLOCKED;
            }
            if (bad == 0 && this->set_entry != 0 && this->access_object_saved_state(&saved_state, 1) == 1) {
                saved_state.flags = 1;
                this->send_object_state_update(&saved_state);
                this->access_object_saved_state(&saved_state, 0);
            }
        }
        break;
    default:
        this->door_flags &= ~DOOR_FLAG_UNLOCKED;
        break;
    }
}

void TODoorFourLightSpace::apply_saved_state(QuestObjectEntry *state, s32) {
    if (state->flags == 1) {
        this->door_flags = (s32)(this->door_flags | DOOR_FLAG_UNLOCKED);
    }
}

s32 TODoorFourLightSpace::init_door_switch_binding() {
    s32 switch_id;

    this->switch_id = (s32)this->set_params[0];
    switch_id = this->switch_id;
    if (switch_id > 256) {
        this->lock_mode = LOCK_LOCKED;
    } else if (switch_id < 0) {
        this->lock_mode = LOCK_UNLOCKED;
    } else if ((s32)this->set_params[2] < 0) {
        if ((get_main_phase() == MAIN_PHASE_ONLINE) || (is_split_screen_active() == 1)) {
            this->lock_mode = LOCK_SWITCH_LATCH;
        } else {
            this->lock_mode = LOCK_SWITCH;
        }
    } else {
        this->lock_mode = LOCK_SWITCH;
    }
    return this->switch_id;
}

void cleanup_pillar_demo_stub_b(void) {}

void cleanup_pillar_demo_stub_a(void) {}
