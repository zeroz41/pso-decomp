#include "pso/system/memory.h"
#include "pso/system/BmlResource.h"
#include "pso/system/BmlAccessors.h"
#include "types.h"
#include "pso/render/NinjaUtil.h"
#include "pso/network/TLobby.h"
#include "pso/object/door/TODoorFourLightBase.h"
#include "pso/object/base/TObjMotion.h"
#include "pso/object/seabed/TObjSeabedSuisoBrakable.h"
#include "pso/player/TObjPlayer.h"
#include "pso/ui/frontend/TAdSinglePlyChrSelectGC.h"
#include "pso/object/door/TODoorLabo.h"
#include "pso/object/door/TODoorLaboNormal.h"
#include "pso/object/door/TODoorFourLightSeabedU.h"
#include "pso/object/door/TODoorFourLightSeabed.h"
#include "pso/system/BmlResourceDescriptor.h"
#include "pso/map/FloorArea.h"
#include "pso/ui/keyboard/SystemBootInit.h"
#include <ginja/GinjaMaterial.h>
#include <ginja/MatrixStack.h>
#include "pso/object/door/TODoorBase.h"
#include "pso/effect/particle/TParticleCtrl.h"
#include "pso/object/door/TODoorAncient01.h"
#include "pso/ui/hud/TRaderMapCore.h"
#include <ginja/TextureState.h>
#include <ginja/MatrixReflect.h>
#include "pso/object/base/TObjCharaHelpers.h"
#include "pso/object/switch/TSwitch.h"
#include <ginja/ModelDrawContext.h>
#include "pso/render/GinjaTexture.h"
#include "pso/object/base/ActorCollision.h"
#include "pso/render/psoLoadTexture.h"
#include <ginja/MatrixStack.h>
#include "pso/quest/QuestFloorDesignation.h"
#include "pso/ui/hud/SplitScreenQuery.h"
#include "ArrayCount.h"

struct BmlResource;
struct NJS_TEXLIST;

#pragma inline_depth(1)
#pragma auto_inline off
#pragma dont_inline off

extern "C" {
__declspec(section ".data") const char *bm_o_door_seabed01_model_names[2] = { "fs_obj_doorx4_atui.gj", NULL };
__declspec(section ".data") const char *bm_o_door_seabed01_motion_names[2] = { "fs_obj_doorx4_atui.njm", NULL };
BmlResourceDescriptor bm_o_door_seabed01_resource_descriptor = { "bm_o_door_seabed01.bml",
                                                                 bm_o_door_seabed01_model_names,
                                                                 bm_o_door_seabed01_motion_names, 1, 1 };
__declspec(section ".data") const char *bm_o_door_seabed01_u_model_names[2] = { "fs_obj_doorx4_u.gj", NULL };
__declspec(section ".data") const char *bm_o_door_seabed01_u_motion_names[2] = { "fs_obj_doorx4_u.njm", NULL };
BmlResourceDescriptor bm_o_door_seabed01_u_resource_descriptor = { "bm_o_door_seabed01_u.bml",
                                                                   bm_o_door_seabed01_u_model_names,
                                                                   bm_o_door_seabed01_u_motion_names, 1, 1 };
__declspec(section ".data")
const char *bm_obj_door_labo_model_names[3] = { "obj_o_labodoor_l.gj", "obj_o_labodoor_l2.gj", NULL };
__declspec(section ".data") const char *bm_obj_door_labo_motion_names[2] = { "obj_o_labodoor_l.njm", NULL };
BmlResourceDescriptor labo_door_resource_descriptor = { "bm_obj_door_labo.bml", bm_obj_door_labo_model_names,
                                                        bm_obj_door_labo_motion_names, 2, 1 };
__declspec(section ".data") const char *bm_obj_labodoor_nrm_model_names[2] = { "obj_m_cdoor_l.gj", NULL };
__declspec(section ".data") const char *bm_obj_labodoor_nrm_motion_names[2] = { "obj_m_cdoor_l.njm", NULL };
BmlResourceDescriptor labo_door_resource_descriptor_2 = { "bm_obj_labodoor_nrm.bml", bm_obj_labodoor_nrm_model_names,
                                                          bm_obj_labodoor_nrm_motion_names, 1, 1 };
}
// clang-format off
CollisionBody labo_door_collision_body_parts[] = {
    { { 0.0f, 20.0f, 0.0f }, 10.0f, 20.0f, COLLISION_SHAPE_BOX, COLLISION_BODY_ENABLED | COLLISION_BODY_LOW | COLLISION_BODY_OBJECT, { 0.0f, 0.0f, 0.0f }, 0.0f },
};
// clang-format on
// The BML archives and texture lists the door classes load and free (TODoorFourLightSeabed,
// TODoorFourLightSeabedU, TODoorLabo, TODoorLaboNormal), in address order.
BmlResource *door_labo_bml_resource;
NJS_TEXLIST *seabed_door_lit_textures;
NJS_TEXLIST *seabed_door_unlit_textures;
BmlResource *seabed_four_light_door_bml_resource;
NJS_TEXLIST *seabed_four_light_door_textures;
NJS_TEXLIST *door_four_light_seabed_u_texture_list;
BmlResource *labo_door_bml_resource;
NJS_TEXLIST *door_labo_green_texture_list;
NJS_TEXLIST *labo_door_red_textures;
BmlResource *door_labo_model_archive;
NJS_TEXLIST *door_labo_normal_green_texture_list;
NJS_TEXLIST *door_labo_normal_red_texture_list;

const char *door_four_light_base_class_name = "TODoorFourLightBase";

TODoorFourLightBase::TODoorFourLightBase(TObject *parent, ObjectSetData *set_data) : TODoorBase(parent) {
    s32 i;
    m_name = door_four_light_base_class_name;
    apply_object_set_data(set_data);
    init_door_switch_binding();
    for (i = 0; i < ARRAY_COUNT(light_nodes); i++) {
        light_nodes[i] = NULL;
    }
    light_count = 0;
}

TODoorFourLightBase::~TODoorFourLightBase() {}

void TODoorFourLightBase::render() {
    if (update_object_view_visibility(view_range, model_radius) != 1) {
        return;
    }
    switch (object_state) {
    case DOOR_OPENING:
    case DOOR_CLOSING:
        push_matrix();
        set_texture_list(get_lit_textures());
        post_translate_matrix(&position.x);
        rotate_matrix_y(0, rotation.y);
        draw_ginja_model_with_motion(model, motion, (f32)animation_frame);
        pop_matrix();
        break;
    case DOOR_OPEN:
        push_matrix();
        set_texture_list(get_lit_textures());
        post_translate_matrix(&position.x);
        rotate_matrix_y(0, rotation.y);
        draw_ginja_model_with_motion(model, motion, (f32)animation_end_frame);
        pop_matrix();
        break;
    case DOOR_CLOSED:
        if (lock_mode == LOCK_SWITCH || lock_mode == LOCK_SWITCH_LATCH) {
            render_lights();
            break;
        }
        push_matrix();
        set_texture_list(get_lit_textures());
        post_translate_matrix(&position.x);
        rotate_matrix_y(0, rotation.y);
        draw_ginja_object(model);
        pop_matrix();
        break;
    }
}

void TODoorFourLightBase::render_lights() {
    s32 i;
    for (i = 0; i < 4; i++) {
        if (light_nodes[i] != NULL) {
            light_nodes[i]->evalflags |= 0x100000;
            light_nodes[i]->evalflags |= 0x200000;
        }
        if (light_nodes[4 + i] != NULL) {
            light_nodes[4 + i]->evalflags |= 0x100000;
            light_nodes[i]->evalflags |= 0x200000;
        }
    }
    if (!(door_flags & DOOR_FLAG_UNLOCKED)) {
        for (i = 0; i < light_count; i++) {
            if (is_current_floor_switch_set((u16)(switch_id + i)) == 1) {
                if (light_nodes[i] != NULL) {
                    light_nodes[i]->evalflags |= 0x100000;
                }
                if (light_nodes[4 + i] != NULL) {
                    light_nodes[4 + i]->evalflags |= 0x100000;
                }
            } else {
                if (light_nodes[i] != NULL) {
                    light_nodes[i]->evalflags &= ~0x100000;
                }
                if (light_nodes[4 + i] != NULL) {
                    light_nodes[4 + i]->evalflags &= ~0x100000;
                }
            }
        }
    }
    push_matrix();
    post_translate_matrix(&position.x);
    rotate_matrix_y(0, rotation.y);
    draw_node_tree((u8 *)model);
    pop_matrix();
    end_effect_render();
}

void TODoorFourLightBase::draw_node_tree(u8 *node_data) {
    u32 eval_flags;
    NJS_OBJECT *child;
    NJS_OBJECT *cur;
    cur = (NJS_OBJECT *)node_data;
    do {
        eval_flags = cur->evalflags;
        if (eval_flags & 0x100000) {
            set_texture_list(get_lit_textures());
        } else {
            set_texture_list(get_unlit_textures());
        }
        if (cur->evalflags & 0x200000) {
            begin_effect_render();
        } else {
            end_effect_render();
        }
        push_matrix();
        if (!(eval_flags & NJD_EVAL_UNIT_POS)) {
            post_translate_matrix(cur->pos);
        }
        if (!(eval_flags & NJD_EVAL_UNIT_ANG)) {
            rotate_matrix_by_node_angles(cur->ang, eval_flags & NJD_EVAL_ZXY_ANG);
        }
        if (!(eval_flags & NJD_EVAL_UNIT_SCL)) {
            scale_current_matrix(cur->scl);
        }
        if (!(eval_flags & NJD_EVAL_HIDE)) {
            draw_ginja_model(cur->model);
        }
        if (!(eval_flags & NJD_EVAL_BREAK)) {
            child = cur->child;
            if (child != NULL) {
                draw_node_tree((u8 *)child);
            }
        }
        pop_matrix();
        cur = cur->sibling;
    } while (cur != NULL);
}

void TODoorFourLightBase::update_door_switch_state() {
    QuestObjectEntry saved_state;
    switch (this->lock_mode) {
    case LOCK_UNLOCKED:
        this->play_door_sound();
        this->door_flags |= DOOR_FLAG_UNLOCKED;
        break;
    case LOCK_SWITCH: {
        s32 found = 0;
        s32 i;
        for (i = 0; i < light_count; i++) {
            if (!is_current_floor_switch_set((u16)(this->switch_id + i))) {
                found = 1;
            }
        }
        if (found != 0) {
            this->door_flags &= ~DOOR_FLAG_UNLOCKED;
        } else {
            this->play_door_sound();
            this->door_flags |= DOOR_FLAG_UNLOCKED;
        }
        break;
    }
    case LOCK_SWITCH_LATCH: {
        s32 found;
        s32 i;
        if (this->door_flags & DOOR_FLAG_UNLOCKED) {
            break;
        }
        found = 0;
        for (i = 0; i < light_count; i++) {
            if (!is_current_floor_switch_set((u16)(this->switch_id + i))) {
                found = 1;
            }
        }
        if (found != 0) {
            this->door_flags &= ~DOOR_FLAG_UNLOCKED;
        } else {
            this->play_door_sound();
            this->door_flags |= DOOR_FLAG_UNLOCKED;
        }
        if (found == 0 && this->set_entry != NULL && this->access_object_saved_state(&saved_state, 1) == 1) {
            saved_state.flags = 1;
            this->send_object_state_update(&saved_state);
            this->access_object_saved_state(&saved_state, 0);
        }
        break;
    }
    default:
        this->door_flags &= ~DOOR_FLAG_UNLOCKED;
        break;
    }
}

void TODoorFourLightBase::apply_saved_state(QuestObjectEntry *state, s32) {
    if (state->flags == 1) {
        this->door_flags = (s32)(this->door_flags | DOOR_FLAG_UNLOCKED);
    }
}

s32 TODoorFourLightBase::init_door_switch_binding() {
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

void TODoorFourLightBase::clamp_light_index() {
    if ((s32)this->set_params[1] < 0) {
        this->set_params[1] = 0;
    }
    if ((s32)this->set_params[1] > 4) {
        this->set_params[1] = 4;
    }
    light_count = this->set_params[1];
}

void load_seabed_four_light_door_resources(void) {
    s32 area;
    area = get_current_floor_area();
    switch (area) {
    case AREA_SEABED_UPPER:
        door_labo_bml_resource = new BmlResource(5, &bm_o_door_seabed01_resource_descriptor, 0, 0, NULL);
        seabed_door_lit_textures = LoadPvmFileTls("fs_obj_doorx4_atui_green.GVM");
        seabed_door_unlit_textures = LoadPvmFileTls("fs_obj_doorx4_atui.GVM");
        return;
    case AREA_SEABED_LOWER:
        door_labo_bml_resource = new BmlResource(5, &bm_o_door_seabed01_resource_descriptor, 0, 0, NULL);
        seabed_door_lit_textures = LoadPvmFileTls("fs_obj_doorx4_atui_green_02.GVM");
        seabed_door_unlit_textures = LoadPvmFileTls("fs_obj_doorx4_atui_02.GVM");
        return;
    }
}

void free_seabed_four_light_door_resources() {
    if (seabed_door_unlit_textures != NULL) {
        release_texture_list(seabed_door_unlit_textures);
        safe_free(seabed_door_unlit_textures);
        seabed_door_unlit_textures = NULL;
    }
    if (seabed_door_lit_textures != NULL) {
        release_texture_list(seabed_door_lit_textures);
        safe_free(seabed_door_lit_textures);
        seabed_door_lit_textures = NULL;
    }
    if (door_labo_bml_resource != NULL) {
        delete door_labo_bml_resource;
        door_labo_bml_resource = NULL;
    }
}

const char *door_four_light_seabed_class_name = "TODoorFourLightSeabed";
const FourLightNodeTable door_four_light_seabed_index_table = { { 2, 4, 9, 11, 3, 5, 10, 12 } };

TODoorFourLightSeabed::TODoorFourLightSeabed(TObject *parent, ObjectSetData *set_data)
    : TODoorFourLightBase(parent, set_data) {
    s32 i;
    m_name = door_four_light_seabed_class_name;
    init_collision_body_parts(this, labo_door_collision_body_parts, 1);
    refresh_collision_body_centers();
    register_object_by_id();
    model = get_bml_model(door_labo_bml_resource, 0);
    motion = get_bml_motion(door_labo_bml_resource, 0);
    animation_end_frame = (f32)motion->nbFrame - 1.0f;
    animation_step = 0.5f;
    {
        FourLightNodeTable tbl = door_four_light_seabed_index_table;
        for (i = 0; i < ARRAY_COUNT(light_nodes); i++) {
            light_nodes[i] = find_object_node(model, tbl.node[i]);
        }
    }
    clamp_light_index();
}

TODoorFourLightSeabed::~TODoorFourLightSeabed() {
    unregister_object_by_id();
    free_collision_body_parts(this);
}

NJS_TEXLIST *TODoorFourLightSeabed::get_unlit_textures() {
    return seabed_door_unlit_textures;
}

NJS_TEXLIST *TODoorFourLightSeabed::get_lit_textures() {
    return seabed_door_lit_textures;
}

void load_seabed_u_four_light_door_resources(void) {
    s32 area;
    area = get_current_floor_area();
    switch (area) {
    case AREA_SEABED_UPPER:
        seabed_four_light_door_bml_resource = new BmlResource(5, &bm_o_door_seabed01_u_resource_descriptor, 0, 0, NULL);
        seabed_four_light_door_textures = LoadPvmFileTls("fs_obj_doorx4_u_green.GVM");
        door_four_light_seabed_u_texture_list = LoadPvmFileTls("fs_obj_doorx4_u.GVM");
        return;
    case AREA_SEABED_LOWER:
        seabed_four_light_door_bml_resource = new BmlResource(5, &bm_o_door_seabed01_u_resource_descriptor, 0, 0, NULL);
        seabed_four_light_door_textures = LoadPvmFileTls("fs_obj_doorx4_usui_green_02.GVM");
        door_four_light_seabed_u_texture_list = LoadPvmFileTls("fs_obj_doorx4_usui_02.GVM");
        return;
    }
}

void free_seabed_u_four_light_door_resources() {
    if (door_four_light_seabed_u_texture_list != NULL) {
        release_texture_list(door_four_light_seabed_u_texture_list);
        safe_free(door_four_light_seabed_u_texture_list);
        door_four_light_seabed_u_texture_list = NULL;
    }
    if (seabed_four_light_door_textures != NULL) {
        release_texture_list(seabed_four_light_door_textures);
        safe_free(seabed_four_light_door_textures);
        seabed_four_light_door_textures = NULL;
    }
    if (seabed_four_light_door_bml_resource != NULL) {
        delete seabed_four_light_door_bml_resource;
        seabed_four_light_door_bml_resource = NULL;
    }
}

const char *odoor_four_light_seabed_u_class_name = "TODoorFourLightSeabedU";
const FourLightNodeTable door_four_light_seabed_u_table = { { 2, 4, 7, 9, 3, 5, 8, 10 } };

TODoorFourLightSeabedU::TODoorFourLightSeabedU(TObject *parent, ObjectSetData *set_data)
    : TODoorFourLightBase(parent, set_data) {
    s32 i;
    m_name = odoor_four_light_seabed_u_class_name;
    init_collision_body_parts(this, labo_door_collision_body_parts, 1);
    refresh_collision_body_centers();
    register_object_by_id();
    model = get_bml_model(seabed_four_light_door_bml_resource, 0);
    motion = get_bml_motion(seabed_four_light_door_bml_resource, 0);
    animation_end_frame = (f32)motion->nbFrame - 1.0f;
    animation_step = 0.5f;
    {
        FourLightNodeTable tbl = door_four_light_seabed_u_table;
        for (i = 0; i < ARRAY_COUNT(light_nodes); i++) {
            light_nodes[i] = find_object_node(model, tbl.node[i]);
        }
    }
    clamp_light_index();
}

TODoorFourLightSeabedU::~TODoorFourLightSeabedU() {
    unregister_object_by_id();
    free_collision_body_parts(this);
}

NJS_TEXLIST *TODoorFourLightSeabedU::get_unlit_textures() {
    return door_four_light_seabed_u_texture_list;
}

NJS_TEXLIST *TODoorFourLightSeabedU::get_lit_textures() {
    return seabed_four_light_door_textures;
}

void load_labo_door_resources(void) {
    BmlResource *r = new BmlResource(5, &labo_door_resource_descriptor, 0, 0, NULL);
    labo_door_bml_resource = r;
    door_labo_green_texture_list = LoadPvmFileTls("obj_o_labodoor_l_grn.GVM");
    labo_door_red_textures = LoadPvmFileTls("obj_o_labodoor_l_red.GVM");
}

const char *odoor_labo_class_name = "TODoorLabo";
const FourLightNodeTable door_labo_link_table = { { 1, -1, -1, -1, 4, -1, -1, -1 } };

void free_labo_door_resources(void) {
    if (labo_door_red_textures != NULL) {
        release_texture_list(labo_door_red_textures);
        safe_free(labo_door_red_textures);
        labo_door_red_textures = NULL;
    }
    if (door_labo_green_texture_list != NULL) {
        release_texture_list(door_labo_green_texture_list);
        safe_free(door_labo_green_texture_list);
        door_labo_green_texture_list = NULL;
    }
    if (labo_door_bml_resource != NULL) {
        delete labo_door_bml_resource;
        labo_door_bml_resource = NULL;
    }
}

TODoorLabo::TODoorLabo(TObject *parent, ObjectSetData *set_data) : TODoorFourLightBase(parent, set_data) {
    FourLightNodeTable tbl;
    s32 i;

    m_name = odoor_labo_class_name;
    init_collision_body_parts(this, labo_door_collision_body_parts, 1);
    refresh_collision_body_centers();
    register_object_by_id();
    init_model_by_type();
    motion = get_bml_motion(labo_door_bml_resource, 0);
    animation_end_frame = (f32)motion->nbFrame - 1.0f;
    animation_step = 0.5f;
    tbl = door_labo_link_table;
    for (i = 0; i < ARRAY_COUNT(tbl.node); i++) {
        if (tbl.node[i] != -1) {
            light_nodes[i] = find_object_node(model, tbl.node[i]);
        }
    }
    light_count = 1;
    model_radius = 50.0f;
}

TODoorLabo::~TODoorLabo() {
    unregister_object_by_id();
    free_collision_body_parts(this);
}

NJS_TEXLIST *TODoorLabo::get_unlit_textures() {
    return labo_door_red_textures;
}

NJS_TEXLIST *TODoorLabo::get_lit_textures() {
    return door_labo_green_texture_list;
}

void TODoorLabo::init_model_by_type() {
    s32 tbl[2] = { 0, 1 };
    if (this->set_params[1] < 0) {
        this->set_params[1] = 0;
    }
    if (this->set_params[1] > 1) {
        this->set_params[1] = 1;
    }
    model = get_bml_model(labo_door_bml_resource, tbl[this->set_params[1]]);
}

void TODoorLabo::load_resources() {
    BmlResource *r = new BmlResource(5, &labo_door_resource_descriptor_2, 0, 0, NULL);
    door_labo_model_archive = r;
    door_labo_normal_green_texture_list = LoadPvmFileTls("o_labodoor_nrm_green.GVM");
    door_labo_normal_red_texture_list = LoadPvmFileTls("o_labodoor_nrm_red.GVM");
}

void TODoorLabo::free_resources() {
    if (door_labo_normal_red_texture_list != NULL) {
        release_texture_list(door_labo_normal_red_texture_list);
        safe_free(door_labo_normal_red_texture_list);
        door_labo_normal_red_texture_list = NULL;
    }
    if (door_labo_normal_green_texture_list != NULL) {
        release_texture_list(door_labo_normal_green_texture_list);
        safe_free(door_labo_normal_green_texture_list);
        door_labo_normal_green_texture_list = NULL;
    }
    if (door_labo_model_archive != NULL) {
        delete door_labo_model_archive;
        door_labo_model_archive = NULL;
    }
}

const char *door_labo_normal_class_name = "TODoorLaboNormal";

TODoorLaboNormal::TODoorLaboNormal(TObject *parent, ObjectSetData *set_data) : TODoorFourLightBase(parent, set_data) {
    s32 i;
    m_name = door_labo_normal_class_name;
    init_collision_body_parts(this, labo_door_collision_body_parts, 1);
    refresh_collision_body_centers();
    register_object_by_id();
    load_model();
    motion = get_bml_motion(door_labo_model_archive, 0);
    animation_end_frame = (f32)motion->nbFrame - 1.0f;
    animation_step = 0.5f;
    {
        FourLightNodeTable t = { { 1, -1, -1, -1, 4, -1, -1, -1 } };
        for (i = 0; i < ARRAY_COUNT(t.node); i++) {
            if (t.node[i] != -1) {
                light_nodes[i] = NULL;
            }
        }
    }
    light_count = 1;
    model_radius = 50.0f;
}

TODoorLaboNormal::~TODoorLaboNormal() {
    unregister_object_by_id();
    free_collision_body_parts(this);
}

NJS_TEXLIST *TODoorLaboNormal::get_unlit_textures() {
    return door_labo_normal_red_texture_list;
}

NJS_TEXLIST *TODoorLaboNormal::get_lit_textures() {
    return door_labo_normal_green_texture_list;
}

void TODoorLaboNormal::load_model() {
    model = get_bml_model(door_labo_model_archive, 0);
}
