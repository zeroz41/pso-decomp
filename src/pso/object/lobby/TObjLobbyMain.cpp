#include "pso/system/BmlAccessors.h"
#include "types.h"
#include "pso/object/lobby/TObjLobbyMain.h"
#include "pso/system/task/TMainTask.h"
#include "pso/effect/particle/TParticleCtrl.h"
#include "pso/system/NinjaTypes.h"
#include "pso/boss/darkfalz/TBoss4Type2.h"
#include <ginja/MatrixVector.h>
#include "pso/network/TLobby.h"
#include "pso/network/LobbyEventTheme.h"
#include "pso/object/lobby/TLobbyEventTheme.h"
#include <ginja/TextureState.h>
#include "pso/player/TObjPlayer.h"
#include "pso/object/base/ActorCollision.h"
#include "pso/system/BmlResource.h"
#include "pso/system/BmlResourceDescriptor.h"
#include <ginja/GinjaMaterial.h>
#include "pso/render/GinjaUvScroll.h"
#include <ginja/ModelDrawContext.h>
#include <ginja/MatrixOps.h>
#include <ginja/MatrixStack.h>
#include <ginja/DebugFont.h>
#include <ginja/MatrixReflect.h>
#include <dolphin/base/PPCArch.h>
#include "pso/player/LocalClientId.h"

// One model per lobby theme; the themes with a motion have it in the motion
// list at the index lobby_main_model_motions gives.
__declspec(section ".data") const char *bm_obj_lobby_main_model_names[19] = {
    "lobby_kusabatake_waku.gj",
    "lobby_chou_nobana.gj",
    "lobby_obj_funsui.gj",
    "lobby_suisou_waku.gj",
    "lobby_tree_waku.gj",
    "lobby_window_waku.gj",
    "lobby_yukidaruma_waku.gj",
    "lobby_fuusya_waku.gj",
    "lobby_nijipipe_waku.gj",
    "lobby_planet_waku.gj",
    "lobby_obj_kadomatu_waku.gj",
    "lobby_tree_sakura_waku.gj",
    "lobby_ivent_christmas.gj",
    "lobby_momiji_waku.gj",
    "lobby_egg_kago.gj",
    "lobby_kabocya_l.gj",
    "lobby_obj_vday_main.gj",
    "lobby_obj_wday_main.gj",
    NULL,
};
__declspec(section ".data") const char *bm_obj_lobby_main_motion_names[6] = {
    "lobby_fuusya_waku.njm", "lobby_nijipipe_waku.njm", "lobby_planet_waku.njm",
    "lobby_kabocya_l.njm",   "lobby_obj_vday_main.njm", NULL,
};
BmlResourceDescriptor bm_obj_lobby_main_resource_descriptor = { "bm_obj_lobby_main.bml", bm_obj_lobby_main_model_names,
                                                                bm_obj_lobby_main_motion_names, 18, 5 };
CollisionBody lobby_main_collision_body = { { 0.0f, 0.0f, 0.0f },
                                            32.0f,
                                            0.0f,
                                            COLLISION_SHAPE_SPHERE,
                                            COLLISION_BODY_ENABLED | COLLISION_BODY_LOW | COLLISION_BODY_OBJECT,
                                            { 0.0f, 0.0f, 0.0f },
                                            0.0f };
// The motion each model plays (5: none).
extern const s32 lobby_main_model_motions[18] = { 5, 5, 5, 5, 5, 5, 5, 0, 1, 2, 5, 5, 5, 5, 5, 3, 4, 4 };
const char *obj_lobby_main_class_name = "TObjLobbyMain";
BmlResource *TObjLobbyMain::model_resource;
NJS_TEXLIST *TObjLobbyMain::lobby_texlist;
GinjaModel *TObjLobbyMain::computer_screen_model;
GinjaModel *TObjLobbyMain::computer_screen_model_b;
s32 TObjLobbyMain::computer_last_frame_tick;

TObjLobbyMain::TObjLobbyMain(TObject *parent, ObjectSetData *set_data) : TObjMapObject(parent) {
    m_name = obj_lobby_main_class_name;
    apply_object_set_data(set_data);
    emitter0 = create_particle_emitter(&position, 546);
    if (emitter0 != NULL) {
        emitter0->set_flags(PARTICLE_FLAG_ANY_DISTANCE);
        emitter0->skip_next_run();
    }
    emitter1 = create_particle_emitter(&position, 546);
    if (emitter1 != NULL) {
        emitter1->set_flags(PARTICLE_FLAG_ANY_DISTANCE);
        emitter1->skip_next_run();
    }
    set_mode_index_from_state();
    resolve_theme_index();
    update_emitter_positions();
    fade_scale = 1.0f;
    fade_state = FADE_STATE_SHOWN;
    model_radius = 120.0f;
    animation_frame = 0.0f;
    init_collision_body_parts(this, &lobby_main_collision_body, 1);
    refresh_collision_body_centers();
    register_object_by_id();
}

TObjLobbyMain::~TObjLobbyMain() {
    if (emitter0 != NULL) {
        emitter0->queue_destruction();
        emitter0 = NULL;
    }
    if (emitter1 != NULL) {
        emitter1->queue_destruction();
        emitter1 = NULL;
    }
    unregister_object_by_id();
    free_collision_body_parts(this);
}

void TObjLobbyMain::load_resources() {
    model_resource = new BmlResource(5, &bm_obj_lobby_main_resource_descriptor, 0, 0, NULL);
    lobby_texlist = get_lobby_main_texlist();
    computer_screen_model = static_cast<GinjaModel *>(
        get_bml_model(model_resource, 6)->child->sibling->sibling->sibling->sibling->sibling->sibling->model);
    computer_screen_model_b =
        static_cast<GinjaModel *>(get_bml_model(model_resource, 2)->child->sibling->sibling->sibling->model);
    computer_last_frame_tick = 0;
}

void TObjLobbyMain::free_resources() {
    if (model_resource != NULL) {
        delete model_resource;
        model_resource = NULL;
    }
}

TObjBase *TObjLobbyMain::create(ObjectSetData *set_data) {
    return new TObjLobbyMain(tl_05, set_data);
}

void TObjLobbyMain::run_task() {
    if (check_demo_mode() == 1) {
        demo_step();
    }
    switch (fade_state) {
    case FADE_STATE_FADE_OUT:
        update_fade();
        break;
    case FADE_STATE_FADE_IN:
        update_fade_in();
        break;
    default:
    case FADE_STATE_SHOWN:
        check_event_theme();
        break;
    }
    update_computer_machines();
    advance_motion_frame();
    update_particles();
}

void TObjLobbyMain::check_event_theme() {
    if (event_theme != get_theme_lobby_type()) {
        fade_state = FADE_STATE_FADE_OUT;
        fade_scale = 1.0f;
    }
}

void TObjLobbyMain::update_fade() {
    fade_scale -= 0.1f;
    if (fade_scale <= 0.0f) {
        fade_state = FADE_STATE_FADE_IN;
        fade_scale = 0.0f;
        resolve_theme_index();
        update_emitter_positions();
        animation_frame = 0.0f;
    }
}

void TObjLobbyMain::update_fade_in() {
    fade_scale += 0.1f;
    if (fade_scale >= 1.0f) {
        fade_state = FADE_STATE_SHOWN;
        fade_scale = 1.0f;
    }
}

void TObjLobbyMain::advance_motion_frame() {
    f32 last;
    s32 motion = lobby_main_model_motions[model_index];
    if (motion != 5) {
        last = (f32)get_bml_motion(model_resource, motion)->nbFrame - 1.0f;
        animation_frame += 1.0f;
        if (last < animation_frame) {
            animation_frame -= last;
        }
    }
}

void TObjLobbyMain::update_computer_machines() {
    if (computer_last_frame_tick != actor_frame_tick) {
        computer_last_frame_tick = actor_frame_tick;
        scroll_ginja_mesh_uvs(computer_screen_model, 1, 1, 10, 1);
        scroll_ginja_mesh_uvs(computer_screen_model_b, 0, -20, 26, 1);
        PPCSync();
    }
}

void TObjLobbyMain::render() {
    s16 index;
    s32 motion;
    if (lobby_texlist != 0 && update_object_view_visibility(view_range, model_radius) != 0) {
        push_matrix();
        post_translate_matrix(&position.x);
        rotate_matrix_y(NULL, rotation.y);
        if (fade_state != FADE_STATE_SHOWN) {
            scale_matrix(NULL, fade_scale, 1.0f, fade_scale);
        }
        set_texture_list(lobby_texlist);
        index = model_index;
        motion = lobby_main_model_motions[index];
        if (motion != 5) {
            draw_ginja_model_with_motion(get_bml_model(model_resource, model_index),
                                         get_bml_motion(model_resource, motion), animation_frame);
        } else {
            draw_ginja_object(get_bml_model(model_resource, index));
        }
        pop_matrix();
    }
}

void TObjLobbyMain::update_particles() {
    if (fade_state == FADE_STATE_SHOWN) {
        switch (model_index) {
        case 3:
            if (emitter0 != NULL) {
                emitter0->cancel_skip_next_run();
            }
            if (emitter1 != NULL) {
                emitter1->cancel_skip_next_run();
            }
            break;
        default:
            if (emitter0 != NULL) {
                emitter0->skip_next_run();
            }
            if (emitter1 != NULL) {
                emitter1->skip_next_run();
            }
            break;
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

void TObjLobbyMain::update_emitter_positions() {
    switch (model_index) {
    case 3:
        if (emitter0 != NULL) {
            Vec pos = { 0.0f, 0.0f, 18.0f };
            emitter0->set_param_ptr(546);
            push_matrix();
            set_matrix_identity(NULL);
            post_translate_matrix(&position.x);
            rotate_matrix_y(NULL, rotation.y);
            matrix_mult_vec(NULL, &pos, &pos);
            emitter0->set_position(&pos);
            pop_matrix();
        }
        if (emitter1 != NULL) {
            Vec pos = { 0.0f, 0.0f, -18.0f };
            emitter1->set_param_ptr(546);
            push_matrix();
            set_matrix_identity(NULL);
            post_translate_matrix(&position.x);
            rotate_matrix_y(NULL, rotation.y);
            matrix_mult_vec(NULL, &pos, &pos);
            emitter1->set_position(&pos);
            pop_matrix();
        }
        break;
    }
}

void TObjLobbyMain::set_mode_index_from_state() {
    switch (set_params[0]) {
    case 1:
        set_model_index = 1;
        return;
    case 2:
        set_model_index = 2;
        return;
    case 3:
        set_model_index = 3;
        return;
    case 4:
        set_model_index = 4;
        return;
    case 5:
        set_model_index = 5;
        return;
    case 6:
        set_model_index = 6;
        return;
    case 7:
        set_model_index = 7;
        return;
    case 8:
        set_model_index = 8;
        return;
    case 9:
        set_model_index = 9;
        return;
    default:
        set_model_index = 0;
        return;
    }
}

void TObjLobbyMain::resolve_theme_index() {
    event_theme = get_theme_lobby_type();
    switch (event_theme) {
    case LOBBY_EVENT_CHRISTMAS:
        model_index = 12;
        return;
    case LOBBY_EVENT_HALLOWEEN:
        model_index = 15;
        return;
    case LOBBY_EVENT_NEW_YEAR:
        model_index = 10;
        return;
    case LOBBY_EVENT_VALENTINE:
        model_index = 16;
        return;
    case LOBBY_EVENT_WHITE_DAY:
        model_index = 17;
        return;
    case LOBBY_EVENT_SAKURA:
        model_index = 11;
        return;
    case LOBBY_EVENT_EASTER:
        model_index = 14;
        return;
    case LOBBY_EVENT_WEDDING:
        model_index = 1;
        return;
    case LOBBY_EVENT_MOMIJI:
        model_index = 13;
        return;
    default:
        model_index = set_model_index;
        return;
    }
}

void TObjLobbyMain::demo_step() {}
