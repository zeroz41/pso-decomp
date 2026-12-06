#include "types.h"
#include "pso/object/lobby/TObjStendGlassLobby.h"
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

const char *bm_obj_lobby_stendglass_motion_names[1] = { NULL };
__declspec(section ".data") const char *bm_obj_lobby_stendglass_model_names[2] = { "lobby_win_s_waku1.gj", NULL };
BmlResourceDescriptor bm_obj_lobby_stendglass_resource_descriptor = { "bm_obj_lobby_stendglass.bml",
                                                                      bm_obj_lobby_stendglass_model_names,
                                                                      bm_obj_lobby_stendglass_motion_names, 1, 0 };
const char *obj_stendglass_lobby_class_name = "TObjStendGlassLobby";
BmlResource *TObjStendGlassLobby::static_model_resource;
NJS_TEXLIST *TObjStendGlassLobby::lobby_texlist;

TObjStendGlassLobby::TObjStendGlassLobby(TObject *parent, ObjectSetData *set_data) : TObjMapObject(parent) {
    m_name = obj_stendglass_lobby_class_name;
    apply_object_set_data(set_data);
    update_state();
    fade_scale = 1.0f;
    model = static_model_resource->models->model;
    texlist = lobby_texlist;
}

TObjStendGlassLobby::~TObjStendGlassLobby() {}

void TObjStendGlassLobby::load_resources() {
    static_model_resource = new BmlResource(5, &bm_obj_lobby_stendglass_resource_descriptor, 0, 0, NULL);
    lobby_texlist = get_lobby_main_texlist();
}

void TObjStendGlassLobby::free_resources() {
    if (static_model_resource != NULL) {
        delete (BmlResource *)static_model_resource;
        static_model_resource = NULL;
    }
}

TObjBase *TObjStendGlassLobby::create(ObjectSetData *set_data) {
    return new TObjStendGlassLobby(tl_05, set_data);
}

void TObjStendGlassLobby::update_state() {
    if ((s32)set_params[0] < 1) {
        event_theme = LOBBY_EVENT_NONE;
    } else {
        event_theme = LOBBY_EVENT_CHRISTMAS;
    }
    if (event_theme == TLobby::get_filtered_event_theme()) {
        fade_state = LOBBY_FADE_SHOWN;
        return;
    }
    fade_state = LOBBY_FADE_HIDDEN;
}

void TObjStendGlassLobby::run_task() {
    if (check_demo_mode() == 1) {
        demo_step();
    }
    switch (fade_state) {
    case LOBBY_FADE_HIDDEN:
        if (event_theme == TLobby::get_filtered_event_theme()) {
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
        if (event_theme != TLobby::get_filtered_event_theme()) {
            fade_state = LOBBY_FADE_OUT;
        }
        break;
    }
}

void TObjStendGlassLobby::render() {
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

void TObjStendGlassLobby::demo_step() {}
