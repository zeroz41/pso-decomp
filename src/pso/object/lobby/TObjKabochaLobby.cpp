#include "types.h"
#include "pso/object/lobby/TObjKabochaLobby.h"
#include "pso/object/lobby/LobbyThemeFade.h"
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

TObjKabochaLobby::TObjKabochaLobby(TObject *parent, ObjectSetData *set_data) : TOBase(parent) {
    m_name = obj_kabocha_lobby_class_name;
    apply_object_set_data(set_data);
    if (TLobby::get_filtered_event_theme() == LOBBY_EVENT_HALLOWEEN) {
        state = LOBBY_FADE_SHOWN;
    } else {
        state = LOBBY_FADE_HIDDEN;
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
        delete model_resource;
        model_resource = NULL;
    }
}

TObjBase *TObjKabochaLobby::create(ObjectSetData *set_data) {
    return new TObjKabochaLobby(tl_05, set_data);
}

void TObjKabochaLobby::run_task() {
    switch (state) {
    case LOBBY_FADE_HIDDEN:
        if (TLobby::get_filtered_event_theme() == LOBBY_EVENT_HALLOWEEN) {
            state = LOBBY_FADE_IN;
        }
        break;
    case LOBBY_FADE_IN:
        scale += 0.1f;
        if (scale >= 1.0f) {
            scale = 1.0f;
            state = LOBBY_FADE_SHOWN;
        }
        break;
    case LOBBY_FADE_OUT:
        scale -= 0.1f;
        if (scale <= 0.0f) {
            scale = 0.0f;
            state = LOBBY_FADE_HIDDEN;
        }
        break;
    case LOBBY_FADE_SHOWN:
    default:
        if (TLobby::get_filtered_event_theme() != LOBBY_EVENT_HALLOWEEN) {
            state = LOBBY_FADE_OUT;
        }
        break;
    }
}

void TObjKabochaLobby::render() {
    if (state == LOBBY_FADE_HIDDEN) {
        return;
    }
    if (lobby_texlist == 0) {
        return;
    }
    if (update_object_view_visibility(view_range, model_radius) == 0) {
        return;
    }
    begin_effect_render();
    set_texture_list(texlist);
    push_matrix();
    post_translate_matrix(&position.x);
    rotate_matrix_y(NULL, rotation.y);
    if (state != LOBBY_FADE_SHOWN) {
        scale_matrix(NULL, scale, 1.0f, scale);
    }
    draw_ginja_object(model);
    pop_matrix();
    end_effect_render();
}
