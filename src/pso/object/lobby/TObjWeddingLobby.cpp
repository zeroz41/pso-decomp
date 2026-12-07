#include "pso/system/BmlAccessors.h"
#include "types.h"
#include "pso/object/lobby/TObjWeddingLobby.h"
#include "pso/object/lobby/LobbyThemeFade.h"
#include "pso/system/task/TMainTask.h"
#include "pso/effect/particle/TParticleCtrl.h"
#include "pso/system/NinjaTypes.h"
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
#include <ginja/ModelDrawContext.h>

__declspec(section ".data")
const char *bm_obj_lobby_bell_model_names[3] = { "lobby_obj_bell_D8_yane.gj", "lobby_obj_bell_VN_null1.gj", NULL };
__declspec(section ".data") const char *bm_obj_lobby_bell_motion_names[2] = { "lobby_obj_bell_VN_null1.njm", NULL };
BmlResourceDescriptor bm_obj_lobby_bell_resource_descriptor = { "bm_obj_lobby_bell.bml", bm_obj_lobby_bell_model_names,
                                                                bm_obj_lobby_bell_motion_names, 2, 1 };
const char *obj_wedding_lobby_class_name = "TObjWeddingLobby";
BmlResource *TObjWeddingLobby::resource_bundle;
NJS_TEXLIST *TObjWeddingLobby::lobby_texlist;

TObjWeddingLobby::TObjWeddingLobby(TObject *parent, ObjectSetData *set_data) : TObjMapObject(parent) {
    m_name = obj_wedding_lobby_class_name;
    apply_object_set_data(set_data);
    if (TLobby::get_filtered_event_theme() == LOBBY_EVENT_WEDDING) {
        fade_state = LOBBY_FADE_SHOWN;
    } else {
        fade_state = LOBBY_FADE_HIDDEN;
    }
    fade_scale = 1.0f;
    animation_frame = 0.0f;
}

TObjWeddingLobby::~TObjWeddingLobby() {}

void TObjWeddingLobby::load_resources() {
    resource_bundle = new BmlResource(5, &bm_obj_lobby_bell_resource_descriptor, 0, 0, NULL);
    lobby_texlist = get_lobby_main_texlist();
}

void TObjWeddingLobby::free_resources() {
    if (resource_bundle != NULL) {
        delete (BmlResource *)resource_bundle;
        resource_bundle = NULL;
    }
}

TObjBase *TObjWeddingLobby::create(ObjectSetData *set_data) {
    return new TObjWeddingLobby(tl_05, set_data);
}

void TObjWeddingLobby::run_task() {
    f32 last;
    if (check_demo_mode() == 1) {
        demo_step();
    }
    switch (fade_state) {
    case LOBBY_FADE_HIDDEN:
        if (TLobby::get_filtered_event_theme() == LOBBY_EVENT_WEDDING) {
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
        if (TLobby::get_filtered_event_theme() != LOBBY_EVENT_WEDDING) {
            fade_state = LOBBY_FADE_OUT;
        }
        break;
    }
    last = (f32)get_bml_motion(resource_bundle, 0)->nbFrame - 1.0f;
    animation_frame += 2.0f;
    if (last < animation_frame) {
        animation_frame -= last;
    }
}

void TObjWeddingLobby::render() {
    if (fade_state != LOBBY_FADE_HIDDEN && lobby_texlist != 0) {
        begin_effect_render();
        set_texture_list(lobby_texlist);
        push_matrix();
        post_translate_matrix(&position.x);
        rotate_matrix_y(NULL, rotation.y);
        if (fade_state != LOBBY_FADE_SHOWN) {
            scale_matrix(NULL, fade_scale, 1.0f, fade_scale);
        }
        draw_ginja_object(get_bml_model(resource_bundle, 0));
        draw_ginja_model_with_motion(get_bml_model(resource_bundle, 1), get_bml_motion(resource_bundle, 0),
                                     (f32)animation_frame);
        pop_matrix();
        end_effect_render();
    }
}

void TObjWeddingLobby::demo_step() {}
