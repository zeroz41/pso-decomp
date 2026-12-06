#include "types.h"
#include "pso/object/lobby/TObjRainbowLobby.h"
#include "pso/object/lobby/LobbyThemeFade.h"
#include "pso/system/task/TMainTask.h"
#include "pso/effect/particle/TParticleCtrl.h"
#include "pso/network/TLobby.h"
#include <ginja/TextureState.h>
#include "pso/system/BmlResource.h"
#include "pso/system/BmlResourceDescriptor.h"
#include <ginja/GinjaMaterial.h>
#include <ginja/MatrixOps.h>
#include <ginja/MatrixStack.h>
#include <ginja/MatrixReflect.h>
#include "pso/object/lobby/TLobbyEventTheme.h"

// Defined (returning u8) in the lobby-event module; the original callers test
// the full register.

const char *bm_obj_lobby_rainbow_motion_names[1] = { NULL };
__declspec(section ".data") const char *bm_obj_lobby_rainbow_model_names[2] = { "lobby_obj_niji.gj", NULL };
BmlResourceDescriptor bm_obj_lobby_rainbow_resource_descriptor = { "bm_obj_lobby_rainbow.bml",
                                                                   bm_obj_lobby_rainbow_model_names,
                                                                   bm_obj_lobby_rainbow_motion_names, 1, 0 };
const char *obj_rainbow_lobby_class_name = "TObjRainbowLobby";
BmlResource *TObjRainbowLobby::shared_model_resource;

TObjRainbowLobby::TObjRainbowLobby(TObject *parent, ObjectSetData *set_data) : TObjMapObject(parent) {
    m_name = obj_rainbow_lobby_class_name;
    apply_object_set_data(set_data);
    if (is_lobby_event_active()) {
        state = LOBBY_FADE_HIDDEN;
    } else {
        state = LOBBY_FADE_SHOWN;
    }
    scale = 1.0f;
    model = shared_model_resource->models->model;
    texlist = shared_model_resource->models->texlist;
}

TObjRainbowLobby::~TObjRainbowLobby() {}

void TObjRainbowLobby::load_resources() {
    shared_model_resource = new BmlResource(1, &bm_obj_lobby_rainbow_resource_descriptor, 0, 0, NULL);
}

void TObjRainbowLobby::free_resources() {
    if (shared_model_resource != NULL) {
        delete (BmlResource *)shared_model_resource;
        shared_model_resource = NULL;
    }
}

TObjBase *TObjRainbowLobby::create(ObjectSetData *set_data) {
    return new TObjRainbowLobby(tl_05, set_data);
}

void TObjRainbowLobby::run_task() {
    switch (state) {
    case LOBBY_FADE_HIDDEN:
        if (TLobbyEventTheme::ended() != 0) {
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
        if (TLobbyEventTheme::started() != 0) {
            state = LOBBY_FADE_OUT;
        }
        break;
    }
}

void TObjRainbowLobby::render() {
    if (state != LOBBY_FADE_HIDDEN) {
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
}
