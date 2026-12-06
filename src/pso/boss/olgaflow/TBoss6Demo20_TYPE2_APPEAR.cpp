#include "pso/system/BmlAccessors.h"
#include "types.h"
#include "pso/system/ModelNodePositionCapture.h"
#include "pso/system/BmlResource.h"
#include "pso/camera/CameraHelpers.h"
#include "pso/camera/CameraPlayback.h"
#include "pso/effect/particle/TParticleCtrl.h"
#include "pso/system/PadRumble.h"
#include "pso/system/task/TObject.h"
#include "pso/camera/TCameraCtrl.h"
#include <ginja/ChunkModelDraw.h>
#include <ginja/MatrixStack.h>
#include "pso/boss/volopt/TBoss3Volopt.h"
#include "pso/boss/darkfalz/TBoss4Type2.h"
#include "pso/boss/olgaflow/TBoss6PlotFalz.h"
#include "pso/ui/hud/TNowLoading.h"
#include <ginja/TextureState.h>
#include "pso/player/TObjPlayer.h"
#include "pso/boss/olgaflow/TBoss6Demo20_TYPE2_APPEAR.h"
#include "pso/boss/olgaflow/TBoss6Type1.h"
#include "pso/system/SoundEffect.h"
#include <ginja/MatrixStack.h>
#include "ArrayCount.h"
#include "AngleUnits.h"

extern const Vec boss6_type2_appear_origin;
extern Vec boss6_type2_appear_offset_particle_origin;

const char TBoss6Demo20_TYPE2_APPEAR::class_name[] = "TBoss6Demo20_TYPE2_APPEAR";
const Vec boss6_type2_appear_origin = { -10000.0f, 0.0f, 0.0f };
extern "C" {
const ModelNodePositionEntry boss6_type2_appear_model_node_descriptors[9] = {
    { 36 }, { 48 }, { 54 }, { 58 }, { 72 }, { 75 }, { 78 }, { 82 }, { -1 },
};
const ParticleScheduleEntry boss6_type2_appear_particle_schedule[9] = {
    { 42, 142, 554, -1 }, { 135, 385, 552, -1 }, { 148, 200, 557, 1 }, { 185, 228, 557, 2 }, { 185, 228, 557, 6 },
    { 214, 257, 557, 3 }, { 214, 257, 557, 7 },  { 294, 357, 556, 0 }, { 100, 157, 377, -2 }
};
const Vec boss6_type2_appear_camera_position = { -10000.0f, 0.0f, 0.0f };
const Angle3 boss6_type2_appear_camera_angles = { 0, 0, 0 };
const CameraPlayback boss6_type2_appear_camera_script = { 1, 3, 0, 0.0f, 0.7f };

__declspec(section ".data") extern s32 boss6_type2_appear_motion_indices[];
__declspec(section ".sdata") extern AppearanceClassTag boss6_type2_appear_name_tag;
}

TBoss6Demo20_TYPE2_APPEAR *TBoss6Demo20_TYPE2_APPEAR::create(TBoss6PlotFalz *plot) {
    return new TBoss6Demo20_TYPE2_APPEAR(plot);
}

#pragma push
#pragma opt_lifetimes off
#pragma pool_data off
#pragma opt_loop_invariants off
#pragma opt_common_subs off
#pragma opt_propagation off

TBoss6Demo20_TYPE2_APPEAR::TBoss6Demo20_TYPE2_APPEAR(TBoss6PlotFalz *plot) : TObject(plot) {
    s32 v;
    BmlResource *archive;
    s32 i;
    m_name = boss6_type2_appear_name_tag.value;
    this->plot = plot;
    archive = TBoss6PlotFalz::get_scene_archive();
    for (i = 0; i < 2; i++) {
        {
            s32 t = boss6_type1_part_model_ids[i];
            v = t;
            opening_parts[i].model = get_bml_model(archive, t);
        }
        opening_parts[i].texture = get_bml_texlist(archive, v);
        opening_parts[i].motion = get_bml_motion(archive, boss6_type2_appear_motion_indices[i]);
    }
    model4.model = get_bml_model(archive, 4);
    model4.texture = get_bml_texlist(archive, 4);
    model4.motion = get_bml_motion(archive, 32);
    model1.model = get_bml_model(archive, 1);
    model1.texture = get_bml_texlist(archive, 1);
    model1.motion = get_bml_motion(archive, 54);
    model12.model = get_bml_model(archive, 12);
    model12.texture = get_bml_texlist(archive, 12);
    model12.motion = get_bml_motion(archive, 34);
    capture = ModelNodePositionCapture::create(boss6_type2_appear_model_node_descriptors, effect_positions);
    for (i = 0; i < ARRAY_COUNT(emitters); i++) {
        emitters[i] = 0;
    }
    activate_camera_mode(CAMERA_MODE_SCRIPTED);
    set_scripted_camera_origin(&boss6_type2_appear_camera_position, &boss6_type2_appear_camera_position,
                               &boss6_type2_appear_camera_angles);
    boss6_type2_appear_camera_script.play(ANGLE_DEGREES(92));
    frame = 0.0f;
    secondary_frame = 0.0f;
    timer = 0;
}

#pragma pop

TBoss6Demo20_TYPE2_APPEAR::~TBoss6Demo20_TYPE2_APPEAR() {
    s32 i;
    for (i = 0; i < ARRAY_COUNT(emitters); i++) {
        if (emitters[i] != 0) {
            TParticleCtrl::release(emitters[i]);
            emitters[i] = 0;
        }
    }
    restore_player_cameras();
    TBoss6PlotFalz::refresh_players_equipment();
    if (capture != 0) {
        ModelNodePositionCapture::destroy(capture);
        capture = 0;
    }
}

void TBoss6Demo20_TYPE2_APPEAR::run_task() {
    s32 i;
    if ((frame += 0.7f) > 284.0f) {
        frame = 284.0f;
    }
    secondary_frame += 0.8f;
    if (secondary_frame >= 30.0f) {
        secondary_frame -= 30.0f;
    }
    switch (timer) {
    case 14:
        play_sound_effect(0x40039E28, 0, 0, 0);
        break;
    case 114:
        play_sound_effect(0x4003A129, 0, 0, 0);
        break;
    case 238:
        play_sound_effect(0x4003972A, 0, 0, 0);
        break;
    case 285:
        play_sound_effect(0x40031C2B, 0, 0, 0);
        break;
    }
    play_persistent_sound(0x4003C627, this, NULL, 0, 0);
    switch (timer) {
    case 185:
        spawn_particle_effect_with_flags(&effect_positions[3], 544, PARTICLE_FLAG_ANY_DISTANCE);
        spawn_particle_effect_with_flags(&effect_positions[7], 544, PARTICLE_FLAG_ANY_DISTANCE);
        break;
    case 237:
        spawn_particle_effect_with_flags(&boss6_type2_appear_origin, 545, PARTICLE_FLAG_ANY_DISTANCE);
        spawn_particle_effect_with_flags(&boss6_type2_appear_origin, 549, PARTICLE_FLAG_ANY_DISTANCE);
        break;
    }
    for (i = 0; i < ARRAY_COUNT(boss6_type2_appear_particle_schedule); i++) {
        const ParticleScheduleEntry *e = &boss6_type2_appear_particle_schedule[i];
        if (timer >= e->start && timer < e->end) {
            const Vec *p = &boss6_type2_appear_origin;
            if (e->src == -2) {
                p = &boss6_type2_appear_offset_particle_origin;
            } else if (e->src >= 0) {
                p = &effect_positions[e->src];
            }
            if (emitters[i] == NULL) {
                emitters[i] = create_particle_emitter(p, e->id);
                if (emitters[i] != NULL) {
                    emitters[i]->set_flags(PARTICLE_FLAG_ANY_DISTANCE);
                }
            } else {
                emitters[i]->set_position(const_cast<Vec *>(p));
            }
        } else if (emitters[i] != NULL) {
            TParticleCtrl::release(emitters[i]);
            emitters[i] = NULL;
        }
    }
    switch (timer) {
    case 5:
    case 50:
    case 120:
    case 140:
    case 235:
    case 290:
    case 310:
        start_pad_rumble_all(0xC0, 15);
        break;
    }
    timer++;
    if (timer >= 407 || plot->get_scene_state() != TBoss6PlotFalz::STATE_DEMO_APP_T2) {
        queue_destruction();
    }
}

void TBoss6Demo20_TYPE2_APPEAR::render() {
    draw_model_12();
    draw_fading_model_4();
    draw_fading_model_pair();
    draw_fading_model_1_pair();
}

extern "C" {

void TBoss6Demo20_TYPE2_APPEAR::draw_fading_model_pair() {
    f32 fade;
    s32 t;
    t = timer;
    if (t < 114) {
        fade = 1.0f;
    } else if (t >= 142) {
        fade = 0.0f;
    } else {
        fade = (f32)(142 - t) / 28.0f;
    }
    if (0.0f != fade) {
        if (fade < 1.0f) {
            TBoss6PlotFalz::set_fade_material_color(fade);
        }
        push_matrix();
        set_motion_packed_rotation();
        post_translate_matrix(&boss6_type2_appear_origin.x);
        s32 i = 0;
        do {
            set_texture_list(opening_parts[i].texture);
            draw_model_motion(opening_parts[i].model, opening_parts[i].motion, frame);
            i++;
        } while (i < 2);
        clear_motion_packed_rotation();
        pop_matrix();
        if (fade < 1.0f) {
            TBoss6PlotFalz::restore_fade_material_color();
        }
    }
}

void TBoss6Demo20_TYPE2_APPEAR::draw_fading_model_4() {
    f32 fade;
    s32 t;

    union {
        f64 d;
        u32 w[2];
    } cvt;

    t = timer;
    if (t < 114) {
        fade = 0.0f;
    } else if (t >= 142) {
        fade = 1.0f;
    } else {
        fade = (t - 114) / 28.0f;
    }
    if ((0.0f != fade) && (capture != NULL)) {
        if (fade < 1.0f) {
            TBoss6PlotFalz::set_fade_material_color(fade);
        }
        push_matrix();
        set_motion_packed_rotation();
        post_translate_matrix(&boss6_type2_appear_origin.x);
        set_texture_list(model4.texture);
        capture->install();
        draw_model_motion(model4.model, model4.motion, frame);
        capture->clear();
        clear_motion_packed_rotation();
        pop_matrix();
        if (fade < 1.0f) {
            TBoss6PlotFalz::restore_fade_material_color();
        }
    }
}

void TBoss6Demo20_TYPE2_APPEAR::draw_fading_model_1_pair() {
    f32 fade;

    union {
        f64 d;
        u32 w[2];
    } cvt;

    s32 t;
    t = timer;
    if (t < 385) {
        fade = 0.0f;
    } else if (t >= 400) {
        fade = 1.0f;
    } else {
        fade = (t - 385) / (-15.0f);
    }
    if (0.0f != fade) {
        if (fade < 1.0f) {
            TBoss6PlotFalz::set_fade_material_color(fade);
        }
        set_texture_list(model1.texture);
        set_motion_packed_rotation();
        push_matrix();
        post_translate_matrix(&effect_positions[4].x);
        draw_model_motion(model1.model, model1.motion, secondary_frame);
        pop_matrix();
        push_matrix();
        post_translate_matrix(&effect_positions[5].x);
        draw_model_motion(model1.model, model1.motion, secondary_frame);
        pop_matrix();
        clear_motion_packed_rotation();
        if (fade < 1.0f) {
            TBoss6PlotFalz::restore_fade_material_color();
        }
    }
}

void TBoss6Demo20_TYPE2_APPEAR::draw_model_12() {
    push_matrix();
    set_motion_packed_rotation();
    post_translate_matrix(&boss6_type2_appear_origin.x);
    set_texture_list(model12.texture);
    draw_model_motion(model12.model, model12.motion, frame);
    clear_motion_packed_rotation();
    pop_matrix();
}
}

// The particle origin, 50 above the appearance origin.
__declspec(section ".data") Vec boss6_type2_appear_offset_particle_origin = { boss6_type2_appear_origin.x,
                                                                              50.0f + boss6_type2_appear_origin.y,
                                                                              boss6_type2_appear_origin.z };
extern "C" {
__declspec(section ".data") s32 boss6_type2_appear_motion_indices[2] = { 31, 33 };
__declspec(section ".sdata") AppearanceClassTag boss6_type2_appear_name_tag = { TBoss6Demo20_TYPE2_APPEAR::class_name,
                                                                                0 };
}
