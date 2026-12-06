#include "types.h"
#include "pso/object/lobby/TObjTreeLobby.h"
#include "pso/object/lobby/LobbyThemeFade.h"
#include "pso/quest/TQuestDamageTask.h"
#include "pso/system/task/TMainTask.h"
#include "pso/effect/particle/TParticleCtrl.h"
#include "pso/network/TLobby.h"
#include <ginja/TextureState.h>
#include "pso/player/TObjPlayer.h"
#include "pso/player/PlayerCommands.h"
#include "pso/system/BmlResource.h"
#include "pso/system/BmlResourceDescriptor.h"
#include <ginja/GinjaMaterial.h>
#include <ginja/MatrixOps.h>
#include <ginja/MatrixStack.h>
#include <ginja/MatrixReflect.h>
#include "pso/object/lobby/TLobbyEventTheme.h"
#include "pso/player/PlayerSlots.h"
#include "pso/object/base/AttackKind.h"

__declspec(section ".sdata") const char *bm_obj_lobby_tree_motion_names[1] = { NULL };
__declspec(section ".data") const char *bm_obj_lobby_tree_model_names[2] = { "lobby_yukieda_hachi.gj", NULL };
BmlResourceDescriptor bm_obj_lobby_tree_resource_descriptor = { "bm_obj_lobby_tree.bml", bm_obj_lobby_tree_model_names,
                                                                bm_obj_lobby_tree_motion_names, 1, 0 };
const char *obj_tree_lobby_class_name = "TObjTreeLobby";
BmlResource *TObjTreeLobby::model_resource;
NJS_TEXLIST *TObjTreeLobby::lobby_texlist;

TQuestDamageTask::TQuestDamageTask(u16 client_id, TObject *parent, f32 damage) : TObject(parent) {
    this->damage = damage;
    this->client_id = client_id;
}

TQuestDamageTask::~TQuestDamageTask() {}

void TQuestDamageTask::run_task() {
    TObjPlayer *player = get_player_by_client_id(client_id);
    if (player != NULL) {
        DirectAttackPayload attack;
        attack.kind = ATTACK_KIND_FIXED_DAMAGE;
        attack.power = damage;
        player->receive_direct_attack(player, attack, NULL, -1, -1);
        queue_destruction();
    }
}

TObjTreeLobby::TObjTreeLobby(TObject *parent, ObjectSetData *set_data) : TObjMapObject(parent) {
    m_name = obj_tree_lobby_class_name;
    apply_object_set_data(set_data);
    if (is_lobby_event_active()) {
        fade_state = LOBBY_FADE_HIDDEN;
    } else {
        fade_state = LOBBY_FADE_SHOWN;
    }
    fade_scale = 1.0f;
    model = model_resource->models->model;
    texlist = lobby_texlist;
}

TObjTreeLobby::~TObjTreeLobby() {}

void TObjTreeLobby::load_resources() {
    model_resource = new BmlResource(5, &bm_obj_lobby_tree_resource_descriptor, 0, 0, NULL);
    lobby_texlist = get_lobby_main_texlist();
}

void TObjTreeLobby::free_resources() {
    if (model_resource != NULL) {
        delete (BmlResource *)model_resource;
        model_resource = NULL;
    }
}

TObjBase *TObjTreeLobby::create(ObjectSetData *set_data) {
    return new TObjTreeLobby(tl_05, set_data);
}

void TObjTreeLobby::run_task() {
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
}

void TObjTreeLobby::render() {
    if (fade_state != LOBBY_FADE_HIDDEN) {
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
