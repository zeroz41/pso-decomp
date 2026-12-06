#include "pso/effect/particle/ParticleFactory.h"
#include "pso/object/base/ActorStatusFlags.h"
#include "pso/object/base/ActorFlags.h"
#include "pso/system/vector.h"
#include "types.h"
#include <ginja/ChunkModelDraw.h>
#include <ginja/DebugFont.h>
#include <ginja/ProjectedStripDraw.h>
#include "pso/boss/barbaray/TBoss7Tentacle.h"
#include "pso/boss/barbaray/TBoss7DeRolLeC.h"
#include "pso/boss/barbaray/TBoss7TentacleNeedle.h"
#include "pso/boss/barbaray/TBoss7Joint.h"
#include "pso/boss/derolle/TObjBoss2Tunnel.h"
#include "pso/system/NinjaTypes.h"
#include "pso/boss/galgryphon/TBoss5Gryphon.h"
#include "pso/player/TObjPlayer.h"
#include "pso/player/PlayerSlots.h"
#include <ginja/MatrixReflect.h>
#include "pso/system/SoundEffect.h"
#include <ginja/MatrixStack.h>
#include "pso/player/PlayerCommands.h"
#include "pso/object/base/TObjCharaHelpers.h"
#include <ginja/AngleLookup.h>
#include <ginja/MatrixTransforms.h>
#include <stdlib.h>
#include "pso/render/render_util.h"
#include <ginja/MatrixStack.h>
#include <ginja/MatrixVector.h>
#include "pso/effect/particle/TParticleCtrl.h"
#include "pso/system/task/TObject.h"
#include "pso/object/base/TObjChara.h"
#include "pso/object/base/TObjMotion.h"
#include "pso/boss/derolle/RandomAngle.h"
#include "AngleUnits.h"
#include "pso/object/base/EntityId.h"
#include "ArrayCount.h"
#include "pso/object/base/AttackKind.h"

// TBoss7Tentacle's and TBoss7TentacleNeedle's class names and angle tables, first in the unit's .rodata.
// The striking tentacle's draw scale (TBoss7Tentacle::render, BARBA_RAY_TENTACLE_STATE_STRIKE).
const f32 boss7_tentacle_draw_scale[3] = { 2.0f, 2.0f, 2.0f };
const s32 TBoss7Tentacle::target_angle_table[4] = { -0x800, 0x800, -0x1300, 0x1300 };
const s32 boss7_tentacle_angle_table[4] = { 0x1000, -0x1000, 0x1800, -0x1800 };
const char *TBoss7Tentacle::name = "TBoss7Tentacle";
const char *boss7_tentacle_needle_name_ptr = "TBoss7TentacleNeedle";

// Unit-owned .bss banks, defined in memory order: the tentacle's working copy of its model nodes,
// then segment_offsets and needle_offsets.
// Defined in this unit (as in the twin TBoss2Tentacle) so the code hoists their base into r31.
NJS_OBJECT boss7_tentacle_model_nodes[14];
Vec TBoss7Tentacle::segment_offsets[14];
u32 TBoss7Tentacle::needle_offsets[14];
NJS_MOTION *boss7_tentacle_needle_motions[4];
NJS_OBJECT *boss7_tentacle_needle_model;

void TBoss7Tentacle::load_static_resource() {
    NJS_OBJECT *src;
    NJS_OBJECT *dst;
    s32 i;

    src = TBoss7DeRolLeC::get_archive_model(1);
    get_boss7_motion(17);
    dst = boss7_tentacle_model_nodes;
    for (i = 0; i < 12; i++) {
        copy_model_node(dst, src);
        dst->child = dst + 1;
        dst++;
        src = src->child;
    }
    copy_model_node(dst, src);
    dst->sibling = dst + 1;
    copy_model_node(&dst[1], src->sibling);
    for (i = 0; i < ARRAY_COUNT(boss7_tentacle_model_nodes); i++) {
        boss7_tentacle_model_nodes[i].evalflags &= ~(NJD_EVAL_UNIT_POS | NJD_EVAL_UNIT_ANG);
        TBoss7Tentacle::segment_offsets[i].x = (f64)boss7_tentacle_model_nodes[i].pos[0];
        TBoss7Tentacle::segment_offsets[i].y = boss7_tentacle_model_nodes[i].pos[1];
        TBoss7Tentacle::segment_offsets[i].z = boss7_tentacle_model_nodes[i].pos[2];
        TBoss7Tentacle::needle_offsets[i] = (u32)boss7_tentacle_model_nodes[i].ang[2];
    }
}

void TBoss7Tentacle::destroy_instance() {}

TBoss7Tentacle::TBoss7Tentacle(TObject *parent, const f32 (*joint)[4], s32 index) : TObject(parent) {
    m_name = TBoss7Tentacle::name;
    model = TBoss7DeRolLeC::get_archive_model(1);
    motion = get_boss7_motion(17);
    this->joint = joint;
    this->index = index;
    state = BARBA_RAY_TENTACLE_STATE_SWAY;
    next_state = BARBA_RAY_TENTACLE_STATE_SWAY;
    attack_phase = BARBA_RAY_TENTACLE_ATTACK_SHRINK;
    init_segments();
    frame = (f32)(motion->nbFrame - 1) * ((1.0f / 32768.0f) * (f32)rand());
    frame_speed = 0.8f;
    yaw = 0;
    pitch = 0;
    sway_speed = 1519;
    sway_phase = random_angle();
    reach = 0.0f;
    bend = 0.0f;
    timer = 0;
    hold_time = 120;
    target.x = 0.0f;
    target.y = 0.0f;
    target.z = 0.0f;
    flags = 0;
    scale.x = 1.0f;
    scale.y = 1.0f;
    scale.z = 1.0f;
}

TBoss7Tentacle::~TBoss7Tentacle() {}

void TBoss7Tentacle::enable_extend() {
    flags &= ~HIDDEN;
}

void TBoss7Tentacle::enable_retract() {
    flags |= HIDDEN;
}

void TBoss7Tentacle::raise() {
    next_state = BARBA_RAY_TENTACLE_STATE_RAISE;
    flags &= ~HIDDEN;
}

void TBoss7Tentacle::start_attack_at_position(const Vec *target, s32 hold_time) {
    if ((hold_time <= 0) || (hold_time >= 600)) {
        hold_time = 120;
    }
    this->hold_time = hold_time;
    VecCopy(&this->target, target);
    request_aim();
}

void TBoss7Tentacle::drop_back() {
    next_state = BARBA_RAY_TENTACLE_STATE_DROP_BACK;
    flags &= ~HIDDEN;
}

void TBoss7Tentacle::speed_up_sway() {
    frame_speed = 1.6f;
    sway_speed = 3038;
    pitch = 0;
    next_state = BARBA_RAY_TENTACLE_STATE_SWAY;
}

void TBoss7Tentacle::init_segments() {
    s32 i;
    for (i = 0; i < ARRAY_COUNT(segment_pos); i++) {
        VecCopy(&segment_pos[i], &TBoss7Tentacle::segment_offsets[i]);
        segment_ang[i] = TBoss7Tentacle::needle_offsets[i];
    }
}

void TBoss7Tentacle::request_sway() {
    next_state = BARBA_RAY_TENTACLE_STATE_SWAY;
    flags &= ~HIDDEN;
}

void TBoss7Tentacle::request_turn_to_rest() {
    next_state = BARBA_RAY_TENTACLE_STATE_TURN_TO_REST;
    flags &= ~HIDDEN;
}

void TBoss7Tentacle::request_aim() {
    next_state = BARBA_RAY_TENTACLE_STATE_AIM;
    flags &= ~HIDDEN;
}

void TBoss7Tentacle::request_strike() {
    next_state = BARBA_RAY_TENTACLE_STATE_STRIKE;
    flags &= ~HIDDEN;
}

void TBoss7Tentacle::enter_sway() {
    pitch = 0;
    yaw = 0;
}

void TBoss7Tentacle::enter_raise() {
    yaw = TBoss7Tentacle::target_angle_table[index];
    pitch = 0;
}

void TBoss7Tentacle::enter_turn_to_rest() {
    yaw = 0;
    pitch = ANGLE_DEGREES(90);
}

void TBoss7Tentacle::setup_state() {
    yaw = TBoss7Tentacle::target_angle_table[index];
    pitch = ANGLE_DEGREES(90);
    attack_phase = BARBA_RAY_TENTACLE_ATTACK_SHRINK;
}

void TBoss7Tentacle::reset_state() {
    yaw = 0;
    pitch = 0;
    attack_phase = BARBA_RAY_TENTACLE_ATTACK_SHRINK;
    init_segments();
    reach = 20.0f;
    timer = 0;
    bend = 0.0f;
    segment_scale = 1.0f;
}

void TBoss7Tentacle::enter_drop_back() {
    yaw = 0;
    pitch = ANGLE_DEGREES(90);
}

s32 TBoss7Tentacle::is_attack_finished() {
    return state == BARBA_RAY_TENTACLE_STATE_TURN_TO_REST;
}

void TBoss7Tentacle::advance_path_position() {
    f32 lim = (f32)(motion->nbFrame - 1);
    frame = frame + frame_speed;
    if (frame >= lim) {
        frame = frame - lim;
    }
}

void TBoss7Tentacle::shape_strike_arc(f32 length) {
    s32 i;
    s32 prev, ang;
    s32 j;
    f32 scale = 0.5f;
    f32 half = scale * length;
    f32 h = 60.0f - position.y;
    f32 a;
    f32 step = reach;
    a = -(h / (half * half));
    step /= 9.0f;
    f32 dx, dy, px, py, w, k;
    for (i = 0; i < 10; i++) {
        f32 t = step * (f32)i;
        f32 d = t - half;
        Vec *pt = (Vec *)((u8 *)segment_pos + (i + 2) * sizeof(Vec));
        pt->x = scale * t;
        pt->y = scale * __fmadds(d, a * d, h);
    }
    segment_pos[2].x = 0.0f;
    segment_pos[2].y = 0.0f;
    segment_pos[2].z = 0.0f;
    px = 0.0f;
    py = 0.0f;
    prev = 0;
    for (j = 3; j <= 11; j++) {
        f32 x = segment_pos[j].x;
        f32 y = segment_pos[j].y;
        dx = x - px;
        dy = y - py;
        px = x;
        py = y;
        ang = (s32)(RADIANS_TO_ANGLE * atan2_float(dy, dx));
        segment_ang[j - 1] = ang - prev;
        prev = ang;
        segment_pos[j].x = newton_sqrtf(__fmadds(dy, dy, dx * dx));
        segment_pos[j].y = 0.0f;
        segment_pos[j].z = 0.0f;
    }
    segment_ang[11] = segment_ang[10];
    w = bend;
    if (w < 1.0f) {
        k = 1.0f - w;
        k *= segment_scale;
        for (i = 2; i < 12; i++) {
            segment_pos[i].x = __fmadds(segment_pos[i].x, w, k * TBoss7Tentacle::segment_offsets[i].x);
        }
        segment_ang[2] = (s32)__fmadds(16384.0f, 1.0f - bend, (f32)segment_ang[2] * w);
        for (i = 3; i < 12; i++) {
            segment_ang[i] = (s32)((f32)segment_ang[i] * w);
        }
    }
}

// The original reaches each table here by its own symbol, not off the unit's pooled .rodata base.
#pragma push
#pragma pool_data off

void TBoss7Tentacle::run_task() {
    switch_state();
    switch (state) {
    case BARBA_RAY_TENTACLE_STATE_SWAY:
        advance_path_position();
        sway_phase = sway_phase + sway_speed;
        yaw = (s32)(1365.0f * (1.0f + sin_table_lookup(sway_phase)));
        if (!(index & 1)) {
            yaw = -yaw;
        }
        break;
    case BARBA_RAY_TENTACLE_STATE_RAISE:
        advance_path_position();
        pitch = approach_angle_limited(pitch, ANGLE_DEGREES(90), 0x280);
        break;
    case BARBA_RAY_TENTACLE_STATE_AIM:
        yaw = approach_angle_limited(yaw, 0, 0x80);
        if (yaw == 0) {
            request_strike();
        }
        break;
    case BARBA_RAY_TENTACLE_STATE_STRIKE: {
        Vec p;
        Vec v;
        f32 len;
        s32 i;
        v.x = 0.0f;
        v.y = 0.0f;
        v.z = 0.0f;
        push_matrix();
        set_matrix_identity(0);
        ::concat_matrix(NULL, joint);
        transform_point_by_current_matrix(&v.x, &position);
        pop_matrix();
        VecCopy(&v, &target);
        subtract_vector(&v, &position);
        len = normalize_vector_xz(&v);
        yaw = (s32)(RADIANS_TO_ANGLE * atan2_float(v.x, v.z)) + ANGLE_DEGREES(180);
        VecCopy(&p, &target);
        switch (attack_phase) {
        case BARBA_RAY_TENTACLE_ATTACK_SHRINK:
            segment_scale -= 0.1f;
            if (segment_scale <= 0.1f) {
                segment_scale = 0.1f;
                timer = 0;
                attack_phase = BARBA_RAY_TENTACLE_ATTACK_REACH_OUT;
            }
            for (i = 2; i < 12; i++) {
                segment_pos[i].x = segment_scale * TBoss7Tentacle::segment_offsets[i].x;
            }
            segment_ang[2] = ANGLE_DEGREES(90);
            break;
        case BARBA_RAY_TENTACLE_ATTACK_REACH_OUT:
            reach += 8.0f;
            if (reach > len) {
                reach = len;
                timer = 0;
                attack_phase = BARBA_RAY_TENTACLE_ATTACK_HOLD;
                {
                    TBoss7DeRolLeC *boss = TBoss7DeRolLeC::get_instance();
                    if (boss != NULL) {
                        boss->emit_hit_effect(&p);
                    }
                }
                play_sound_effect(0x3A809, &p, 0, 0);
            }
            if (reach >= 0.4f * len) {
                bend = 1.0f;
            } else {
                bend = reach / (0.4f * len);
            }
            pitch = approach_angle_limited(pitch, boss7_tentacle_angle_table[index], 0x100);
            shape_strike_arc(len);
            break;
        case BARBA_RAY_TENTACLE_ATTACK_HOLD:
            timer = timer + 1;
            if (timer > hold_time) {
                timer = 0;
                segment_scale = 1.0f;
                attack_phase = BARBA_RAY_TENTACLE_ATTACK_PULL_BACK;
            }
            break;
        case BARBA_RAY_TENTACLE_ATTACK_PULL_BACK:
            reach -= 8.0f;
            if (reach < 20.0f) {
                reach = 20.0f;
                attack_phase = BARBA_RAY_TENTACLE_ATTACK_HOLD;
                request_turn_to_rest();
            }
            if (reach >= 0.4f * len) {
                bend = 1.0f;
            } else {
                bend = reach / (0.4f * len);
            }
            pitch = approach_angle_limited(pitch, 0, 0x100);
            shape_strike_arc(len);
            break;
        }
        break;
    }
    case BARBA_RAY_TENTACLE_STATE_TURN_TO_REST:
        advance_path_position();
        yaw = approach_angle_limited(yaw, TBoss7Tentacle::target_angle_table[index], 0x80);
        break;
    case BARBA_RAY_TENTACLE_STATE_DROP_BACK:
        advance_path_position();
        pitch = approach_angle_limited(pitch, 0, 0x280);
        if (pitch == 0) {
            request_sway();
        }
        break;
    }
    update_extend_amount();
}

#pragma pop

void TBoss7Tentacle::switch_state() {
    TBoss7Tentacle_state state = next_state;
    if (state != this->state) {
        switch (state) {
        case BARBA_RAY_TENTACLE_STATE_SWAY:
            enter_sway();
            break;
        case BARBA_RAY_TENTACLE_STATE_RAISE:
            enter_raise();
            break;
        case BARBA_RAY_TENTACLE_STATE_TURN_TO_REST:
            enter_turn_to_rest();
            break;
        case BARBA_RAY_TENTACLE_STATE_AIM:
            setup_state();
            break;
        case BARBA_RAY_TENTACLE_STATE_STRIKE:
            reset_state();
            break;
        case BARBA_RAY_TENTACLE_STATE_DROP_BACK:
            enter_drop_back();
            break;
        }
        this->state = next_state;
    }
}

#pragma push
#pragma opt_common_subs off

void TBoss7Tentacle::update_extend_amount() {
    if (flags & HIDDEN) {
        scale.z = scale.z - 0.1f;
        if (scale.z < 0.0f) {
            scale.z = 0.0f;
        }
    } else {
        scale.z += 0.2f;
        if (scale.z > 1.0f) {
            scale.z = 1.0f;
        }
    }
}

#pragma pop

void TBoss7Tentacle::render() {
    s32 i;
    TBoss7DeRolLeC::set_archive_textures();
    push_matrix();
    switch (state) {
    case BARBA_RAY_TENTACLE_STATE_SWAY:
        set_motion_packed_rotation();
        ::concat_matrix(NULL, joint);
        rotate_matrix_y(0, yaw);
        scale_current_matrix(&scale.x);
        draw_model_motion(model, motion, frame);
        clear_motion_packed_rotation();
        break;
    case BARBA_RAY_TENTACLE_STATE_RAISE:
    case BARBA_RAY_TENTACLE_STATE_TURN_TO_REST:
    case BARBA_RAY_TENTACLE_STATE_DROP_BACK:
        set_motion_packed_rotation();
        ::concat_matrix(NULL, joint);
        rotate_matrix_zyx(0, pitch, yaw, 0);
        scale_current_matrix(&scale.x);
        draw_model_motion(model, motion, frame);
        clear_motion_packed_rotation();
        break;
    case BARBA_RAY_TENTACLE_STATE_AIM:
        ::concat_matrix(NULL, joint);
        rotate_matrix_zyx(0, pitch, yaw, 0);
        scale_current_matrix(&scale.x);
        draw_chunk_object(model);
        break;
    case BARBA_RAY_TENTACLE_STATE_STRIKE:
        post_translate_matrix(&position.x);
        scale_current_matrix(boss7_tentacle_draw_scale);
        rotate_matrix_zyx(0, 0, yaw, pitch);
        for (i = 0; i < ARRAY_COUNT(boss7_tentacle_model_nodes); i++) {
            boss7_tentacle_model_nodes[i].pos[0] = segment_pos[i].x;
            boss7_tentacle_model_nodes[i].pos[1] = segment_pos[i].y;
            boss7_tentacle_model_nodes[i].pos[2] = segment_pos[i].z;
            boss7_tentacle_model_nodes[i].ang[2] = segment_ang[i];
        }
        scale_current_matrix(&scale.x);
        draw_chunk_object(boss7_tentacle_model_nodes);
        break;
    }
    pop_matrix();
}

void TBoss7TentacleNeedle::load_static_resource() {
    boss7_tentacle_needle_model = TBoss7DeRolLeC::get_archive_model(5);
    boss7_tentacle_needle_motions[0] = get_boss7_motion(19);
    boss7_tentacle_needle_motions[1] = get_boss7_motion(20);
    boss7_tentacle_needle_motions[2] = get_boss7_motion(18);
}

void TBoss7TentacleNeedle::destroy_instance() {
    boss7_tentacle_needle_motions[0] = NULL;
    boss7_tentacle_needle_model = NULL;
    boss7_tentacle_needle_motions[1] = NULL;
    boss7_tentacle_needle_motions[2] = NULL;
}

TBoss7TentacleNeedle::TBoss7TentacleNeedle(TObject *parent, Vec *pos) : TObject(parent) {
    s32 *pos_s32 = (s32 *)pos;
    m_name = boss7_tentacle_needle_name_ptr;
    pad_34 = 1e-05f;
    rotation[0] = 0;
    rotation[1] = (s32)(65536.0f * ((1.0f / 32768.0f) * (f32)rand()));
    rotation[2] = 0;
    position.x = __fmadds(5.0f, (1.0f / 32768.0f) * (f32)rand(), pos->x) - 2.5f;
    position.y = pos->y;
    position.z = __fmadds(5.0f, (1.0f / 32768.0f) * (f32)rand(), pos->z) - 2.5f;
    state = BARBA_RAY_NEEDLE_STATE_WAIT;
    timer = 0;
    s32 w0;
    s32 w1;
    s32 w2;
    s32 v[3];
    w2 = pos_s32[0];
    w0 = w2;
    w1 = pos_s32[1];
    w2 = pos_s32[2];
    v[0] = w0;
    v[1] = w1;
    v[2] = w2;
    particle_emitter = create_particle_emitter(reinterpret_cast<Vec *>(v), 530);
    for (s32 i = 0; i < CLIENT_SLOT_COUNT; i++) {
        player_hit[i] = 0;
    }
    motion = boss7_tentacle_needle_motions[0];
    frame = 0.0f;
}

TBoss7TentacleNeedle::~TBoss7TentacleNeedle() {
    if (particle_emitter != NULL) {
        particle_emitter->queue_destruction();
        particle_emitter = NULL;
    }
}

void TBoss7TentacleNeedle::run_task() {
    switch (state) {
    case BARBA_RAY_NEEDLE_STATE_WAIT:
        advance_needle_timer();
        return;
    case BARBA_RAY_NEEDLE_STATE_RISE:
        update_retract_state();
        return;
    case BARBA_RAY_NEEDLE_STATE_STING:
        damage_nearby_players();
        return;
    case BARBA_RAY_NEEDLE_STATE_SINK:
        update_sink();
        return;
    }
}

void TBoss7TentacleNeedle::render() {
    TBoss7DeRolLeC::set_archive_textures();
    set_motion_packed_rotation();
    push_matrix();
    post_translate_matrix(&position.x);
    rotate_matrix_by_node_angles(rotation, 1);
    draw_model_motion(boss7_tentacle_needle_model, motion, frame);
    pop_matrix();
    clear_motion_packed_rotation();
}

void TBoss7TentacleNeedle::advance_needle_timer() {
    if (timer == 30) {
        state = BARBA_RAY_NEEDLE_STATE_RISE;
        frame = 14.0f;
        return;
    }
    timer = timer + 1;
}

void TBoss7TentacleNeedle::update_retract_state() {
    if ((24.5f < frame) && (frame <= 25.5f)) {
        restart_particle_effect();
    }
    if (advance_toward_limit(1.0f) != 0) {
        state = BARBA_RAY_NEEDLE_STATE_STING;
        timer = 0;
        motion = boss7_tentacle_needle_motions[1];
        frame = 0.0f;
    }
}

void TBoss7TentacleNeedle::damage_nearby_players() {
    s32 i;
    TObjPlayer *player;
    advance_anim_time_wrapped(0.6f);
    for (i = 0; (u16)i != CLIENT_SLOT_COUNT; i++) {
        player = get_player_by_client_id((u16)i);
        if (player != NULL && horizontal_distance_squared(&player->position, &position) < 100.0f) {
            if (timer == 0 && player->roll_physical_accuracy((TObjChara *)m_up, 0, 10.0f) != 0) {
                player->receive_physical_attack((TObjChara *)m_up, 1.0f);
            }
            if (!player->test_actor_flags(ACTOR_FLAG_DEAD | ACTOR_STATUS_POISON)) {
                DirectAttackPayload hit;
                hit.kind = ATTACK_KIND_POISON;
                hit.power = 100.0f;
                player->receive_direct_attack((TObjBase *)m_up, hit, NULL, -1, -1);
                if (player_hit[(u16)i] == 0) {
                    spawn_particle_effect(&player->body_center, 532);
                    player_hit[(u16)i] = 1;
                }
            }
        }
    }
    if (timer == 60) {
        state = BARBA_RAY_NEEDLE_STATE_SINK;
        timer = 0;
        motion = boss7_tentacle_needle_motions[2];
        frame = 0.0f;
    } else {
        timer += 1;
    }
}

void TBoss7TentacleNeedle::update_sink() {
    if (advance_toward_limit(1.0f) != 0) {
        queue_destruction();
        disallow_rendering();
    }
}

s32 TBoss7TentacleNeedle::advance_toward_limit(f32 step) {
    if (frame < (f32)motion->nbFrame - 1.0f) {
        frame = frame + step;
        return 0;
    }
    frame = 0.0f;
    return 1;
}

void TBoss7TentacleNeedle::advance_anim_time_wrapped(f32 step) {
    f32 lim = (f32)motion->nbFrame - 1.0f;
    frame += step;
    if (lim <= frame) {
        frame -= lim;
    }
}

void TBoss7TentacleNeedle::restart_particle_effect() {
    TParticleCtrl *effect;
    if (particle_emitter != NULL) {
        particle_emitter->queue_destruction();
        particle_emitter = NULL;
    }
    effect = spawn_particle_effect(&position, 533);
    if (effect != NULL) {
        attach_particle_model(effect, TBoss7DeRolLeC::get_archive_model(4), TBoss7DeRolLeC::get_archive_textures(), 0,
                              0, 1.0f);
    }
    play_sound_effect(0x3A809, &position, 0, 0);
}
