#include "pso/enemy/EnemyStateRecord.h"
#include "pso/object/base/ActorFlags.h"
#include "pso/system/BmlAccessors.h"
#include "AngleUnits.h"
#include "pso/enemy/EnemyRtIndex.h"
#include "pso/object/base/AttackKind.h"
#define TOBJECT_OUT_OF_LINE_HELPERS
#include "pso/system/BmlResource.h"
#include "types.h"
#include "pso/boss/olgaflow/TBoss6Mine.h"
#include "pso/boss/olgaflow/TBoss6Type1.h"
#include "pso/object/TObjControl.h"
#include <ginja/ChunkModelDraw.h>
#include <ginja/MatrixStack.h>
#include "pso/system/vector.h"
#include "pso/object/base/TObjChara.h"
#include "pso/enemy/TObjEnemy.h"
#include "pso/player/TObjPlayer.h"

#pragma inline_depth(1)
#pragma auto_inline off
#pragma dont_inline off

#include <stddef.h>
#include "pso/boss/volopt/TBoss3Volopt.h"
#include "pso/boss/darkfalz/TBoss4Type2.h"
#include "pso/boss/olgaflow/TBoss6PlotFalz.h"
#include "pso/enemy/lappy/TObjEneLappy.h"
#include "pso/network/TLobby.h"
#include "pso/enemy/BattleParameters.h"
#include <ginja/TextureState.h>

#include "pso/ui/hud/TNowLoading.h"
#include "pso/effect/particle/TParticleCtrl.h"
#include "pso/system/SoundEffect.h"
#include "pso/player/PlayerCommands.h"
#include "pso/object/base/TObjCharaHelpers.h"
#include <ginja/AngleLookup.h>
#include "pso/render/render_util.h"
#include "pso/system/task/TObject.h"
#include "pso/enemy/dd/TObjEneDD.h"
#include "pso/ui/hud/TRaderMapCore.h"
#include "pso/math/InverseTrig.h"
#include <ginja/MatrixVector.h>
#include <ginja/MatrixTransforms.h>
#include <ginja/MatrixOps.h>
#include <ginja/MatrixStack.h>
#include <ginja/MatrixReflect.h>
#include "pso/object/base/ActorCollision.h"
#include "pso/system/task/TMainTask.h"
#include "pso/enemy/BattleParamTables.h"
#include "fused.h"
#include "ArrayCount.h"

CollisionBody TBoss6Mine::collision_body_template[1] = {
    { { 0.0f, 0.0f, 0.0f }, 15.0f, 0.0f, 0, 0x801B, { 0.0f, 0.0f, 0.0f }, 0.0f },
};

const char *TBoss6Mine::class_name = "TBoss6Mine";

f32 asinf(f32 x) {
    return asin(x);
}

TBoss6Mine *TBoss6Mine::create(TBoss6MineSetData *set_data) {
    return new TBoss6Mine(new TObjControl((TObject *)tl_04), set_data);
}

#pragma push
#pragma fp_contract on

TBoss6Mine::TBoss6Mine(TObject *parent, TBoss6MineSetData *set_data) : TObjEnemy(parent) {
    EnemyStateRecord record;
    f32 f;
    m_name = TBoss6Mine::class_name;
    owner = set_data->owner;
    VecCopy(&position, &set_data->origin);
    VecCopy(&target_pos, &set_data->offset);
    heading = set_data->heading;
    seed = set_data->seed;
    add_target_attributes(TARGET_ATTRIBUTE_DARK);
    apply_set_data(&set_data->placement);
    if (exchange_object_state(&record, 1) != 0) {
        record.flags = 0;
        record.damage = 0;
        exchange_object_state(&record, 0);
    }
    scene_archive = TBoss6PlotFalz::get_scene_archive();
    texlist = 0;
    model = 0;
    VecCopy(&prev_position, VecCopy(&home_position, VecCopy(&center, &position)));
    init_collision_body_parts(this, TBoss6Mine::collision_body_template,
                              ARRAY_COUNT(TBoss6Mine::collision_body_template));
    VecCopy(&body_center, &position);
    velocity.z = 0.0f;
    velocity.y = 0.0f;
    velocity.x = 0.0f;
    target = 0;
    bind_enemy_combat_stats(register_boss(45), dispatch_shared_handler_b(45), register_object(45));
    referenceHp = hp;
    register_by_id();
    set_param(RT_INDEX_UNKNOWN);
    rise_delay = (s32)FUSED_MUL_ADD(136.0f, next_random_float(&seed), 7.0f);
    spread_frames = 150 - rise_delay;
    arm_delay = (s32)FUSED_MUL_ADD(57.0f, next_random_float(&seed), 3.0f);
    travel_distance = __fmadds(80.0f, next_random_float(&seed), 120.0f);
    f = dispatch_shared_handler_a(45)->values.floats[0];
    damage = f;
    if (0.0f == f) {
        damage = 20;
    }
    fade_amount = 0.0f;
    VecCopy(&start_pos, &position);
    anim_frame = 1.0f;
    yaw = 0;
    pitch = 0;
    spin = 0;
    state_frames = 0;
    state = BOSS6_MINE_STATE_TRAVEL;
    emitter = create_particle_emitter(&position, 326);
    if (emitter != NULL) {
        emitter->set_flags(PARTICLE_FLAG_ANY_DISTANCE);
    }
}

#pragma pop

TBoss6Mine::~TBoss6Mine() {
    if (this->emitter != NULL) {
        TParticleCtrl::release(this->emitter);
        this->emitter = 0;
    }
    free_collision_body_parts(this);
    if (this->owner != NULL) {
        this->owner->tick_timer();
    }
}

void TBoss6Mine::run_task() {
    u32 color;
    if (check_demo_mode()) {
        return;
    }
    if (!TBoss6PlotFalz::is_type1_active()) {
        this->owner = NULL;
        queue_destruction();
        return;
    }
    if (TObjEneDD::query_teammate_state() != 0) {
        return;
    }
    VecCopy(&this->prev_position, &this->position);
    static void (TBoss6Mine::*const handlers[BOSS6_MINE_STATE_COUNT])() = {
        &TBoss6Mine::state_0, &TBoss6Mine::state_1, &TBoss6Mine::state_2, &TBoss6Mine::state_3,
        &TBoss6Mine::state_4, &TBoss6Mine::state_5, &TBoss6Mine::state_6, &TBoss6Mine::state_7,
    };
    void (TBoss6Mine::*handler)() = handlers[this->state];
    if (handler != 0) {
        (this->*handler)();
    }
    copy_pos();
    if (this->state == BOSS6_MINE_STATE_RISE) {
        update_collisions();
        submit_cursor_candidate(this, -1);
    }
    color = 0xFF7F5126;
    if (this->state == BOSS6_MINE_STATE_RISE) {
        color = RADAR_ENEMY_COLOR;
    }
    add_radar_scaled_marker(&this->position, color, 1, 1, 1.0f);
    update_facing_angles();
    this->fade_amount += -0.06666667f;
    if (this->fade_amount < 0.0f) {
        this->fade_amount = 0.0f;
    }
    if (this->emitter != 0) {
        this->emitter->set_position(&this->position);
    }
    if (is_far_from_origin()) {
        queue_destruction();
    }
}

void TBoss6Mine::state_0() {
    f32 step;
    f32 height;
    s32 frames;
    s32 left;
    frames = this->state_frames;
    step = this->travel_distance / 30.0f;
    if (frames > 15) {
        left = 30 - frames;
        if (left > 0) {
            height = this->start_pos.y;
            this->start_pos.y = (f32)(height + ((-50.0f - height) / (f32)left));
        }
    }
    this->position.x = (f32)__fmadds(step, sin_table_lookup(this->heading), this->position.x);
    this->position.z = (f32)__fmadds(step, cos_table_lookup(this->heading), this->position.z);
    this->position.y =
        (f32)__fmadds(-100.0f, sin_table_lookup((s32)(this->state_frames << 15) / 30), this->start_pos.y);
    frames = this->state_frames + 1;
    this->state_frames = frames;
    if (frames > 30) {
        this->state_frames = 0;
        this->state = BOSS6_MINE_STATE_RISE_DELAY;
    }
}

void TBoss6Mine::state_1() {
    s32 frames = this->state_frames + 1;
    this->state_frames = frames;
    if (frames > (s32)this->rise_delay) {
        this->state_frames = 0;
        this->state = BOSS6_MINE_STATE_RISE;
    }
}

void TBoss6Mine::state_2() {
    this->anim_frame += 0.33333334f;
    if (this->anim_frame >= 10.0f) {
        this->anim_frame -= 10.0f;
    }
    this->position.y += 0.6944444f;
    if (this->position.y >= 75.0f) {
        this->position.y = 75.0f;
        this->state_frames = 0;
        this->state = BOSS6_MINE_STATE_SPREAD;
    }
    play_persistent_sound(0x4003B21C, this, &this->position, 0, 0);
}

void TBoss6Mine::state_3() {
    Vec v;
    f32 len;
    f32 remaining;
    f32 radius;
    remaining = (f32)((s32)this->spread_frames - this->state_frames + 1);
    VecCopy(&v, &this->position);
    v.y = 0.0f;
    len = vector_length(&v);
    if (len > 0.00001f) {
        normalize_vector(&v);
    }
    radius = len + (120.0f - len) / remaining;
    this->position.x = radius * v.x;
    this->position.z = radius * v.z;
    this->anim_frame += 0.8333334f;
    if (this->anim_frame >= 9.0f) {
        this->anim_frame = 9.0f;
    }
    if (++this->state_frames > (s32)this->spread_frames) {
        this->state_frames = 0;
        this->state = BOSS6_MINE_STATE_ARM_DELAY;
    }
}

void TBoss6Mine::state_4() {
    s32 frames = this->state_frames + 1;
    this->state_frames = frames;
    if (frames > (s32)this->arm_delay) {
        this->state_frames = 0;
        this->state = BOSS6_MINE_STATE_FLY_TO_TARGET;
        play_sound_effect(0x4003B51D, &this->position, 0, 0);
    }
}

#pragma push
#pragma opt_common_subs off

void TBoss6Mine::state_5() {
    Vec step;
    Vec ground;
    f32 ground_y;
    VecCopy(&step, &this->target_pos);
    subtract_vector(&step, &this->position);
    if (vector_length(&step) <= 8.333333f) {
        this->state_frames = 0;
        this->state = BOSS6_MINE_STATE_EXPLODE;
        return;
    }
    normalize_vector(&step);
    step.x *= 8.333333f;
    step.y *= 8.333333f;
    step.z *= 8.333333f;
    vec3_add_to(&this->position, &step);
    VecCopy(&ground, &this->position);
    ground_y = ground.y - 10.0f;
    ground.y = ground_y;
    if ((project_actor_to_ground(this, &ground, 0) != 0) && (ground_y < ground.y)) {
        ground.y += 10.0f;
        VecCopy(&this->position, &ground);
        this->state_frames = 0;
        this->state = BOSS6_MINE_STATE_EXPLODE;
    }
}

#pragma pop

void TBoss6Mine::state_6() {
    explode_damage_players();
    spawn_particle_effect_with_flags(&this->position, 251, PARTICLE_FLAG_ANY_DISTANCE);
    spawn_particle_effect_with_flags(&this->position, 252, PARTICLE_FLAG_ANY_DISTANCE);
    TBoss6PlotFalz::apply_radial_effect_to_players(&this->position, (s16)0xC0, (s16)0xF, 100.0f);
    queue_destruction();
}

void TBoss6Mine::state_7() {
    spawn_particle_effect_with_flags(&this->position, 252, PARTICLE_FLAG_ANY_DISTANCE);
    queue_destruction();
}

void TBoss6Mine::explode_damage_players() {
    s32 count = TLobby::get_game_mode();
    for (s32 i = 0; i < count; i++) {
        TObjPlayer *player = TObjPlayer::get_player_data(i);
        if (TBoss6PlotFalz::is_active(player)) {
            Vec v = position;
            subtract_vector(&v, &player->position);
            v.y = 0.0f;
            if (!(vector_length(&v) > 22.5f)) {
                DirectAttackPayload h;
                s32 damage = TBoss6PlotFalz::rand_vary_count(this->damage, 0.1f);
                h.kind = ATTACK_KIND_FIRE;
                h.power = damage;
                player->receive_direct_attack(this, h, 0, -1, -1);
            }
        }
    }
    play_sound_effect(0x4003BA1E, &this->position, 0, 0);
}

s32 TBoss6Mine::is_far_from_origin() {
    return vector_length(&position) > 500.0f;
}

void TBoss6Mine::update_facing_angles() {
    Vec v;
    s32 a;
    s32 b;
    switch (this->state) {
    case BOSS6_MINE_STATE_FLY_TO_TARGET:
    case BOSS6_MINE_STATE_EXPLODE:
        VecCopy(&v, &position);
        subtract_vector(&v, &prev_position);
        if (vector_length(&v) <= 0.00001f) {
            a = 0;
            b = 0;
        } else {
            normalize_vector(&v);
            a = RADIANS_TO_ANGLE * atan2_float(-v.x, -v.z);
            b = RADIANS_TO_ANGLE * asinf(v.y);
            if (b < -ANGLE_DEGREES(45)) {
                b = -ANGLE_DEGREES(45);
            } else if (b > ANGLE_DEGREES(45)) {
                b = ANGLE_DEGREES(45);
            }
        }
        yaw = approach_angle_limited(yaw, a, ANGLE_DEGREES(24));
        pitch = approach_angle_limited(pitch, b, ANGLE_DEGREES(6));
        spin += ANGLE_DEGREES(12);
        break;
    }
}

void TBoss6Mine::render() {
    push_matrix();
    post_translate_matrix(&position.x);
    rotate_matrix_y(NULL, yaw);
    rotate_matrix_x(NULL, pitch);
    rotate_matrix_y(NULL, spin);
    draw();
    pop_matrix();
}

void TBoss6Mine::draw() {
    NJS_TEXLIST *texlist;
    NJS_MOTION *bml_motion;
    NJS_OBJECT *bml_model;

    set_motion_packed_rotation();
    texlist = get_bml_texlist(scene_archive, 2);
    bml_model = get_bml_model(scene_archive, 2);
    bml_motion = get_bml_motion(scene_archive, 0);
    set_texture_list(texlist);
    apply_boss6_hit_flash_color(this->fade_amount, 0.0f);
    draw_model_motion(bml_model, bml_motion, this->anim_frame);
    TBoss6PlotFalz::update_camera_target();
    clear_motion_packed_rotation();
}

void TBoss6Mine::copy_pos() {
    VecCopy(&body_center, &position);
}

void TBoss6Mine::run_hit_reaction() {
    this->actorFlags = (this->actorFlags & ~ACTOR_FLAG_HIT);
    this->fade_amount = 1.0f;
}

void TBoss6Mine::run_death_reaction() {
    if (this->state != BOSS6_MINE_STATE_DEAD) {
        this->state = BOSS6_MINE_STATE_DEAD;
    }
}

void TBoss6Mine::render_shadows() {
    if (position.y >= 0.0f) {
        TObjEnemy::render_shadows();
    }
}
