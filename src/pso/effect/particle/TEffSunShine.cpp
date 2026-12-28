#include "pso/effect/particle/ParticleDefinition.h"
#include "pso/render/render_util.h"
#include "pso/effect/particle/TEffSunShine.h"
#include "pso/system/NinjaTypes.h"
#include "types.h"
#include "pso/effect/TEffect.h"
#include "pso/render/TFadeBase.h"
#include "pso/system/vector.h"
#include "pso/effect/particle/TParticleBehaiv.h"
#include "pso/effect/particle/TParticleEmit.h"

#include "pso/effect/particle/TParticleCtrl.h"
#include "pso/ui/window/TWindowSubStatusDisp.h"
#include <ginja/ScreenQuadDraw.h>
#include <ginja/TextureState.h>
#include "pso/player/TObjPlayer.h"
#include "pso/object/base/TObjMotion.h"
#include "pso/system/task/TObject.h"
#include "pso/system/task/TMainTask.h"
#include "pso/object/base/TObjAction.h"
#include <ginja/MatrixStack.h>
#include <ginja/MatrixReflect.h>
#include "pso/network/client_id.h"
#include "pso/map/CsnQuery.h"
#include <ginja/DebugFont.h>
#include <ginja/MatrixOps.h>
#include <ginja/MatrixStack.h>
#include "pso/player/PlayerSlots.h"
#include "pso/camera/TCameraCtrl.h"
#include <ginja/MatrixVector.h>
#include "pso/effect/sprite/TQuadSprite.h"
#include "pso/system/scene/OfflineGameScene.h"

s32 sun_shine_enabled = 1;

TEffSunShine::TEffSunShine(ObjectSetData *set_data, TObject *parent) : TObjBase(parent) {
    apply_object_set_data(set_data);
    alpha = 225.0f;
    sun_shine_enabled = 1;
}

TEffSunShine::~TEffSunShine() {}

void TEffSunShine::run_task() {
    Vec forward;
    Vec to_glare;
    f32 strength;
    f32 alignment;
    if (camera_ctrl_instance != NULL) {
        to_glare.x = position.x - camera_ctrl_instance->pos.x;
        to_glare.y = 0.0f;
        to_glare.z = position.z - camera_ctrl_instance->pos.z;
        if (vec_squared_length(&to_glare) != 0.0f) {
            normalize_vector(&to_glare);
        }
        push_matrix_from(identity_matrix);
        Vec ahead = { 0.0f, 0.0f, -1.0f };
        rotate_matrix_y(0, camera_ctrl_instance->yaw);
        rotate_vector_by_matrix(0, &ahead, &forward);
        pop_matrix();
        facing = vec3_dot(&forward, &to_glare);
        alignment = fabs_float(facing);
        if (facing >= 0.0f) {
            strength = fabs_float(1.0f - alignment);
            if (strength > 0.6f) {
                strength = 0.6f;
            }
        } else {
            strength = 0.0f;
        }
        glare_size = __fmadds(50.0f, strength, 25.0f);
        Vec eye = camera_ctrl_instance->pos;
        if (csnVector(&eye, &position, 0x100) != 0) {
            occluded = 1;
        } else {
            occluded = 0;
        }
    }
}

void TEffSunShine::render() {
    NJS_COLOR color;
    QuadSpriteRect quad;
    f32 limit;
    f32 v;
    f32 size;
    f32 w;
    f32 h;

    limit = 225.0f;
    if (sun_shine_enabled == 0) {
        return;
    }
    if (occluded != 0) {
        limit = 50.0f;
    }
    if (alpha < limit) {
        v = 3.0f + alpha;
        alpha = v < 0.0f ? 0.0f : (v < limit ? v : limit);
    } else {
        v = alpha - 3.0f;
        alpha = v < limit ? limit : (v < 255.0f ? v : 255.0f);
    }
    begin_effect_render();
    if (facing > 0.0f) {
        project_world_to_screen(0, &position, screen_position);
        if (screen_position[0] > 650.0f) {
            screen_position[0] = 650.0f;
        }
        if (screen_position[0] < -10.0f) {
            screen_position[0] = -10.0f;
        }
        if (screen_position[1] > 490.0f) {
            screen_position[1] = 490.0f;
        }
        if (screen_position[1] < -10.0f) {
            screen_position[1] = -10.0f;
        }
    }
    set_additive_blend();
    begin_screen_draw(1);
    set_texture_list(reinterpret_cast<NJS_TEXLIST *>(particle_definitions[31].texlist));
    set_draw_texture_and_color(particle_definitions[31].texture, -1);
    if (facing < 0.0f) {
        color.argb.a = 0;
    } else if (facing <= 0.5f) {
        v = facing * (2.5f * alpha);
        color.argb.a = v < 0.0f ? 0.0f : (v < 255.0f ? v : 255.0f);
    } else {
        color.argb.a = alpha;
    }
    if (scale.x < 0.0f) {
        color.argb.r = 0x80;
        color.argb.g = 0x80;
        color.argb.b = 0x80;
    } else if (scale.x >= 10.0f) {
        color.argb.r = 0x55;
        color.argb.g = 0x23;
        color.argb.b = 0;
    } else {
        color.argb.r = 0xFF;
        color.argb.g = 0x80;
        color.argb.b = 0x40;
    }
    w = particle_definitions[31].width;
    h = particle_definitions[31].height;
    size = 0.5f * glare_size;
    w *= size;
    h *= size;
    quad.x0 = screen_position[0] - w;
    quad.x1 = screen_position[0] + w;
    quad.y0 = screen_position[1] - h;
    quad.y1 = screen_position[1] + h;
    quad.u0 = 0.0f;
    quad.v0 = 0.0f;
    quad.u1 = 1.0f;
    quad.v1 = 1.0f;
    set_constant_material_color(color.color);
    draw_textured_quad_at_depth(&quad.x0, 0.1f);
    end_screen_draw();
    end_effect_render();
}

TObjBase *TEffSunShine::create(ObjectSetData *set_data) {
    if (is_split_screen()) {
        return NULL;
    }
    return new TEffSunShine(set_data, tl_particle);
}

TObjBase *TEffSunShineCollision::create(ObjectSetData *set_data) {
    if (is_split_screen()) {
        return NULL;
    }
    return new TEffSunShineCollision(set_data, tl_particle);
}

TEffSunShineCollision::TEffSunShineCollision(ObjectSetData *set_data, TObject *parent) : TObjBase(parent) {
    apply_object_set_data(set_data);
}

TEffSunShineCollision::~TEffSunShineCollision() {}

void TEffSunShineCollision::run_task() {
    TObjPlayer *player = get_player_by_client_id(local_client_id);
    if (player != NULL && horizontal_distance_squared(&player->position, &position) < 400.0f) {
        if (scale.x > 0.0f) {
            sun_shine_enabled = 1;
            return;
        }
        sun_shine_enabled = 0;
    }
}

void TEffSunShineCollision::render() {
    if (check_demo_mode()) {
        NJS_ARGB color = { 0.5f, 0.0f, 1.0f, 1.0f };
        debug_draw_sphere(&position, &color, 40.0f);
    }
}
