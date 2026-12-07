#include "types.h"
#include "pso/object/lobby/TObjKabochaLobby.h"
#include "pso/system/task/TMainTask.h"
#include "pso/effect/particle/TParticleCtrl.h"
#include "pso/network/TLobby.h"
#include "pso/network/LobbyEventTheme.h"
#include "pso/object/lobby/TLobbyEventTheme.h"
#include <ginja/TextureState.h>
#include "pso/system/BmlResource.h"
#include "pso/system/BmlResourceDescriptor.h"
#include <ginja/GinjaMaterial.h>
#include <ginja/MatrixOps.h>
#include <ginja/MatrixStack.h>
#include <ginja/MatrixReflect.h>

const char *bm_obj_lobby_kabocha_motion_names[1] = { NULL };
__declspec(section ".data") const char *bm_obj_lobby_kabocha_model_names[2] = { "lobby_kabocya_s.gj", NULL };
BmlResourceDescriptor lobby_pumpkin_resource_descriptor = { "bm_obj_lobby_kabocha.bml",
                                                            bm_obj_lobby_kabocha_model_names,
                                                            bm_obj_lobby_kabocha_motion_names, 1, 0 };
const char *obj_kabocha_lobby_class_name = "TObjKabochaLobby";
BmlResource *TObjKabochaLobby::model_resource;
NJS_TEXLIST *TObjKabochaLobby::lobby_texlist;

TObjKabochaLobby::TObjKabochaLobby(TObject *parent, ObjectSetData *set_data) : TObjMapObject(parent) {
    m_name = obj_kabocha_lobby_class_name;
    apply_object_set_data(set_data);
    if (TLobby::get_filtered_event_theme() == LOBBY_EVENT_HALLOWEEN) {
        state = 3;
    } else {
        state = 0;
    }
    scale = 1.0f;
    model = model_resource->models->model;
    texlist = lobby_texlist;
}

TObjKabochaLobby::~TObjKabochaLobby() {}

void TObjKabochaLobby::load_resources() {
    model_resource = new BmlResource(5, &lobby_pumpkin_resource_descriptor, 0, 0, NULL);
    lobby_texlist = get_lobby_main_texlist();
}

void TObjKabochaLobby::free_resources() {
    if (model_resource != NULL) {
        delete (BmlResource *)model_resource;
        model_resource = NULL;
    }
}

TObjBase *TObjKabochaLobby::create(ObjectSetData *set_data) {
    return new TObjKabochaLobby(tl_05, set_data);
}

void TObjKabochaLobby::run_task() {
    switch (state) {
    case 0:
        if (TLobby::get_filtered_event_theme() == LOBBY_EVENT_HALLOWEEN) {
            state = 2;
        }
        break;
    case 2:
        scale += 0.1f;
        if (scale >= 1.0f) {
            scale = 1.0f;
            state = 3;
        }
        break;
    case 1:
        scale -= 0.1f;
        if (scale <= 0.0f) {
            scale = 0.0f;
            state = 0;
        }
        break;
    case 3:
    default:
        if (TLobby::get_filtered_event_theme() != LOBBY_EVENT_HALLOWEEN) {
            state = 1;
        }
        break;
    }
}

void TObjKabochaLobby::render() {
    if (state != 0 && lobby_texlist != 0 && update_object_view_visibility(view_range, model_radius) != 0) {
        begin_effect_render();
        set_texture_list(texlist);
        push_matrix();
        post_translate_matrix(&position.x);
        rotate_matrix_y(NULL, rotation.y);
        if (state != 3) {
            scale_matrix(NULL, scale, 1.0f, scale);
        }
        draw_ginja_object(model);
        pop_matrix();
        end_effect_render();
    }
}
