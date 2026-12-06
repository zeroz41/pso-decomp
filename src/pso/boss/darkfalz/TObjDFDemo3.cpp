#include "pso/system/BmlAccessors.h"

#include "pso/system/BmlResource.h"
#include "pso/system/ModelNodePositionCapture.h"
#include "types.h"
#include "pso/camera/CameraPlayback.h"
#include "pso/camera/CameraHelpers.h"
#include "pso/system/task/TObject.h"
#include "pso/object/base/TObjMotion.h"
#include <ginja/ChunkModelDraw.h>
#include <ginja/MatrixStack.h>
#include <ginja/ProjectedStripDraw.h>
#include "pso/system/vector.h"
#include "pso/boss/darkfalz/TObjDFDemo3.h"
#include "pso/boss/darkfalz/TBoss4Type2.h"
#include "pso/boss/darkfalz/TBoss4Uro.h"
#include "pso/camera/TCameraCtrl.h"
#include "pso/ui/hud/TNowLoading.h"
#include "pso/player/TObjPlayer.h"
#include "pso/effect/particle/TParticleCtrl.h"
#include <ginja/MatrixReflect.h>
#include "pso/system/SoundEffect.h"
#include "pso/boss/darkfalz/TBoss4DarkFalz.h"
#include <ginja/TextureState.h>
#include "pso/boss/darkfalz/TObjDFDemo5.h"

#include <ginja/MatrixStack.h>
#include <ginja/MatrixOps.h>
#include <ginja/MatrixVector.h>
#include "ArrayCount.h"
#include "AngleUnits.h"

const char *TObjDFDemo3::name = "TObjDFDemo3";
extern "C" {
__declspec(section ".rodata") Angle3 df_demo3_zero_camera_angles = { 0, 0, 0 };
ModelNodePositionEntry df_demo3_node_capture_entries[2] = { { 0 }, { -1 } };
CameraPlayback df_demo3_camera_playback = { 0, 6, 0, 0.0f, 1.0f };

TObjDFDemo3 *TObjDFDemo3::create(TObject *parent, const Vec *position, s32 angle) {
    return new TObjDFDemo3(parent, position, angle);
}

TObjDFDemo3::TObjDFDemo3(TObject *parent, const Vec *position, s32 angle) : TObjBase(parent) {
    BmlResource *cnt;
    this->m_name = TObjDFDemo3::name;
    VecCopy(&this->camera_position, position);
    this->camera_position.y = 0.0f;
    {
        Vec v = this->camera_position;
        v.y = 0.0f;
        if (!(vector_length(&v) <= 0.01f)) {
            normalize_vector(&v);
            v.x *= -50.0f;
            v.z *= -50.0f;
            vec3_add_to(&this->camera_position, &v);
        }
    }
    this->angle = angle;
    cnt = TBoss4DarkFalz::get_dat_resource();
    this->part.model = get_bml_model(cnt, 18);
    this->part.texlist = get_bml_texlist(cnt, 18);
    this->part.motion = get_bml_motion(cnt, 69);
    this->frame = -1.0f;
    this->emitters[0] = NULL;
    activate_camera_mode(CAMERA_MODE_SCRIPTED);
    {
        Angle3 c = df_demo3_zero_camera_angles;
        c.y = this->angle;
        const Vec *camera_position = &this->camera_position;
        set_scripted_camera_origin(camera_position, camera_position, &c);
    }
    df_demo3_camera_playback.play(ANGLE_DEGREES(30));
    this->node_list = ModelNodePositionCapture::create(df_demo3_node_capture_entries, &this->emitter_position);
    this->timer = 0;
}

TObjDFDemo3::~TObjDFDemo3() {
    s32 i;
    if (node_list != NULL) {
        ModelNodePositionCapture::destroy(node_list);
        node_list = NULL;
    }
    for (i = 0; i < ARRAY_COUNT(emitters); i++) {
        if (emitters[i] != NULL) {
            TParticleCtrl::release(emitters[i]);
            emitters[i] = NULL;
        }
    }
    if (!TBoss4DarkFalz::is_online_or_split_screen()) {
        restore_player_cameras();
    }
}

#pragma push
#pragma opt_common_subs off

void TObjDFDemo3::run_task() {
    s32 current_timer;
    s32 next_timer;
    TParticleCtrl *particle;
    if (timer >= 90) {
        if (emitters[0] != NULL) {
            TParticleCtrl::release(emitters[0]);
            emitters[0] = NULL;
        }
    } else {
        particle = emitters[0];
        if (particle == NULL) {
            emitters[0] = create_particle_emitter(&emitter_position, 445);
            if (emitters[0] != NULL) {
                emitters[0]->set_flags(PARTICLE_FLAG_ANY_DISTANCE);
            }
        } else if (particle != NULL) {
            particle->set_position(&emitter_position);
        }
    }
    if (timer == 134) {
        particle = (TParticleCtrl *)spawn_particle_effect(&camera_position, 155);
        if (particle != NULL) {
            particle->set_flags(PARTICLE_FLAG_ANY_DISTANCE);
        }
    }
    current_timer = timer;
    if (current_timer == 40 || current_timer == 60) {
        play_sound_effect(0x4003D03A, &camera_position, 0, 1);
    }
    if ((frame += 1.0f) > 119.0f) {
        frame = 119.0f;
    }
    next_timer = timer + 1;
    timer = next_timer;
    if (next_timer >= 140) {
        queue_destruction();
    }
}

#pragma pop

void TObjDFDemo3::render() {
    f32 a = 1.0f;
    s32 t = timer;
    if (t < 5) {
        a = (f32)t / 5.0f;
    } else if (t > 134) {
        a = (f32)(139 - t) / 5.0f;
    }
    if (a <= 0.0f) {
        return;
    }
    if (a < 1.0f) {
        begin_alpha_blend(a);
    }
    push_matrix();
    set_motion_packed_rotation();
    post_translate_matrix(&camera_position.x);
    rotate_matrix_y(0, angle);
    set_texture_list(part.texlist);
    node_list->install();
    set_chunk_render_flags(1);
    draw_model_motion(part.model, part.motion, frame);
    node_list->clear();
    set_chunk_render_flags(2);
    draw_model_motion(part.model, part.motion, frame);
    clear_chunk_render_flags();
    clear_motion_packed_rotation();
    pop_matrix();
    if (a < 1.0f) {
        end_alpha_blend();
    }
}
}
