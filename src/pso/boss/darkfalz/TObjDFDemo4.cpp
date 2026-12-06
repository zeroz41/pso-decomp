#include "pso/system/BmlAccessors.h"
#define TOBJECT_OUT_OF_LINE_HELPERS
#include "pso/effect/particle/ParticleFactory.h"
#include "types.h"
#include "pso/system/ModelNodePositionCapture.h"
#include "pso/boss/darkfalz/TObjDFDemo4.h"
#include "pso/effect/particle/TParticleCtrl.h"
#include "pso/boss/darkfalz/TBoss4Uro.h"
#include "pso/camera/CameraHelpers.h"
#include "pso/camera/TCameraCtrl.h"
#include <ginja/TextureState.h>
#include "pso/player/TObjPlayer.h"
#include <ginja/ChunkModelDraw.h>
#include "pso/system/BmlResource.h"
#include <ginja/MatrixStack.h>
#include "pso/system/PadRumble.h"
#include "pso/system/SoundEffect.h"
#include "pso/system/vector.h"
#include <ginja/MatrixReflect.h>
#include "pso/boss/darkfalz/TBoss4Type2.h"
#include "pso/boss/darkfalz/TBoss4DarkFalz.h"
#include "pso/boss/darkfalz/TBoss4Zanzo.h"
#include "ArrayCount.h"
#include "AngleUnits.h"

// Dark Falz's afterimage (zanzo) models.

const char *TObjDFDemo4::name = "TObjDFDemo4";
// The motions of the afterimage and body models.
s32 df_demo4_zanzo_motion_ids[2] = { 18, 17 };
s32 df_demo4_body_motion_ids[3] = { 32, 33, 34 };
ModelNodePositionEntry df_demo4_node_capture_entries[3] = { { 52 }, { 53 }, { -1 } };

TObjDFDemo4 *TObjDFDemo4::create(TObject *parent, const Vec *position, s32 angle) {
    return new TObjDFDemo4(parent, position, angle);
}

// The nodes ModelNodeTables::init builds the strips on.
inline const ModelNodeSpec *strip_nodes() {
    static const ModelNodeSpec df_demo4_strip_nodes[2] = { { 12, 74, 1 }, { 14, 74, 1 } };
    return df_demo4_strip_nodes;
}

// The intro camera: its playback and angles (the yaw is the object's).
inline const CameraPlayback *intro_camera_playback() {
    static const CameraPlayback df_demo4_intro_camera_playback = { 0, 3, 0, 0.0f, 0.5f };
    return &df_demo4_intro_camera_playback;
}

inline const Angle3 *intro_camera_angles() {
    static const Angle3 df_demo4_intro_camera_angles = { 0, 0, 0 };
    return &df_demo4_intro_camera_angles;
}

TObjDFDemo4::TObjDFDemo4(TObject *parent, const Vec *pos, s32 angle) : TObjBase(parent) {
    BmlResource *res;
    s32 i;
    m_name = TObjDFDemo4::name;
    VecCopy(&this->pos, pos);
    this->angle = angle;
    res = TBoss4DarkFalz::get_dat_resource();
    for (i = 0; i < ARRAY_COUNT(zanzo_parts); i++) {
        int id = boss4_zanzo_bml_index_table[i];
        zanzo_parts[i].model = get_bml_model(res, id);
        zanzo_parts[i].texlist = get_bml_texlist(res, id);
        zanzo_parts[i].motion = get_bml_motion(res, df_demo4_zanzo_motion_ids[i]);
    }
    for (i = 0; i < ARRAY_COUNT(boss4_type3_model_ids); i++) {
        int id = boss4_type3_model_ids[i];
        body_parts[i].model = get_bml_model(res, id);
        body_parts[i].texlist = get_bml_texlist(res, id);
        body_parts[i].motion = get_bml_motion(res, df_demo4_body_motion_ids[i]);
    }
    frame = -0.5f;
    node_tables.init(strip_nodes(), 2);
    for (s32 j = 0; j < ARRAY_COUNT(particle_emitters); j++) {
        particle_emitters[j] = NULL;
    }
    activate_camera_mode(CAMERA_MODE_SCRIPTED);
    {
        CameraPlayback playback = *intro_camera_playback();
        Angle3 angles = *intro_camera_angles();
        angles.y = this->angle;
        set_scripted_camera_origin(&this->pos, &this->pos, &angles);
        playback.play(ANGLE_DEGREES(92));
    }
    node_list = ModelNodePositionCapture::create(df_demo4_node_capture_entries, node_positions);
    timer = 0;
}

TObjDFDemo4::~TObjDFDemo4() {
    s32 i;
    node_tables.destroy();
    if (node_list != NULL) {
        ModelNodePositionCapture::destroy(node_list);
        node_list = NULL;
    }
    for (i = 0; i < ARRAY_COUNT(particle_emitters); i++) {
        if (particle_emitters[i] != NULL) {
            TParticleCtrl::release(particle_emitters[i]);
            particle_emitters[i] = NULL;
        }
    }
    restore_player_cameras();
}

void TObjDFDemo4::run_task() {
    TParticleCtrl *fx;
    if (timer <= 60 && (fx = spawn_particle_effect(&pos, 334)) != NULL) {
        fx->set_flags(PARTICLE_FLAG_ANY_DISTANCE);
    }
    if (timer == 68) {
        if ((fx = spawn_particle_effect(&pos, 379)) != NULL) {
            fx->set_flags(PARTICLE_FLAG_ANY_DISTANCE);
        }
        if ((fx = spawn_particle_effect(&pos, 380)) != NULL) {
            fx->set_flags(PARTICLE_FLAG_ANY_DISTANCE);
        }
    }
    if (timer == 72) {
        if ((fx = spawn_particle_effect(&pos, 378)) != NULL) {
            fx->set_flags(PARTICLE_FLAG_ANY_DISTANCE);
        }
        play_sound_effect(0x40039E09, &pos, 0, 1);
        start_pad_rumble_all(0xC0, 15);
    }
    if (timer == 114) {
        play_sound_effect(0x4003B227, &pos, 0, 1);
    }
    if (timer >= 170) {
        TParticleCtrl **p = &particle_emitters[0];
        s32 i;
        for (i = 0; i < ARRAY_COUNT(node_positions); i++) {
            Vec *v = &node_positions[i];
            if (*p == NULL) {
                *p = create_particle_emitter(v, 327);
                if (*p != NULL) {
                    (*p)->set_flags(PARTICLE_FLAG_ANY_DISTANCE);
                }
            } else {
                (*p)->set_position(v);
            }
            p = &particle_emitters[1];
        }
    }
    if (timer == 114) {
        Vec p = { 10000.0f, -10.0f, 0.0f };
        Angle3 angles = { 0, 0, 0 };
        VecCopy(&pos, &p);
        angle = 0;
        set_scripted_camera_origin(&pos, &pos, &angles);
    }
    if ((frame += 0.5f) > 119.0f) {
        frame = 119.0f;
    }
    node_tables.scroll_strips();
    if (++timer >= 240) {
        queue_destruction();
    }
}

void TObjDFDemo4::render() {
    draw_zanzo_parts();
    draw_body_parts();
}

void TObjDFDemo4::draw_zanzo_parts() {
    f32 alpha;
    s32 i;
    alpha = 1.0f;
    if (timer > 76) {
        return;
    }
    if (timer > 68) {
        alpha = (f32)(76 - timer) / 8.0f;
    }
    if (alpha < 1.0f) {
        begin_alpha_blend(alpha);
    }
    push_matrix();
    set_motion_packed_rotation();
    post_translate_matrix(&pos.x);
    rotate_matrix_y(NULL, angle);
    for (i = 0; i < ARRAY_COUNT(zanzo_parts); i++) {
        set_texture_list(reinterpret_cast<NJS_TEXLIST *>(zanzo_parts[i].texlist));
        draw_model_motion(zanzo_parts[i].model, zanzo_parts[i].motion, 120.0f);
    }
    clear_motion_packed_rotation();
    pop_matrix();
    if (alpha < 1.0f) {
        end_alpha_blend();
    }
}

void TObjDFDemo4::draw_body_parts() {
    s32 i;
    if (timer >= 68) {
        push_matrix();
        set_motion_packed_rotation();
        post_translate_matrix(&pos.x);
        rotate_matrix_y(NULL, angle);
        for (i = 0; i < ARRAY_COUNT(body_parts); i++) {
            set_texture_list(reinterpret_cast<NJS_TEXLIST *>(body_parts[i].texlist));
            if (i == 0) {
                node_list->install();
            }
            draw_model_motion(body_parts[i].model, body_parts[i].motion, frame);
            if (i == 0) {
                node_list->clear();
            }
        }
        clear_motion_packed_rotation();
        pop_matrix();
    }
}
