// The seabed tanks: the set object TObjSeabedSuiso_CH, the breakable tank
// TObjSeabedSuisoBrakable and its debris chip TObjSuisoChip, with the tank
// resources they share (the archive and texture loader, the scrolled-texture
// and model-node tables).
#include "types.h"
#include "pso/system/memory.h"
#include "pso/system/BmlAccessors.h"
#include "pso/object/seabed/TObjSuisoChip.h"
#include "pso/object/seabed/TObjSeabedSuisoBrakable.h"
#include "pso/object/seabed/TObjSeabedSuiso_CH.h"
#include "pso/system/task/TMainTask.h"
#include "pso/effect/particle/TParticleCtrl.h"
#include "pso/system/NinjaTypes.h"
#include "pso/map/FloorArea.h"
#include "pso/render/psoLoadTexture.h"
#include "pso/object/switch/TSwitch.h"
#include "pso/ui/frontend/TAdSinglePlyChrSelectGC_CardSequence.h"
#include "pso/object/door/TObjDoorJung.h"
#include <ginja/TextureState.h>
#include "pso/object/base/TObjAction.h"
#include "pso/object/base/ActorCollision.h"
#include "pso/system/BmlResource.h"
#include "pso/system/BmlResourceDescriptor.h"
#include <ginja/GinjaMaterial.h>
#include "pso/render/GinjaTexture.h"
#include "pso/render/GinjaUvScroll.h"
#include <ginja/MatrixStack.h>
#include <ginja/ModelDrawContext.h>
#include "pso/system/vector.h"
#include "pso/render/NinjaUtil.h"
#include "pso/ui/frontend/TAdSinglePlyChrSelectGC.h"
#include <ginja/DebugFont.h>
#include <ginja/MatrixReflect.h>
#include "pso/player/LocalClientId.h"
#include "ArrayCount.h"

// The tank archives of the lower (bm_obj_seabed_suiso) and the upper
// (bm_obj_seabed_suiso_2) seabed: the same 50 models and 2 motions.
const char *bm_obj_seabed_suiso_model_names[51] = {
    "contena01_obj2.gj",
    "kowaremoni_1.gj",
    "kowaremoni_10.gj",
    "kowaremoni_2.gj",
    "kowaremoni_3.gj",
    "kowaremoni_4.gj",
    "kowaremoni_5.gj",
    "kowaremoni_6.gj",
    "kowaremoni_7.gj",
    "kowaremoni_8.gj",
    "kowaremoni_9.gj",
    "kowaremoni_obj.gj",
    "moni02.gj",
    "obj_o_orga.gj",
    "suisou_c2koware_1.gj",
    "suisou_c2koware_10.gj",
    "suisou_c2koware_11.gj",
    "suisou_c2koware_12.gj",
    "suisou_c2koware_13.gj",
    "suisou_c2koware_14.gj",
    "suisou_c2koware_15.gj",
    "suisou_c2koware_16.gj",
    "suisou_c2koware_17.gj",
    "suisou_c2koware_2.gj",
    "suisou_c2koware_3.gj",
    "suisou_c2koware_4.gj",
    "suisou_c2koware_5.gj",
    "suisou_c2koware_6.gj",
    "suisou_c2koware_7.gj",
    "suisou_c2koware_8.gj",
    "suisou_c2koware_9.gj",
    "suisou_c2koware_obj1.gj",
    "suisou_h_obj1.gj",
    "suisou_l2_obj1.gj",
    "suisou_l2koware_1.gj",
    "suisou_l2koware_10.gj",
    "suisou_l2koware_11.gj",
    "suisou_l2koware_12.gj",
    "suisou_l2koware_13.gj",
    "suisou_l2koware_14.gj",
    "suisou_l2koware_15.gj",
    "suisou_l2koware_16.gj",
    "suisou_l2koware_2.gj",
    "suisou_l2koware_3.gj",
    "suisou_l2koware_4.gj",
    "suisou_l2koware_5.gj",
    "suisou_l2koware_6.gj",
    "suisou_l2koware_7.gj",
    "suisou_l2koware_8.gj",
    "suisou_l2koware_9.gj",
    NULL,
};
const char *bm_obj_seabed_suiso_motion_names[3] = { "moni02.njm", "suisou_h_obj1.njm", NULL };
BmlResourceDescriptor bm_obj_seabed_suiso_resource_descriptor = {
    "bm_obj_seabed_suiso.bml", bm_obj_seabed_suiso_model_names, bm_obj_seabed_suiso_motion_names, 50, 2,
};
const char *bm_obj_seabed_suiso_2_model_names[51] = {
    "contena01_obj2.gj",
    "kowaremoni_1.gj",
    "kowaremoni_10.gj",
    "kowaremoni_2.gj",
    "kowaremoni_3.gj",
    "kowaremoni_4.gj",
    "kowaremoni_5.gj",
    "kowaremoni_6.gj",
    "kowaremoni_7.gj",
    "kowaremoni_8.gj",
    "kowaremoni_9.gj",
    "kowaremoni_obj.gj",
    "moni02.gj",
    "obj_o_orga.gj",
    "suisou_c2koware_1.gj",
    "suisou_c2koware_10.gj",
    "suisou_c2koware_11.gj",
    "suisou_c2koware_12.gj",
    "suisou_c2koware_13.gj",
    "suisou_c2koware_14.gj",
    "suisou_c2koware_15.gj",
    "suisou_c2koware_16.gj",
    "suisou_c2koware_17.gj",
    "suisou_c2koware_2.gj",
    "suisou_c2koware_3.gj",
    "suisou_c2koware_4.gj",
    "suisou_c2koware_5.gj",
    "suisou_c2koware_6.gj",
    "suisou_c2koware_7.gj",
    "suisou_c2koware_8.gj",
    "suisou_c2koware_9.gj",
    "suisou_c2koware_obj1.gj",
    "suisou_h_obj1.gj",
    "suisou_l2_obj1.gj",
    "suisou_l2koware_1.gj",
    "suisou_l2koware_10.gj",
    "suisou_l2koware_11.gj",
    "suisou_l2koware_12.gj",
    "suisou_l2koware_13.gj",
    "suisou_l2koware_14.gj",
    "suisou_l2koware_15.gj",
    "suisou_l2koware_16.gj",
    "suisou_l2koware_2.gj",
    "suisou_l2koware_3.gj",
    "suisou_l2koware_4.gj",
    "suisou_l2koware_5.gj",
    "suisou_l2koware_6.gj",
    "suisou_l2koware_7.gj",
    "suisou_l2koware_8.gj",
    "suisou_l2koware_9.gj",
    NULL,
};
const char *bm_obj_seabed_suiso_2_motion_names[3] = { "moni02.njm", "suisou_h_obj1.njm", NULL };
BmlResourceDescriptor bm_obj_seabed_suiso_2_resource_descriptor = {
    "bm_obj_seabed_suiso_2.bml", bm_obj_seabed_suiso_2_model_names, bm_obj_seabed_suiso_2_motion_names, 50, 2,
};

const SeabedSuisoTextureNames seabed_suiso_2_texture_names = {
    { "nk_h128_gazo0", "nk_h128_gazo02", "nk_h032_kasan05", "nk_o032_orga01", "nk_h064_gragh04" },
};
const SeabedSuisoTextureNames seabed_suiso_texture_names = {
    { "nk_h128_gazo0", "nk_h128_gazo02", "nk_h008_kasan03", "nk_o032_orga01", "nk_h064_gragh04" },
};

const char *TObjSeabedSuiso_CH::class_name = "TObjSeabedSuiso_CH";
const char *TObjSeabedSuisoBrakable::class_name = "TObjSeabedSuisoBrakable";
const char *TObjSuisoChip::class_name = "TObjSuisoChip";

SeabedSuisoKind seabed_suiso_kind_params[4] = {
    { 32, 1, 0.1f, 514, 300.0f, 60.0f },
    { 0, -1, 0.0f, -1, 300.0f, 60.0f },
    { 12, 0, 0.05f, -1, 300.0f, 60.0f },
    { 13, -1, 0.1f, -1, 300.0f, 60.0f },
};

// clang-format off
CollisionBody seabed_suiso_chip_collision_bodies[4] = {
    { { 0.0f, 0.0f, 0.0f }, 10.0f, 10.0f, COLLISION_SHAPE_BOX, COLLISION_BODY_ENABLED | COLLISION_BODY_LOW | COLLISION_BODY_OBJECT, { 0.0f, 0.0f, 0.0f }, 0.0f },
    { { 0.0f, 0.0f, 0.0f }, 20.0f, 10.0f, COLLISION_SHAPE_BOX, COLLISION_BODY_ENABLED | COLLISION_BODY_LOW | COLLISION_BODY_OBJECT, { 0.0f, 0.0f, 0.0f }, 0.0f },
    { { 0.0f, 0.0f, 0.0f }, 1.0f, 20.0f, COLLISION_SHAPE_BOX, COLLISION_BODY_ENABLED | COLLISION_BODY_LOW | COLLISION_BODY_OBJECT, { 0.0f, 0.0f, 0.0f }, 0.0f },
    { { 0.0f, 0.0f, 0.0f }, 18.0f, 18.0f, COLLISION_SHAPE_BOX, COLLISION_BODY_ENABLED | COLLISION_BODY_LOW | COLLISION_BODY_OBJECT, { 0.0f, 0.0f, 0.0f }, 0.0f },
};
// clang-format on

SeabedSuisoBreakSet seabed_suiso_break_sets[3] = {
    {
        { 33, { 0.0f, 0.0f, 0.0f } },
        {
            { 34, { 0.0f, 37.0f, 0.0f } },
            { 42, { 0.0f, 37.0f, 0.0f } },
            { 43, { 0.0f, 32.0f, 0.0f } },
            { 44, { 0.0f, 32.0f, 0.0f } },
            { 45, { 14.0f, 20.0f, 0.0f } },
            { 46, { -14.0f, 20.0f, 0.0f } },
            { 47, { 0.0f, 20.0f, -5.0f } },
            { 48, { 0.0f, 20.0f, 5.0f } },
            { 49, { 0.0f, 7.0f, 0.0f } },
            { 35, { 0.0f, 5.0f, 0.0f } },
            { 36, { 0.0f, 26.0f, 0.0f } },
            { 37, { 0.0f, 3.0f, 0.0f } },
            { 38, { 18.0f, 18.0f, 8.0f } },
            { 39, { 18.0f, 18.0f, -8.0f } },
            { 40, { -18.0f, 18.0f, -8.0f } },
            { 41, { -18.0f, 18.0f, 8.0f } },
            { -1, { 0.0f, 0.0f, 0.0f } },
        },
    },
    {
        { 31, { 0.0f, 0.0f, 0.0f } },
        {
            { 14, { -3.0f, 53.0f, 0.0f } },
            { 23, { 2.0f, 53.0f, 3.0f } },
            { 24, { 3.0f, 34.0f, 0.0f } },
            { 25, { -3.0f, 34.0f, 0.0f } },
            { 26, { 4.0f, 34.0f, 4.0f } },
            { 27, { 4.0f, 20.0f, -4.0f } },
            { 28, { -4.0f, 20.0f, -4.0f } },
            { 29, { -4.0f, 20.0f, 4.0f } },
            { 30, { 0.0f, 26.0f, 0.0f } },
            { 15, { 0.0f, 27.0f, 0.0f } },
            { 16, { 5.0f, 13.0f, 0.0f } },
            { 17, { -5.0f, 13.0f, 0.0f } },
            { 18, { 6.0f, 6.0f, 6.0f } },
            { 19, { 6.0f, 6.0f, -6.0f } },
            { 20, { -6.0f, 6.0f, -6.0f } },
            { 21, { -6.0f, 6.0f, 6.0f } },
            { 22, { 0.0f, 7.0f, 0.0f } },
        },
    },
    {
        { 11, { 0.0f, 0.0f, 0.0f } },
        {
            { 1, { -10.0f, 0.0f, 0.0f } },
            { 3, { 10.0f, 10.0f, 0.0f } },
            { 4, { 0.0f, 8.0f, 0.0f } },
            { 5, { 0.0f, 5.0f, 3.0f } },
            { 6, { -5.0f, 15.0f, 1.0f } },
            { 7, { 5.0f, 15.0f, 1.0f } },
            { 8, { -5.0f, 8.0f, 1.0f } },
            { 9, { 5.0f, 8.0f, 1.0f } },
            { 10, { 0.0f, 1.0f, -2.0f } },
            { 2, { 0.0f, 1.0f, 2.0f } },
            { -1, { 0.0f, 0.0f, 0.0f } },
            { -1, { 0.0f, 0.0f, 0.0f } },
            { -1, { 0.0f, 0.0f, 0.0f } },
            { -1, { 0.0f, 0.0f, 0.0f } },
            { -1, { 0.0f, 0.0f, 0.0f } },
            { -1, { 0.0f, 0.0f, 0.0f } },
            { -1, { 0.0f, 0.0f, 0.0f } },
        },
    },
};

CollisionBody seabed_suiso_brakable_collision_bodies[3] = {
    { { 0.0f, 0.0f, 0.0f }, 10.0f, 20.0f, 1, 0x10003, { 0.0f, 0.0f, 0.0f }, 0.0f },
    { { 0.0f, 0.0f, 0.0f }, 10.0f, 10.0f, 1, 0x10003, { 0.0f, 0.0f, 0.0f }, 0.0f },
    { { 0.0f, 0.0f, 0.0f }, 5.0f, 12.0f, 1, 0x10003, { 0.0f, 0.0f, 0.0f }, 0.0f },
};

BmlResource *TObjSeabedSuisoBrakable::bml_resource;
NJS_TEXLIST *TObjSeabedSuisoBrakable::texture_list;
s32 TObjSeabedSuiso_CH::last_uv_scroll_tick;
s32 TObjSeabedSuisoBrakable::last_uv_scroll_tick;

s32 TObjSeabedSuisoBrakable::texture_entries[5];
NJS_OBJECT *TObjSeabedSuisoBrakable::model12_nodes[3];
NJS_OBJECT *TObjSeabedSuisoBrakable::model13_nodes[3];

void TObjSeabedSuisoBrakable::run_demo_task() {}

NJS_OBJECT *TObjSeabedSuisoBrakable::get_model13_node(int index) {
    return model13_nodes[index];
}

NJS_OBJECT *TObjSeabedSuisoBrakable::get_model12_node(int index) {
    return model12_nodes[index];
}

s32 TObjSeabedSuisoBrakable::get_texture_entry(int index) {
    return texture_entries[index];
}

void TObjSeabedSuisoBrakable::load_resources() {
    s32 i;
    s32 j;
    NJS_OBJECT *model;

    switch (get_current_floor_area()) {
    case AREA_SEABED_LOWER: {
        bml_resource = new BmlResource(1, &bm_obj_seabed_suiso_2_resource_descriptor, 0, 0, NULL);
        if ((texture_list = LoadPvmFileTls("obj_seabed_suiso_2.GVM")) != NULL) {
            SeabedSuisoTextureNames names = seabed_suiso_2_texture_names;
            for (i = 0; i < ARRAY_COUNT(texture_entries); i++) {
                texture_entries[i] = find_texture_entry_by_name(texture_list, names.name[i]);
            }
        }
        break;
    }
    case AREA_SEABED_UPPER:
    default: {
        bml_resource = new BmlResource(1, &bm_obj_seabed_suiso_resource_descriptor, 0, 0, NULL);
        if ((texture_list = LoadPvmFileTls("obj_seabed_suiso.GVM")) != NULL) {
            SeabedSuisoTextureNames names = seabed_suiso_texture_names;
            for (j = 0; j < ARRAY_COUNT(texture_entries); j++) {
                texture_entries[j] = find_texture_entry_by_name(texture_list, names.name[j]);
            }
        }
        break;
    }
    }
    if ((model = get_bml_model(bml_resource, 12)) != NULL) {
        model12_nodes[0] = find_object_node(model, 1);
        model12_nodes[1] = find_object_node(model, 2);
        model12_nodes[2] = find_object_node(model, 4);
    }
    if ((model = get_bml_model(bml_resource, 13)) != NULL) {
        model13_nodes[0] = find_object_node(model, 1);
        model13_nodes[1] = find_object_node(model, 2);
        model13_nodes[2] = find_object_node(model, 3);
        for (i = 0; i < ARRAY_COUNT(model13_nodes); i++) {
            if (model13_nodes[i] != NULL) {
                model13_nodes[i]->evalflags |= 0x100000;
            }
        }
    }
}

void TObjSeabedSuisoBrakable::free_static_resources() {
    if (texture_list != NULL) {
        release_texture_list(texture_list);
        safe_free(texture_list);
        texture_list = NULL;
    }
    if (bml_resource != NULL) {
        delete bml_resource;
        bml_resource = NULL;
    }
}

NJS_OBJECT *TObjSeabedSuisoBrakable::get_model(int index) {
    if (bml_resource != NULL) {
        return get_bml_model(bml_resource, index);
    }
    return NULL;
}

NJS_TEXLIST *TObjSeabedSuisoBrakable::get_texlist(int index) {
    return texture_list;
}

NJS_MOTION *TObjSeabedSuisoBrakable::get_bml_motion_by_index(s32 index) {
    if (bml_resource != NULL) {
        return get_bml_motion(bml_resource, index);
    }
    return NULL;
}

TObjSeabedSuiso_CH::TObjSeabedSuiso_CH(TObject *parent, ObjectSetData *set_data) : TOBase(parent) {
    m_name = class_name;
    apply_object_set_data(set_data);
    init_kind_params();
    kind = (s32)fabs_float((f32)set_params[0]);
    if (kind > ARRAY_COUNT(seabed_suiso_chip_collision_bodies) - 1) {
        kind = ARRAY_COUNT(seabed_suiso_chip_collision_bodies) - 1;
    }
    init_collision_body_parts(&seabed_suiso_chip_collision_bodies[kind], 1);
    register_object_by_id();
    if (seabed_suiso_kind_params[kind].particle >= 0) {
        emitter = create_particle_emitter(&position, seabed_suiso_kind_params[kind].particle);
    } else {
        emitter = NULL;
    }
}

void TObjSeabedSuiso_CH::init_kind_params() {
    u32 params;

    kind = (s32)fabs_float((f32)set_params[0]);
    if (kind > ARRAY_COUNT(seabed_suiso_kind_params) - 1) {
        kind = ARRAY_COUNT(seabed_suiso_kind_params) - 1;
    }
    kind_model = TObjSeabedSuisoBrakable::get_model(seabed_suiso_kind_params[kind].model);
    if (seabed_suiso_kind_params[kind].motion != -1) {
        motion = TObjSeabedSuisoBrakable::get_bml_motion_by_index(seabed_suiso_kind_params[kind].motion);
        animation_step = seabed_suiso_kind_params[kind].motion_speed;
    } else {
        motion = NULL;
        animation_step = 0.0f;
    }
    if (motion != NULL) {
        animation_end_frame = (f32)motion->nbFrame - 1.0f;
    }
    view_range = seabed_suiso_kind_params[kind].view_range;
    model_radius = seabed_suiso_kind_params[kind].model_radius;
    if (kind == KIND_ORGA) {
        params = set_params[1];
        switch_count = params >> 16;
        switch_count = (s32)switch_count < 0 ? 0 : (0xFF < (s32)switch_count ? 0xFF : (s32)switch_count);
        first_switch = params & 0xFFFF;
        first_switch =
            first_switch < 0 ? 0 : (256 - (s32)switch_count < first_switch ? 256 - (s32)switch_count : first_switch);
    } else {
        switch_count = 0;
        first_switch = 0;
    }
}

TObjSeabedSuiso_CH::~TObjSeabedSuiso_CH() {
    if (emitter != NULL) {
        emitter->queue_destruction();
        emitter = NULL;
    }
    unregister_object_by_id();
    free_collision_body_parts();
}

void TObjSeabedSuiso_CH::render() {
    if (update_object_view_visibility(view_range, model_radius) != 0) {
        end_effect_render();
        update_state();
        set_texture_list(TObjSeabedSuisoBrakable::get_texlist(0));
        push_matrix();
        post_translate_matrix(&position.x);
        rotate_matrix_y(NULL, rotation.y);
        if (motion != NULL) {
            draw_ginja_model_with_motion(kind_model, motion, animation_frame);
        } else {
            draw_ginja_box_tree(kind_model);
        }
        pop_matrix();
        set_model_node_callback(0);
    }
}

void TObjSeabedSuiso_CH::update_state() {
    switch (kind) {
    case KIND_MONITOR:
        scroll_kind2_uvs();
        return;
    case KIND_ORGA:
        update_switch_lock();
    case KIND_TANK_H:
        return;
    }
}

void TObjSeabedSuiso_CH::scroll_kind2_uvs() {
    s32 entry;
    NJS_OBJECT *node = find_object_node(kind_model, 4);

    if (last_uv_scroll_tick != actor_frame_tick) {
        if (node != NULL && node->model != NULL) {
            entry = TObjSeabedSuisoBrakable::get_texture_entry(0);
            if (entry != -1) {
                scroll_ginja_mesh_uvs(node->ginja_model, 1, 0, entry, 1);
            }
        }
        last_uv_scroll_tick = actor_frame_tick;
    }
    set_model_node_callback(TObjSeabedSuisoBrakable::notify_break);
}

void TObjSeabedSuiso_CH::update_switch_lock() {
    NJS_OBJECT *node;
    s32 entry;
    s32 all_set = 1;
    s32 i;

    if ((s32)switch_count > 0) {
        for (i = 0; i < (s32)switch_count; i++) {
            if (!is_current_floor_switch_set((u16)(first_switch + i))) {
                all_set = 0;
            }
        }
    }
    if (all_set != 0) {
        if ((node = TObjSeabedSuisoBrakable::get_model13_node(1)) != NULL) {
            node->evalflags &= ~NJD_EVAL_HIDE;
        }
        if ((node = TObjSeabedSuisoBrakable::get_model13_node(2)) != NULL) {
            node->evalflags &= ~NJD_EVAL_HIDE;
        }
    } else {
        if ((node = TObjSeabedSuisoBrakable::get_model13_node(1)) != NULL) {
            node->evalflags |= NJD_EVAL_HIDE;
        }
        if ((node = TObjSeabedSuisoBrakable::get_model13_node(2)) != NULL) {
            node->evalflags |= NJD_EVAL_HIDE;
        }
    }
    if (last_uv_scroll_tick != actor_frame_tick) {
        entry = TObjSeabedSuisoBrakable::get_texture_entry(4);
        node = TObjSeabedSuisoBrakable::get_model13_node(2);
        if (node != NULL && entry != -1) {
            scroll_ginja_mesh_uvs(node->ginja_model, 0, 1, entry, 1);
        }
        entry = TObjSeabedSuisoBrakable::get_texture_entry(3);
        node = TObjSeabedSuisoBrakable::get_model13_node(0);
        if (node != NULL && entry != -1) {
            scroll_ginja_mesh_uvs(node->ginja_model, 0, 3, entry, 1);
        }
        last_uv_scroll_tick = actor_frame_tick;
    }
}

void TObjSeabedSuiso_CH::run_task() {
    if (motion != NULL) {
        update_anim_phase();
    }
}

TObjBase *TObjSeabedSuiso_CH::create(ObjectSetData *set_data) {
    return new TObjSeabedSuiso_CH(tl_05, set_data);
}

void TObjSeabedSuisoBrakable::notify_break(NJS_OBJECT *node) {
    if (get_model12_node(0) == node || get_model12_node(1) == node || get_model12_node(2) == node) {
        begin_effect_render();
        return;
    }
    end_effect_render();
}

TObjSeabedSuisoBrakable::TObjSeabedSuisoBrakable(ObjectSetData *set_data) {
    m_name = class_name;
    apply_object_set_data(set_data);
    kind = (s32)fabs_float((f32)set_params[1]);
    if (kind > ARRAY_COUNT(seabed_suiso_brakable_collision_bodies) - 1) {
        kind = ARRAY_COUNT(seabed_suiso_brakable_collision_bodies) - 1;
    }
    init_model();
    switch_id = set_params[0];
    if (switch_id < 0 || switch_id >= 256) {
        switch_id = -1;
    }
    init_collision_body_parts(&seabed_suiso_brakable_collision_bodies[kind], 1);
    register_object_by_id();
}

TObjSeabedSuisoBrakable::~TObjSeabedSuisoBrakable() {
    unregister_object_by_id();
    free_collision_body_parts();
}

TObjBase *TObjSeabedSuisoBrakable::create_instance(ObjectSetData *set_data) {
    return new TObjSeabedSuisoBrakable(set_data);
}

void TObjSeabedSuisoBrakable::spawn_break_effect() {}

void TObjSeabedSuisoBrakable::throw_debris() {
    TObjChipParams params;
    SeabedSuisoPiece *piece;
    s32 i;

    params.bounce = 0.35f;
    params.drag = 0.07f;
    params.gravity = 0.54f;
    VecCopy(&params.pos, &position);
    params.velocity_range.x = 2.5f;
    params.velocity_range.y = 4.0f;
    params.velocity_range.z = 2.5f;
    params.spin_range[0] = 0x200;
    params.spin_range[1] = 0x150;
    params.spin_range[2] = 0x200;
    params.count = 1;
    params.life = 60;
    params.floor_y = position.y;
    params.scale = 1.0f;
    params.model = 0;
    params.textures = get_texlist(0);
    params.flags = 0x11;
    piece = seabed_suiso_break_sets[kind].chips;
    for (i = 0; i < 17; i++, piece++) {
        if (piece->model >= 0) {
            params.model = get_model(piece->model);
            params.pos.x = piece->pos.x;
            params.pos.y = piece->pos.y;
            params.pos.z = piece->pos.z;
            new TObjSuisoChip(this, &params);
        }
    }
}

void TObjSeabedSuisoBrakable::init_model() {
    model = get_model(seabed_suiso_break_sets[kind].whole.model);
    texlist = get_texlist(0);
    view_radius = 40.0f;
}

void TObjSeabedSuisoBrakable::render() {
    pre_draw();
    TORockCave::render();
}

void TObjSeabedSuisoBrakable::pre_draw() {
    NJS_OBJECT *node;
    s32 entry;

    if (kind == KIND_MONITOR) {
        node = find_object_node(model, 2);
        if (last_uv_scroll_tick != actor_frame_tick) {
            if (node != NULL && node->model != NULL) {
                entry = get_texture_entry(1);
                if (entry != -1) {
                    scroll_ginja_mesh_uvs(node->ginja_model, 0, 1, entry, 1);
                }
            }
            last_uv_scroll_tick = actor_frame_tick;
        }
    }
    if (kind == KIND_TANK_L2) {
        node = find_object_node(model, 8);
        if (last_uv_scroll_tick != actor_frame_tick) {
            if (node != NULL && node->model != NULL) {
                entry = get_texture_entry(2);
                if (entry != -1) {
                    scroll_ginja_mesh_uvs(node->ginja_model, 0, 1, entry, 1);
                }
            }
            last_uv_scroll_tick = actor_frame_tick;
        }
    }
}

TObjSuisoChip::TObjSuisoChip(TObjBase *owner, TObjChipParams *params) : TObjChip(tl_05, params) {
    m_name = class_name;
    if (owner != NULL) {
        VecCopy(&origin, &owner->position);
        rotation_y = owner->rotation.y;
    } else {
        origin.y = 0.0f;
        origin.x = origin.y = 0.0f;
        rotation_y = 0;
    }
    hide_chips = 0;
    pad_248 = 20;
}

TObjSuisoChip::TObjSuisoChip(TObjBase *owner, TObjChipSpawnParams *params) : TObjChip(tl_05, params) {
    m_name = class_name;
    if (owner != NULL) {
        VecCopy(&origin, &owner->position);
        rotation_y = owner->rotation.y;
    } else {
        origin.y = 0.0f;
        origin.x = origin.y = 0.0f;
        rotation_y = 0;
    }
    hide_chips = 0;
    pad_248 = 20;
}

TObjSuisoChip::~TObjSuisoChip() {}

void TObjSuisoChip::draw_ginja_chips() {
    TObjChipPiece *piece;
    s32 i;

    if (hide_chips != 1) {
        piece = pieces;
        push_matrix();
        post_translate_matrix(&origin.x);
        rotate_matrix_y(NULL, rotation_y);
        for (i = 0; i < params.count; i++, piece++) {
            push_matrix();
            post_translate_matrix(&piece->pos.x);
            rotate_matrix_yxz(NULL, piece->rotation[0], piece->rotation[1], piece->rotation[2]);
            draw_ginja_object(params.model);
            pop_matrix();
        }
        pop_matrix();
    }
}

s32 TObjSuisoChip::is_in_view(Vec *center, f32 max_depth, f32 radius) {
    return TObjChip::is_in_view(&origin, max_depth, radius);
}

s32 TObjSuisoChip::is_finished() {
    return TObjChip::is_finished();
}
