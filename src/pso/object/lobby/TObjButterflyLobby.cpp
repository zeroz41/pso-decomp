#include "pso/system/BmlAccessors.h"
#include "pso/system/BmlResourceLoader.h"
#include "pso/system/BmlResource.h"
#include <ginja/ModelDrawContext.h>
#include "types.h"
#include "pso/object/lobby/TObjButterflyLobby.h"
#include "pso/object/lobby/LobbyThemeFade.h"
#include <ginja/MatrixStack.h>
#include "pso/system/vector.h"

#include "pso/network/TLobby.h"
#include <ginja/TextureState.h>
#include "pso/player/TObjPlayer.h"
#include "pso/object/base/TObjMotion.h"
#include "pso/object/lobby/TLobbyEventTheme.h"
#include "pso/system/BmlResourceDescriptor.h"
#include <ginja/MatrixReflect.h>
#include <ginja/AngleLookup.h>
#include <stdlib.h>
#include "pso/system/task/TObject.h"
#include "pso/system/task/TMainTask.h"
#include "pso/map/CsnQuery.h"
#include <ginja/MatrixVector.h>
#include <ginja/MatrixOps.h>
#include <ginja/MatrixStack.h>
#include "AngleUnits.h"
#include "fused.h"

const char *bm_butterfly_lobby_model_names[3] = { "lobby_chou00_bule.gj", "lobby_chou01_red.gj", NULL };
const char *bm_butterfly_lobby_motion_names[2] = { "lobby_chou00_bule.njm", NULL };
BmlResourceDescriptor bm_butterfly_lobby_resource_descriptor = {
    "bm_butterfly_lobby.bml", bm_butterfly_lobby_model_names, bm_butterfly_lobby_motion_names, 2, 1,
};
/* inferred: TObject name the constructor stores */
const char *butterfly_lobby_name = "TObjButterflyLobby";

BmlResource *lobby_butterfly_bml_resource;

void load_lobby_butterfly_bml_resource(void) {
    lobby_butterfly_bml_resource = new BmlResource(1, &bm_butterfly_lobby_resource_descriptor, 0, 0, NULL);
}

void TObjButterflyLobby::destroy_instance() {
    if (lobby_butterfly_bml_resource != NULL) {
        delete lobby_butterfly_bml_resource;
        lobby_butterfly_bml_resource = NULL;
    }
}

void *TObjButterflyLobby::create(ObjectSetData *set_data) {
    return new TObjButterflyLobby(tl_05, set_data);
}

TObjButterflyLobby::TObjButterflyLobby(TObject *parent, ObjectSetData *set_data) : TObjBase(parent) {
    m_name = butterfly_lobby_name;
    VecCopy(&position, &set_data->position);
    copy_xyz(&rotation, set_data->rotation);
    VecCopy(&scale, &set_data->scale);
    if (is_lobby_event_active()) {
        appear_state = LOBBY_FADE_HIDDEN;
    } else {
        appear_state = LOBBY_FADE_SHOWN;
    }
    appear_scale = 1.0f;
    if (set_data->set_params[0] < 1) {
        lobby_model = get_bml_model(lobby_butterfly_bml_resource, 0);
        model_textures = get_bml_texlist(lobby_butterfly_bml_resource, 0);
    } else {
        lobby_model = get_bml_model(lobby_butterfly_bml_resource, 1);
        model_textures = get_bml_texlist(lobby_butterfly_bml_resource, 1);
    }
    init_params();
}

TObjButterflyLobby::~TObjButterflyLobby() {}

#define FRND() ((1.0f / 32768.0f) * (f32)rand())
#pragma fp_contract on

void TObjButterflyLobby::run_task() {
    f32 base;
    update_fade();
    base = __fmadds(3.2f, sin_table_lookup(this->bob_phase), this->hover_origin.y);
    if (this->rising == 0) {
        this->lift = 5.0f * (base - this->position.y);
        if (this->lift < -4.0f) {
            this->lift = -4.0f;
        } else if (this->lift > 4.0f) {
            this->lift = 4.0f;
        }
        this->animation_speed = FUSED_MUL_ADD(2.0f, (0.01f * this->lift), 0.3f);
        this->velocity.y = __fmadds(0.1f, 0.027f * this->lift, this->velocity.y);
        this->animation_frame += this->animation_speed;
        if (this->animation_frame > 5.0f) {
            this->animation_frame = 0.0f;
        }
    } else {
        this->lift = -7.0f * (base - this->position.y);
        if (this->lift < 0.1f) {
            this->lift = 0.1f;
        } else if (this->lift > 4.0f) {
            this->lift = 4.0f;
        }
        this->animation_speed = __fmadds(2.0f, 0.1f * this->lift, 0.32f);
        this->velocity.y = __fnmsubs(0.5f, 0.027f * this->lift, this->velocity.y);
        this->velocity.y -= 0.027f;
        this->animation_frame += this->animation_speed;
        if (this->animation_frame > 5.0f) {
            this->animation_frame = 0.0f;
            this->rising = 0;
        }
    }
    switch (this->flight_state) {
    case LOBBY_BUTTERFLY_HOVER:
        this->velocity.x *= 0.8f;
        this->velocity.z *= 0.8f;
        break;
    case LOBBY_BUTTERFLY_DRIFT:
        if (this->rising == 0) {
            Vec in;
            Vec out;
            in.x = 2.0f * (0.0015f * __fmsubs(2.0f, FRND(), 1.0f));
            in.y = 0.0f;
            in.z = __fmadds(2.0f, 0.0015f * FRND(), 0.05f);
            push_matrix_from(identity_matrix);
            rotate_matrix_y(0, this->rotation.y);
            rotate_vector_by_matrix(0, &in, &out);
            pop_matrices(1);
            this->velocity.x += out.x;
            this->velocity.z += out.z;
            this->velocity.x *= 0.72f;
            this->velocity.z *= 0.72f;
        } else {
            this->velocity.x *= 0.85f;
            this->velocity.z *= 0.85f;
        }
        break;
    case LOBBY_BUTTERFLY_TURN:
        if (this->turn_dir == 0) {
            this->rotation.y += __fmadds(200.0f, FRND(), 200.0f);
        } else {
            this->rotation.y -= __fmadds(200.0f, FRND(), 200.0f);
        }
        if (this->rising == 0) {
            Vec in;
            Vec out;
            in.x = 2.0f * (0.025f * __fmsubs(2.0f, FRND(), 1.0f));
            in.y = 0.0f;
            in.z = __fmadds(2.0f, 0.025f * FRND(), 0.05f);
            push_matrix_from(identity_matrix);
            rotate_matrix_y(0, this->rotation.y);
            rotate_vector_by_matrix(0, &in, &out);
            pop_matrices(1);
            this->velocity.x += out.x;
            this->velocity.z += out.z;
            this->velocity.x *= 0.85f;
            this->velocity.z *= 0.85f;
        } else {
            this->velocity.x *= 0.75f;
            this->velocity.z *= 0.75f;
        }
        break;
    }
    {
        Vec p;
        VecCopy(&p, &this->position);
        p.y += this->velocity.y;
        if (csnVector(&this->position, &p, -1) == 0) {
            VecCopy(&this->position, &p);
        } else {
            this->hover_origin.y = this->position.y;
            if (this->velocity.y < 0.0f) {
                this->hover_origin.y += 10.0f;
            } else {
                this->hover_origin.y -= 10.0f;
            }
        }
        p.x += this->velocity.x;
        if (csnVector(&this->position, &p, -1) == 0) {
            VecCopy(&this->position, &p);
        }
        p.z += this->velocity.z;
        if (csnVector(&this->position, &p, -1) == 0) {
            VecCopy(&this->position, &p);
        }
    }
    if (this->position.y > 12.0f + base) {
        this->position.y = 12.0f + base;
    } else if (this->position.y < base - 6.0f) {
        this->position.y = base - 6.0f;
    }
    if (this->state_timer != 0) {
        this->state_timer--;
    } else {
        switch (this->flight_state) {
        case LOBBY_BUTTERFLY_HOVER:
            this->flight_state = LOBBY_BUTTERFLY_DRIFT;
            this->state_timer = __fmadds(2.0f, 20.0f * FRND(), 20.0f);
            break;
        case LOBBY_BUTTERFLY_DRIFT:
            if (FRND() < 0.5f) {
                this->flight_state = LOBBY_BUTTERFLY_TURN;
                this->state_timer = __fmadds(50.0f, FRND(), 50.0f);
                if (FRND() < 0.5f) {
                    this->turn_dir = 0;
                } else {
                    this->turn_dir = 1;
                }
            } else {
                this->flight_state = LOBBY_BUTTERFLY_HOVER;
                this->state_timer = __fmadds(30.0f, FRND(), 30.0f);
            }
            break;
        case LOBBY_BUTTERFLY_TURN:
            if (FRND() < 0.4f) {
                this->flight_state = LOBBY_BUTTERFLY_TURN;
                this->state_timer = __fmadds(50.0f, FRND(), 50.0f);
                if (FRND() < 0.5f) {
                    this->turn_dir = 0;
                } else {
                    this->turn_dir = 1;
                }
            } else {
                this->flight_state = LOBBY_BUTTERFLY_DRIFT;
                this->state_timer = __fmadds(2.0f, 30.0f * FRND(), 30.0f);
            }
            break;
        }
    }
    this->bob_phase += (s32)FUSED_MUL_ADD(40.0f, FRND(), 160.0f);
}

#pragma fp_contract reset

void TObjButterflyLobby::update_fade() {
    switch (appear_state) {
    case LOBBY_FADE_HIDDEN:
        if (TLobbyEventTheme::ended() != 0) {
            appear_state = LOBBY_FADE_IN;
        }
        break;
    case LOBBY_FADE_IN:
        appear_scale += 0.1f;
        if (appear_scale >= 1.0f) {
            appear_scale = 1.0f;
            appear_state = LOBBY_FADE_SHOWN;
        }
        break;
    case LOBBY_FADE_OUT:
        appear_scale -= 0.1f;
        if (appear_scale <= 0.0f) {
            appear_scale = 0.0f;
            appear_state = LOBBY_FADE_HIDDEN;
        }
        break;
    case LOBBY_FADE_SHOWN:
    default:
        if (TLobbyEventTheme::started() != 0) {
            appear_state = LOBBY_FADE_OUT;
        }
        break;
    }
}

void TObjButterflyLobby::render() {
    if ((this->update_object_view_visibility(400.0f, 20.0f) != 0) && ((s32)this->appear_state != LOBBY_FADE_HIDDEN)) {
        set_texture_list(this->model_textures);
        draw_butterfly();
    }
}

void TObjButterflyLobby::init_params() {
    VecCopy(&this->hover_origin, &this->position);
    this->velocity.x = 0.0f;
    this->velocity.y = 0.0f;
    this->velocity.z = 0.0f;
    animation_frame = (0.5f * ((1.0f / 32768.0f) * (f32)rand()));
    this->lift = 0.0f;
    this->flight_state = LOBBY_BUTTERFLY_HOVER;
    this->rising = 0;
    this->state_timer = 30;
    this->bob_phase = 0;
}

void TObjButterflyLobby::draw_butterfly() {
    f32 size;

    push_matrix();
    post_translate_matrix(&position.x);
    rotate_matrix_y(0, rotation.y);
    rotate_matrix_x(0, -ANGLE_DEGREES(45));
    if ((s32)appear_state != LOBBY_FADE_SHOWN) {
        size = appear_scale;
        scale_matrix(0, size, size, size);
    }
    draw_ginja_model_with_motion(lobby_model, get_bml_motion(lobby_butterfly_bml_resource, 0), animation_frame);
    pop_matrix();
}
