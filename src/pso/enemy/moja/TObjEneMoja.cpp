#include "pso/technique/TTecZondeEff.h"
#include "pso/system/memory.h"
#include "pso/enemy/EnemyTargeting.h"
#include "pso/effect/particle/ParticleFactory.h"
#include "pso/animation/SampledMotionPoints.h"
#include "pso/npc/TObjNpcEnemy.h"
#include "pso/npc/NpcAnimationBinding.h"
#include "pso/player/PlayerAttackParams.h"
#include <ginja/ChunkModelDraw.h>
#include "types.h"
#include "pso/enemy/BattleParameters.h"
#include "pso/object/base/TObjMotion.h"
#include "pso/system/vector.h"
#include "pso/enemy/gibbles/TObjEneGibbles.h"
#include "pso/technique/TTecZondeEff.h"
#include "pso/enemy/lappy/TObjEneLappy.h"
#include "pso/player/TObjPlayer.h"
#include "pso/enemy/TObjEnemy.h"
#include "pso/enemy/moja/TObjEneMoja.h"
#include "pso/enemy/BattleParameters.h"
#include <ginja/MatrixReflect.h>
#include "pso/system/SoundEffect.h"
#include "pso/player/PlayerCommands.h"
#include <ginja/MatrixStack.h>
#include "pso/effect/particle/TParticleCtrl.h"
#include "pso/boss/derolle/TObjBoss2Tunnel.h"
#include "pso/enemy/berura/TObjEneRe7Berura.h"
#include "pso/render/RenderFadeState.h"
#include "pso/camera/TCameraCtrl.h"
#include "pso/ui/hud/TRaderMapCore.h"
#include "pso/technique/TTecFoie.h"
#include "pso/technique/TTecGiBarta.h"
#include "pso/technique/TTecMegid.h"
#include <ginja/TextureState.h>
#include "pso/boss/darkfalz/TOBoss4Rock.h"
#include "pso/effect/TAttackTrace.h"
#include "pso/object/base/ActorCollision.h"
#include "pso/system/BmlResource.h"
#include "pso/system/BmlResourceDescriptor.h"
#include "pso/network/TLobby.h"
#include <ginja/DebugFont.h>

#include "pso/object/base/TObjChara.h"

#include "pso/system/task/TObject.h"
#include "pso/system/task/TMainTask.h"
#include "pso/object/TObjControl.h"
#include "pso/ui/TLevelSelect.h"
#include <ginja/MatrixVector.h>
#include <ginja/MatrixTransforms.h>

#include "pso/object/base/TObjCharaHelpers.h"
#include "pso/render/render_util.h"
#include "pso/map/CsnQuery.h"
#include "pso/object/ambient/TObjLight_SceneLights.h"
#include <ginja/MatrixOps.h>
#include <ginja/MatrixStack.h>
#include "pso/math/ScratchVectors.h"
#include "pso/network/client_id.h"
#include "pso/render/model_render_state.h"
#include "pso/boss/volopt/EnemyEffectHelpers.h"
#include "pso/player/TPlyDispData.h"
#include "pso/object/base/TObjBase.h"
#include "pso/player/PlayerSlots.h"
#include "pso/object/TDeadSpot.h"
#include "pso/enemy/shark/TObjEneShark.h"
#include "pso/enemy/BattleParamTables.h"
#include "pso/audio/SoundRequests.h"
#include "AngleUnits.h"
#include "pso/object/base/EntityId.h"
#include "ArrayCount.h"
#include "pso/system/Difficulty.h"
#include "pso/enemy/EnemyRtIndex.h"
#include "pso/object/base/AttackKind.h"
#include "pso/object/base/ActorStatusFlags.h"
extern "C" {
// The Moja passes its behaviour parameters too; enemy_pursue_point does not read them.
f32 enemy_pursue_point(TObjEnemy *enemy, s32 turn_speed, Vec point, BattleMovementParams *params, f32 speed, f32 step);
s32 select_enemy_destination(TObjChara *chara, Vec dest, s32 flags);
s32 copy_position_if_valid(TObjChara *chara, Vec pos);
}
void calc_velocity_toward_destination(TObjChara *chara, Vec from, Vec to, f32 speed);

// The Moja's models and motions, and the archive that holds them; the second
// set is the one Ultimate loads.
const char *moja_model_names[] = { "bm2c_s_moj_body.nj", "bm2f_s_moj_body.nj", "bm2w_s_moj_body.nj", NULL };
const char *moja_motion_names[] = { "cstand_bm2c_s_moj_body.njm", "cwalk_bm2c_s_moj_body.njm",
                                    "damage_bm2f_s_moj_body.njm", "deadb_bm2f_s_moj_body.njm",
                                    "dead_bm2f_s_moj_body.njm",   "giva_bm2f_s_moj_body.njm",
                                    "hoe_bm2f_s_moj_body.njm",    "jump_bm2f_s_moj_body.njm",
                                    "punch_bm2f_s_moj_body.njm",  "stand_bm2f_s_moj_body.njm",
                                    "walk_bm2f_s_moj_body.njm",   NULL };
BmlResourceDescriptor moja_bml_descriptor = { "bm_ene_bm2_moja.bml", moja_model_names, moja_motion_names, 3, 11 };
const char *moja_ultimate_model_names[] = { "bm2c_s_moj_body.nj", "bm2f_s_moj_body.nj", "bm2w_s_moj_body.nj", NULL };
const char *moja_ultimate_motion_names[] = { "cstand_bm2c_s_moj_body.njm", "cwalk_bm2c_s_moj_body.njm",
                                             "damage_bm2f_s_moj_body.njm", "deadb_bm2f_s_moj_body.njm",
                                             "dead_bm2f_s_moj_body.njm",   "giva_bm2f_s_moj_body.njm",
                                             "hoe_bm2f_s_moj_body.njm",    "jump_bm2f_s_moj_body.njm",
                                             "punch_bm2f_s_moj_body.njm",  "stand_bm2f_s_moj_body.njm",
                                             "walk_bm2f_s_moj_body.njm",   NULL };
BmlResourceDescriptor moja_ultimate_bml_descriptor = { "bm_ene_bm2_moja_a.bml", moja_ultimate_model_names,
                                                       moja_ultimate_motion_names, 3, 11 };

// The Moja's actions (TObjMotion::action_table).
TObjMotionAction moja_motion_actions[9] = {
    { MOTION_MODE_LOOP, 0, 9, 0.5f, 0x1 },  { MOTION_MODE_CHAIN, 2, 6, 0.7f, 0x20 },
    { MOTION_MODE_LOOP, 0, 10, 0.6f, 0x1 }, { MOTION_MODE_CHAIN, 0, 8, 0.7f, 0x4 },
    { MOTION_MODE_CHAIN, 0, 5, 0.4f, 0x4 }, { MOTION_MODE_CHAIN, 0, 7, 0.5f, 0x4 },
    { MOTION_MODE_CHAIN, 0, 2, 0.8f, 0x8 }, { MOTION_MODE_ONCE, 7, 4, 0.7f, 0x10 },
    { MOTION_MODE_ONCE, 7, 3, 0.7f, 0x10 }
};
EnemyMoveParams moja_movement_params[2] = { { 250.0f, 0.75f, 0x400, { 0x1E0000, 0, 0, 0 } },
                                            { 250.0f, 0.75f, 0x400, { 0, 0x1E0000, 0, 0 } } };
CollisionBody moja_collision_body = { { 0.0f, 20.0f, 0.0f },
                                      12.5f,
                                      0.0f,
                                      COLLISION_SHAPE_SPHERE,
                                      COLLISION_BODY_ENABLED | COLLISION_BODY_LOW | COLLISION_BODY_ENEMY,
                                      { 0.0f, 0.0f, 0.0f },
                                      0.0f };

const char *moja_name = "TObjEneMoja";

// What load_resources sets up and free_resources releases: the combat stat
// blocks of the two variants, the archive and the punch's sampled trail.
player_stats **moja_boss_stats_handles;
AttackParams **moja_attack_params;
ActorParamBlock **moja_object_handles;
BattleMovementParams **moja_behavior_params;
BmlResource *moja_bml_resource;
SampledMotionPoints *moja_punch_points;

// The collision flags the Moja gets back when it can be hit again.
static const s32 moja_hittable_body_flags = COLLISION_BODY_ENABLED | COLLISION_BODY_ENEMY;

TObjEneMoja::TObjEneMoja(TObject *parent, EnemyPlacement *setData) : TObjEnemy(parent) {
    m_name = moja_name;
    apply_set_data(setData);
    init_position_vectors();
    mode = MOJA_MODE_IDLE;
    phase = MOJA_IDLE_PHASE_START;
    techniqueChance = 0.3f + parameters[1];
    if (techniqueChance < 0.0f) {
        techniqueChance = 0.0f;
    } else if (1.0f < techniqueChance) {
        techniqueChance = 1.0f;
    }
    jumpChance = 0.6f + parameters[2];
    if (jumpChance < 0.0f) {
        jumpChance = 0.0f;
    } else if (1.0f < jumpChance) {
        jumpChance = 1.0f;
    }
    set_appearance_from_param();
    select_rare_variant();
    subtype = 1;
    action_table = moja_motion_actions;
    set_action_table(action_table);
    motion_list = moja_bml_resource->motions;
    requested_action = 0;
    set_animation(requested_action);
    set_requested_action(requested_action);
    init_collision_body_parts(this, &moja_collision_body, 1);
    attack = MOJA_ATTACK_PUNCH;
    bind_enemy_combat_stats(moja_boss_stats_handles[variant], moja_attack_params[attack + variant * MOJA_ATTACK_COUNT],
                            moja_object_handles[variant]);
    movementParameters = &moja_movement_params[variant];
    referenceHp = hp;
    update_prev_position();
    copy_position();
    register_object_by_id();
    resetTimer = 0;
    timer = resetTimer;
    unused_37C = 0;
    attackSequence = -1;
    roar = 1;
    add_target_attributes(TARGET_ATTRIBUTE_NATIVE);
    actorFlags |= ACTOR_FLAG_UNTARGETABLE;
    sinkOffset = 0.0f;
    attack_trace = TAttackTraceStrip::create(0xFF303030, 0x0A303030);
    for (s32 i = 0; i < ARRAY_COUNT(camera_fades); i++) {
        camera_fades[i].activate_and_dispatch();
    }
    clear_lobby_object_state();
}

TObjEneMoja::~TObjEneMoja() {
    if (attack_trace != NULL) {
        attack_trace->queue_destruction();
        attack_trace = NULL;
    }
    free_collision_body_parts(this);
}

void TObjEneMoja::load_resources() {
    switch (game_difficulty_selection) {
    case DIFFICULTY_ULTIMATE: {
        BmlResource *memory = new BmlResource(1, &moja_ultimate_bml_descriptor, 0, 0, NULL);
        moja_bml_resource = memory;
        break;
    }
    default: {
        BmlResource *memory = new BmlResource(1, &moja_bml_descriptor, 0, 0, NULL);
        moja_bml_resource = memory;
        break;
    }
    }
    SampledMotionPoints *points = new SampledMotionPoints(2, 9.0f, 16.0f, 0.7f);
    moja_punch_points = points;
    Vec first;
    Vec second;
    first.x = first.y = first.z = 0.0f;
    second.x = -20.0f;
    second.y = 0.0f;
    second.z = 0.0f;
    points->sample_node_offsets(moja_bml_resource->models[1].model,
                                (NJS_MOTION *)moja_bml_resource->motions[moja_motion_actions[3].motion].motion, 38,
                                &first, &second);
    moja_boss_stats_handles = new player_stats *[2];
    moja_attack_params = new AttackParams *[6];
    moja_object_handles = new ActorParamBlock *[2];
    moja_behavior_params = new BattleMovementParams *[2];
    moja_boss_stats_handles[0] = register_boss(73);
    moja_boss_stats_handles[1] = register_boss(74);
    moja_attack_params[0] = dispatch_shared_handler_b(72);
    moja_attack_params[1] = dispatch_shared_handler_b(73);
    moja_attack_params[2] = dispatch_shared_handler_b(74);
    moja_attack_params[3] = dispatch_shared_handler_b(75);
    moja_attack_params[4] = dispatch_shared_handler_b(76);
    moja_attack_params[5] = dispatch_shared_handler_b(77);
    moja_object_handles[0] = register_object(72);
    moja_object_handles[1] = register_object(73);
    moja_behavior_params[0] = dispatch_shared_handler_a(72);
    moja_behavior_params[1] = dispatch_shared_handler_a(73);
    s16 ids[3] = { 0x32, 0x33, 0x34 };
    NpcAnimationBinding binding = { moja_bml_resource->motions, moja_motion_actions, 0, 2, 9 };
    for (s32 i = 0; i < ARRAY_COUNT(ids); i++) {
        TObjNpcEnemy::register_animated_chunk(ids[i], moja_bml_resource->models[i].model,
                                              moja_bml_resource->models[i].texlist, &binding,
                                              moja_collision_body.radius, 0.0f);
    }
}

void TObjEneMoja::free_resources() {
    if (moja_boss_stats_handles != NULL) {
        delete[] moja_boss_stats_handles;
        moja_boss_stats_handles = NULL;
    }
    if (moja_attack_params != NULL) {
        delete[] moja_attack_params;
        moja_attack_params = NULL;
    }
    if (moja_object_handles != NULL) {
        delete[] moja_object_handles;
        moja_object_handles = NULL;
    }
    if (moja_behavior_params != NULL) {
        delete[] moja_behavior_params;
        moja_behavior_params = NULL;
    }
    if (moja_punch_points != NULL) {
        delete moja_punch_points;
        moja_punch_points = NULL;
    }
    if (moja_bml_resource != NULL) {
        delete moja_bml_resource;
        moja_bml_resource = NULL;
    }
}

void *TObjEneMoja::create(EnemyPlacement *setData) {
    TObjControl *parent = new TObjControl(tl_04);
    return new TObjEneMoja(parent, setData);
}

void TObjEneMoja::run_task() {
    u16 id;
    TObjPlayer *player;
    TObjChara *t;
    if (check_demo_mode() == 1) {
        moja_run_task_stub(this);
        return;
    }
    id = this->targetId;
    if (id < 0x1000U) {
        player = get_player_by_client_id(id);
        if (player != NULL) {
            if (player->get_floor() == get_current_floor()) {
                this->target = player;
                goto done;
            }
        }
        this->target = NULL;
    done:;
    } else if (id < 0x4000U) {
        this->target = get_enemy_entity(id);
    } else {
        this->targetId = NO_ENTITY_ID;
        this->target = NULL;
    }
    {
        switch (this->mode) {
        case MOJA_MODE_IDLE:
            update_idle_state();
            break;
        case MOJA_MODE_APPEARANCE_JUMP:
            update_appearance_jump();
            break;
        case MOJA_MODE_APPEARANCE_DROP_UNUSED:
            update_appearance_drop();
            break;
        case MOJA_MODE_APPROACH:
            update_approach_state();
            break;
        case MOJA_MODE_PUNCH_ATTACK:
            update_punch_attack();
            break;
        case MOJA_MODE_TECHNIQUE:
            update_technique_state();
            break;
        case MOJA_MODE_ATTACK_JUMP:
            update_attack_jump();
            break;
        case MOJA_MODE_MISS:
            update_invincibility();
            break;
        case MOJA_MODE_HIT:
            update_ground_effect();
            break;
        case MOJA_MODE_DEATH:
            update_death_state();
            break;
        }
    }
    update_prev_position();
    copy_position();
    submit_cursor_candidate(this, -1);
    t = this->target;
    if ((t != NULL) && (t->actorFlags & (ACTOR_FLAG_DEAD | ACTOR_FLAG_HIDDEN))) {
        this->attackSequence = -1;
        (this->timer) = 0;
        (this->actorFlags) = (s32)((this->actorFlags) & 0xFFDFFFFF);
        this->target = NULL;
    }
    this->frame_timer++;
    minimap_render_dot(&this->position, RADAR_ENEMY_COLOR, 1, 0);
}

void TObjEneMoja::render() {
    Vec pos;
    RenderFadeState *fade;
    s32 cam;
    s32 vis;
    s32 draw;
    s32 id;
    cam = 0;
    if (is_split_screen()) {
        cam = TCameraCtrl::get_camera_mode();
    }
    vis = this->classify_actor_view_detail(250.0f, 500.0f, 30.0f);
    if (vis == 0) {
        return;
    }
    select_actor_lighting(this);
    set_texture_list(texlist);
    id = model_render_flags;
    fade = &camera_fades[cam];
    saved_model_render_flags = id;
    saved_chunk_polygon_flags_and_mask = chunk_polygon_flags_and_mask;
    saved_chunk_polygon_flags_or_mask = chunk_polygon_flags_or_mask;
    model_render_flags = id | 1;
    fade->update();
    draw = 1;
    if (fade->updateFromCamera(&position) == 1) {
        fade->set_flags_and_apply_damage_color();
        if (defer_render() != 0) {
            draw = 0;
        } else {
            model_render_flags &= ~1;
        }
    }
    if (draw != 0) {
        set_motion_packed_rotation();
        push_matrix();
        translate_matrix(0, 0.0f, sinkOffset, 0.0f);
        post_translate_matrix(&position.x);
        rotate_matrix_y(0, rotation.y);
        if (check_demo_mode() == 1) {
            draw_chunk_object(model);
        } else {
            toggle_particle_effect();
            if (vis == 1) {
                this->draw();
            } else {
                draw_motion_model();
            }
            end_effect_render();
        }
        pop_matrix();
        clear_motion_packed_rotation();
    }
    model_render_flags &= ~1;
    if (fade->updateFromCamera(&position) == 1) {
        fade->clear_flag_and_notify();
    }
    chunk_polygon_flags_and_mask = saved_chunk_polygon_flags_and_mask;
    chunk_polygon_flags_or_mask = saved_chunk_polygon_flags_or_mask;
    model_render_flags = saved_model_render_flags;
    restore_scene_lighting();
    switch (mode) {
    case MOJA_MODE_IDLE:
    case MOJA_MODE_APPEARANCE_JUMP:
    case MOJA_MODE_DEATH:
        break;
    default:
        pos.x = 2.0f;
        pos.y = 1.0f;
        pos.z = 2.0f;
        draw_ground_shadow(&pos, 0);
        break;
    }
}

// TObjChara's slot 28. Picks the nearest player or enemy it can reach as the
// target (inferred purpose; the slot has no evidenced name).
void TObjEneMoja::refresh_target() {
    u16 best_id;
    s32 i;
    u16 id;
    TObjPlayer *p;
    f32 best;
    f32 d;
    TObjPlayer *q;
    u16 tid;
    if (appearance != 1 && ((mode != MOJA_MODE_IDLE && target == NULL) || is_actor_cadence_frame(30))) {
        if (test_actor_flags(ACTOR_STATUS_CONFUSE)) {
            i = 0;
            best_id = NO_ENTITY_ID;
            Vec v = { 0.0f, 0.0f, 0.0f };
            best = movementParameters->search_range * movementParameters->search_range;
            for (; i < registered_player_count + registered_enemy_count; i++) {
                p = TObjPlayer::get_player_data(i);
                if (p == NULL) {
                    break;
                }
                id = p->get_entity_id();
                if (id < FIRST_OBJECT_ID && id != entity_id &&
                    !(p->actorFlags & (ACTOR_FLAG_DEAD | ACTOR_FLAG_HIDDEN))) {
                    f32 xx;
                    f32 zz;
                    VecCopy(&v, &p->body_center);
                    subtract_vector(&v, &body_center);
                    xx = v.x * v.x;
                    zz = v.z * v.z;
                    d = xx + zz;
                    if (d < best && check_path_obstructed(this, &p->body_center) != 1 &&
                        csnVector(&body_center, &p->body_center, -1) == NULL) {
                        best_id = id;
                        best = d;
                    }
                }
            }
            targetId = best_id;
        } else {
            targetId = find_nearest_visible_player(this, NULL, movementParameters->search_range);
        }
        tid = targetId;
        if (tid < 0x1000U) {
            q = get_player_by_client_id(tid);
            if (q != NULL) {
                if (q->get_floor() == get_current_floor()) {
                    target = q;
                    return;
                }
            }
            target = NULL;
            return;
        }
        if (tid < 0x4000U) {
            target = get_enemy_entity(tid);
            return;
        }
        targetId = NO_ENTITY_ID;
        target = NULL;
    }
}

s32 TObjEneMoja::update_action_hold_status() {
    if (TObjChara::update_action_hold_status() != 0) {
        switch (this->mode) {
        case MOJA_MODE_IDLE:
        case MOJA_MODE_APPEARANCE_JUMP:
            this->mode = MOJA_MODE_IDLE;
            this->phase = MOJA_IDLE_PHASE_START;
            this->roar = 1;
            this->attackSequence = -1;
            (this->timer) = 0;
            this->appearance = 0;
            this->requested_action = 2;
            clear_actor_flags(ACTOR_FLAG_UNTARGETABLE | ACTOR_FLAG_HIDDEN | ACTOR_FLAG_INVULNERABLE);
            bodies->flags |= COLLISION_BODY_ENABLED;
            break;
        }
        return 1;
    }
    return 0;
}

s32 TObjEneMoja::update_movement_status() {
    if (TObjChara::update_movement_status() != 0) {
        switch (this->mode) {
        case MOJA_MODE_IDLE:
        case MOJA_MODE_APPEARANCE_JUMP:
            this->mode = MOJA_MODE_IDLE;
            this->phase = MOJA_IDLE_PHASE_START;
            this->roar = 1;
            this->attackSequence = -1;
            (this->timer) = 0;
            this->appearance = 0;
            this->requested_action = 2;
            clear_actor_flags(ACTOR_FLAG_UNTARGETABLE | ACTOR_FLAG_HIDDEN | ACTOR_FLAG_INVULNERABLE);
            bodies->flags |= COLLISION_BODY_ENABLED;
            break;
        }
        return 1;
    }
    return 0;
}

void TObjEneMoja::run_idle_action() {
    s32 m;

    m = mode;
    if ((m >= MOJA_MODE_APPROACH) || (m < 0)) {
        phase = 0;
        roar = 1;
        (this->actorFlags) = (s32)((this->actorFlags) | ACTOR_FLAG_UNTARGETABLE);
    }
    switch (appearance) {
    case 0:
        mode = MOJA_MODE_IDLE;
        this->requested_action = 2;
        return;
    case 1:
        mode = MOJA_MODE_APPEARANCE_JUMP;
        this->requested_action = 5;
        return;
    default:
        mode = MOJA_MODE_IDLE;
        this->requested_action = 0;
        return;
    }
}

void TObjEneMoja::update_idle_state() {
    switch (phase) {
    case MOJA_IDLE_PHASE_START:
    default: {
        if (select_enemy_destination(this, home_position, 7) != 0) {
            copy_position_if_valid(this, body_center);
        }
        switch (appearance) {
        case 0:
            phase = MOJA_IDLE_PHASE_WANDER;
            break;
        }
        break;
    }
    case MOJA_IDLE_PHASE_WANDER:
        advance_animation();
        enemy_wander_home(movementParameters->move_speed, 100.0f, 100.0f, movementParameters->turn_speed);
        break;
    }
    refresh_collision_body_centers();
    clear_actor_flags(0x200000);
}

void TObjEneMoja::update_appearance_jump() {
    Vec off;
    Vec tmp;
    Vec delta;
    f32 ticks;
    f32 dist;
    TObjPlayer *p;
    s32 i;
    actorFlags |= ACTOR_FLAG_HIDDEN | ACTOR_FLAG_INVULNERABLE;
    bodies->flags &= ~COLLISION_BODY_ENABLED;
    advance_animation();
    switch (phase) {
    case MOJA_APPEARANCE_JUMP_PHASE_START:
    default:
        off.x = 0.0f;
        off.y = -500.0f;
        off.z = 200.0f;
        push_matrix_from(identity_matrix);
        rotate_matrix_y(0, rotation.y);
        rotate_vector_by_matrix(0, &off, &off);
        pop_matrices(1);
        VecCopy(&tmp, &home_position);
        subtract_vector(&tmp, &off);
        VecCopy(&position, &tmp);
        if (!is_passing_frame(8.0f)) {
            return;
        }
        VecCopy(&move_destination, &home_position);
        VecCopy(&move_origin, &position);
        VecCopy(&delta, &move_destination);
        subtract_vector(&delta, &position);
        rotation.y = (s32)(RADIANS_TO_ANGLE * atan2_float(delta.x, delta.z));
        jumpSpeed = newton_sqrtf(delta.x * delta.x + delta.z * delta.z);
        ticks = 12.0f / play_speed;
        jumpSpeed = jumpSpeed / ticks;
        calc_velocity_toward_destination(this, move_origin, move_destination, jumpSpeed);
        velocity.y = delta.y / ticks;
        phase = MOJA_APPEARANCE_JUMP_PHASE_LEAP;
        break;
    case MOJA_APPEARANCE_JUMP_PHASE_LEAP:
        position.x += velocity.x;
        position.y += velocity.y;
        position.z += velocity.z;
        if (!is_passing_frame(20.0f)) {
            return;
        }
        phase = MOJA_APPEARANCE_JUMP_PHASE_LAND;
        for (i = 0; i < entity_table_count; i++) {
            p = TObjPlayer::get_player_data(i);
            if (p == NULL) {
                break;
            }
            if ((u16)p->get_entity_id() >= FIRST_ENEMY_ID) {
                break;
            }
            if (obj_is_hit_receivable(p)) {
                dist = horizontal_distance_squared(&p->body_center, &body_center);
                if (dist <= 2500.0f) {
                    DirectAttackPayload hit;
                    hit.kind = ATTACK_KIND_PHYSICAL;
                    hit.power = 25.0f;
                    f32 damage = p->receive_direct_attack(this, hit, 0, -1, -1);
                    p->apply_knockback_from_attacker(this, damage);
                }
                if (dist <= 10000.0f && !is_split_screen() && local_client_id == (u16)p->get_entity_id()) {
                    TCameraCtrl::set_shake_preset(CAMERA_SHAKE_LIGHT);
                }
            }
        }
        spawn_particle_effect(&position, 203);
        spawn_particle_effect(&position, 240);
        play_sound_effect(remap_sound_for_area(0x3AD03), &position, 0, 0);
        play_effect_if_v2(-0x300);
        break;
    case MOJA_APPEARANCE_JUMP_PHASE_LAND:
        apply_actor_gravity(this, 0, 0.0f);
        if (action_flags != 4) {
            actorFlags &= 0xF9DFFFFF;
            bodies->flags |= COLLISION_BODY_ENABLED;
            attackSequence = -1;
            timer = 0;
            appearance = 0;
        }
        break;
    }
}

void TObjEneMoja::update_appearance_drop() {
    f32 ticks;
    f32 dist;
    TObjPlayer *p;
    s32 i;
    actorFlags |= ACTOR_FLAG_HIDDEN | ACTOR_FLAG_INVULNERABLE;
    bodies->flags &= ~COLLISION_BODY_ENABLED;
    advance_animation();
    switch (phase) {
    case MOJA_APPEARANCE_DROP_PHASE_START:
    default:
        VecCopy((Vec *)&scratch_vec, &home_position);
        subtract_vector(&scratch_vec, &position);
        rotation.y =
            approach_angle_limited(rotation.y, (s32)(RADIANS_TO_ANGLE * atan2_float(scratch_vec.x, scratch_vec.z)),
                                   movementParameters->turn_speed);
        if (rotation.y >= movementParameters->turn_speed) {
            return;
        }
        requested_action = 5;
        if (!is_passing_frame(8.0f)) {
            return;
        }
        VecCopy(&move_destination, &home_position);
        VecCopy(&move_origin, &position);
        jumpSpeed = newton_sqrtf(scratch_vec.x * scratch_vec.x + scratch_vec.z * scratch_vec.z);
        ticks = 12.0f / play_speed;
        jumpSpeed = jumpSpeed / ticks;
        calc_velocity_toward_destination(this, move_origin, move_destination, jumpSpeed);
        velocity.y = scratch_vec.y / ticks;
        phase = MOJA_APPEARANCE_DROP_PHASE_LEAP;
        break;
    case MOJA_APPEARANCE_DROP_PHASE_LEAP:
        position.x += velocity.x;
        position.y += velocity.y;
        position.z += velocity.z;
        if (!is_passing_frame(20.0f)) {
            return;
        }
        phase = MOJA_APPEARANCE_DROP_PHASE_LAND;
        for (i = 0; i < entity_table_count; i++) {
            p = TObjPlayer::get_player_data(i);
            if (p == NULL) {
                break;
            }
            if ((u16)p->get_entity_id() >= FIRST_ENEMY_ID) {
                break;
            }
            if (obj_is_hit_receivable(p)) {
                dist = horizontal_distance_squared(&p->body_center, &body_center);
                if (dist <= 2500.0f) {
                    DirectAttackPayload hit;
                    hit.kind = ATTACK_KIND_PHYSICAL;
                    hit.power = 25.0f;
                    f32 damage = p->receive_direct_attack(this, hit, 0, -1, -1);
                    p->apply_knockback_from_attacker(this, damage);
                }
                if (dist <= 10000.0f && !is_split_screen() && local_client_id == (u16)p->get_entity_id()) {
                    TCameraCtrl::set_shake_preset(CAMERA_SHAKE_LIGHT);
                }
            }
        }
        spawn_particle_effect(&position, 203);
        spawn_particle_effect(&position, 240);
        play_sound_effect(remap_sound_for_area(0x3AD03), &position, 0, 0);
        play_effect_if_v2(-0x300);
        break;
    case MOJA_APPEARANCE_DROP_PHASE_LAND:
        apply_actor_gravity(this, 0, 0.0f);
        if (action_flags != 4) {
            actorFlags &= 0xF9DFFFFF;
            bodies->flags |= COLLISION_BODY_ENABLED;
            attackSequence = -1;
            timer = 0;
            appearance = 0;
        }
        break;
    }
}

void TObjEneMoja::run_move_action() {
    if ((s16)mode != MOJA_MODE_APPROACH) {
        mode = MOJA_MODE_APPROACH;
        switch ((s32)roar) {
        case 1:
            phase = MOJA_APPROACH_PHASE_START;
            this->requested_action = 1;
            break;
        default:
            phase = MOJA_APPROACH_PHASE_START;
            this->requested_action = 2;
            break;
        }
        attackSequence = -1;
        (this->actorFlags) =
            (s32)((this->actorFlags) & ~(ACTOR_FLAG_UNTARGETABLE | ACTOR_FLAG_HIDDEN | ACTOR_FLAG_INVULNERABLE));
        bodies->flags |= COLLISION_BODY_ENABLED;
        appearance = 0;
    }
}

void TObjEneMoja::update_approach_state() {
    TObjChara *t;
    switch (phase) {
    case MOJA_APPROACH_PHASE_START:
        apply_actor_gravity(this, 0, 0.0f);
        if (is_passing_frame(0.0f)) {
            play_sound_effect(remap_sound_for_area(0x3AD0A), &position, 0, 0);
            play_effect_if_v2(-0x200);
        }
        if (action_flags != 0x20U) {
            set_override_speed(moja_behavior_params[variant]->values.floats[3]);
            requested_action = 2;
            if (select_enemy_destination(this, target->body_center, 1) != 0) {
                copy_position_if_valid(this, body_center);
            }
            phase = MOJA_APPROACH_PHASE_PURSUE;
            roar = 0;
            timer = 150;
        }
        break;
    case MOJA_APPROACH_PHASE_PURSUE:
    default:
        t = target;
        if (t != NULL) {
            if (movementParameters->search_range * movementParameters->search_range <
                enemy_pursue_point(this, movementParameters->turn_speed, t->body_center, moja_behavior_params[variant],
                                   moja_behavior_params[variant]->values.floats[2], 30.0f)) {
                target = NULL;
            }
            if (horizontal_distance_squared(&move_destination, &position) <
                    (movementParameters->move_speed + bodies->radius) *
                        (movementParameters->move_speed + bodies->radius) ||
                --timer < 0) {
                attackSequence = 0;
            }
        }
        if (is_passing_frame(4.0f) || is_passing_frame(19.0f)) {
            play_sound_effect(remap_sound_for_area(0x3A801), &position, 0, 0);
            play_effect_if_v2(-0x400);
        }
        break;
    }
    advance_animation();
    update_collisions();
}

s32 TObjEneMoja::is_target_in_attack_range() {
    s32 angd;
    s32 lim;
    s32 i;
    f32 sq;
    f32 dist;
    f32 radius;
    TObjChara *t;
    CollisionBody *c;
    Vec d;
    if (this->mode > MOJA_MODE_APPEARANCE_JUMP && (t = this->target) != NULL && this->attack_params != NULL &&
        !(t->actorFlags & (ACTOR_FLAG_DEAD | ACTOR_FLAG_HIDDEN))) {
        dist = calc_xz_distance_sq(this, t, &d);
        angd = angle_difference_abs(this->rotation.y, (s32)(RADIANS_TO_ANGLE * atan2_float(d.x, d.z)));
        c = this->target->bodies;
        if (c != NULL) {
            radius = c->radius;
        } else {
            radius = 10.0f;
        }
        for (i = 0; i < MOJA_ATTACK_COUNT; i++) {
            this->attack_params = moja_attack_params[i + (this->variant) * MOJA_ATTACK_COUNT];
            sq =
                (radius + this->attack_params->get_attack_range()) * (radius + this->attack_params->get_attack_range());
            lim = this->attack_params->get_attack_angle();
            if (dist <= sq && angd <= lim) {
                this->attack = i;
                switch (this->attack) {
                case MOJA_ATTACK_PUNCH:
                    if (this->attackSequence == -1) {
                        this->attackSequence = 0;
                    }
                    return 1;
                case MOJA_ATTACK_TECHNIQUE:
                    if (this->attackSequence != -1 && !(this->techniqueChance < 0.00001f)) {
                        if (random_ratio() < this->techniqueChance) {
                            return 1;
                        }
                        this->attackSequence = -1;
                        select_enemy_destination(this, body_center, 1);
                        copy_position_if_valid(this, body_center);
                    }
                    break;
                case MOJA_ATTACK_JUMP:
                    if (this->attackSequence != -1) {
                        if (22500.0f < dist && random_ratio() < this->jumpChance) {
                            return 1;
                        }
                        this->attackSequence = -1;
                        select_enemy_destination(this, body_center, 1);
                        copy_position_if_valid(this, body_center);
                    }
                    break;
                }
            }
        }
    }
    return 0;
}

void TObjEneMoja::run_attack_action() {
    switch (attack) {
    case MOJA_ATTACK_JUMP:
        mode = MOJA_MODE_ATTACK_JUMP;
        requested_action = 5;
        break;
    case MOJA_ATTACK_TECHNIQUE:
        mode = MOJA_MODE_TECHNIQUE;
        requested_action = 2;
        break;
    case MOJA_ATTACK_PUNCH:
    default:
        mode = MOJA_MODE_PUNCH_ATTACK;
        requested_action = 3;
        break;
    }
    phase = 0;
    actorFlags |= 0x200000;
    actorFlags &= ~(ACTOR_FLAG_UNTARGETABLE | ACTOR_FLAG_HIDDEN | ACTOR_FLAG_INVULNERABLE);
    bodies->flags |= COLLISION_BODY_ENABLED;
    appearance = 0;
}

void TObjEneMoja::update_punch_attack() {
    Vec trail[2];
    s32 t;
    s32 n;
    s32 i;
    TObjChara *p;
    TAttackTraceStrip *trace;
    Vec *e;
    switch (phase) {
    case MOJA_PUNCH_ATTACK_PHASE_START:
        set_override_speed(moja_behavior_params[variant]->values.floats[0]);
        phase = MOJA_PUNCH_ATTACK_PHASE_PUNCH;
    case MOJA_PUNCH_ATTACK_PHASE_PUNCH:
        advance_animation();
        if (is_passing_frame(9.0f)) {
            play_sound_effect(remap_sound_for_area(0x3AD04), &position, 0, 0);
            play_effect_if_v2(-0x300);
        }
        if (is_passing_frame(12.0f)) {
            t = test_actor_flags(ACTOR_STATUS_CONFUSE);
            n = registered_player_count;
            if (t != 0) {
                n += registered_enemy_count;
            }
            for (i = 0; i < n; i++) {
                p = TObjPlayer::get_player_data(i);
                if (p == NULL || p == this) {
                    break;
                }
                if (obj_is_hit_receivable(p) && !(p->actorFlags & (ACTOR_FLAG_DEAD | ACTOR_FLAG_HIDDEN)) &&
                    (p->select_melee_contact_body(this, 1.0f) != 0)) {
                    f32 damage = p->receive_physical_attack(this, 1.0f);
                    p->apply_knockback_from_attacker(this, damage);
                    if (0.5f < random_ratio()) {
                        roar = 1;
                    }
                }
            }
        }
        if ((9.0f <= frame) && (frame <= 16.0f)) {
            e = moja_punch_points->lookup(frame);
            if (e != NULL) {
                push_matrix();
                set_matrix_identity(0);
                post_translate_matrix(&position.x);
                rotate_matrix_y(0, rotation.y);
                matrix_mult_vec_array(NULL, e, trail, 2);
                pop_matrix();
                trace = attack_trace;
                if (trace != NULL) {
                    trace->add_segment(&trail[0], &trail[1]);
                }
            }
        }
        if (action_flags != 4U) {
            attackSequence += 1;
            phase = MOJA_PUNCH_ATTACK_PHASE_REST;
            switch (roar) {
            case 1:
                requested_action = 1;
                timer = 0;
                break;
            default:
                requested_action = 0;
                timer = (s16)moja_behavior_params[variant]->values.floats[1];
                break;
            }
        }
        break;
    case MOJA_PUNCH_ATTACK_PHASE_REST:
        advance_animation();
        if (is_passing_frame(0.0f) && (roar == 1)) {
            play_sound_effect(remap_sound_for_area(0x3AD0A), &position, 0, 0);
            play_effect_if_v2(-0x200);
        }
        if (action_flags != 0x20U) {
            if ((f32)--timer < 0.0f) {
                timer = 0;
                phase = MOJA_PUNCH_ATTACK_PHASE_PUNCH;
                roar = 0;
                targetId = NO_ENTITY_ID;
                target = NULL;
                if (attackSequence >= 3) {
                    attackSequence = -1;
                }
                actorFlags &= 0xFFDFFFFF;
            }
        }
        break;
    }
    apply_actor_gravity(this, 0, 0.0f);
    update_collisions();
}

#pragma push
#pragma opt_common_subs off

void TObjEneMoja::update_technique_state() {
    Vec dir;
    Vec pos;
    Angle3 ang;
    s32 ang2;
    void *obj;
    TObjPlayer *p;
    s32 a;
    u16 id;
    id = targetId;
    if (id < FIRST_ENEMY_ID) {
        p = get_player_by_client_id(id);
        if (p != NULL && p->get_floor() == get_current_floor() && get_room() == p->get_room()) {
            target = p;
        } else {
            target = NULL;
        }
    } else if (id < FIRST_OBJECT_ID) {
        target = get_enemy_entity(id);
    } else {
        targetId = NO_ENTITY_ID;
        target = NULL;
    }
    advance_animation();
    switch (phase) {
    case MOJA_TECHNIQUE_PHASE_TURN:
    default:
        if (target == NULL) {
            phase = MOJA_TECHNIQUE_PHASE_DONE;
            attackSequence = -1;
            actorFlags &= 0xFFDFFFFF;
        } else {
            if (select_enemy_destination(this, target->body_center, 1) != 0) {
                copy_position_if_valid(this, body_center);
                a = enemy_turn_toward_dest(movementParameters->turn_speed);
                enemy_set_heading_velocity(movementParameters->move_speed, this, rotation.y);
                move_with_wall_slide(this);
            } else {
                VecCopy(&dir, (const Vec *)&target->body_center);
                subtract_vector(&dir, &body_center);
                a = turn_toward_direction(movementParameters->turn_speed, &dir);
            }
            if (a < 256) {
                phase = MOJA_TECHNIQUE_PHASE_CAST;
                requested_action = 4;
            } else {
                requested_action = 2;
            }
        }
        break;
    case MOJA_TECHNIQUE_PHASE_CAST:
        if (is_passing_frame(22.0f)) {
            pos.x = 0.0f;
            pos.y = 3.0f;
            pos.z = 17.0f;
            push_matrix_from(identity_matrix);
            rotate_matrix_y(0, rotation.y);
            rotate_vector_by_matrix(0, &pos, &pos);
            pop_matrices(1);
            vec3_add_to(&pos, &body_center);
            if (target != NULL) {
                VecCopy(&dir, (const Vec *)&target->body_center);
                subtract_vector(&dir, &body_center);
                ang2 = turn_toward_direction(movementParameters->turn_speed, &dir);
            } else {
                ang2 = attack_params->get_attack_angle();
            }
            if (game_difficulty_selection == DIFFICULTY_ULTIMATE) {
                switch (variant) {
                case 1:
                    if (ang2 < attack_params->get_attack_angle() / 2 && target != NULL) {
                        TTecMegid::create(this, &pos, &target->body_center, calc_technique_level());
                    } else {
                        TTecMegid::create_ex(this, &pos, rotation.y, calc_technique_level());
                    }
                    play_sound_effect(0x4002A60B, &pos, 0, 0);
                    break;
                default:
                    spawn_particle_effect(&pos, 185);
                    spawn_particle_effect(&pos, 186);
                    if (ang2 < attack_params->get_attack_angle() / 2) {
                        if (normalize_vector_safe(&dir) < 0.00001f) {
                            dir.y = dir.x = 0.0f;
                            dir.z = 1.0f;
                            push_matrix_from(identity_matrix);
                            rotate_matrix_y(0, rotation.y);
                            rotate_vector_by_matrix(0, &dir, &dir);
                            pop_matrix();
                        }
                        if (target != NULL) {
                            DirectAttackPayload hit;
                            hit.kind = ATTACK_KIND_THUNDER;
                            hit.power = __fmadds(20.0f, (f32)calc_technique_level(), 240.0f);
                            target->receive_direct_attack(this, hit, 0, -1, -1);
                        }
                    } else {
                        dir.y = dir.x = 0.0f;
                        dir.z = 1.0f;
                        push_matrix_from(identity_matrix);
                        rotate_matrix_y(0, rotation.y);
                        rotate_vector_by_matrix(0, &dir, &dir);
                        pop_matrix();
                    }
                    new TTecZondeEff(tl_07, &pos, &dir, 0x14000000, 20, (f32)(attack_params->get_attack_range()), 1.8f);
                    play_sound_effect(0x4002A408, &pos, 0, 0);
                    break;
                }
            } else {
                switch (variant) {
                case 1:
                    TTecGiBarta::create_ex(this, &pos, rotation.y, calc_technique_level());
                    break;
                default:
                    if (ang2 < attack_params->get_attack_angle() / 2 && target != NULL) {
                        TTecFoie::create_ex(this, &pos, &target->body_center, calc_technique_level());
                    } else {
                        TTecFoie::create(this, &pos, rotation.y, calc_technique_level());
                    }
                    break;
                }
                dir.y = dir.x = 0.0f;
                dir.z = 1.0f;
                push_matrix_from(identity_matrix);
                rotate_matrix_y(0, rotation.y);
                rotate_vector_by_matrix(0, &dir, &dir);
                pop_matrices(1);
                {
                    f32 xx = dir.x * dir.x;
                    f32 yy = dir.y * dir.y;
                    ang.x = (s32)(RADIANS_TO_ANGLE * atan2_float(dir.z, newton_sqrtf(xx + yy)));
                }
                ang.y = 0;
                ang.z = -(s32)(RADIANS_TO_ANGLE * atan2_float(dir.x, dir.y));
                spawn_directional_particle(&pos, &ang, 204);
                play_sound_effect(remap_sound_for_area(0x3E405), &pos, 0, 0);
            }
        }
        if (action_flags != 4) {
            phase = MOJA_TECHNIQUE_PHASE_DONE;
            timer = 30;
        }
        break;
    case MOJA_TECHNIQUE_PHASE_DONE:
        attackSequence++;
        if (attackSequence >= 2) {
            attackSequence = -1;
            actorFlags &= 0xFFDFFFFF;
        } else {
            phase = MOJA_TECHNIQUE_PHASE_TURN;
            timer = 0;
        }
        break;
    }
    apply_actor_gravity(this, (s32 *)(0), 0.0f);
    update_collisions();
}

#pragma pop

void TObjEneMoja::update_attack_jump() {
    Vec delta;
    TObjPlayer *p;
    s32 i;
    f32 d;

    actorFlags |= ACTOR_FLAG_HIDDEN | ACTOR_FLAG_INVULNERABLE;
    bodies->flags &= ~COLLISION_BODY_ENABLED;
    advance_animation();
    switch (phase) {
    case MOJA_ATTACK_JUMP_PHASE_START:
    default:
        apply_actor_gravity(this, 0, 0.0f);
        if (is_passing_frame(8.0f)) {
            if (target != NULL) {
                if (select_enemy_destination(this, target->body_center, 1) != 0) {
                    copy_position_if_valid(this, body_center);
                    VecCopy(&delta, &move_destination);
                    subtract_vector(&delta, &body_center);
                    jumpSpeed = -20.0f + newton_sqrtf(delta.x * delta.x + delta.z * delta.z);
                    jumpSpeed = jumpSpeed / (12.0f / play_speed);
                    phase = MOJA_ATTACK_JUMP_PHASE_LEAP;
                } else {
                    phase = MOJA_ATTACK_JUMP_PHASE_LAND;
                }
            } else {
                phase = MOJA_ATTACK_JUMP_PHASE_LAND;
            }
            spawn_particle_effect(&position, 243);
            play_sound_effect(remap_sound_for_area(0x3A802), &position, 0, 0);
        }
        break;
    case MOJA_ATTACK_JUMP_PHASE_LEAP:
        calc_velocity_toward_destination(this, move_origin, move_destination, jumpSpeed);
        move_with_wall_slide(this);
        if (is_passing_frame(20.0f)) {
            phase = MOJA_ATTACK_JUMP_PHASE_LAND;
            for (i = 0; i < entity_table_count; i++) {
                p = TObjPlayer::get_player_data(i);
                if (p == NULL || (u16)p->get_entity_id() >= FIRST_ENEMY_ID) {
                    break;
                }
                if (obj_is_hit_receivable(p)) {
                    d = horizontal_distance_squared(&p->body_center, &body_center);
                    if (d <= attack_params->get_damage_radius() * attack_params->get_damage_radius()) {
                        DirectAttackPayload hit;
                        hit.kind = ATTACK_KIND_PHYSICAL;
                        hit.power = attack_params->get_atp_min();
                        f32 damage = p->receive_direct_attack(this, hit, 0, -1, -1);
                        p->apply_knockback_from_attacker(this, damage);
                    }
                    if (d <= 10000.0f && !is_split_screen() && local_client_id == (u16)p->get_entity_id()) {
                        TCameraCtrl::set_shake_preset(CAMERA_SHAKE_LIGHT);
                    }
                }
            }
            spawn_particle_effect(&position, 203);
            spawn_particle_effect(&position, 240);
            play_sound_effect(remap_sound_for_area(0x3AD03), &position, 0, 0);
            play_effect_if_v2(-0x300);
        }
        break;
    case MOJA_ATTACK_JUMP_PHASE_LAND:
        apply_actor_gravity(this, 0, 0.0f);
        if (action_flags != 4) {
            actorFlags &= ~0x06200000;
            bodies->flags |= COLLISION_BODY_ENABLED;
            attackSequence = -1;
            timer = 0;
        }
        break;
    }
}

void TObjEneMoja::run_miss_reaction() {
    switch (mode) {
    case MOJA_MODE_PUNCH_ATTACK:
        (this->actorFlags) &= ~ACTOR_FLAG_ATTACK_MISSED;
        ((this->bodies))->flags |= moja_hittable_body_flags;
        referenceHp = (s16)hp;
        roar = 0;
        break;
    default:
        mode = MOJA_MODE_MISS;
        (this->timer) = 15;
    case MOJA_MODE_MISS:
        this->requested_action = 0;
        (this->actorFlags) = (s32)((this->actorFlags) & 0xFF9BFFFF);
        break;
    }
    appearance = 0;
}

void TObjEneMoja::update_invincibility() {
    s16 t;

    advance_animation();
    if (!(actorFlags & ACTOR_FLAG_ON_GROUND)) {
        apply_actor_gravity(this, 0, 0.0f);
    }
    update_collisions();
    t = timer;
    timer = t - 1;
    if (t < 0) {
        actorFlags &= ~ACTOR_FLAG_ATTACK_MISSED;
        bodies->flags |= moja_hittable_body_flags;
        timer = resetTimer;
        referenceHp = hp;
    }
}

void TObjEneMoja::run_hit_reaction() {
    switch (mode) {
    case MOJA_MODE_PUNCH_ATTACK:
        (this->actorFlags) = (s32)((this->actorFlags) & ~(ACTOR_FLAG_HIT | ACTOR_FLAG_HEAVY_DAMAGE | ACTOR_FLAG_HIDDEN |
                                                          ACTOR_FLAG_INVULNERABLE));
        bodies->flags &= ~COLLISION_BODY_HIT;
        referenceHp = (s16)hp;
        roar = 0;
        break;
    default:
        mode = MOJA_MODE_HIT;
    case MOJA_MODE_HIT:
        this->requested_action = 6;
        (this->actorFlags) = (s32)((this->actorFlags) & 0xFFDBFFFF);
        break;
    }
    appearance = 0;
}

void TObjEneMoja::update_ground_effect() {
    advance_animation();
    if (is_passing_frame(0.0f)) {
        play_sound_effect(remap_sound_for_area(0x3A807), &position, 0, 0);
        play_effect_if_v2(-0x300);
    }
    velocity.z = 0.0f;
    velocity.x = 0.0f;
    apply_actor_gravity(this, 0, 0.0f);
    update_collisions();
    if (action_flags != 8U) {
        actorFlags &= ~(ACTOR_FLAG_HIT | ACTOR_FLAG_HEAVY_DAMAGE | ACTOR_FLAG_INVULNERABLE);
        bodies->flags &= ~COLLISION_BODY_HIT;
        referenceHp = hp;
        roar = 0;
    }
}

void TObjEneMoja::run_death_reaction() {
    if ((s16)this->mode != MOJA_MODE_DEATH) {
        this->mode = MOJA_MODE_DEATH;
        this->requested_action = 7;
        bodies->flags &= ~(COLLISION_BODY_ENABLED | COLLISION_BODY_ENEMY);
        spawn_particle_effect(&body_center, 241);
        refresh_lobby_state();
        send_entity_set_flags();
        this->appearance = 0;
    }
}

void TObjEneMoja::update_death_state() {
    Vec v;

    advance_animation();
    if (is_passing_frame(0.0f)) {
        play_sound_effect(remap_sound_for_area(0x3A809), &position, 0, 0);
    }
    if (is_passing_frame(27.0f)) {
        v.x = 0.0f;
        v.y = 10.0f;
        v.z = 0.5f * this->stat_block->proportions;
        push_matrix_from(identity_matrix);
        rotate_matrix_y(0, this->rotation.y);
        rotate_vector_by_matrix(0, &v, &v);
        pop_matrix();
        vec3_add_to(&v, &position);
        play_sound_effect(remap_sound_for_area(0x3AD03), &v, 0, 0);
        play_effect_if_v2(-0x300);
        spawn_particle_effect(&v, 240);
        spawn_dead_spot_kind2_scale15(&v, 20);
        spawn_effect_at_ground(&v, 50);
    }
    if (this->frame < 0.5f * (30.0f * this->play_speed)) {
        move_with_wall_slide(this);
        velocity.x *= 0.5f;
        this->velocity.z *= 0.5f;
    } else if (!((this->actorFlags) & ACTOR_FLAG_ON_GROUND)) {
        apply_actor_gravity(this, 0, 0.0f);
    }
    this->sinkOffset -= 0.1f;
    if (this->sinkOffset < -20.0f) {
        queue_destruction();
    }
}

void TObjEneMoja::select_rare_variant() {
    s32 v;
    v = variant;
    if (v >= 1) {
        variant = 1;
        set_param(RT_INDEX_HILDEBLUE);
        bindModel(2);
        return;
    }
    if (v <= 0) {
        if (random_ratio() < 0.002f) {
            variant = 1;
            set_param(RT_INDEX_HILDEBLUE);
            bindModel(2);
            return;
        }
        variant = 0;
        set_param(RT_INDEX_HILDEBEAR);
        bindModel(1);
    }
}

void TObjEneMoja::set_appearance_from_param() {
    f32 lo = 0.0f;
    if (parameters[0] < lo) {
        parameters[0] = lo;
    } else if (1.0f < parameters[0]) {
        parameters[0] = 1.0f;
    }
    appearance = (s32)parameters[0];
}
