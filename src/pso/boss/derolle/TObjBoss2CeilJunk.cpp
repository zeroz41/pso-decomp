#include "pso/system/vector.h"
#include "types.h"
#include "pso/boss/derolle/TObjBoss2CeilJunk.h"
#include "pso/boss/derolle/Boss2CommonResource.h"
#include "pso/boss/derolle/TBoss2BreakUp.h"
#include "pso/system/BmlResource.h"
#include "pso/render/MaterialColorFade.h"
#include "pso/boss/dragon/TObjBoss1MokoHill.h"
#include <ginja/ChunkMaterialState.h>
#include <ginja/GinjaMaterial.h>
#include <ginja/MatrixStack.h>
#include <ginja/ProjectedStripDraw.h>

#include "pso/boss/derolle/TObjBoss2Tunnel.h"
#include "pso/boss/derolle/TBoss2DeRolLe.h"
#include "pso/enemy/dd/TObjEneDD.h"
#include "pso/camera/TCameraCtrl.h"
#include "pso/network/TLobby.h"
#include <ginja/TextureState.h>
#include "pso/player/TObjPlayer.h"
#include <ginja/MatrixReflect.h>
#include "pso/system/SoundEffect.h"
#include "pso/object/base/TObjCharaHelpers.h"
#include <ginja/AngleLookup.h>
#include <stdlib.h>
#include "pso/system/task/TObject.h"
#include "pso/system/task/TMainTask.h"
#include <ginja/MatrixStack.h>
#include <ginja/MatrixOps.h>
#include <ginja/MatrixTransforms.h>
#include "pso/render/model_render_state.h"
#include "pso/boss/derolle/RandomAngle.h"

const s32 boss2_ceil_junk_model_index_table[6] = { 0, 1, 2, 4, 3, 5 };
const f32 TObjBoss2CeilJunk::height_offset_table[6] = { 10.0f, 10.0f, 7.0f, 3.0f, 10.0f, 6.0f };
const f32 TObjBoss2CeilJunk::radius_table[6] = { 15.0f, 15.0f, 10.5f, 15.0f, 0.45000002f, 1.2f };
const char *TObjBoss2CeilJunk::name = "TObjBoss2CeilJunk";
const NJS_ARGB boss2_ceil_junk_render_color = { 0.0f, 0.0f, 0.0f, 0.0f };

// The surface the junk splashes into: the De Rol Le arena's water level.
const f32 boss2_ceil_junk_water_level = boss2_water_level;

TObjBoss2CeilJunk *TObjBoss2CeilJunk::create(const Vec *position) {
    return new TObjBoss2CeilJunk(tl_05, position);
}

#pragma push
#pragma opt_dead_assignments off

TObjBoss2CeilJunk::TObjBoss2CeilJunk(TObject *parent, const Vec *position) : TObjBase(parent) {
    static const f32 ceil_junk_kind_count = 6.0f;
    const volatile f32 *scale;
    f32 fraction;
    f32 random;
    m_name = TObjBoss2CeilJunk::name;
    VecCopy(&this->position, position);
    random = (f32)rand();
    fraction = (1.0f / 32768.0f) * random;
    scale = &ceil_junk_kind_count;
    kind = (s32)(*scale * fraction);
    if (TObjBoss2Tunnel::spawn_effect(&this->position, &prev_position, &ground_normal) == 0) {
        state = DE_ROL_LE_CEIL_JUNK_FALLING_INTO_WATER;
    } else {
        state = DE_ROL_LE_CEIL_JUNK_FALLING_ONTO_GROUND;
        home_position.y = prev_position.y + TObjBoss2CeilJunk::height_offset_table[kind];
    }
    rotation.y = random_angle();
    rotation.x = (s32)(4096.0f * rand_signed_unit());
    velocity.x = 0.0f;
    velocity.y = 0.0f;
    velocity.z = 0.0f;
    fade_timer = 0;
    alpha = 1.0f;
}

#pragma pop

TObjBoss2CeilJunk::~TObjBoss2CeilJunk() {}

void TObjBoss2CeilJunk::run_task() {
    Vec p;
    Vec d;
    s32 id;
    s32 hit;
    s32 n;
    TObjPlayer *pl;
    s32 i;
    f32 top;
    f32 bottom;
    f32 rad;
    f32 h;
    switch (state) {
    case DE_ROL_LE_CEIL_JUNK_FALLING_INTO_WATER:
        velocity.y += -0.3f;
        if (velocity.y < -10.0f) {
            velocity.y = -10.0f;
        }
        position.y += velocity.y;
        if (position.y <= boss2_ceil_junk_water_level) {
            state = DE_ROL_LE_CEIL_JUNK_SINKING;
            VecCopy(&p, &position);
            switch (kind) {
            case 0:
            case 1:
            case 3:
                id = 0x170;
                break;
            case 2:
            case 4:
            case 5:
                id = 0x171;
                p.y += 5.0f;
                break;
            }
            TObjBoss2CeilJunk::create_particle(&p, id);
        }
        break;
    case DE_ROL_LE_CEIL_JUNK_SINKING:
        position.y -= 3.0f;
        if (position.y < (-50.0f)) {
            queue_destruction();
        }
        break;
    case DE_ROL_LE_CEIL_JUNK_FALLING_ONTO_GROUND:
        velocity.y += -0.3f;
        if (velocity.y < -10.0f) {
            velocity.y = -10.0f;
        }
        position.y += velocity.y;
        if (position.y - home_position.y < 30.0f) {
            hit = 0;
            n = TLobby::get_game_mode();
            top = position.y - velocity.y;
            bottom = position.y - TObjBoss2CeilJunk::height_offset_table[kind];
            rad = 10.0f + TObjBoss2CeilJunk::radius_table[kind];
            for (i = 0; i < n; i++) {
                pl = TObjPlayer::get_player_data(i);
                if (pl->is_valid_target()) {
                    h = pl->base_stats.proportions + pl->position.y;
                    if (top > h && bottom < h) {
                        VecCopy(&d, &pl->position);
                        subtract_vector(&d, &position);
                        if (normalize_vector_xz(&d) < rad) {
                            hit = 1;
                            TBoss2DeRolLe::forward_switch_phase_stats((TObjChara *)pl);
                        }
                    }
                }
            }
            if (position.y <= home_position.y) {
                position.y = home_position.y;
                hit = 1;
                TObjBoss2CeilJunk::create_particle(&position, 352);
            }
            if (hit != 0) {
                velocity.y *= -0.5f;
                velocity.x = 2.0f * sin_table_lookup(rotation.y);
                velocity.z = 2.0f * cos_table_lookup(rotation.y);
                state = DE_ROL_LE_CEIL_JUNK_BOUNCING_AWAY;
                play_sound_effect(0x4003A801, &position, 0, 0);
                TCameraCtrl::set_shake_preset(CAMERA_SHAKE_LIGHT);
            }
        }
        break;
    case DE_ROL_LE_CEIL_JUNK_BOUNCING_AWAY:
        velocity.y += -0.3f;
        if (velocity.y < -10.0f) {
            velocity.y = -10.0f;
        }
        rotation.x += 0x1323;
        vec3_add_to(&position, &velocity);
        fade_timer++;
        if (fade_timer >= 10) {
            alpha -= 0.04f;
            if (alpha <= 0.0f) {
                alpha = 0.0f;
                queue_destruction();
            }
        }
        break;
    }
}

void TObjBoss2CeilJunk::render() {
    float shadow_scale;
    if (state == DE_ROL_LE_CEIL_JUNK_FALLING_ONTO_GROUND) {
        Vec s;
        f32 t = TObjBoss2CeilJunk::radius_table[kind];
        shadow_scale = 0.2f * t;
        s.y = 1.0f;
        s.x = (s.z = shadow_scale);
        TObjEneDD::draw_oriented_shadow(&prev_position, &ground_normal, 0, &s);
    }
    saved_model_render_flags = model_render_flags;
    if (alpha < 1.0f) {
        model_render_flags = saved_model_render_flags | 0x8820;
        {
            NJS_ARGB c = boss2_ceil_junk_render_color;
            c.a = -1.0f + alpha;
            set_constant_material(&c);
        }
        set_chunk_material_override_pair(NJD_FST_MASK, NJD_FST_UA);
        set_chunk_blend(0x2500);
    }
    push_matrix();
    set_texture_list(boss2_common_texture_list);
    post_translate_matrix(&position.x);
    rotate_matrix_y(0, this->rotation.y);
    rotate_matrix_x(0, this->rotation.x);
    draw_ginja_object(boss2_common_resource->models[boss2_ceil_junk_model_index_table[kind]].model);
    pop_matrix();
    model_render_flags = saved_model_render_flags;
    set_chunk_material_override_pair(NJD_FST_MASK, 0);
}
