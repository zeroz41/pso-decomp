#include "types.h"
#include "pso/object/base/TOBase.h"
#include <ginja/TextureState.h>
#include <stdlib.h>
#include "pso/system/task/TMainTask.h"
#include "pso/effect/particle/TParticleCtrl.h"
#include <ginja/MatrixTransforms.h>
#include "pso/object/cave/TOSignCave02.h"
#include "pso/system/BmlResource.h"
#include "pso/system/BmlResourceDescriptor.h"
#include <ginja/GinjaMaterial.h>
#include <ginja/MatrixStack.h>
#include "pso/system/NinjaTypes.h"
#include <ginja/MatrixReflect.h>

const char *bm_fs_obj_dokanban02_model_names[] = { "fs_obj_dokanban02.gj", NULL };
const char *bm_fs_obj_dokanban02_motion_names[] = { NULL };
BmlResourceDescriptor bm_fs_obj_dokanban02_resource_descriptor = {
    "bm_fs_obj_dokanban02.bml", bm_fs_obj_dokanban02_model_names, bm_fs_obj_dokanban02_motion_names, 1, 0,
};
const char *sign_cave02_class_name = "TOSignCave02";
BmlResource *sign_cave02_bml_resource;

TOSignCave02::TOSignCave02(TObject *parent, ObjectSetData *set_data) : TOBase(parent) {
    m_name = sign_cave02_class_name;
    apply_object_set_data(set_data);
    model = sign_cave02_bml_resource->models[0].model;
    texlist = sign_cave02_bml_resource->models[0].texlist;
    view_range = 500.0f;
    model_radius = 300.0f;
}

TOSignCave02::~TOSignCave02() {}

void TOSignCave02::load_shared_resource() {
    BmlResource *resource = new BmlResource(1, &bm_fs_obj_dokanban02_resource_descriptor, 0, 0, NULL);
    sign_cave02_bml_resource = resource;
}

void TOSignCave02::release_static_resource() {
    if (sign_cave02_bml_resource != NULL) {
        delete sign_cave02_bml_resource;
        sign_cave02_bml_resource = NULL;
    }
}

TObjBase *TOSignCave02::create(ObjectSetData *set_data) {
    return new TOSignCave02(tl_05, set_data);
}

void TOSignCave02::render() {
    NJS_OBJECT *node;
    if (update_object_view_visibility(view_range, model_radius) != 0) {
        set_texture_list(texlist);
        push_matrix();
        post_translate_matrix(&position.x);
        rotate_matrix_y(NULL, rotation.y);
        node = model;
        translate_matrix(0, node->pos[0], node->pos[1], node->pos[2]);
        draw_ginja_model(node->model);
        push_matrix();
        node = node->child;
        translate_matrix(0, node->pos[0], node->pos[1], node->pos[2]);
        draw_ginja_model(node->model);
        begin_effect_render();
        push_matrix();
        node = node->child;
        translate_matrix(0, node->pos[0], node->pos[1], node->pos[2]);
        draw_ginja_model(node->model);
        push_matrix();
        node = node->child;
        translate_matrix(0, node->pos[0], node->pos[1], node->pos[2]);
        draw_ginja_model(node->model);
        pop_matrix();
        pop_matrix();
        end_effect_render();
        pop_matrix();
        push_matrix();
        node = model->child->sibling;
        translate_matrix(0, node->pos[0], node->pos[1], node->pos[2]);
        draw_ginja_model(node->model);
        begin_effect_render();
        push_matrix();
        node = node->child;
        translate_matrix(0, node->pos[0], node->pos[1], node->pos[2]);
        draw_ginja_model(node->model);
        pop_matrix();
        end_effect_render();
        pop_matrix();
        push_matrix();
        node = model->child->sibling->sibling;
        translate_matrix(0, node->pos[0], node->pos[1], node->pos[2]);
        draw_ginja_model(node->model);
        begin_effect_render();
        push_matrix();
        node = node->child;
        translate_matrix(0, node->pos[0], node->pos[1], node->pos[2]);
        draw_ginja_model(node->model);
        push_matrix();
        node = node->child;
        translate_matrix(0, node->pos[0], node->pos[1], node->pos[2]);
        draw_ginja_model(node->model);
        pop_matrix();
        pop_matrix();
        end_effect_render();
        pop_matrix();
        pop_matrix();
    }
}
