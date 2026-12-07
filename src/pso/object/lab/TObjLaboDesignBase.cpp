#include "pso/system/BmlAccessors.h"
#define TOBJECT_OUT_OF_LINE_HELPERS
#include "types.h"
#include "pso/system/task/TMainTask.h"
#include "pso/object/base/TObjMotion.h"
#include "pso/object/base/ActorCollision.h"
#include "pso/effect/particle/TParticleCtrl.h"
#include "pso/player/TObjPlayer.h"
#include <ginja/MatrixStack.h>
#include <ginja/GinjaMaterial.h>
#include "pso/system/BmlResourceDescriptor.h"
#include "pso/system/BmlResource.h"
#include <ginja/TextureState.h>
#include <ginja/MatrixStack.h>
#include "pso/system/NinjaTypes.h"
#include "pso/system/task/TObject.h"
#include "pso/object/lab/TObjLaboDesignBase.h"
#include "pso/object/base/ObjectSetData.h"
#include "pso/map/TObjMapCsn.h"
#include <ginja/MatrixReflect.h>
#include "pso/camera/TCameraCtrl.h"
#include "pso/render/NinjaUtil.h"
#include "ArrayCount.h"

#pragma inline_depth(1)
#pragma auto_inline off
#pragma dont_inline off

const char *bm_obj_comp_army_motion_filenames[1] = { 0 };
const char *bm_obj_comp_norm_motion_filenames[1] = { 0 };
const char *bm_obj_desk_motion_filenames[1] = { 0 };
const char *bm_obj_partition_army_motion_filenames[1] = { 0 };
const char *bm_obj_partition_norm_motion_filenames[1] = { 0 };
const char *bm_obj_table_labo_motion_filenames[1] = { 0 };
extern const char *bm_obj_comp_army_model_filenames[2];
extern BmlResourceDescriptor bm_obj_comp_army_resource_descriptor;
extern const char *bm_obj_comp_norm_model_filenames[2];
extern BmlResourceDescriptor bm_obj_comp_norm_resource_descriptor;
extern const char *bm_obj_desk_model_filenames[2];
extern BmlResourceDescriptor bm_obj_desk_resource_descriptor;
extern const char *bm_obj_partition_army_model_filenames[2];
extern BmlResourceDescriptor bm_obj_partition_army_resource_descriptor;
extern const char *bm_obj_partition_norm_model_filenames[2];
extern BmlResourceDescriptor bm_obj_partition_norm_resource_descriptor;
extern const char *bm_obj_table_labo_model_filenames[2];
extern BmlResourceDescriptor bm_obj_table_labo_resource_descriptor;
__declspec(section ".data") const char *bm_obj_comp_army_model_filenames[2] = {
    "labocity_computer_army.gj",
    NULL,
};
BmlResourceDescriptor bm_obj_comp_army_resource_descriptor = {
    "bm_obj_comp_army.bml", bm_obj_comp_army_model_filenames, bm_obj_comp_army_motion_filenames, 1, 0,
};
__declspec(section ".data") const char *bm_obj_comp_norm_model_filenames[2] = {
    "labocity_computer_norm.gj",
    NULL,
};
BmlResourceDescriptor bm_obj_comp_norm_resource_descriptor = {
    "bm_obj_comp_norm.bml", bm_obj_comp_norm_model_filenames, bm_obj_comp_norm_motion_filenames, 1, 0,
};
__declspec(section ".data") const char *bm_obj_desk_model_filenames[2] = {
    "labocity_desk.gj",
    NULL,
};
BmlResourceDescriptor bm_obj_desk_resource_descriptor = {
    "bm_obj_desk.bml", bm_obj_desk_model_filenames, bm_obj_desk_motion_filenames, 1, 0,
};
__declspec(section ".data") const char *bm_obj_partition_army_model_filenames[2] = {
    "labocity_partition_army.gj",
    NULL,
};
BmlResourceDescriptor bm_obj_partition_army_resource_descriptor = {
    "bm_obj_partition_army.bml", bm_obj_partition_army_model_filenames, bm_obj_partition_army_motion_filenames, 1, 0,
};
__declspec(section ".data") const char *bm_obj_partition_norm_model_filenames[2] = {
    "labocity_partition_norm.gj",
    NULL,
};
BmlResourceDescriptor bm_obj_partition_norm_resource_descriptor = {
    "bm_obj_partition_norm.bml", bm_obj_partition_norm_model_filenames, bm_obj_partition_norm_motion_filenames, 1, 0,
};
__declspec(section ".data") const char *bm_obj_table_labo_model_filenames[2] = {
    "labocity_table.gj",
    NULL,
};
BmlResourceDescriptor bm_obj_table_labo_resource_descriptor = {
    "bm_obj_table_labo.bml", bm_obj_table_labo_model_filenames, bm_obj_table_labo_motion_filenames, 1, 0,
};

LaboDesignObjectEntry labo_design_object_descriptors[LABO_DESIGN_COUNT + 1] = {
    { LABO_DESIGN_COMPUTER_ARMY, &bm_obj_comp_army_resource_descriptor },
    { LABO_DESIGN_COMPUTER_NORM, &bm_obj_comp_norm_resource_descriptor },
    { LABO_DESIGN_DESK, &bm_obj_desk_resource_descriptor },
    { LABO_DESIGN_PARTITION_ARMY, &bm_obj_partition_army_resource_descriptor },
    { LABO_DESIGN_PARTITION_NORM, &bm_obj_partition_norm_resource_descriptor },
    { LABO_DESIGN_TABLE, &bm_obj_table_labo_resource_descriptor },
    { -1, NULL },
};
// clang-format off
CollisionBody labo_design_entry_table[LABO_DESIGN_COUNT] = {
    { { 0.0f, 20.0f, 0.0f }, 5.0f, 10.0f, COLLISION_SHAPE_BOX, COLLISION_BODY_ENABLED | COLLISION_BODY_LOW | COLLISION_BODY_OBJECT, { 0.0f, 0.0f, 0.0f }, 0.0f },
    { { 0.0f, 20.0f, 0.0f }, 5.0f, 10.0f, COLLISION_SHAPE_BOX, COLLISION_BODY_ENABLED | COLLISION_BODY_LOW | COLLISION_BODY_OBJECT, { 0.0f, 0.0f, 0.0f }, 0.0f },
    { { 0.0f, 20.0f, 0.0f }, 5.0f, 10.0f, COLLISION_SHAPE_BOX, COLLISION_BODY_ENABLED | COLLISION_BODY_LOW | COLLISION_BODY_OBJECT, { 0.0f, 0.0f, 0.0f }, 0.0f },
    { { 0.0f, 20.0f, 0.0f }, 5.0f, 20.0f, COLLISION_SHAPE_BOX, COLLISION_BODY_ENABLED | COLLISION_BODY_LOW | COLLISION_BODY_OBJECT, { 0.0f, 0.0f, 0.0f }, 0.0f },
    { { 0.0f, 20.0f, 0.0f }, 5.0f, 20.0f, COLLISION_SHAPE_BOX, COLLISION_BODY_ENABLED | COLLISION_BODY_LOW | COLLISION_BODY_OBJECT, { 0.0f, 0.0f, 0.0f }, 0.0f },
    { { 0.0f, 20.0f, 0.0f }, 10.0f, 40.0f, COLLISION_SHAPE_BOX, COLLISION_BODY_ENABLED | COLLISION_BODY_LOW | COLLISION_BODY_OBJECT, { 0.0f, 0.0f, 0.0f }, 0.0f },
};
// clang-format on
const char *TObjLaboDesignBase::class_name = "TObjLaboDesignBase";

typedef void (TObjLaboDesignBase::*RenderAction)();

void load_labo_design_object_table(void) {
    s32 i;
    LaboDesignObjectEntry *e;
    BmlResource *resource;
    for (i = 0; i < ARRAY_COUNT(labo_design_object_table); i++) {
        labo_design_object_table[i] = NULL;
    }
    e = labo_design_object_descriptors;
    if (e != NULL) {
        while (e->id != -1) {
            resource = new BmlResource(5, e->descriptor, 0, 0, NULL);
            labo_design_object_table[e->id] = resource;
            e++;
        }
    }
}

void free_object_table(void) {
    s32 i;
    for (i = ARRAY_COUNT(labo_design_object_table) - 1; i >= 0; i--) {
        if (labo_design_object_table[i] != 0) {
            delete labo_design_object_table[i];
            labo_design_object_table[i] = NULL;
        }
    }
}

BmlResource *get_labo_design_object(labo_design_id design) {
    return labo_design_object_table[design];
}

CollisionBody *get_labo_design_entry(labo_design_id design) {
    return &labo_design_entry_table[design];
}

TObjLaboDesignBase::TObjLaboDesignBase(TObject *parent, ObjectSetData *set_data, labo_design_id state)
    : TObjCollidable(parent) {
    labo_design_id design;
    m_name = class_name;
    apply_object_set_data(set_data);
    this->state = state;
    model_resource = get_labo_design_object(this->state);
    init_collision_body_parts(this, get_labo_design_entry(this->state), 1);
    register_object_by_id();
    view_depth = 400.0f;
    view_radius = 50.0f;
    map_csn = NULL;
    design = this->state;
    if ((design == LABO_DESIGN_PARTITION_ARMY) || (design == LABO_DESIGN_PARTITION_NORM)) {
        ObjectSetData wall_set = *set_data;
        wall_set.scale.x = 40.0f;
        wall_set.scale.y = 20.0f;
        wall_set.scale.z = 10.0f;
        map_csn = static_cast<TObjMapCsn *>(TObjMapCsn::create(&wall_set));
    }
}

TObjLaboDesignBase::~TObjLaboDesignBase() {
    if (map_csn != NULL) {
        map_csn->queue_destruction();
        map_csn = 0;
    }
    unregister_object_by_id();
    free_collision_body_parts(this);
}

void TObjLaboDesignBase::run_task() {}

void TObjLaboDesignBase::render() {
    static RenderAction tbl[8] = {
        &TObjLaboDesignBase::render_model, &TObjLaboDesignBase::render_model, &TObjLaboDesignBase::render_model,
        &TObjLaboDesignBase::render_model, &TObjLaboDesignBase::render_model, &TObjLaboDesignBase::render_model,
        &TObjLaboDesignBase::render_model, &TObjLaboDesignBase::render_model,
    };
    if (update_object_view_visibility(view_depth, view_radius) == 1) {
        (this->*(tbl[state]))();
    }
}

void TObjLaboDesignBase::render_model() {
    set_texture_list(get_bml_texlist(model_resource, 0));
    push_matrix();
    post_translate_matrix(&position.x);
    rotate_matrix_y(0, rotation.y);
    draw_node_tree(get_bml_model(model_resource, 0));
    pop_matrix();
    end_effect_render();
}

void TObjLaboDesignBase::draw_node_tree(NJS_OBJECT *node) {
    u32 flags;
    NJS_OBJECT *child;
    do {
        flags = node->evalflags;
        if (flags & 0x100000) {
            begin_effect_render();
        } else {
            end_effect_render();
        }
        push_matrix();
        if (!(flags & NJD_EVAL_UNIT_POS)) {
            post_translate_matrix(node->pos);
        }
        if (!(flags & NJD_EVAL_UNIT_ANG)) {
            rotate_matrix_by_node_angles(node->ang, flags & NJD_EVAL_ZXY_ANG);
        }
        if (!(flags & NJD_EVAL_UNIT_SCL)) {
            scale_current_matrix(node->scl);
        }
        if (!(flags & NJD_EVAL_HIDE)) {
            draw_ginja_model(node->model);
        }
        if (!(flags & NJD_EVAL_BREAK)) {
            child = node->child;
            if (child != NULL) {
                draw_node_tree(child);
            }
        }
        pop_matrix();
        node = node->sibling;
    } while (node != NULL);
}

s32 TObjLaboDesignBase::update_object_view_visibility(f32 near_dist, f32 far_dist) {
    if (TMainTask::get_render_pass() == 1) {
        return visibility;
    }
    if (xz_distance_squared(&this->position, &camera_ctrl_instance->pos) < (far_dist * far_dist)) {
        visibility = 1;
        return visibility;
    }
    return TObjBase::update_object_view_visibility(near_dist, far_dist);
}

TObjBase *TObjLaboDesignBase::create(ObjectSetData *set_data) {
    return new TObjLaboDesignBase(tl_05, set_data, LABO_DESIGN_COMPUTER_ARMY);
}

TObjBase *TObjLaboDesignBase::create_state1(ObjectSetData *set_data) {
    return new TObjLaboDesignBase(tl_05, set_data, LABO_DESIGN_COMPUTER_NORM);
}

TObjBase *TObjLaboDesignBase::create_state2(ObjectSetData *set_data) {
    return new TObjLaboDesignBase(tl_05, set_data, LABO_DESIGN_DESK);
}

TObjBase *TObjLaboDesignBase::create_state3(ObjectSetData *set_data) {
    return new TObjLaboDesignBase(tl_05, set_data, LABO_DESIGN_PARTITION_ARMY);
}

TObjBase *TObjLaboDesignBase::create_state4(ObjectSetData *set_data) {
    return new TObjLaboDesignBase(tl_05, set_data, LABO_DESIGN_PARTITION_NORM);
}

TObjBase *TObjLaboDesignBase::create_state5(ObjectSetData *set_data) {
    return new TObjLaboDesignBase(tl_05, set_data, LABO_DESIGN_TABLE);
}

BmlResource *labo_design_object_table[LABO_DESIGN_COUNT];
