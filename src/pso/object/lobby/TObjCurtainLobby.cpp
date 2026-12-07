#include "types.h"
#include "pso/object/lobby/TObjCurtainLobby.h"
#include "pso/object/lobby/LobbyThemeFade.h"
#include "pso/system/task/TMainTask.h"
#include "pso/effect/particle/TParticleCtrl.h"
#include "pso/network/TLobby.h"
#include "pso/network/LobbyEventTheme.h"
#include "pso/object/lobby/TLobbyEventTheme.h"
#include <ginja/TextureState.h>
#include "pso/player/TObjPlayer.h"
#include "pso/system/BmlResource.h"
#include "pso/system/BmlResourceDescriptor.h"
#include <ginja/GinjaMaterial.h>
#include <ginja/MatrixOps.h>
#include <ginja/MatrixStack.h>
#include <ginja/MatrixReflect.h>

__declspec(section ".sdata") const char *bm_obj_lobby_curtain_motion_names[1] = { NULL };
__declspec(section ".data") const char *bm_obj_lobby_curtain_model_names[2] = { "lobby_kouhaku_hashira.gj", NULL };
BmlResourceDescriptor bm_obj_lobby_curtain_resource_descriptor = { "bm_obj_lobby_curtain.bml",
                                                                   bm_obj_lobby_curtain_model_names,
                                                                   bm_obj_lobby_curtain_motion_names, 1, 0 };
const char *obj_curtain_lobby_class_name = "TObjCurtainLobby";
BmlResource *TObjCurtainLobby::model_resource;
NJS_TEXLIST *TObjCurtainLobby::lobby_texlist;

TObjCurtainLobby::TObjCurtainLobby(TObject *parent, ObjectSetData *set_data) : TObjMapObject(parent) {
    m_name = obj_curtain_lobby_class_name;
    apply_object_set_data(set_data);
    if (get_lobby_theme_clamped() == LOBBY_EVENT_KOUHAKU) {
        state = LOBBY_FADE_SHOWN;
    } else {
        state = LOBBY_FADE_HIDDEN;
    }
    scale = 1.0f;
    model = model_resource->models->model;
    texlist = lobby_texlist;
}

TObjCurtainLobby::~TObjCurtainLobby() {}

void TObjCurtainLobby::load_resources() {
    model_resource = new BmlResource(5, &bm_obj_lobby_curtain_resource_descriptor, 0, 0, NULL);
    lobby_texlist = get_lobby_main_texlist();
}

void TObjCurtainLobby::free_resources() {
    if (model_resource != NULL) {
        delete (BmlResource *)model_resource;
        model_resource = NULL;
    }
}

TObjBase *TObjCurtainLobby::create(ObjectSetData *set_data) {
    return new TObjCurtainLobby(tl_05, set_data);
}

void TObjCurtainLobby::run_task() {
    if (check_demo_mode() == 1) {
        demo_step();
    }
    switch (state) {
    case LOBBY_FADE_HIDDEN:
        if (get_lobby_theme_clamped() == LOBBY_EVENT_KOUHAKU) {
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
        if (get_lobby_theme_clamped() != LOBBY_EVENT_KOUHAKU) {
            state = LOBBY_FADE_OUT;
        }
        break;
    }
}

void TObjCurtainLobby::render() {
    if (state != LOBBY_FADE_HIDDEN && texlist != NULL) {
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

void TObjCurtainLobby::demo_step() {}

s32 TObjCurtainLobby::get_lobby_theme_clamped() {
    s32 theme = TLobby::get_filtered_event_theme();
    switch (theme) {
    case LOBBY_EVENT_KOUHAKU:
    case LOBBY_EVENT_SAKURA_KOUHAKU:
        theme = LOBBY_EVENT_KOUHAKU;
        break;
    }
    return theme;
}
