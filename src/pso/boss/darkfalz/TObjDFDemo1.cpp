#include "pso/system/BmlAccessors.h"
#include "pso/effect/particle/ParticleFactory.h"
#include "types.h"
#include "pso/boss/darkfalz/TObjDFDemo1.h"
#include "pso/effect/particle/TParticleCtrl.h"
#include "pso/boss/darkfalz/TBoss4DarkFalz.h"
#include "pso/boss/darkfalz/TBoss4Uro.h"
#include "pso/render/ScreenSpriteDraw.h"
#include <ginja/AngleLookup.h>
#include "pso/camera/CameraHelpers.h"
#include "pso/camera/TCameraCtrl.h"
#include <ginja/TextureState.h>
#include "pso/player/TObjPlayer.h"
#include <ginja/ChunkModelDraw.h>
#include "pso/system/BmlResource.h"
#include <ginja/MatrixOps.h>
#include <ginja/MatrixStack.h>
#include "pso/render/NinjaUtil.h"
#include "pso/system/PadRumble.h"
#include "pso/system/SoundEffect.h"
#include "pso/system/vector.h"
#include <ginja/MatrixReflect.h>

// TBoss4Type1's body models and TBoss4Zanzo's model table.
#include "pso/render/model_render_state.h"
#include "pso/boss/darkfalz/TBoss4Type2.h"
#include "pso/boss/darkfalz/TBoss4Type1.h"
#include "pso/boss/darkfalz/TBoss4Zanzo.h"
#include "ArrayCount.h"
#include "AngleUnits.h"
// Defined after the constructor: it follows the constructor's angle template in .rodata.
extern const ModelNodeSpec df_demo1_strip_specs[6];

const char *TObjDFDemo1::name = "TObjDFDemo1";
DFDemo1Emitter df_demo1_emitters[4] = {
    { 324, 44, 124, { 130.0f, 10.0f, 0.0f } },
    { 324, 44, 124, { 0.0f, 10.0f, 130.0f } },
    { 324, 44, 124, { -130.0f, 10.0f, 0.0f } },
    { 335, 144, 170, { 0.0f, 40.0f, 0.0f } },
};
// The motions of the body models and of the zanzo models.
s32 df_demo1_body_motion_ids[6] = { 80, 78, 27, 27, 27, 26 };
s32 df_demo1_zanzo_motion_ids[2] = { 29, 28 };
CameraPlayback df_demo1_camera_playback = { 0, 2, 0, 0.0f, 0.5f };
DFDemo1NodeColor df_demo1_node_colors[3] = { { 0, 2, 5 }, { 1, 6, 5 }, { 1, 105, 3 } };

TObjDFDemo1 *TObjDFDemo1::create(TObject *parent, const Vec *pos, s32 angle) {
    return new TObjDFDemo1(parent, pos, angle);
}

TObjDFDemo1::TObjDFDemo1(TObject *parent, const Vec *pos, s32 angle) : TObjBase(parent) {
    BmlResource *res;
    s32 i;
    m_name = TObjDFDemo1::name;
    VecCopy(&this->pos, pos);
    this->angle = angle;
    res = TBoss4DarkFalz::get_dat_resource();
    for (i = 0; i < ARRAY_COUNT(body_parts); i++) {
        int id = boss4_type1_model_ids[i];
        body_parts[i].model = get_bml_model(res, id);
        body_parts[i].texlist = get_bml_texlist(res, id);
        body_parts[i].motion = get_bml_motion(res, df_demo1_body_motion_ids[i]);
    }
    for (i = 0; i < ARRAY_COUNT(zanzo_parts); i++) {
        int id = boss4_zanzo_bml_index_table[i];
        zanzo_parts[i].model = get_bml_model(res, id);
        zanzo_parts[i].texlist = get_bml_texlist(res, id);
        zanzo_parts[i].motion = get_bml_motion(res, df_demo1_zanzo_motion_ids[i]);
    }
    frame = -0.5f;
    for (s32 j = 0; j < ARRAY_COUNT(particle_emitters); j++) {
        particle_emitters[j] = NULL;
    }
    activate_camera_mode(CAMERA_MODE_SCRIPTED);
    {
        Angle3 angles = { 0, this->angle, 0 };
        set_scripted_camera_origin(&this->pos, &this->pos, &angles);
    }
    df_demo1_camera_playback.play(ANGLE_DEGREES(90));
    play_sound_effect(0x4003A324, &position, 0, 1);
    scroll = 0.0f;
    strips.init(df_demo1_strip_specs, ARRAY_COUNT(df_demo1_strip_specs));
    timer = 0;
}

// The nodes ModelNodeTables::init builds the strips on.
const ModelNodeSpec df_demo1_strip_specs[6] = {
    { 11, 3, 0 }, { 10, 5, 0 }, { 10, 96, 0 }, { 10, 99, 0 }, { 10, 101, 0 }, { 10, 104, 0 },
};

TObjDFDemo1::~TObjDFDemo1() {
    s32 i;
    strips.destroy();
    for (i = 0; i < ARRAY_COUNT(particle_emitters); i++) {
        if (particle_emitters[i] != NULL) {
            TParticleCtrl::release(particle_emitters[i]);
            particle_emitters[i] = NULL;
        }
    }
    restore_player_cameras();
}

void TObjDFDemo1::run_task() {
    DFDemo1Emitter *e;
    s32 i;
    for (i = 0; i < ARRAY_COUNT(df_demo1_emitters); i++) {
        e = &df_demo1_emitters[i];
        if (timer >= e->end) {
            if (particle_emitters[i] != NULL) {
                TParticleCtrl::release(particle_emitters[i]);
                particle_emitters[i] = NULL;
            }
        } else if (timer >= e->start) {
            if (particle_emitters[i] == NULL) {
                f32 s = sin_table_lookup(-angle);
                f32 c = cos_table_lookup(-angle);
                Vec p;
                p.x = __fmadds(c, e->offset.x, s * e->offset.z);
                p.z = __fmadds(-s, e->offset.x, c * e->offset.z);
                p.y = e->offset.y;
                vec3_add_to(&p, &pos);
                particle_emitters[i] = create_particle_emitter(&p, df_demo1_emitters[i].effect);
                if (particle_emitters[i] != NULL) {
                    particle_emitters[i]->set_flags(PARTICLE_FLAG_ANY_DISTANCE);
                }
            }
        }
    }
    if (timer >= 70 && timer <= 130) {
        TParticleCtrl *fx = spawn_particle_effect(&pos, 334);
        if (fx != NULL) {
            fx->set_flags(PARTICLE_FLAG_ANY_DISTANCE);
        }
    }
    if (timer == 70 || timer == 44) {
        start_pad_rumble_all(0xC0, 15);
    }
    if (timer == 124) {
        play_sound_effect(0x4003AA26, &pos, 0, 1);
    }
    if ((frame += 0.5f) > 149.0f) {
        frame = 149.0f;
    }
    if ((scroll += 1.0f / 45.0f) >= 1.0f) {
        scroll -= 1.0f;
    }
    strips.scroll_strips();
    if (++timer >= 300) {
        queue_destruction();
    }
}

void TObjDFDemo1::render() {
    draw_fading_model();
    draw_zanzo_parts();
}

void TObjDFDemo1::draw_fading_model() {
    f32 max;
    f32 alpha;
    f32 f;
    s32 i;
    alpha = 1.0f;
    if (timer >= 136) {
        return;
    }
    if (timer > 124) {
        alpha = (f32)(136 - timer) / 12.0f;
    }
    if (alpha < 1.0f) {
        begin_alpha_blend(alpha);
    }
    push_matrix();
    set_motion_packed_rotation();
    post_translate_matrix(&pos.x);
    rotate_matrix_y(NULL, angle);
    max = 30.0f;
    for (i = 0; i < ARRAY_COUNT(body_parts); i++) {
        set_texture_list(body_parts[i].texlist);
        f = frame;
        switch (i) {
        case 0:
        case 1:
            if (f > max) {
                f = max;
            }
            break;
        }
        draw_model_motion(body_parts[i].model, body_parts[i].motion, f);
    }
    clear_motion_packed_rotation();
    pop_matrix();
    if (alpha < 1.0f) {
        end_alpha_blend();
    }
}

void TObjDFDemo1::draw_zanzo_parts() {
    f32 alpha;
    s32 i;
    s16 *col;
    f32 f;
    DFDemo1NodeColor *e;
    s32 j;
    alpha = 1.0f;
    if (timer <= 124) {
        return;
    }
    if (timer < 136) {
        alpha = (timer - 124) / 12.0f;
    }
    col = find_model_node(zanzo_parts[1].model, 106)->chunk_model->polygon_list;
    f = 0.0f;
    if (timer >= 240) {
        f = 1.0f;
    } else if (timer > 230) {
        f = (timer - 230) / 10.0f;
    }
    col[3] = (col[3] & 0xFF) | ((s32)(255.0f * f) << 8);
    f = 0.0f;
    if (timer >= 260) {
        f = 1.0f;
    } else if (timer > 240) {
        f = (timer - 240) / 20.0f;
    }
    for (i = 0; i < ARRAY_COUNT(df_demo1_node_colors); i++) {
        e = &df_demo1_node_colors[i];
        col = find_model_node(zanzo_parts[e->part].model, e->node)->chunk_model->polygon_list;
        s32 old = col[e->slot];
        col[e->slot] = (old & 0xFF) | ((s32)(255.0f * f) << 8);
    }
    if (alpha < 1.0f) {
        begin_alpha_blend(alpha);
    }
    model_render_flags |= 0x20000;
    set_texture_scroll(0.0f, scroll);
    push_matrix();
    set_motion_packed_rotation();
    post_translate_matrix(&pos.x);
    rotate_matrix_y(NULL, angle);
    for (j = 0; j < ARRAY_COUNT(zanzo_parts); j++) {
        set_texture_list(zanzo_parts[j].texlist);
        draw_model_motion(zanzo_parts[j].model, zanzo_parts[j].motion, frame);
    }
    clear_motion_packed_rotation();
    pop_matrix();
    model_render_flags &= ~0x20000;
    if (alpha < 1.0f) {
        end_alpha_blend();
    }
}
