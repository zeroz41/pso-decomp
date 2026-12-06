#include "pso/system/BmlAccessors.h"
#include "types.h"
#include <stdlib.h>
#include "pso/system/task/TMainTask.h"
#include "pso/effect/particle/TParticleCtrl.h"
#include <ginja/MatrixTransforms.h>
#include "pso/object/mine/TOMonitorMachine01.h"
#include <ginja/TextureState.h>
#include "pso/system/BmlResource.h"
#include "pso/system/BmlResourceDescriptor.h"
#include <ginja/GinjaMaterial.h>
#include "pso/render/GinjaUvScroll.h"
#include <ginja/MatrixOps.h>
#include <ginja/MatrixStack.h>
#include "pso/system/NinjaTypes.h"
#include <ginja/MatrixReflect.h>
#include "pso/player/LocalClientId.h"

const char *bm_fs_obj_monitor_model_names[] = { "fs_obj_monitor.gj", NULL };
const char *bm_fs_obj_monitor_motion_names[] = { NULL };
BmlResourceDescriptor bm_fs_obj_monitor_resource_descriptor = {
    "bm_fs_obj_monitor.bml", bm_fs_obj_monitor_model_names, bm_fs_obj_monitor_motion_names, 1, 0,
};
const char *monitor_machine01_class_name = "TOMonitorMachine01";
BmlResource *monitor_machine01_bml_resource;
s32 monitor_machine01_last_update_tick;
// The two screen meshes whose UVs scroll once per frame.
GinjaModel *monitor_machine01_scroll_meshes[2];

TOMonitorMachine01::TOMonitorMachine01(ObjectSetData *set_data) : TObjMapObject(tl_05) {
    m_name = monitor_machine01_class_name;
    apply_object_set_data(set_data);
    model = get_bml_model(monitor_machine01_bml_resource, 0);
    texlist = get_bml_texlist(monitor_machine01_bml_resource, 0);
    view_range = 500.0f;
    model_radius = 15.0f;
    actorFlags |= ACTOR_FLAG_OBJECT;
    object_state = MONITOR_MACHINE_CLOSED;
    slide = 0.0f;
    screen_scale = 0.0f;
    hold_timer = 0.0f;
    if (set_params[0] < 0) {
        set_params[0] = 0;
    } else if (4 <= set_params[0]) {
        set_params[0] = 3;
    }
}

TOMonitorMachine01::~TOMonitorMachine01() {}

void TOMonitorMachine01::load_resources() {
    NJS_OBJECT *screen;
    BmlResource *resource = new BmlResource(1, &bm_fs_obj_monitor_resource_descriptor, 0, 0, NULL);
    monitor_machine01_bml_resource = resource;
    screen = ((NJS_OBJECT *)resource->models[0].model)->child->sibling->sibling;
    monitor_machine01_scroll_meshes[1] = screen->ginja_model;
    monitor_machine01_scroll_meshes[0] = screen->sibling->sibling->ginja_model;
    monitor_machine01_last_update_tick = 0;
}

void TOMonitorMachine01::reset_static_state() {
    s32 i;
    monitor_machine01_last_update_tick = 0;
    for (i = 0; i < 2; i++) {
        monitor_machine01_scroll_meshes[i] = NULL;
    }
    if (monitor_machine01_bml_resource != NULL) {
        delete monitor_machine01_bml_resource;
        monitor_machine01_bml_resource = NULL;
    }
}

void *TOMonitorMachine01::create(ObjectSetData *set_data) {
    return new TOMonitorMachine01(set_data);
}

void TOMonitorMachine01::render() {
    NJS_OBJECT *n;
    if (update_object_view_visibility(view_range, model_radius) != 0) {
        push_matrix();
        post_translate_matrix(&position.x);
        rotate_matrix_y(NULL, rotation.y);
        set_texture_list(texlist);
        n = model->child;
        push_matrix();
        translate_matrix(0, -slide, 0.0f, 0.0f);
        draw_ginja_model(n->model);
        pop_matrix();
        begin_effect_render();
        n = n->sibling;
        if (set_params[0] == 2) {
            push_matrix();
            scale_matrix(NULL, screen_scale, screen_scale, 1.0f);
            draw_ginja_model(n->model);
            pop_matrix();
        }
        n = n->sibling;
        if (set_params[0] == 1) {
            push_matrix();
            scale_matrix(NULL, screen_scale, screen_scale, 1.0f);
            draw_ginja_model(n->model);
            pop_matrix();
        }
        end_effect_render();
        n = n->sibling;
        push_matrix();
        translate_matrix(0, slide, 0.0f, 0.0f);
        draw_ginja_model(n->model);
        pop_matrix();
        begin_effect_render();
        n = n->sibling;
        if (set_params[0] == 0) {
            push_matrix();
            scale_matrix(NULL, screen_scale, screen_scale, 1.0f);
            draw_ginja_model(n->model);
            pop_matrix();
        }
        n = n->sibling;
        if (set_params[0] == 3) {
            push_matrix();
            scale_matrix(NULL, screen_scale, screen_scale, 1.0f);
            draw_ginja_model(n->model);
            pop_matrix();
        }
        end_effect_render();
        pop_matrix();
    }
}

void TOMonitorMachine01::run_task() {
    if (monitor_machine01_last_update_tick != actor_frame_tick) {
        monitor_machine01_last_update_tick = actor_frame_tick;
        scroll_ginja_mesh_uvs(monitor_machine01_scroll_meshes[0], 1, 0, 1, 1);
        scroll_ginja_mesh_uvs(monitor_machine01_scroll_meshes[1], 1, 0, 1, 1);
    }
    switch (object_state) {
    default:
        hold_timer += 1.0f;
        if (60.0f <= hold_timer) {
            object_state = MONITOR_MACHINE_OPENING;
            hold_timer = 0.0f;
            set_params[0]++;
            if (set_params[0] >= 4) {
                set_params[0] = 0;
            }
        }
        break;
    case MONITOR_MACHINE_OPENING:
        slide += 0.6666667f;
        screen_scale += 0.06666667f;
        if (10.0f <= slide) {
            object_state = MONITOR_MACHINE_SHOWING;
            slide = 10.0f;
            screen_scale = 1.0f;
        }
        break;
    case MONITOR_MACHINE_SHOWING:
        hold_timer += 1.0f;
        if (300.0f <= hold_timer) {
            object_state = MONITOR_MACHINE_CLOSING;
            hold_timer = 0.0f;
        }
        break;
    case MONITOR_MACHINE_CLOSING:
        slide -= 0.6666667f;
        screen_scale -= 0.06666667f;
        if (slide <= 0.0f) {
            object_state = MONITOR_MACHINE_CLOSED;
            screen_scale = 0.0f;
            slide = 0.0f;
        }
        break;
    }
}
