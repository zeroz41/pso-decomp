#include "pso/system/BmlAccessors.h"
#define TOBJECT_OUT_OF_LINE_HELPERS
#include "types.h"
#include "pso/system/ModelNodePositionCapture.h"
#include "pso/system/BmlResource.h"
#include "pso/system/PadRumble.h"
#include "pso/system/SoundEffect.h"
#include <ginja/MatrixStack.h>
#include "pso/system/vector.h"
#include "pso/camera/CameraHelpers.h"
#include "pso/camera/TCameraCtrl.h"
#include <ginja/ChunkModelDraw.h>
#include "pso/boss/olgaflow/TBoss6Demo11_TYPE1_DEAD.h"
#include "pso/boss/olgaflow/TBoss6Type1.h"
#include "pso/boss/olgaflow/TBoss6PlotFalz.h"
#include <ginja/TextureState.h>
#include "pso/effect/particle/TParticleCtrl.h"
#include "ArrayCount.h"
#include "AngleUnits.h"

// One node of the list ModelNodePositionCapture::create reads (node -1 ends it).

const char TBoss6Demo11_TYPE1_DEAD::class_name_string[] = "TBoss6Demo11_TYPE1_DEAD";
static s32 death_motion_indices[2] = { 4, 5 };   // motion ids
static Vec death_origin = { 0.0f, 0.0f, 70.0f }; // start position
const char *TBoss6Demo11_TYPE1_DEAD::name = TBoss6Demo11_TYPE1_DEAD::class_name_string;

TBoss6Demo11_TYPE1_DEAD *TBoss6Demo11_TYPE1_DEAD::create(TBoss6PlotFalz *plot, const Vec *target) {
    return new TBoss6Demo11_TYPE1_DEAD(plot, target);
}

inline const ModelNodePositionEntry *dead_effect_nodes() {
    static const ModelNodePositionEntry boss6_demo11_dead_effect_nodes[] = {
        { 0, { 0.0f, 0.0f, 0.0f } },  { 4, { 0.0f, 0.0f, 0.0f } },  { 6, { 0.0f, 0.0f, 0.0f } },
        { 25, { 0.0f, 0.0f, 0.0f } }, { 49, { 0.0f, 0.0f, 0.0f } }, { -1, { 0.0f, 0.0f, 0.0f } },
    };
    return boss6_demo11_dead_effect_nodes;
}

inline const Angle3 *dead_camera_angles() {
    static const Angle3 boss6_demo11_dead_camera_angles = { 0, 0, 0 };
    return &boss6_demo11_dead_camera_angles;
}

inline const CameraPlayback *dead_camera_playback() {
    static const CameraPlayback boss6_demo11_dead_camera_playback = { 1, 0, 0, 0.0f, 0.7f };
    return &boss6_demo11_dead_camera_playback;
}

TBoss6Demo11_TYPE1_DEAD::TBoss6Demo11_TYPE1_DEAD(TBoss6PlotFalz *plot, const Vec *) : TObject(plot) {
    u32 model_id;
    BmlResource *resource;
    s32 i;
    m_name = TBoss6Demo11_TYPE1_DEAD::name;
    this->plot = plot;
    VecCopy(&position, &death_origin);
    resource = TBoss6PlotFalz::get_scene_archive();
    for (i = 0; i < 2; i++) {
        model_id = boss6_type1_part_model_ids[i];
        parts[i].model = get_bml_model(resource, model_id);
        parts[i].texture = get_bml_texlist(resource, model_id);
        parts[i].motion = get_bml_motion(resource, death_motion_indices[i]);
    }
    node_effect = ModelNodePositionCapture::create(dead_effect_nodes(), effect_points);
    emitter = NULL;
    activate_camera_mode(CAMERA_MODE_SCRIPTED);
    set_scripted_camera_origin(&position, &position, dead_camera_angles());
    dead_camera_playback()->play(ANGLE_DEGREES(92));
    frame = 0.0f;
    timer = 0;
}

TBoss6Demo11_TYPE1_DEAD::~TBoss6Demo11_TYPE1_DEAD() {
    restore_player_cameras();
    if (node_effect != NULL) {
        ModelNodePositionCapture::destroy(node_effect);
        node_effect = NULL;
    }
    if (emitter != NULL) {
        TParticleCtrl::release(emitter);
        emitter = NULL;
    }
}

static const f32 TBoss6Demo11_TYPE1_DEAD_progress_limit = 179.0f;

void TBoss6Demo11_TYPE1_DEAD::run_task() {
    static const FishSpawnEntry fish_spawn_entry_table[4] = {
        { 7, 42, 4 },
        { 71, 128, 3 },
        { 107, 137, 1 },
        { 142, 185, 2 },
    };
    s32 found;
    s32 i;
    Vec *p;
    Vec *q;
    const FishSpawnEntry *t;
    if ((frame += 0.7f) > TBoss6Demo11_TYPE1_DEAD_progress_limit) {
        frame = TBoss6Demo11_TYPE1_DEAD_progress_limit;
    }
    switch (timer) {
    case 152:
        play_sound_effect(0x40032104, 0, 0, 0);
        break;
    case 249:
        play_sound_effect(0x40032B25, 0, 0, 0);
        break;
    case 30:
        play_sound_effect(0x4003A811, 0, 0, 0);
        break;
    case 60:
    case 90:
    case 20:
    case 10:
        play_sound_effect(0x40032E23, 0, 0, 0);
        break;
    }
    if (timer >= 137) {
        play_persistent_sound(0x4003A424, this, NULL, 0, 0);
    }
    switch (timer) {
    case 14:
        q = &effect_points[4];
        spawn_particle_effect_with_flags(q, 540, PARTICLE_FLAG_ANY_DISTANCE);
        spawn_particle_effect_with_flags(q, 541, PARTICLE_FLAG_ANY_DISTANCE);
        break;
    case 78:
        q = &effect_points[3];
        spawn_particle_effect_with_flags(q, 540, PARTICLE_FLAG_ANY_DISTANCE);
        spawn_particle_effect_with_flags(q, 541, PARTICLE_FLAG_ANY_DISTANCE);
        break;
    }
    if (timer >= 185 && !(timer & 3)) {
        q = &effect_points[0];
        spawn_particle_effect_with_flags(q, 316, PARTICLE_FLAG_ANY_DISTANCE);
        spawn_particle_effect_with_flags(q, 317, PARTICLE_FLAG_ANY_DISTANCE);
    }
    found = 0;
    for (i = 0; i < ARRAY_COUNT(fish_spawn_entry_table); i++) {
        t = &fish_spawn_entry_table[i];
        if (timer >= t->start && timer < t->end) {
            p = &effect_points[t->point];
            if (emitter == NULL) {
                emitter = create_particle_emitter(p, 543);
                if (emitter != NULL) {
                    emitter->set_flags(PARTICLE_FLAG_ANY_DISTANCE);
                }
            } else {
                emitter->set_position(p);
            }
            found = 1;
            break;
        }
    }
    if (found == 0 && emitter != NULL) {
        TParticleCtrl::release(emitter);
        emitter = NULL;
    }
    switch (timer) {
    case 5:
    case 25:
    case 70:
    case 95:
    case 110:
    case 140:
    case 190:
    case 255:
        start_pad_rumble_all(0xC0, 15);
        break;
    }
    timer++;
    if (timer >= 257 || plot->get_scene_state() != TBoss6PlotFalz::STATE_DEMO_DED_T1) {
        queue_destruction();
    }
}

void TBoss6Demo11_TYPE1_DEAD::render() {
    render_fade_model();
}

void TBoss6Demo11_TYPE1_DEAD::render_fade_model() {
    f32 fade;
    if (timer < 191) {
        fade = 1.0f;
    } else if (timer >= 204) {
        fade = 0.0f;
    } else {
        fade = (f32)(204 - timer) / 13.0f;
    }
    if (0.0f != fade) {
        if (fade < 1.0f) {
            TBoss6PlotFalz::set_fade_material_color(fade);
        }
        push_matrix();
        set_motion_packed_rotation();
        post_translate_matrix(&position.x);
        set_texture_list(parts[0].texture);
        draw_model_motion(parts[0].model, parts[0].motion, frame);
        set_texture_list(parts[1].texture);
        node_effect->install();
        draw_model_motion(parts[1].model, parts[1].motion, frame);
        node_effect->clear();
        clear_motion_packed_rotation();
        pop_matrix();
        if (fade < 1.0f) {
            TBoss6PlotFalz::restore_fade_material_color();
        }
    }
}
