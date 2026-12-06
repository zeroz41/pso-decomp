#include "types.h"
#include "pso/object/lobby/TObjSuisouLobby.h"
#include "pso/object/lobby/LobbyThemeFade.h"
#include "pso/system/task/TMainTask.h"
#include "pso/effect/particle/TParticleCtrl.h"
#include "pso/object/lobby/TLobbyEventTheme.h"
#include <ginja/MatrixVector.h>
#include "pso/network/TLobby.h"
#include <ginja/TextureState.h>
#include "pso/player/TObjPlayer.h"
#include "pso/system/BmlResource.h"
#include "pso/system/BmlResourceDescriptor.h"
#include <ginja/GinjaMaterial.h>
#include <ginja/MatrixOps.h>
#include <ginja/MatrixStack.h>
#include <ginja/DebugFont.h>
#include <ginja/MatrixReflect.h>

__declspec(section ".data") const char *bm_obj_lobby_suisou_model_names[2] = { "lobby_suisou_s_waku.gj", NULL };
__declspec(section ".sdata") const char *bm_obj_lobby_suisou_motion_names[1] = { NULL };
BmlResourceDescriptor bm_obj_lobby_suisou_resource_descriptor = { "bm_obj_lobby_suisou.bml",
                                                                  bm_obj_lobby_suisou_model_names,
                                                                  bm_obj_lobby_suisou_motion_names, 1, 0 };
const char *obj_suisou_lobby_class_name = "TObjSuisouLobby";
// Where the two bubble emitters sit, in the tank's own space.
const Vec obj_suisou_lobby_front_bubbles = { 0.0f, 0.0f, 60.0f };
const Vec obj_suisou_lobby_back_bubbles = { 0.0f, 0.0f, -60.0f };
BmlResource *TObjSuisouLobby::model_resource;
NJS_TEXLIST *TObjSuisouLobby::lobby_texlist;

TObjSuisouLobby::TObjSuisouLobby(TObject *parent, ObjectSetData *set_data) : TObjMapObject(parent) {
    m_name = obj_suisou_lobby_class_name;
    apply_object_set_data(set_data);
    {
        Vec pos = obj_suisou_lobby_front_bubbles;
        push_matrix();
        set_matrix_identity(NULL);
        post_translate_matrix(&position.x);
        rotate_matrix_y(NULL, rotation.y);
        matrix_mult_vec(NULL, &pos, &pos);
        emitter0 = create_particle_emitter(&pos, 546);
        pop_matrix();
        if (emitter0 != NULL) {
            emitter0->skip_next_run();
        }
    }
    {
        Vec pos = obj_suisou_lobby_back_bubbles;
        push_matrix();
        set_matrix_identity(NULL);
        post_translate_matrix(&position.x);
        rotate_matrix_y(NULL, rotation.y);
        matrix_mult_vec(NULL, &pos, &pos);
        emitter1 = create_particle_emitter(&pos, 546);
        pop_matrix();
        if (emitter1 != NULL) {
            emitter1->skip_next_run();
        }
    }
    if (is_lobby_event_active()) {
        fade_state = LOBBY_FADE_HIDDEN;
    } else {
        fade_state = LOBBY_FADE_SHOWN;
    }
    init_stub();
    fade_scale = 1.0f;
    model = model_resource->models->model;
    texlist = lobby_texlist;
}

TObjSuisouLobby::~TObjSuisouLobby() {
    if (emitter0 != NULL) {
        emitter0->queue_destruction();
        emitter0 = NULL;
    }
    if (emitter1 != NULL) {
        emitter1->queue_destruction();
        emitter1 = NULL;
    }
}

void TObjSuisouLobby::load_resources() {
    model_resource = new BmlResource(5, &bm_obj_lobby_suisou_resource_descriptor, 0, 0, NULL);
    lobby_texlist = get_lobby_main_texlist();
}

void TObjSuisouLobby::free_resources() {
    if (model_resource != NULL) {
        delete model_resource;
        model_resource = NULL;
    }
}

TObjBase *TObjSuisouLobby::create(ObjectSetData *set_data) {
    return new TObjSuisouLobby(tl_05, set_data);
}

void TObjSuisouLobby::init_stub() {}

void TObjSuisouLobby::update_particle() {
    if (fade_state == LOBBY_FADE_SHOWN) {
        if (emitter0 != NULL) {
            emitter0->cancel_skip_next_run();
        }
        if (emitter1 != NULL) {
            emitter1->cancel_skip_next_run();
        }
    } else {
        if (emitter0 != NULL) {
            emitter0->skip_next_run();
        }
        if (emitter1 != NULL) {
            emitter1->skip_next_run();
        }
    }
}

void TObjSuisouLobby::run_task() {
    if (check_demo_mode() == 1) {
        demo_step();
    }
    switch (fade_state) {
    case LOBBY_FADE_HIDDEN:
        if (TLobbyEventTheme::ended() != 0) {
            fade_state = LOBBY_FADE_IN;
        }
        break;
    case LOBBY_FADE_IN:
        fade_scale += 0.1f;
        if (fade_scale >= 1.0f) {
            fade_scale = 1.0f;
            fade_state = LOBBY_FADE_SHOWN;
        }
        break;
    case LOBBY_FADE_OUT:
        fade_scale -= 0.1f;
        if (fade_scale <= 0.0f) {
            fade_scale = 0.0f;
            fade_state = LOBBY_FADE_HIDDEN;
        }
        break;
    case LOBBY_FADE_SHOWN:
    default:
        if (TLobbyEventTheme::started() != 0) {
            fade_state = LOBBY_FADE_OUT;
        }
        break;
    }
    update_particle();
}

void TObjSuisouLobby::render() {
    if (fade_state != LOBBY_FADE_HIDDEN && texlist != NULL) {
        begin_effect_render();
        set_texture_list(texlist);
        push_matrix();
        post_translate_matrix(&position.x);
        rotate_matrix_y(NULL, rotation.y);
        if (fade_state != LOBBY_FADE_SHOWN) {
            scale_matrix(NULL, fade_scale, 1.0f, fade_scale);
        }
        draw_ginja_object(model);
        pop_matrix();
        end_effect_render();
    }
}

void TObjSuisouLobby::demo_step() {}
