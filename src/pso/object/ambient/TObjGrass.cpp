#include "pso/enemy/EnemyTargeting.h"
#include "pso/system/memory.h"
#include "pso/system/SoundEffect.h"
#include "pso/object/base/HitEligibility.h"
#include "pso/map/CsnGroundQuery.h"
#include "pso/system/EnemyBmlResource.h"
#include "pso/system/BmlResource.h"
#include "pso/effect/particle/ParticleFactory.h"
#include "pso/npc/NpcAnimationBinding.h"
#include "pso/npc/TObjNpcEnemy.h"
#include "pso/system/BmlResourceLoad.h"
#include "pso/animation/SampledMotionPoints.h"
#include "pso/system/SoundEffect.h"
#include "pso/player/PlayerAttackParams.h"
#include <ginja/ChunkModelNodeCallback.h>
#include "types.h"
#include "pso/object/ambient/TObjCGrass.h"
#include "pso/system/AreaSound.h"
#include "pso/system/task/TObject.h"
#include "pso/object/TObjControl.h"
#include "pso/object/ambient/TObjGrassWeb.h"
#include "pso/enemy/panarms/TObjEnePanarms.h"
#include "pso/object/base/TObjMotion.h"
#include "pso/system/vector.h"
#include "pso/object/base/TObjChara.h"
#include "pso/object/base/TObjCharaHelpers.h"
#include "pso/enemy/TObjEnemy.h"
#include <ginja/DebugFont.h>

#include "pso/object/ambient/TObjGrass.h"
#include "pso/enemy/TObjEnemyColorFade.h"
#include "pso/map/FloorArea.h"
#include "pso/effect/particle/TParticleCtrl.h"
#include "pso/boss/volopt/TBoss3Volopt.h"
#include "pso/boss/derolle/TObjBoss2Tunnel_Snapshot.h"
#include "pso/enemy/dd/TObjEneDD.h"
#include "pso/enemy/sinowzoa/TObjEneMe3SinowZoa.h"
#include "pso/enemy/berura/TObjEneRe7Berura.h"
#include "pso/camera/TCameraCtrl.h"
#include "pso/network/TLobby.h"
#include <ginja/TextureState.h>

#include "pso/player/TObjPlayer.h"
#include "pso/player/PlayerCommands.h"
#include <ginja/MatrixReflect.h>
#include <ginja/ProjectedStripDraw.h>
#include <ginja/MatrixStack.h>
#include "pso/boss/darkfalz/TOBoss4Rock.h"
#include "pso/system/task/TMainTask.h"
#include <ginja/MatrixVector.h>
#include "pso/network/TProtocol.h"
#include "pso/math/ScratchVectors.h"
#include "pso/object/base/CollisionActorLookup.h"
#include "pso/object/ambient/TObjLight_SceneLights.h"
#include "pso/boss/volopt/EnemyEffectHelpers.h"
#include "pso/object/base/TObjBase.h"
#include "pso/player/PlayerSlots.h"
#include "pso/ui/hud/TRaderMapCore.h"
#include <ginja/MatrixOps.h>
#include "pso/enemy/EnemyTargeting.h"
#include <ginja/MatrixTransforms.h>
#include <ginja/MatrixStack.h>
#include "pso/render/render_util.h"
#include "pso/network/client_id.h"
#include "pso/render/model_render_state.h"
#include "pso/object/TDeadSpot.h"
#include "pso/object/base/TObjCollidable.h"
#include "pso/ui/TLevelSelect.h"
#include "pso/enemy/EnemyMovement.h"
#include "pso/object/base/ActorCollision.h"
#include "pso/enemy/BattleParameters.h"
#include "pso/enemy/BattleParamTables.h"
#include "pso/audio/SoundRequests.h"
#include "AngleUnits.h"
#include "pso/object/base/EntityId.h"
#include "pso/system/Difficulty.h"
#include "pso/enemy/EnemyRtIndex.h"
#include "pso/object/base/ActorStatusFlags.h"

player_stats *grass_base_stats;
AttackParams **grass_attack_params; // the three attack parameter sets
ActorParamBlock *grass_resistance_stats;
BattleMovementParams *grass_battle_movement_params;
s32 grass_render_node_index;
BmlResource *grass_resource_bundle;
SampledMotionPoints *grass_left_attack_points;  // sampled from the lattack motion
SampledMotionPoints *grass_right_attack_points; // sampled from the rattack motion

extern const char *bm_ene_grass_model_names[2];
extern const char *bm_ene_grass_motion_names[9];
__declspec(section ".data") const char *bm_ene_grass_model_names[2] = {
    "re1_b_grass_base.nj",
    NULL,
};
const char *bm_ene_grass_motion_names[9] = {
    "damege_re1_b_base.njm", "die_re1_b_base.njm",     "lattack_re1_b_base.njm",
    "mad_re1_b_base.njm",    "rattack_re1_b_base.njm", "spit_re1_b_base.njm",
    "wait_re1_b_base.njm",   "walk_re1_b_base.njm",    NULL,
};
BmlResourceDescriptor bm_ene_grass_resource_descriptor = {
    "bm_ene_grass.bml", bm_ene_grass_model_names, bm_ene_grass_motion_names, 1, 8,
};
TObjMotionAction grass_grass_type_param_table[8] = {
    { MOTION_MODE_LOOP, 0, 6, 0.7f, 0x1 },  { MOTION_MODE_LOOP, 1, 7, 1.3f, 0x1 },
    { MOTION_MODE_CHAIN, 0, 2, 0.7f, 0x4 }, { MOTION_MODE_CHAIN, 0, 4, 0.7f, 0x4 },
    { MOTION_MODE_CHAIN, 0, 5, 0.7f, 0x4 }, { MOTION_MODE_CHAIN, 0, 0, 0.6f, 0x8 },
    { MOTION_MODE_ONCE, 5, 1, 0.4f, 0x10 }, { MOTION_MODE_CHAIN, 1, 3, 0.5f, 0x20 },
};
EnemyMoveParams grass_movement_params[1] = {
    { 400.0f, 0.75f, 0x100, { 0x1E0000, 0, 1, 0 } },
};
// clang-format off
CollisionBody grass_collision_body_parts[1] = {
    { { 0.0f, 15.0f, 0.0f }, 10.0f, 0.0f, COLLISION_SHAPE_SPHERE, COLLISION_BODY_ENABLED | COLLISION_BODY_LOW | COLLISION_BODY_ENEMY, { 0.0f, 0.0f, 0.0f }, 0.0f },
};
// clang-format on
const char *grass_class_name = "TObjGrass";
const NpcAnimationBinding grass_spawn_descriptor = { NULL, grass_grass_type_param_table, 0, 1, 8 };
const Vec grass_zero_vector = { 0.0f, 0.0f, 0.0f };
const char *grass_web_class_name = "TObjGrassWeb";

Vec grass_camera_vec;
Vec grass_render_vec;
Vec grass_origin_vec;

void TObjGrass::init_from_table_entry(s32 i) {
    model = grass_resource_bundle->models[i].model;
    texlist = grass_resource_bundle->models[i].texlist;
}

void TObjGrass::clear_hit_targets() {
    s32 i;
    for (i = 0; i < CLIENT_SLOT_COUNT; i++) {
        hit_targets[i] = NULL;
    }
}

TObjGrass::TObjGrass(TObject *parent, EnemyPlacement *set_data) : TObjEnemy(parent) {
    m_name = grass_class_name;
    apply_set_data(set_data);
    init_position_vectors();
    apply_actor_gravity(this, 0, 0.0f);
    motion_list = grass_resource_bundle->motions;
    scale.y = 1.3f;
    variant = 0;
    ((TObjEnemy *)this)->set_param(RT_INDEX_GRASS_ASSASSIN);
    resetTimer = 30;
    timer = resetTimer;
    subtype = 0;
    init_from_table_entry(variant);
    action_table = grass_grass_type_param_table;
    set_action_table(action_table);
    if (0.0f < parameters[1]) {
        move_mode = 2;
    } else {
        move_mode = 1;
    }
    requested_action = 0;
    set_animation(requested_action);
    set_requested_action(requested_action);
    init_collision_body_parts(this, &grass_collision_body_parts[variant], 1);
    attack_kind = GRASS_ATTACK_SWING;
    bind_enemy_combat_stats(grass_base_stats, grass_attack_params[attack_kind], grass_resistance_stats);
    movementParameters = &grass_movement_params[variant];
    referenceHp = hp;
    update_prev_position();
    copy_position();
    register_object_by_id();
    charge_distance = 0.0f;
    mode = GRASS_MODE_IDLE;
    phase = GRASS_IDLE_PHASE_START_FADE_IN;
    particle_timer = 0;
    clear_hit_targets();
    add_target_attributes(TARGET_ATTRIBUTE_A_BEAST);
    set_actor_flags(ACTOR_FLAG_UNTARGETABLE | ACTOR_FLAG_INVULNERABLE);
    fade.reset_obstruction_fade();
    fading_in = 1;
    savers[0] = TAttackTraceStrip::create(0xA0303030, 0xFFFF0088);
    savers[1] = TAttackTraceStrip::create(0xA0303030, 0xFFFF0088);
    view_detail = 0;
    clear_lobby_object_state();
}

TObjGrass::~TObjGrass() {
    s32 i;
    for (i = 0; i < 2; i++) {
        if (savers[i] != NULL) {
            savers[i]->queue_destruction();
            savers[i] = NULL;
        }
    }
    free_collision_body_parts(this);
}

void TObjGrass::load_resources() {
    BmlResource *p;
    if (TObjEneDD::check_v2_mode()) {
        grass_resource_bundle = load_enemy_bml_resource_named(&bm_ene_grass_resource_descriptor, "bm_ene_grass_a.bml");
    } else {
        p = new BmlResource(1, &bm_ene_grass_resource_descriptor, 0, 0, NULL);
        grass_resource_bundle = p;
    }
    grass_render_node_index = 0;
    grass_origin_vec.x = grass_origin_vec.y = grass_origin_vec.z = 0.0f;
    grass_left_attack_points = new SampledMotionPoints(2, 0.0f, 20.0f, 0.7f);
    grass_right_attack_points = new SampledMotionPoints(2, 0.0f, 20.0f, 0.7f);
    grass_left_attack_points->sample_two_nodes(
        (NJS_OBJECT *)grass_resource_bundle->models[0].model,
        (NJS_MOTION *)grass_resource_bundle->motions[grass_grass_type_param_table[2].motion].motion, 0x46, 0x48);
    grass_right_attack_points->sample_two_nodes(
        (NJS_OBJECT *)grass_resource_bundle->models[0].model,
        (NJS_MOTION *)grass_resource_bundle->motions[grass_grass_type_param_table[3].motion].motion, 0x3C, 0x3E);
    grass_attack_params = new AttackParams *[3];
    grass_base_stats = register_boss(78);
    grass_attack_params[0] = (AttackParams *)dispatch_shared_handler_b(81);
    grass_attack_params[2] = (AttackParams *)dispatch_shared_handler_b(82);
    grass_attack_params[1] = (AttackParams *)dispatch_shared_handler_b(83);
    grass_resistance_stats = register_object(77);
    grass_battle_movement_params = dispatch_shared_handler_a(77);
    {
        NpcAnimationBinding binding = grass_spawn_descriptor;
        binding.motions = grass_resource_bundle->motions;
        TObjNpcEnemy::register_animated_chunk(0x35, grass_resource_bundle->models[0].model,
                                              grass_resource_bundle->models[0].texlist, &binding, 10.0f, 0.0f);
    }
}

void TObjGrass::destroy_all() {
    if (grass_attack_params != NULL) {
        delete[] grass_attack_params;
        grass_attack_params = NULL;
    }
    if (grass_right_attack_points != NULL) {
        delete grass_right_attack_points;
        grass_right_attack_points = NULL;
    }
    if (grass_left_attack_points != NULL) {
        delete grass_left_attack_points;
        grass_left_attack_points = NULL;
    }
    if (grass_resource_bundle != NULL) {
        delete grass_resource_bundle;
        grass_resource_bundle = NULL;
    }
}

void *TObjGrass::create(EnemyPlacement *set_data) {
    TObjControl *parent = new TObjControl(tl_04);
    return new TObjGrass(parent, set_data);
}

void TObjGrass::run_task() {
    s16 mode;
    u16 client;
    TObjPlayer *player;
    TObjChara *target;
    if (check_demo_mode() == 1) {
        update_demo();
        return;
    }
    client = this->targetId;
    if (client < 0x1000U) {
        player = get_player_by_client_id(client);
        if (player != NULL) {
            if (player->get_floor() == get_current_floor()) {
                this->target = player;
                goto done;
            }
        }
        this->target = NULL;
    done:;
    } else if (client < 0x4000U) {
        this->target = get_enemy_entity(client);
    } else {
        this->targetId = NO_ENTITY_ID;
        this->target = NULL;
    }
    mode = this->mode;
    {
        switch (this->mode) {
        case GRASS_MODE_IDLE:
            update_ai();
            break;
        case GRASS_MODE_MOVE_FORWARD:
            this->update_move_forward();
            break;
        case GRASS_MODE_CHASE_TARGET:
            update_chase_target();
            break;
        case GRASS_MODE_SWING_ATTACK:
            this->update_swing_attack();
            break;
        case GRASS_MODE_CHARGE_ATTACK:
            this->update_charge_attack();
            break;
        case GRASS_MODE_WEB_ATTACK:
            update_web_attack();
            break;
        case GRASS_MODE_MISS:
            update();
            break;
        case GRASS_MODE_HIT_REACTION:
            this->update_hit_reaction();
            break;
        case GRASS_MODE_DYING:
            update_dying();
            break;
        case 9:
            break;
        }
    }
    target = this->target;
    if ((target != NULL) && (target->actorFlags & (ACTOR_FLAG_DEAD | ACTOR_FLAG_HIDDEN))) {
        this->timer = 0;
        this->actorFlags = (s32)(this->actorFlags & 0xFFDFFFFF);
        this->target = NULL;
    }
    this->update_prev_position();
    this->copy_position();
    submit_cursor_candidate(this, -1);
    this->frame_timer += 1.0f;
}

void TObjGrass::render() {
    if (actorFlags & ACTOR_FLAG_HIDDEN) {
        return;
    }
    view_detail = classify_actor_view_detail(250.0f, 500.0f, 40.0f);
    if (view_detail == 0) {
        return;
    }
    select_actor_lighting(this);
    set_texture_list(texlist);
    push_matrix();
    translate_matrix(0, 0.0f, parameters[2], 0.0f);
    post_translate_matrix(&this->position.x);
    rotate_matrix_y(0, rotation.y);
    scale_matrix(0, 1.3f, scale.y, 1.3f);
    if (check_demo_mode() == 1) {
        draw_chunk_object(model);
    } else {
        toggle_particle_effect();
        grass_render_node_index = 0;
        set_chunk_model_node_callback(TObjGrass::update_camera_vec_by_stage);
        if (fading_in == 1) {
            if (fade.has_visible_opacity()) {
                saved_model_render_flags = model_render_flags;
                saved_chunk_polygon_flags_and_mask = chunk_polygon_flags_and_mask;
                saved_chunk_polygon_flags_or_mask = chunk_polygon_flags_or_mask;
                fade.set_flags_and_apply_damage_color();
                if (defer_render() == 0) {
                    draw();
                }
                fade.clear_flag_and_notify();
                chunk_polygon_flags_and_mask = saved_chunk_polygon_flags_and_mask;
                chunk_polygon_flags_or_mask = saved_chunk_polygon_flags_or_mask;
                model_render_flags = saved_model_render_flags;
            }
        } else {
            model_render_flags |= 0x01000000;
            if (view_detail == 1) {
                draw();
            } else {
                draw_motion_model();
            }
            model_render_flags &= 0xFEFFFFFF;
        }
        end_effect_render();
    }
    set_chunk_model_node_callback(NULL);
    pop_matrix();
    restore_scene_lighting();
    VecCopy(&camera_vec, &grass_camera_vec);
    VecCopy(&render_vec, &grass_render_vec);
    VecCopy(&origin_vec, &grass_origin_vec);
    switch (mode) {
    case GRASS_MODE_IDLE:
    case GRASS_MODE_MOVE_FORWARD:
    case GRASS_MODE_DYING:
    case 9:
        break;
    default: {
        Vec v;
        v.x = 1.0f;
        v.y = 1.0f;
        v.z = 4.0f;
        draw_ground_shadow(&v, 0);
        break;
    }
    }
}

void TObjGrass::refresh_target() {
    u16 best_id;
    s32 i;
    u16 id;
    TObjPlayer *p;
    f32 best;
    f32 d;
    TObjPlayer *q;
    u16 tid;
    if (this->is_actor_cadence_frame(30)) {
        if (this->fading_in == 1) {
            this->targetId = NO_ENTITY_ID;
            this->target = NULL;
            return;
        }
        if (this->test_actor_flags(ACTOR_STATUS_CONFUSE)) {
            i = 0;
            best_id = NO_ENTITY_ID;
            Vec v = grass_zero_vector;
            best = this->movementParameters->search_range * this->movementParameters->search_range;
            for (; i < registered_player_count + registered_enemy_count; i++) {
                p = TObjPlayer::get_player_data(i);
                if (p == NULL) {
                    break;
                }
                id = p->get_entity_id();
                if (id < FIRST_OBJECT_ID && id != this->entity_id &&
                    !(p->actorFlags & (ACTOR_FLAG_DEAD | ACTOR_FLAG_HIDDEN))) {
                    f32 xx;
                    f32 zz;
                    VecCopy(&v, &p->body_center);
                    subtract_vector(&v, &this->body_center);
                    xx = v.x * v.x;
                    zz = v.z * v.z;
                    d = xx + zz;
                    if (d < best && check_path_obstructed(this, &p->body_center) != 1) {
                        best_id = id;
                        best = d;
                    }
                }
            }
            this->targetId = best_id;
        } else {
            this->targetId = find_nearest_visible_player(this, NULL, this->movementParameters->search_range);
        }
        tid = this->targetId;
        if (tid < 0x1000U) {
            q = get_player_by_client_id(tid);
            if (q != NULL) {
                if (q->get_floor() == get_current_floor()) {
                    this->target = q;
                    this->clear_actor_flags(ACTOR_FLAG_UNTARGETABLE | ACTOR_FLAG_INVULNERABLE);
                    return;
                }
            }
            this->target = NULL;
            return;
        }
        if (tid < 0x4000U) {
            this->target = get_enemy_entity(tid);
            this->clear_actor_flags(ACTOR_FLAG_UNTARGETABLE | ACTOR_FLAG_INVULNERABLE);
        }
    }
}

s32 TObjGrass::update_action_hold_status() {
    if (TObjChara::update_action_hold_status() != 0) {
        switch (this->mode) {
        case GRASS_MODE_IDLE:
            this->fading_in = 0;
            this->phase = GRASS_IDLE_PHASE_PICK_ACTION;
            this->requested_action = 1;
            clear_actor_flags((u32)(ACTOR_FLAG_UNTARGETABLE | ACTOR_FLAG_INVULNERABLE));
        }
        return 1;
    }
    return 0;
}

s32 TObjGrass::update_movement_status() {
    if (TObjChara::update_movement_status() != 0) {
        switch (this->mode) {
        case GRASS_MODE_IDLE:
            this->fading_in = 0;
            this->phase = GRASS_IDLE_PHASE_PICK_ACTION;
            this->requested_action = 1;
            clear_actor_flags((u32)(ACTOR_FLAG_UNTARGETABLE | ACTOR_FLAG_INVULNERABLE));
        }
        return 1;
    }
    return 0;
}

void TObjGrass::run_idle_action() {
    switch (this->mode) {
    case GRASS_MODE_IDLE:
        switch (this->phase) {
        case GRASS_IDLE_PHASE_START_FADE_IN:
        case GRASS_IDLE_PHASE_FADE_IN:
            break;
        default:
            this->phase = GRASS_IDLE_PHASE_PICK_ACTION;
        case GRASS_IDLE_PHASE_PICK_ACTION:
            if (this->fading_in != 0) {
                this->phase = GRASS_IDLE_PHASE_START_FADE_IN;
            }
            break;
        }
        break;
    default:
        this->mode = GRASS_MODE_IDLE;
        if (this->fading_in != 0) {
            this->phase = GRASS_IDLE_PHASE_START_FADE_IN;
        } else {
            this->phase = GRASS_IDLE_PHASE_PICK_ACTION;
        }
        this->requested_action = 1;
        break;
    }
}

#pragma push
#pragma opt_common_subs off

void TObjGrass::update_ai() {
    advance_animation();
    switch (phase) {
    case GRASS_IDLE_PHASE_START_FADE_IN:
        set_actor_flags(ACTOR_FLAG_UNTARGETABLE | ACTOR_FLAG_INVULNERABLE);
        fade.start_fade_in();
        play_area_sound_effect(&position);
        phase = GRASS_IDLE_PHASE_FADE_IN;
        break;
    case GRASS_IDLE_PHASE_FADE_IN:
        set_actor_flags(ACTOR_FLAG_UNTARGETABLE | ACTOR_FLAG_INVULNERABLE);
        if (fade.advance_toward_max() == 1) {
            phase = GRASS_IDLE_PHASE_PICK_ACTION;
            requested_action = 1;
            fading_in = 0;
        }
        break;
    default:
        phase = GRASS_IDLE_PHASE_PICK_ACTION;
    case GRASS_IDLE_PHASE_PICK_ACTION:
        clear_actor_flags(ACTOR_FLAG_UNTARGETABLE | ACTOR_FLAG_INVULNERABLE);
        switch (move_mode) {
        case 1:
            requested_action = 1;
            if (10000.0f < horizontal_distance_squared(&position, &home_position)) {
                Vec *d;
                Vec *v;
                s32 ang;
                VecCopy(&move_destination, &home_position);
                VecCopy(&move_origin, &body_center);
                VecCopy(&prev_position, &position);
                VecCopy(&scratch_vec, &home_position);
                subtract_vector(&scratch_vec, &position);
                d = &scratch_vec;
                ang = (s32)(RADIANS_TO_ANGLE * atan2_float(d->x, d->z));
                v = &scratch_vec2;
                v->x = v->y = 0.0f;
                v->z = movementParameters->move_speed;
                push_matrix_from(identity_matrix);
                rotate_matrix_y(0, ang);
                rotate_vector_by_matrix(0, &scratch_vec2, &scratch_vec2);
                pop_matrices(1);
                vec3_add_to(&scratch_vec2, &position);
                if (project_actor_to_ground(this, &scratch_vec2, NULL) == 1) {
                    requested_action = 1;
                    VecCopy(&position, &scratch_vec2);
                    rotation.y = approach_angle_limited(rotation.y, ang, movementParameters->turn_speed);
                } else {
                    f32 r = fabs_float(d->z);
                    if (fabs_float(scratch_vec.x) < r) {
                        ang = (s32)(RADIANS_TO_ANGLE * atan2_float(scratch_vec.x, 0.0f));
                    } else {
                        ang = (s32)(RADIANS_TO_ANGLE * atan2_float(0.0f, d->z));
                    }
                    v->y = 0.0f;
                    scratch_vec2.x = 0.0f;
                    v->z = movementParameters->move_speed;
                    push_matrix_from(identity_matrix);
                    rotate_matrix_y(0, ang);
                    rotate_vector_by_matrix(0, &scratch_vec2, &scratch_vec2);
                    pop_matrices(1);
                    vec3_add_to(&scratch_vec2, &position);
                    if (project_actor_to_ground(this, &scratch_vec2, NULL) == 1) {
                        requested_action = 1;
                        VecCopy(&position, &scratch_vec2);
                        rotation.y = approach_angle_limited(rotation.y, ang, movementParameters->turn_speed);
                    } else {
                        s32 ang2;
                        r = fabs_float(d->z);
                        if (fabs_float(scratch_vec.x) < r) {
                            ang2 = (s32)(RADIANS_TO_ANGLE * atan2_float(0.0f, d->z));
                        } else {
                            ang2 = (s32)(RADIANS_TO_ANGLE * atan2_float(scratch_vec.x, 0.0f));
                        }
                        v->y = 0.0f;
                        scratch_vec2.x = 0.0f;
                        v->z = movementParameters->move_speed;
                        push_matrix_from(identity_matrix);
                        rotate_matrix_y(0, ang2);
                        rotate_vector_by_matrix(0, &scratch_vec2, &scratch_vec2);
                        pop_matrices(1);
                        vec3_add_to(&scratch_vec2, &position);
                        if (project_actor_to_ground(this, &scratch_vec2, NULL) == 1) {
                            requested_action = 1;
                            VecCopy(&position, &scratch_vec2);
                            rotation.y = approach_angle_limited(rotation.y, ang2, movementParameters->turn_speed);
                        } else {
                            requested_action = 1;
                        }
                    }
                }
                enemy_turn_toward_dest(movementParameters->turn_speed);
                enemy_set_heading_velocity(movementParameters->move_speed, this, rotation.y);
                move_with_wall_slide(this);
            } else {
                enemy_wander_home(0.25f * movementParameters->move_speed, 100.0f, 50.0f,
                                  movementParameters->turn_speed);
            }
            refresh_collision_body_centers();
            break;
        default:
            requested_action = 0;
            if (!(actorFlags & ACTOR_FLAG_ON_GROUND)) {
                apply_actor_gravity(this, (s32 *)(0), 0.0f);
            }
            break;
        }
        break;
    }
    minimap_render_dot(&position, RADAR_ENEMY_COLOR, 1, 0);
    clear_actor_flags(0x200000);
}

#pragma pop

void TObjGrass::run_move_action() {
    s16 mode;

    mode = this->mode;
    if ((mode >= GRASS_MODE_SWING_ATTACK) || (mode < GRASS_MODE_MOVE_FORWARD)) {
        this->requested_action = 1;
        if ((s16)this->move_mode == 2) {
            this->mode = GRASS_MODE_MOVE_FORWARD;
        } else {
            this->mode = GRASS_MODE_CHASE_TARGET;
        }
        this->phase = GRASS_CHASE_PHASE_TURN;
        clear_actor_flags((u32)(ACTOR_FLAG_UNTARGETABLE | ACTOR_FLAG_INVULNERABLE));
    }
}

void TObjGrass::update_move_forward() {
    Vec v;
    f32 d;
    f32 lo2;
    f32 hi2;
    set_actor_flags(ACTOR_FLAG_UNTARGETABLE | ACTOR_FLAG_INVULNERABLE);
    advance_animation();
    v.y = 0.0f;
    v.x = 0.0f;
    v.z = parameters[1];
    push_matrix_from(identity_matrix);
    rotate_matrix_y(0, rotation.y);
    rotate_vector_by_matrix(0, &v, &v);
    pop_matrices(1);
    vec3_add_to(&v, &home_position);
    d = step_toward_destination(this, v, 2.0f * movementParameters->move_speed);
    lo2 = movementParameters->search_range * movementParameters->search_range;
    hi2 = movementParameters->move_speed * movementParameters->move_speed;
    if (lo2 < d || d < hi2) {
        target = NULL;
        move_mode = 0;
    }
    apply_actor_gravity(this, (s32 *)(0), 0.0f);
    play_persistent_sound(remap_sound_for_area(0x4003A801), this, &position, 0, 0);
    play_effect_if_v2(-0x200);
    minimap_render_dot(&position, RADAR_ENEMY_COLOR, 1, 0);
}

void TObjGrass::update_chase_target() {
    f32 speed;
    f32 dist;
    s32 turn;
    EnemyMoveParams *prm;
    clear_actor_flags(ACTOR_FLAG_UNTARGETABLE | ACTOR_FLAG_INVULNERABLE);
    prm = movementParameters;
    speed = prm->move_speed;
    turn = prm->turn_speed;
    if (actorFlags & 0x2000) {
        speed *= 2.0f;
        play_speed = 2.0f * action_table[requested_action].speed;
        {
            f32 ft = (f32)turn;
            ft *= 2.0f;
            turn = (s32)ft;
        }
        play_persistent_sound(remap_sound_for_area(0x4003A300), this, &position, 0, 0);
    } else {
        play_persistent_sound(remap_sound_for_area(0x4003A801), this, &position, 0, 0);
        play_effect_if_v2(-0x200);
    }
    advance_animation();
    if (target != NULL) {
        switch (phase) {
        default:
            phase = GRASS_CHASE_PHASE_TURN;
        case GRASS_CHASE_PHASE_TURN: {
            Vec v;
            dist = enemy_move_toward(this, turn, target->body_center, 0, 0.125f * speed);
            VecCopy(&v, &target->body_center);
            subtract_vector(&v, &body_center);
            turn = angle_difference_abs(rotation.y, (s32)(RADIANS_TO_ANGLE * atan2_float(v.x, v.z)));
            if (turn < attack_params->get_attack_angle()) {
                phase = GRASS_CHASE_PHASE_PURSUE;
            }
            break;
        }
        case GRASS_CHASE_PHASE_PURSUE: {
            f32 r;
            enemy_pursue_point(this, turn, target->body_center, speed, 40.0f);
            dist = horizontal_distance_squared(&move_destination, &body_center);
            r = speed + bodies->radius;
            if (dist < r * r) {
                if (targetId == NO_ENTITY_ID) {
                    target = NULL;
                } else {
                    phase = GRASS_CHASE_PHASE_TURN;
                }
            }
            break;
        }
        }
        if (movementParameters->search_range * movementParameters->search_range < dist) {
            target = NULL;
        }
    }
    update_collisions();
    minimap_render_dot(&position, RADAR_ENEMY_COLOR, 1, 0);
}

#define TBL  grass_attack_params
#define T318 attack_params
#define IN_RANGE()                                                                                                     \
    (dist <= (r + T318->get_attack_range()) * (r + T318->get_attack_range()) && ang <= T318->get_attack_angle())
#define BIND(n)                                                                                                        \
    attack_kind = (n);                                                                                                 \
    bind_enemy_combat_stats(NULL, TBL[attack_kind], NULL);                                                             \
    return 1;

s32 TObjGrass::is_target_in_attack_range() {
    f32 dist;
    TObjChara *t;
    s32 ang;
    f32 r;
    TObjChara *tgt;
    s32 i;
    u16 target_id;
    Vec v;

    tgt = this->target;
    if (tgt != NULL && T318 != NULL && !(tgt->actorFlags & (ACTOR_FLAG_DEAD | ACTOR_FLAG_HIDDEN))) {
        if (test_actor_flags(0x2000)) {
            BIND(GRASS_ATTACK_CHARGE)
        }
        dist = calc_xz_distance_sq(this, target, &v);
        ang = angle_difference_abs(this->rotation.y, (s32)(RADIANS_TO_ANGLE * atan2_float(v.x, v.z)));
        t = this->target;
        if (t->bodies != NULL) {
            r = t->bodies->radius;
        } else {
            r = 10.0f;
        }
        target_id = ((TObjBase *)(t))->get_entity_id();
        if (target_id < FIRST_ENEMY_ID) {
            t = this->target;
            if (((TObjPlayer *)t)->check_player_flag1() == 1 ||
                (enable_v2_features == 1 && t->test_actor_flags(ACTOR_STATUS_FREEZE))) {
                T318 = TBL[GRASS_ATTACK_SWING];
                if (IN_RANGE()) {
                    BIND(GRASS_ATTACK_SWING)
                }
                return 0;
            }
            for (i = 0; i < 2; i++) {
                T318 = TBL[i];
                if (IN_RANGE()) {
                    BIND(i)
                }
            }
        } else if (target_id < FIRST_OBJECT_ID) {
            T318 = TBL[GRASS_ATTACK_SWING];
            if (IN_RANGE()) {
                BIND(GRASS_ATTACK_SWING)
            }
        }
    }
    return 0;
}

#undef BIND
#undef IN_RANGE
#undef T318
#undef TBL

void TObjGrass::run_attack_action() {
    switch (this->attack_kind) {
    default:
        this->attack_kind = GRASS_ATTACK_SWING;
    case GRASS_ATTACK_SWING:
        this->mode = GRASS_MODE_SWING_ATTACK;
        break;
    case GRASS_ATTACK_WEB:
        this->mode = GRASS_MODE_WEB_ATTACK;
        break;
    case GRASS_ATTACK_CHARGE:
        this->mode = GRASS_MODE_CHARGE_ATTACK;
        this->charge_distance = 0.0f;
        clear_hit_targets();
        break;
    }
    this->phase = GRASS_ATTACK_PHASE_AIM;
    this->requested_action = 1;
    this->actorFlags = (s32)(this->actorFlags | 0x200000);
    this->actorFlags = (s32)(this->actorFlags & ~ACTOR_FLAG_UNTARGETABLE);
}

void TObjGrass::update_swing_attack() {
    Vec trace[2];
    Vec to_target;
    s32 ang;
    Vec *ent;
    s32 idx;
    clear_actor_flags(ACTOR_FLAG_UNTARGETABLE | ACTOR_FLAG_INVULNERABLE);
    advance_animation();
    switch (this->phase) {
    default:
        this->phase = GRASS_ATTACK_PHASE_AIM;
    case GRASS_ATTACK_PHASE_AIM:
        if (this->target == NULL) {
            this->actorFlags &= ~0x200000;
            this->timer = 0;
        } else {
            VecCopy(&to_target, &this->target->body_center);
            subtract_vector(&to_target, &this->body_center);
            ang = turn_toward_direction(this->movementParameters->turn_speed, &to_target);
            apply_actor_gravity(this, (s32 *)(0), 0.0f);
            if (ang < this->attack_params->get_attack_angle()) {
                this->phase = GRASS_ATTACK_PHASE_STRIKE;
                if (0.5f < random_ratio()) {
                    this->requested_action = 2;
                } else {
                    this->requested_action = 3;
                }
            }
        }
        break;
    case GRASS_ATTACK_PHASE_STRIKE:
        apply_actor_gravity(this, (s32 *)(0), 0.0f);
        if (is_passing_frame(14.0f)) {
            if (this->target != NULL && this->target->select_melee_contact_body(this, 1.0f) != 0) {
                f32 damage = this->target->receive_physical_attack(this, 1.0f);
                this->target->apply_knockback_from_attacker(this, damage);
            }
            switch (get_current_floor_area()) {
            case AREA_CAVE1:
            case AREA_CAVE2:
            case AREA_CAVE3:
                play_sound_effect(0x4003A60D, &this->position, 0, 0);
                break;
            case AREA_BATTLE1:
            case AREA_BATTLE2:
                if (enable_v2_features == 1) {
                    play_sound_effect(0x30022, &this->position, 0, 0);
                }
                break;
            case AREA_PIONEER2_EP2:
                break;
            case AREA_VR_TEMPLE_ALPHA:
            case AREA_VR_TEMPLE_BETA:
                play_sound_effect(0x3A316, &this->position, 0, 0);
                break;
            }
        }
        if (this->frame < 20.0f) {
            switch (this->requested_action) {
            case 2:
                ent = grass_left_attack_points->lookup(this->frame);
                idx = 0;
                break;
            case 3:
                ent = grass_right_attack_points->lookup(this->frame);
                idx = 1;
                break;
            default:
                ent = NULL;
                break;
            }
            if (ent != NULL) {
                push_matrix();
                set_matrix_identity(0);
                post_translate_matrix(&this->position.x);
                rotate_matrix_y(0, this->rotation.y);
                scale_matrix(0, 1.3f, 1.3f, 1.3f);
                matrix_mult_vec_array(NULL, ent, trace, 2);
                pop_matrix();
                if (this->savers[idx] != NULL) {
                    this->savers[idx]->add_segment(&trace[0], &trace[1]);
                }
            }
        }
        if (this->action_flags != 4U) {
            this->phase = GRASS_ATTACK_PHASE_RECOVER;
            this->requested_action = 0;
            this->timer = 15;
        }
        break;
    case GRASS_ATTACK_PHASE_RECOVER:
        apply_actor_gravity(this, (s32 *)(0), 0.0f);
        (this->timer)--;
        if (this->timer < 0) {
            this->actorFlags &= ~0x200000;
            this->timer = 0;
        }
        break;
    }
    update_collisions();
    play_persistent_sound(remap_sound_for_area(0x4003A801), this, &this->position, 0, 0);
    play_effect_if_v2(-0x200);
    minimap_render_dot(&this->position, RADAR_ENEMY_COLOR, 1, 0);
}

void TObjGrass::update_charge_attack() {
    if (this->targetId < FIRST_ENEMY_ID) {
        TObjPlayer *p = get_player_by_client_id(this->targetId);
        if (p != NULL && p->get_floor() == get_current_floor()) {
            this->target = p;
        } else {
            this->target = NULL;
        }
    } else {
        this->targetId = NO_ENTITY_ID;
        this->target = NULL;
    }
    this->clear_actor_flags(ACTOR_FLAG_UNTARGETABLE);
    if (this->target == NULL) {
        this->targetId = NO_ENTITY_ID;
        this->clear_actor_flags(0x4202000);
        this->timer = 0;
        return;
    }
    switch (this->phase) {
    default:
        this->phase = GRASS_ATTACK_PHASE_AIM;
    case GRASS_ATTACK_PHASE_AIM:
        this->clear_actor_flags(ACTOR_FLAG_INVULNERABLE);
        this->clear_player_status_flag(0, COLLISION_BODY_IGNORE_ATTACK);
        play_persistent_sound(this->remap_sound_for_area(0x4003A801), this, &this->position, 0, 0);
        play_effect_if_v2(-0x200);
        this->play_speed = 2.0f * this->action_table[this->requested_action].speed;
        this->advance_animation();
        apply_actor_gravity(this, (s32 *)(0), 0.0f);
        if (this->target != NULL) {
            Vec v;
            s32 d;
            VecCopy(&v, &this->target->body_center);
            subtract_vector(&v, &this->body_center);
            d = this->turn_toward_direction((s32)(2.0f * (f32)this->movementParameters->turn_speed), &v);
            if (d < this->attack_params->get_attack_angle()) {
                s32 ang = (s32)(RADIANS_TO_ANGLE * atan2_float(v.x, v.z));
                this->charge_distance =
                    30.0f + (newton_sqrtf(TObjPlayer::calc_distance_to_client(this, this->targetId, NULL)) +
                             this->get_collision_body_radius(0));
                if (this->charge_distance < 100.0f) {
                    this->charge_distance = 100.0f;
                }
                v.z = 0.0f;
                v.x = 0.0f;
                v.z = this->charge_distance;
                push_matrix_from(identity_matrix);
                rotate_matrix_y(0, ang);
                rotate_vector_by_matrix(0, &v, &v);
                pop_matrices(1);
                vec3_add_to(&v, &this->body_center);
                if (select_enemy_destination(this, v, 1) != 0 ||
                    select_enemy_destination(this, this->target->body_center, 1) != 0) {
                    this->phase = GRASS_ATTACK_PHASE_CHARGE_START;
                    this->requested_action = 7;
                    this->set_actor_flags(ACTOR_FLAG_INVULNERABLE);
                    this->set_indexed_flags(0, COLLISION_BODY_IGNORE_ATTACK);
                    copy_position_if_valid(this, this->body_center);
                    play_sound_effect(this->remap_sound_for_area(0x4003A806), &this->position, 0, 0);
                    play_effect_if_v2(-0x200);
                } else {
                    if (this->targetId == NO_ENTITY_ID) {
                        this->target = NULL;
                    } else {
                        this->phase = GRASS_ATTACK_PHASE_RECOVER;
                        this->requested_action = 0;
                        this->timer = 90;
                    }
                    clear_hit_targets();
                }
            }
        }
        break;
    case GRASS_ATTACK_PHASE_CHARGE_START:
        this->set_actor_flags(ACTOR_FLAG_INVULNERABLE);
        this->set_indexed_flags(0, COLLISION_BODY_IGNORE_ATTACK);
        this->advance_animation();
        apply_actor_gravity(this, (s32 *)(0), 0.0f);
        if (this->action_flags != 0x20) {
            this->phase = GRASS_ATTACK_PHASE_STRIKE;
            this->requested_action = 1;
            this->clear_actor_flags(ACTOR_FLAG_INVULNERABLE);
            this->clear_player_status_flag(0, COLLISION_BODY_IGNORE_ATTACK);
        }
        break;
    case GRASS_ATTACK_PHASE_STRIKE: {
        s32 i;
        this->clear_actor_flags(ACTOR_FLAG_INVULNERABLE);
        this->clear_player_status_flag(0, COLLISION_BODY_IGNORE_ATTACK);
        this->play_speed = 2.0f * this->action_table[this->requested_action].speed;
        this->advance_animation();
        for (i = 0; i < CLIENT_SLOT_COUNT; i++) {
            if (this->hit_targets[i] == NULL) {
                TObjChara *p = TObjPlayer::get_player_data(i);
                if (p == NULL) {
                    break;
                }
                if ((u16)p->get_entity_id() >= FIRST_ENEMY_ID) {
                    break;
                }
                if (obj_is_hit_receivable(p) && this->find_actor_body_contact(p, 10000.0f) != 0 &&
                    p->select_melee_contact_body(this, 1.0f) != 0) {
                    f32 dmg = p->receive_physical_attack(this, 1.0f);
                    p->set_actor_flags(ACTOR_FLAG_HEAVY_DAMAGE);
                    p->apply_knockback_from_attacker(this, 2.0f * dmg);
                    if (!is_split_screen() && local_client_id == (u16)p->get_entity_id()) {
                        TCameraCtrl::set_shake_preset(CAMERA_SHAKE_HEAVY);
                    }
                    this->hit_targets[i] = p;
                }
            }
        }
        if (this->target != NULL) {
            EnemyMoveParams *prm = this->movementParameters;
            f32 spd = 2.0f * prm->move_speed;
            f32 d2;
            f32 t;
            if (enable_v2_features == 1 && game_difficulty_selection == DIFFICULTY_ULTIMATE) {
                spd *= 2.0f;
            }
            this->enemy_turn_toward_dest((s32)(2.0f * (f32)prm->turn_speed));
            enemy_set_heading_velocity(spd, this, this->rotation.y);
            move_with_wall_slide(this);
            d2 = horizontal_distance_squared(&this->move_destination, &this->body_center);
            if (this->targetId == NO_ENTITY_ID) {
                this->lost_target_frames++;
            }
            t = spd + this->bodies->radius;
            if (d2 < t * t || this->movementParameters->search_range * this->movementParameters->search_range < d2 ||
                150.0f < (f32)this->lost_target_frames) {
                if (this->targetId == NO_ENTITY_ID) {
                    this->target = NULL;
                } else {
                    this->phase = GRASS_ATTACK_PHASE_RECOVER;
                    this->requested_action = 0;
                    this->timer = 90;
                }
                clear_hit_targets();
                this->lost_target_frames = 0;
            }
        }
        play_persistent_sound(this->remap_sound_for_area(0x4003A300), this, &this->position, 0, 0);
        if (this->view_detail != 0) {
            Vec w;
            Angle3 ang;
            w.y = 0.0f;
            w.x = 0.0f;
            w.z = 4.0f;
            push_matrix_from(identity_matrix);
            rotate_matrix_y(0, this->rotation.y);
            rotate_vector_by_matrix(0, &w, &w);
            pop_matrix();
            vec3_add_to(&this->camera_vec, &w);
            ang.x = -(s32)(RADIANS_TO_ANGLE *
                           atan2_float(this->velocity.z, newton_sqrtf(this->velocity.x * this->velocity.x)));
            ang.y = 0;
            ang.z = (s32)(RADIANS_TO_ANGLE * atan2_float(this->velocity.x, 0.0f));
            spawn_directional_particle(&this->camera_vec, &ang, 336);
        }
        break;
    }
    case GRASS_ATTACK_PHASE_RECOVER:
        this->clear_actor_flags(ACTOR_FLAG_INVULNERABLE);
        this->clear_player_status_flag(0, COLLISION_BODY_IGNORE_ATTACK);
        this->play_speed = 2.0f * this->action_table[this->requested_action].speed;
        this->advance_animation();
        apply_actor_gravity(this, (s32 *)(0), 0.0f);
        this->timer--;
        if (this->timer < 0) {
            this->clear_actor_flags(0x200000);
            this->timer = 0;
            this->targetId = NO_ENTITY_ID;
            this->target = NULL;
        }
        break;
    }
    this->refresh_collision_body_centers();
    minimap_render_dot(&this->position, RADAR_ENEMY_COLOR, 1, 0);
}

void TObjGrass::update_web_attack() {
    Vec v;
    Vec v2;
    Angle3 ang;
    if (targetId < FIRST_ENEMY_ID) {
        TObjPlayer *p = get_player_by_client_id(targetId);
        if (p != NULL && p->get_floor() == get_current_floor()) {
            target = p;
        } else {
            target = NULL;
        }
    } else {
        targetId = NO_ENTITY_ID;
        target = NULL;
    }
    clear_actor_flags(ACTOR_FLAG_UNTARGETABLE | ACTOR_FLAG_INVULNERABLE);
    advance_animation();
    switch (phase) {
    case GRASS_ATTACK_PHASE_AIM:
        if (target == NULL) {
            actorFlags &= ~0x200000;
            timer = 0;
        } else {
            s32 d;
            VecCopy(&v, &target->body_center);
            subtract_vector(&v, &body_center);
            d = turn_toward_direction(movementParameters->turn_speed, &v);
            apply_actor_gravity(this, (s32 *)(0), 0.0f);
            if (d < grass_attack_params[1]->get_attack_angle()) {
                phase = GRASS_ATTACK_PHASE_STRIKE;
                requested_action = 4;
                timer = 0;
            }
        }
        break;
    case GRASS_ATTACK_PHASE_STRIKE:
        play_persistent_sound(remap_sound_for_area(0x40039E07), this, &position, 0, 0);
        apply_actor_gravity(this, (s32 *)(0), 0.0f);
        if (target != NULL) {
            s32 d;
            VecCopy(&v2, &target->body_center);
            subtract_vector(&v2, &body_center);
            d = angle_difference_abs(rotation.y, (s32)(RADIANS_TO_ANGLE * atan2_float(v2.x, v2.z)));
            if (d < grass_attack_params[1]->get_attack_angle()) {
                VecCopy(&v2, &target->position);
                subtract_vector(&v2, &render_vec);
                ang.x = (s32)(RADIANS_TO_ANGLE * atan2_float(v2.z, newton_sqrtf(v2.x * v2.x + v2.y * v2.y)));
                ang.y = 0;
                ang.z = -(s32)(RADIANS_TO_ANGLE * atan2_float(v2.x, v2.y));
                spawn_directional_particle(&this->render_vec, &ang, 202);
                if (this->action_flags != 4 && !this->target->test_actor_flags(ACTOR_FLAG_INVULNERABLE)) {
                    if (enable_v2_features == 1 && game_difficulty_selection == DIFFICULTY_ULTIMATE) {
                        target->apply_movement_ailment(0);
                    } else {
                        new TObjGrassWeb(tl_05, target);
                    }
                }
            } else {
                this->action_flags &= ~4;
            }
        } else {
            this->action_flags &= ~4;
        }
        if (this->action_flags != 4) {
            this->phase = GRASS_ATTACK_PHASE_RECOVER;
            this->requested_action = 1;
            this->timer = 15;
        }
        break;
    case GRASS_ATTACK_PHASE_RECOVER:
        apply_actor_gravity(this, (s32 *)(0), 0.0f);
        timer--;
        if (timer < 0) {
            actorFlags &= ~0x200000;
            timer = 0;
        }
        break;
    }
    update_collisions();
    play_persistent_sound(remap_sound_for_area(0x4003A801), this, &position, 0, 0);
    play_effect_if_v2(-0x200);
    minimap_render_dot(&position, RADAR_ENEMY_COLOR, 1, 0);
}

void TObjGrass::run_miss_reaction() {
    if ((s16)this->mode != GRASS_MODE_MISS) {
        this->mode = GRASS_MODE_MISS;
        this->requested_action = 0;
    }
    this->actorFlags = (s32)(this->actorFlags & 0xFF9BFFFF);
}

void TObjGrass::update() {
    s16 timer;

    this->clear_actor_flags((u32)(ACTOR_FLAG_UNTARGETABLE | ACTOR_FLAG_INVULNERABLE));
    this->advance_animation();
    if (!(this->actorFlags & ACTOR_FLAG_ON_GROUND)) {
        apply_actor_gravity(this, (s32 *)(0), 0.0f);
    }
    update_collisions();
    play_persistent_sound(this->remap_sound_for_area(0x4003A801), (u8 *)this, &this->position, 0, 0);
    play_effect_if_v2(-0x200);
    timer = this->timer;
    this->timer = (timer - 1);
    if (timer < 0) {
        this->actorFlags = (s32)(this->actorFlags & ~ACTOR_FLAG_ATTACK_MISSED);
        this->timer = (s16)this->resetTimer;
        this->referenceHp = (s16)this->hp;
    }
    minimap_render_dot(&this->position, RADAR_ENEMY_COLOR, 1, 0);
}

void TObjGrass::run_hit_reaction() {
    if ((s16)this->mode != GRASS_MODE_HIT_REACTION) {
        this->mode = GRASS_MODE_HIT_REACTION;
        this->requested_action = 5;
        this->actorFlags = (s32)(this->actorFlags & ~ACTOR_FLAG_UNTARGETABLE);
    }
    this->actorFlags = (s32)(this->actorFlags & 0xFFDFFFFF);
}

void TObjGrass::update_hit_reaction() {
    CollisionBody *bodies;
    clear_actor_flags((u32)(ACTOR_FLAG_UNTARGETABLE | ACTOR_FLAG_INVULNERABLE));
    advance_animation();
    this->velocity.z = 0.0f;
    this->velocity.x = 0.0f;
    apply_actor_gravity(this, (s32 *)(0), 0.0f);
    update_collisions();
    if (is_passing_frame(0.0f)) {
        play_sound_effect(remap_sound_for_area(0x4003A603), &this->position, 0, 0);
        play_effect_if_v2(-0x200);
    }
    if ((this->action_flags) != 8U) {
        this->actorFlags = (s32)((this->actorFlags) & ~(ACTOR_FLAG_HIT | ACTOR_FLAG_HEAVY_DAMAGE));
        bodies = this->bodies;
        bodies->flags &= ~COLLISION_BODY_HIT;
        if ((this->hp) < ((this->hpmax) * (this->parameters[0]))) {
            this->actorFlags = (s32)((this->actorFlags) | 0x2000);
            this->target = NULL;
            this->targetId = (float)0xFFFF;
            VecCopy(&this->move_origin, &this->body_center);
            VecCopy(&this->move_destination, &this->body_center);
            this->charge_distance = 0.0f;
        }
        this->referenceHp = this->hp;
    }
    play_persistent_sound(remap_sound_for_area(0x4003A801), this, &this->position, 0, 0);
    play_effect_if_v2(-0x200);
    minimap_render_dot(&this->position, RADAR_ENEMY_COLOR, 1, 0);
}

void TObjGrass::run_death_reaction() {
    if (this->mode != GRASS_MODE_DYING) {
        this->mode = GRASS_MODE_DYING;
        this->phase = GRASS_DYING_PHASE_START;
        this->requested_action = 6;
        this->bodies->flags &= ~(COLLISION_BODY_ENABLED | COLLISION_BODY_ENEMY);
        spawn_particle_effect(&this->body_center, 242);
        refresh_lobby_state();
        this->send_entity_set_flags();
    }
}

void TObjGrass::update_camera_vec_by_stage(NJS_OBJECT *) {
    Vec *v;

    switch (grass_render_node_index) {
    case 49:
        v = &grass_camera_vec;
        grass_camera_vec.x = 0.0f;
        v->y = 0.0f;
        v->z = 0.0f;
        transform_vec_by_camera(&ninja_camera, v, v);
        break;
    case 50:
        break;
    case 52:
        break;
    case 53:
        v = &grass_render_vec;
        grass_render_vec.x = 0.0f;
        v->y = 0.0f;
        v->z = 0.0f;
        transform_vec_by_camera(&ninja_camera, v, v);
        break;
    case 63:
        break;
    case 73:
        break;
    case 12:
        v = &grass_origin_vec;
        grass_origin_vec.x = 0.0f;
        v->y = 0.0f;
        v->z = 0.0f;
        transform_vec_by_camera(&ninja_camera, v, v);
        break;
    }
    grass_render_node_index++;
}

#pragma push
#pragma opt_common_subs off

void TObjGrass::update_dying() {
    set_actor_flags(ACTOR_FLAG_UNTARGETABLE | ACTOR_FLAG_INVULNERABLE);
    advance_animation();
    switch (phase) {
    default:
        phase = GRASS_DYING_PHASE_START;
    case GRASS_DYING_PHASE_START:
        apply_actor_gravity(this, (s32 *)(0), 0.0f);
        if (is_passing_frame(0.0f)) {
            play_sound_effect(remap_sound_for_area(0x4003A804), &position, 0, 0);
            phase = GRASS_DYING_PHASE_SLIDE;
        }
        break;
    case GRASS_DYING_PHASE_SLIDE:
        move_with_wall_slide(this);
        velocity.x *= 0.5f;
        velocity.z *= 0.5f;
        if (is_passing_frame(23.0f)) {
            phase = GRASS_DYING_PHASE_SINK;
            spawn_particle_effect(&position, 240);
        }
        break;
    case GRASS_DYING_PHASE_SINK:
        if (is_passing_frame(32.0f)) {
            Vec v;
            v.y = 0.0f;
            v.x = 0.0f;
            v.z = -15.0f;
            push_matrix_from(identity_matrix);
            rotate_matrix_y(0, rotation.y);
            rotate_vector_by_matrix(0, &v, &v);
            pop_matrices(1);
            vec3_add_to(&v, &position);
            switch (get_current_floor_area()) {
            case AREA_CAVE1:
            case AREA_CAVE2:
            case AREA_CAVE3: {
                new TObjCGrass(v, (s32)(12.0f + parameters[3]), 240);
                break;
            }
            }
            play_sound_effect(remap_sound_for_area(0x4003AB0A), &position, 0, 0);
            spawn_dead_spot_kind1_scale15(&position, 10);
            spawn_ground_effect(&position, 30);
        }
        scale.y -= 0.01f;
        if (scale.y < 0.0f) {
            scale.y = 0.0f;
        }
        parameters[2] -= 0.01f;
        if (parameters[2] < (-5.0f)) {
            actorFlags |= ACTOR_FLAG_HIDDEN;
            parameters[2] = -5.0f;
            queue_destruction();
        }
        break;
    }
    if (frame < 32.0f) {
        particle_timer++;
        if (particle_timer == 4) {
            particle_timer = 0;
            spawn_particle_effect(&origin_vec, 242);
        }
    }
}

#pragma pop

void TObjGrass::update_demo() {}

TObjGrassWeb::TObjGrassWeb(TObject *parent, TObjCollidable *target) : TObjBase(parent) {
    if (target != NULL) {
        m_name = grass_web_class_name;
        VecCopy(&position, &target->position);
        state = GRASS_WEB_APPLY_TO_PLAYER;
        target_id = target->get_entity_id();
        set_params[0] = 180;
    } else {
        TObject::queue_destruction();
    }
}

TObjGrassWeb::~TObjGrassWeb() {}

void TObjGrassWeb::render() {}

void TObjGrassWeb::run_task() {
    switch (this->state) {
    case GRASS_WEB_APPLY_TO_PLAYER:
        apply_to_player();
        return;
    case GRASS_WEB_HOLD:
        update_hold();
        return;
    default:
        queue_destruction();
        return;
    }
}

void TObjGrassWeb::apply_to_player() {
    TObjPlayer *player;

    this->state = GRASS_WEB_HOLD;
    player = get_player_by_client_id(this->target_id);
    if ((player != NULL) && player->is_locally_controlled() && player->all_parents_unqueued_for_destruction() &&
        !player->test_actor_flags(ACTOR_FLAG_DEAD)) {
        TObjPlayer::play_effect(player, this->set_params[0], 1);
    }
}

void TObjGrassWeb::update_hold() {
    switch (get_current_floor_area()) {
    case AREA_CAVE1:
    case AREA_CAVE2:
    case AREA_CAVE3:
        play_persistent_sound(0x4003A809, this, &position, 0, 0);
        break;
    case AREA_BATTLE1:
    case AREA_BATTLE2:
        if (enable_v2_features == 1) {
            play_persistent_sound(0x3051E, this, &position, 0, 0);
        }
        break;
    case AREA_PIONEER2_EP2:
        break;
    case AREA_VR_TEMPLE_ALPHA:
    case AREA_VR_TEMPLE_BETA:
        play_persistent_sound(0x3A81D, this, &position, 0, 0);
        break;
    }
    if (set_params[0]-- < 0) {
        state = GRASS_WEB_DONE;
    }
}

void TObjGrassWeb::queue_destruction() {
    TObject::queue_destruction();
}
