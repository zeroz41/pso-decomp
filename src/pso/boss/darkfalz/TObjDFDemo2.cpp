#include "pso/system/BmlAccessors.h"

#include "pso/system/BmlResource.h"
#include "types.h"
#include "pso/camera/CameraPlayback.h"
#include "pso/camera/CameraHelpers.h"
#include "pso/effect/particle/TParticleCtrl.h"
#include "pso/system/PadRumble.h"
#include "pso/system/task/TObject.h"
#include "pso/object/base/TObjMotion.h"
#include <ginja/ChunkModelDraw.h>
#include <ginja/MatrixStack.h>
#include "pso/system/vector.h"
#include "pso/boss/darkfalz/TObjDFDemo3.h"
#include "pso/boss/darkfalz/TObjDFDemo2.h"
#include "pso/boss/darkfalz/TBoss4DarkFalz.h"
#include "pso/boss/volopt/TBoss3Volopt.h"
#include "pso/boss/darkfalz/TBoss4Type2.h"
#include "pso/boss/darkfalz/TBoss4Uro.h"
#include "pso/camera/TCameraCtrl.h"
#include "pso/ui/hud/TNowLoading.h"
#include <ginja/TextureState.h>
#include "pso/player/TObjPlayer.h"
#include <ginja/MatrixStack.h>
#include <ginja/MatrixReflect.h>
#include "pso/system/SoundEffect.h"
#include "pso/boss/darkfalz/TBoss4Zanzo.h"
#include "ArrayCount.h"
#include "AngleUnits.h"

const char *TObjDFDemo2::name = "TObjDFDemo2";
__declspec(section ".rodata") Angle3 df_demo2_zero_camera_angles = { 0, 0, 0 };
__declspec(section ".data") s32 TObjDFDemo2::motion_index_table[2] = { 18, 17 };
CameraPlayback df_demo2_camera_playback = { 0, 0, 0, 0.0f, 0.5f };

TObjDFDemo2 *TObjDFDemo2::create(TObject *parent, const Vec *position, s32 angle, s32 variant) {
    return new TObjDFDemo2(parent, position, angle, variant);
}

#pragma push
#pragma opt_common_subs off
#pragma opt_propagation off

TObjDFDemo2::TObjDFDemo2(TObject *parent, const Vec *position, s32 angle, s32 variant) : TObjBase(parent) {
    s32 k;
    BmlResource *archive;
    s32 i;

    this->m_name = TObjDFDemo2::name;
    VecCopy(&this->camera_position, position);
    this->angle = angle;
    this->variant = variant;
    archive = TBoss4DarkFalz::get_dat_resource();
    for (i = 0; i < ARRAY_COUNT(parts); i++) {
        s32 t = boss4_zanzo_bml_index_table[i];
        k = t;
        this->parts[i].model = get_bml_model(archive, t);
        this->parts[i].texlist = get_bml_texlist(archive, k);
        this->parts[i].motion = get_bml_motion(archive, TObjDFDemo2::motion_index_table[i]);
    }
    this->frame = -0.5f;
    activate_camera_mode(CAMERA_MODE_SCRIPTED);
    {
        Angle3 p = df_demo2_zero_camera_angles;
        p.y = this->angle;
        set_scripted_camera_origin(&this->camera_position, &this->camera_position, &p);
    }
    df_demo2_camera_playback.play(ANGLE_DEGREES(96));
    play_sound_effect(0x4003A325, &this->camera_position, 0, 1);
    this->timer = 0;
}

#pragma pop

TObjDFDemo2::~TObjDFDemo2() {}

void TObjDFDemo2::run_task() {
    TParticleCtrl *effect;
    if (timer == 144) {
        effect = (TParticleCtrl *)spawn_particle_effect(&camera_position, 195);
        if (effect != NULL) {
            effect->set_flags(PARTICLE_FLAG_ANY_DISTANCE);
        }
        play_sound_effect(0x4003AD15, &camera_position, 0, 1);
        start_pad_rumble_all(0xC0, 15);
    }
    while (timer >= 180) {
        if (variant != 0 || timer <= 220) {
            effect = (TParticleCtrl *)spawn_particle_effect(&camera_position, 334);
            if (effect != NULL) {
                effect->set_flags(PARTICLE_FLAG_ANY_DISTANCE);
            }
        }
        break;
    }
    if ((frame += 0.5f) > 119.0f) {
        frame = 119.0f;
    }
    if (++timer >= 280) {
        queue_destruction();
    }
}

void TObjDFDemo2::render() {
    f32 alpha;
    s32 i;
    alpha = 1.0f;
    if (variant == 0) {
        if (timer >= 240) {
            return;
        }
        if (timer > 200) {
            alpha = (f32)(240 - timer) / 40.0f;
        }
    }
    if (alpha <= 0.0f) {
        return;
    }
    if (alpha < 1.0f) {
        begin_alpha_blend(alpha);
    }
    push_matrix();
    set_motion_packed_rotation();
    post_translate_matrix(&camera_position.x);
    rotate_matrix_y(0, angle);
    for (i = 0; i < ARRAY_COUNT(parts); i++) {
        set_texture_list(parts[i].texlist);
        draw_model_motion(parts[i].model, parts[i].motion, frame);
    }
    clear_motion_packed_rotation();
    pop_matrix();
    if (alpha < 1.0f) {
        end_alpha_blend();
    }
}
