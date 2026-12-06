#include "pso/enemy/EnemyTargeting.h"
#include "pso/object/base/ActorFlags.h"
#include "pso/effect/particle/ParticleFactory.h"
#include "pso/player/PlayerAttackParams.h"
#include "pso/npc/TObjNpcEnemy.h"
#include "pso/npc/NpcAnimationBinding.h"
#include <ginja/ChunkModelNodeCallback.h>
#include "pso/boss/volopt/EnemyEffectHelpers.h"
#include "types.h"
#include "pso/system/AreaSound.h"
#include "pso/system/task/TObject.h"
#include "pso/object/TObjControl.h"
#include "pso/system/BmlResource.h"
#include "pso/system/BmlResourceDescriptor.h"
#include "pso/enemy/illgill/TObjIllGillKage.h"
#include "pso/player/TObjPlayer.h"
#include "pso/system/vector.h"
#include <ginja/MatrixOps.h>
#include "pso/object/base/TObjChara.h"
#include "pso/enemy/TObjEnemy.h"
#include "pso/object/base/TObjMotion.h"
#include "pso/enemy/illgill/TObjEneIllGill.h"
#include <ginja/MatrixReflect.h>
#include "pso/system/SoundEffect.h"
#include <ginja/MatrixStack.h>
#include <ginja/MatrixVector.h>
#include "pso/network/TLobby.h"
#include "pso/enemy/TObjEnemyColorFade.h"
#include "pso/boss/volopt/TBoss3Volopt.h"
#include "pso/boss/darkfalz/TBoss4Type2.h"
#include "pso/boss/derolle/TObjBoss2Tunnel_Snapshot.h"
#include "pso/enemy/lappy/TObjEneLappy.h"
#include "pso/enemy/sinowzoa/TObjEneMe3SinowZoa.h"
#include "pso/enemy/panarms/TObjEnePanarms.h"
#include "pso/enemy/berura/TObjEneRe7Berura.h"
#include "pso/camera/TCameraCtrl.h"
#include "pso/ui/hud/TNowLoading.h"
#include <ginja/TextureState.h>
#include "pso/ui/frontend/TAdSinglePlyChrSelectGC.h"
#include "pso/effect/particle/TParticleCtrl.h"
#include "pso/ui/TLevelSelect.h"
#include "pso/math/ScratchVectors.h"
#include "pso/object/ambient/TObjLight_SceneLights.h"
#include <ginja/MatrixTransforms.h>
#include "pso/object/base/TObjCharaHelpers.h"
#include "pso/render/render_util.h"
#include "pso/player/PlayerSlots.h"
#include "pso/ui/hud/TRaderMapCore.h"
#include "pso/system/task/TMainTask.h"
#include "pso/network/client_id.h"
#include "pso/object/base/ActorCollision.h"
#include "pso/player/PlayerCommands.h"
#include "pso/object/base/CollisionActorLookup.h"
#include "pso/render/model_render_state.h"
#include <ginja/MatrixStack.h>
#include "pso/enemy/EnemyMovement.h"
#include "pso/object/base/TObjBase.h"
#include "pso/object/TDeadSpot.h"
#include "pso/network/TProtocol.h"
#include "pso/enemy/BattleParamTables.h"
#include "AngleUnits.h"
#include "pso/object/base/EntityId.h"
#include "ArrayCount.h"
#include "pso/system/Difficulty.h"
#include "pso/enemy/EnemyRtIndex.h"
#include "pso/object/base/ActorStatusFlags.h"
#include "pso/weapon/WeaponSpecialKind.h"
extern "C" {
BmlResource *illGillResource;
player_stats *ill_gill_boss_registration_id;
ActorParamBlock *ill_gill_resistance_params;
IllGillAttackBehavior *illGillAttackBehavior;
s32 illGillModelNodeIndex;
extern const char *TObjEneIllGill_model_file_list[2];
extern const char *TObjEneIllGill_motion_name_table[11];
Vec illGillWeaponEffectPosition;
Vec illGillShadowEffectPosition;
Vec illGillChargeEffectPosition1;
Vec illGillChargeEffectPosition2;
u32 lbl_80543A90[4];
__declspec(section ".data") const char *TObjEneIllGill_model_file_list[2] = {
    "darkand_body.nj",
    NULL,
};
const char *TObjEneIllGill_motion_name_table[11] = {
    "wait_darkand_body.njm",
    "walk_darkand_body.njm",
    "kamae_darkand_body.njm",
    "tackle_darkand_body.njm",
    "lattack_darkand_body.njm",
    "rattack_darkand_body.njm",
    "damage_darkand_body.njm",
    "prekamae_darkand_body.njm",
    "kage_darkand_body.njm",
    "dead_darkand_body.njm",
    NULL,
};
BmlResourceDescriptor illGillResourceDescriptor = { "bm_ene_ill_gill.bml", TObjEneIllGill_model_file_list,
                                                    TObjEneIllGill_motion_name_table, 1, 10 };
TObjMotionAction illGillActions[10] = {
    { MOTION_MODE_LOOP, 0, 0, 0.6f, 0x1 },  { MOTION_MODE_LOOP, 1, 1, 0.8f, 0x1 },
    { MOTION_MODE_CHAIN, 0, 4, 1.0f, 0x4 }, { MOTION_MODE_CHAIN, 0, 5, 1.0f, 0x4 },
    { MOTION_MODE_CHAIN, 0, 8, 1.0f, 0x4 }, { MOTION_MODE_CHAIN, 0, 6, 1.0f, 0x8 },
    { MOTION_MODE_ONCE, 5, 9, 1.0f, 0x10 }, { MOTION_MODE_CHAIN, 8, 7, 1.0f, 0x20 },
    { MOTION_MODE_ONCE, 9, 2, 1.0f, 0x20 }, { MOTION_MODE_CHAIN, 0, 3, 1.0f, 0x20 },
};
EnemyMoveParams illGillMovement = { 400.0f, 0.9f, 0x400, { 0x1e0000, 0, 1, 0 } };
CollisionBody illGillCollisionBody = { { 0.0f, 13.200001f, 0.0f },
                                       7.2000003f,
                                       0.0f,
                                       COLLISION_SHAPE_SPHERE,
                                       COLLISION_BODY_ENABLED | COLLISION_BODY_LOW | COLLISION_BODY_ENEMY,
                                       { 0.0f, 0.0f, 0.0f },
                                       0.0f };
AttackParams *ill_gill_combat_parameter_variants[4] = { 0, 0, 0, 0 };
const char *TObjEneIllGill_class_name = "TObjEneIllGill";
const NpcAnimationBinding illGillAnimBinding = { NULL, illGillActions, 0, 1, 10 };
const Vec ill_gill_target_zero_vec = { 0.0f, 0.0f, 0.0f };
const char *ill_gill_kage_class_name = "TObjIllGillKage";
}

void TObjEneIllGill::load_shared_resources() {
    BmlResource *resource;
    Vec *q;

    illGillResource = new BmlResource(1, &illGillResourceDescriptor, 0, 0, NULL);
    ill_gill_boss_registration_id = register_boss(38);
    ill_gill_combat_parameter_variants[0] = dispatch_shared_handler_b(38);
    ill_gill_combat_parameter_variants[1] = dispatch_shared_handler_b(39);
    ill_gill_combat_parameter_variants[2] = dispatch_shared_handler_b(40);
    ill_gill_combat_parameter_variants[3] = dispatch_shared_handler_b(41);
    ill_gill_resistance_params = register_object(38);
    illGillAttackBehavior = (IllGillAttackBehavior *)dispatch_shared_handler_a(38);
    illGillModelNodeIndex = 0;
    q = &illGillWeaponEffectPosition;
    q->x = q->y = q->z = 0.0f;
    q = &illGillShadowEffectPosition;
    q->x = q->y = q->z = 0.0f;
    q = &illGillChargeEffectPosition1;
    q->x = q->y = q->z = 0.0f;
    q = &illGillChargeEffectPosition2;
    q->x = q->y = q->z = 0.0f;
    {
        NpcAnimationBinding pos = illGillAnimBinding;
        resource = illGillResource;
        pos.motions = resource->motions;
        TObjNpcEnemy::register_animated_chunk((s16)0x43, resource->models->model, resource->models->texlist, &pos,
                                              illGillCollisionBody.radius, 0.0f);
    }
}

void TObjEneIllGill::free_effect() {
    delete illGillResource;
    illGillResource = NULL;
}

TObjEneIllGill::TObjEneIllGill(TObject *parent, EnemyPlacement *setData) : TObjEnemy(parent) {
    m_name = TObjEneIllGill_class_name;
    this->set_param(RT_INDEX_ILL_GILL);
    this->apply_set_data(setData);
    this->clear_lobby_object_state();
    init_position_vectors();
    apply_actor_gravity(this, (s32 *)(0), 0.0f);
    model = illGillResource->models->model;
    texlist = illGillResource->models->texlist;
    motion_list = illGillResource->motions;
    action_table = illGillActions;
    this->set_action_table(action_table);
    requested_action = 0;
    this->set_animation(requested_action);
    this->set_requested_action(requested_action);
    this->enable_motion_blend();
    scale.x = 1.2f;
    scale.y = 1.2f;
    scale.z = 1.2f;
    this->add_target_attributes(TARGET_ATTRIBUTE_DARK);
    init_collision_body_parts(this, &illGillCollisionBody, 1);
    this->update_prev_position();
    copy_position();
    register_object_by_id();
    movementParameters = &illGillMovement;
    attackType = 0;
    this->bind_enemy_combat_stats(ill_gill_boss_registration_id, ill_gill_combat_parameter_variants[attackType],
                                  ill_gill_resistance_params);
    deathTimer = 0;
    mode = ILL_GILL_MODE_IDLE;
    phase = ILL_GILL_IDLE_PHASE_START;
    weaponSpecial = 0;
    hitFrame = 0;
    weaponEffectPosition.z = 0.0f;
    weaponEffectPosition.y = 0.0f;
    weaponEffectPosition.x = 0.0f;
    shadowEffectPosition.z = 0.0f;
    shadowEffectPosition.y = 0.0f;
    shadowEffectPosition.x = 0.0f;
    chargeEffectPosition1.z = 0.0f;
    chargeEffectPosition1.y = 0.0f;
    chargeEffectPosition1.x = 0.0f;
    chargeEffectPosition2.z = 0.0f;
    chargeEffectPosition2.y = 0.0f;
    chargeEffectPosition2.x = 0.0f;
    tertiaryEffect = 0;
    secondaryEffect = 0;
    primaryEffect = 0;
    chargeDistance = 0.0f;
    chargeFrames = 0;
    viewDetail = 0;
    fade.reset_obstruction_fade();
    fadingIn = 1;
    this->clear_charge_hits();
    if (0.0f != parameters[0]) {
        actorFlags |= 0x2000;
        target = 0;
        targetId = NO_ENTITY_ID;
        VecCopy(&move_origin, &body_center);
        VecCopy(&move_destination, &body_center);
        chargeDistance = 0.0f;
    }
}

TObjEneIllGill::~TObjEneIllGill() {
    free_resources();
    free_collision_body_parts(this);
}

void *TObjEneIllGill::create(EnemyPlacement *setData) {
    TObjControl *parent = new TObjControl(tl_04);
    return new TObjEneIllGill(parent, setData);
}

void TObjEneIllGill::run_task() {
    switch (this->mode) {
    case ILL_GILL_MODE_IDLE:
        update_idle();
        break;
    case ILL_GILL_MODE_FORWARD_MOVEMENT:
        update_forward_movement();
        break;
    case ILL_GILL_MODE_CHASE_TARGET:
        update_chase_target();
        break;
    case ILL_GILL_MODE_WEAPON_ATTACK:
        update_weapon_attack();
        break;
    case ILL_GILL_MODE_CHARGE_ATTACK:
        update_charge_attack();
        break;
    case ILL_GILL_MODE_SHADOW_ATTACK:
        update_shadow_attack();
        break;
    case ILL_GILL_MODE_MISS_UNUSED:
        update_state_6();
        break;
    case ILL_GILL_MODE_DAMAGE_RECOVERY:
        update_damage_recovery();
        break;
    case ILL_GILL_MODE_DEATH_FALL:
        update_death_fall();
        break;
    case 9:
        break;
    }
    if (this->target != NULL && (((TObjChara *)this->target)->actorFlags & (ACTOR_FLAG_DEAD | ACTOR_FLAG_HIDDEN))) {
        this->actionTimer = 0;
        this->actorFlags &= ~0x200000;
        this->target = NULL;
    }
    this->update_prev_position();
    this->copy_position();
    submit_cursor_candidate(this, -1);
    this->frame_timer += 1.0f;
}

void TObjEneIllGill::render() {
    if (is_split_screen()) {
        TCameraCtrl::get_camera_mode();
    }
    this->viewDetail = classify_actor_view_detail(250.0f, 500.0f, 40.0f);
    if (this->viewDetail != 0) {
        select_actor_lighting(this);
        set_texture_list(this->texlist);
        push_matrix();
        post_translate_matrix(&position.x);
        rotate_matrix_y(0, this->rotation.y);
        scale_matrix(0, this->scale.x, this->scale.y, this->scale.z);
        illGillModelNodeIndex = 0;
        set_chunk_model_node_callback(TObjEneIllGill::capture_effect_positions);
        if (this->fadingIn != 0 && !check_demo_mode()) {
            if (fade.has_visible_opacity()) {
                saved_model_render_flags = model_render_flags;
                saved_chunk_polygon_flags_and_mask = chunk_polygon_flags_and_mask;
                saved_chunk_polygon_flags_or_mask = chunk_polygon_flags_or_mask;
                fade.set_flags_and_apply_damage_color();
                this->draw();
                fade.clear_flag_and_notify();
                chunk_polygon_flags_and_mask = saved_chunk_polygon_flags_and_mask;
                chunk_polygon_flags_or_mask = saved_chunk_polygon_flags_or_mask;
                model_render_flags = saved_model_render_flags;
            }
        } else if (this->viewDetail == 1) {
            this->draw();
        } else {
            this->draw_motion_model();
        }
        set_chunk_model_node_callback(NULL);
        VecCopy(&weaponEffectPosition, (const Vec *)&illGillWeaponEffectPosition);
        VecCopy(&shadowEffectPosition, (const Vec *)&illGillShadowEffectPosition);
        VecCopy(&chargeEffectPosition1, (const Vec *)&illGillChargeEffectPosition1);
        VecCopy(&chargeEffectPosition2, (const Vec *)&illGillChargeEffectPosition2);
        pop_matrix();
    }
}

#pragma push
#pragma opt_loop_invariants off

void TObjEneIllGill::refresh_target() {
    u16 best;
    s32 i;
    TObjPlayer *pl;
    u16 id;
    f32 bestDist;
    f32 d;
    u16 t;
    TObjPlayer *ent;
    if (is_actor_cadence_frame(30)) {
        if (fadingIn != 0) {
            targetId = NO_ENTITY_ID;
            target = 0;
            return;
        }
        if (test_actor_flags(ACTOR_STATUS_CONFUSE)) {
            i = 0;
            best = NO_ENTITY_ID;
            Vec v = ill_gill_target_zero_vec;
            bestDist = movementParameters->search_range * movementParameters->search_range;
            for (; i < registered_player_count + registered_enemy_count; i++) {
                pl = TObjPlayer::get_player_data(i);
                if (pl == NULL)
                    break;
                if (!obj_is_hit_receivable(pl))
                    continue;
                id = pl->get_entity_id();
                if (id >= FIRST_OBJECT_ID)
                    continue;
                if (id == entity_id)
                    continue;
                if (pl->actorFlags & (ACTOR_FLAG_DEAD | ACTOR_FLAG_HIDDEN))
                    continue;
                VecCopy(&v, &pl->body_center);
                subtract_vector(&v, &body_center);
                d = v.x * v.x + v.z * v.z;
                if (d < bestDist && check_path_obstructed(this, &pl->body_center) == 0) {
                    best = id;
                    bestDist = d;
                }
            }
            targetId = best;
        } else {
            targetId = find_nearest_visible_player(this, NULL, movementParameters->search_range);
        }
        t = targetId;
        if (t < FIRST_ENEMY_ID) {
            ent = get_player_by_client_id(t);
            if (ent != 0) {
                if (ent->get_floor() == get_current_floor()) {
                    target = ent;
                    clear_actor_flags(ACTOR_FLAG_UNTARGETABLE | ACTOR_FLAG_INVULNERABLE);
                    return;
                }
            }
            target = 0;
            set_actor_flags(ACTOR_FLAG_UNTARGETABLE | ACTOR_FLAG_INVULNERABLE);
            return;
        }
        if (t < FIRST_OBJECT_ID) {
            target = get_enemy_entity(t);
            clear_actor_flags(ACTOR_FLAG_UNTARGETABLE | ACTOR_FLAG_INVULNERABLE);
        }
    }
}

#pragma pop

s32 TObjEneIllGill::update_action_hold_status() {
    if (TObjChara::update_action_hold_status() != 0) {
        switch (mode) {
        default:
            break;
        case ILL_GILL_MODE_IDLE:
            fadingIn = 0;
            phase = ILL_GILL_IDLE_PHASE_START;
            requested_action = 1;
            clear_actor_flags(ACTOR_FLAG_UNTARGETABLE | ACTOR_FLAG_INVULNERABLE);
            break;
        }
        return 1;
    }
    return 0;
}

s32 TObjEneIllGill::update_movement_status() {
    if (TObjChara::update_movement_status() != 0) {
        switch (mode) {
        default:
            break;
        case ILL_GILL_MODE_IDLE:
            fadingIn = 0;
            phase = ILL_GILL_IDLE_PHASE_START;
            requested_action = 1;
            clear_actor_flags(ACTOR_FLAG_UNTARGETABLE | ACTOR_FLAG_INVULNERABLE);
            break;
        }
        return 1;
    }
    return 0;
}

void TObjEneIllGill::run_idle_action() {
    switch (mode) {
    case ILL_GILL_MODE_IDLE:
        switch (phase) {
        case ILL_GILL_IDLE_PHASE_START:
        case ILL_GILL_IDLE_PHASE_FADE_IN:
            break;
        default:
            phase = ILL_GILL_IDLE_PHASE_WANDER;
            if ((s32)fadingIn != 0) {
                phase = ILL_GILL_IDLE_PHASE_START;
            }
            break;
        }
        break;
    default:
        mode = ILL_GILL_MODE_IDLE;
        if ((s32)fadingIn != 0) {
            phase = ILL_GILL_IDLE_PHASE_START;
        } else {
            phase = ILL_GILL_IDLE_PHASE_WANDER;
        }
        requested_action = 1;
        free_resources();
        break;
    }
}

s32 TObjEneIllGill::project_step_to_ground(s32 angle) {
    scratch_vec2.y = 0.0f;
    scratch_vec2.x = 0.0f;
    scratch_vec2.z = movementParameters->move_speed;
    push_matrix_from(identity_matrix);
    rotate_matrix_y(0, angle);
    rotate_vector_by_matrix(0, &scratch_vec2, &scratch_vec2);
    pop_matrices(1);
    vec3_add_to(&scratch_vec2, &position);
    return project_actor_to_ground(this, &scratch_vec2, 0);
}

void TObjEneIllGill::clear_charge_hits() {
    for (s32 i = 0; i < ARRAY_COUNT(chargeHits); i++) {
        chargeHits[i] = NULL;
    }
}

void TObjEneIllGill::move_toward_dest_with_detour() {
    s32 ang;
    VecCopy(&this->move_destination, (const Vec *)&this->home_position);
    VecCopy(&this->move_origin, (const Vec *)&this->body_center);
    VecCopy((Vec *)&this->prev_position, (const Vec *)&this->position);
    VecCopy((Vec *)&scratch_vec, (const Vec *)&this->home_position);
    subtract_vector(&scratch_vec, &this->position);
    ang = (s32)(RADIANS_TO_ANGLE * atan2_float(scratch_vec.x, scratch_vec.z));
    if (this->project_step_to_ground(ang) == 1) {
        this->requested_action = 1;
        VecCopy((Vec *)&this->position, (const Vec *)&scratch_vec2);
        this->rotation.y = approach_angle_limited(this->rotation.y, ang, this->movementParameters->turn_speed);
    } else {
        if (fabs_float(scratch_vec.x) < fabs_float(scratch_vec.z)) {
            ang = (s32)(RADIANS_TO_ANGLE * atan2_float(scratch_vec.x, 0.0f));
        } else {
            ang = (s32)(RADIANS_TO_ANGLE * atan2_float(0.0f, scratch_vec.z));
        }
        if (this->project_step_to_ground(ang) == 1) {
            this->requested_action = 1;
            VecCopy((Vec *)&this->position, (const Vec *)&scratch_vec2);
            this->rotation.y = approach_angle_limited(this->rotation.y, ang, this->movementParameters->turn_speed);
        } else {
            if (fabs_float(scratch_vec.x) < fabs_float(scratch_vec.z)) {
                ang = (s32)(RADIANS_TO_ANGLE * atan2_float(0.0f, scratch_vec.z));
            } else {
                ang = (s32)(RADIANS_TO_ANGLE * atan2_float(scratch_vec.x, 0.0f));
            }
            if (this->project_step_to_ground(ang) == 1) {
                this->requested_action = 1;
                VecCopy((Vec *)&this->position, (const Vec *)&scratch_vec2);
                this->rotation.y = approach_angle_limited(this->rotation.y, ang, this->movementParameters->turn_speed);
            } else {
                this->requested_action = 0;
            }
        }
    }
    this->enemy_turn_toward_dest(this->movementParameters->turn_speed);
    enemy_set_heading_velocity(this->movementParameters->move_speed, this, this->rotation.y);
    (*(&this->body_center)).y += 5.0f;
    move_with_wall_slide(this);
}

void TObjEneIllGill::update_idle() {
    EnemyMoveParams *movement;

    this->advance_animation();
    switch (this->phase) {
    case ILL_GILL_IDLE_PHASE_START:
        this->set_actor_flags(ACTOR_FLAG_UNTARGETABLE | ACTOR_FLAG_INVULNERABLE);
        ((TObjEnemyColorFade *)(&this->fade))->start_fade_in();
        play_area_se_with_particle(&position);
        this->phase = ILL_GILL_IDLE_PHASE_FADE_IN;
        break;
    case ILL_GILL_IDLE_PHASE_FADE_IN:
        this->set_actor_flags(ACTOR_FLAG_UNTARGETABLE | ACTOR_FLAG_INVULNERABLE);
        if (fade.advance_toward_max() == 1) {
            this->phase = ILL_GILL_IDLE_PHASE_WANDER;
            this->requested_action = 1;
            this->fadingIn = 0;
        }
        break;
    case ILL_GILL_IDLE_PHASE_WANDER:
        this->clear_actor_flags(ACTOR_FLAG_UNTARGETABLE | ACTOR_FLAG_INVULNERABLE);
        this->requested_action = 1;
        if (horizontal_distance_squared(&this->position, &this->home_position) > 10000.0f) {
            move_toward_dest_with_detour();
        } else {
            this->body_center.y += 5.0f;
            movement = movementParameters;
            this->enemy_wander_home((f32)(0.25f * movement->move_speed), 100.0f, 50.0f, movement->turn_speed);
        }
        this->refresh_collision_body_centers();
        break;
    default:
        this->requested_action = 0;
        if (!(this->actorFlags & ACTOR_FLAG_ON_GROUND)) {
            apply_actor_gravity(this, (s32 *)(0), 0.0f);
        }
        break;
    }
    minimap_render_dot(&this->position, RADAR_ENEMY_COLOR, 1, 0);
    this->clear_actor_flags(0x200000);
}

void TObjEneIllGill::update_forward_movement() {
    Vec v;
    f32 d;
    f32 a;
    f32 b;
    EnemyMoveParams *movement;
    this->requested_action = 0;
    this->advance_animation();
    this->set_actor_flags(ACTOR_FLAG_UNTARGETABLE | ACTOR_FLAG_INVULNERABLE);
    v.y = 0.0f;
    v.x = 0.0f;
    v.z = 1.0f;
    push_matrix_from(identity_matrix);
    rotate_matrix_y(0, this->rotation.y);
    rotate_vector_by_matrix(0, &v, &v);
    pop_matrices(1);
    vec3_add_to(&v, &home_position);
    this->body_center.y += 5.0f;
    d = step_toward_destination(this, v, 2.0f * movementParameters->move_speed);
    movement = movementParameters;
    a = movement->search_range * movement->search_range;
    b = movement->move_speed * movement->move_speed;
    if (a < d || d < b) {
        this->target = 0;
    }
    apply_actor_gravity(this, (s32 *)(0), 0.0f);
    minimap_render_dot(&position, RADAR_ENEMY_COLOR, 1, 0);
}

void TObjEneIllGill::run_move_action() {
    if (this->mode >= ILL_GILL_MODE_WEAPON_ATTACK || this->mode < ILL_GILL_MODE_FORWARD_MOVEMENT) {
        this->requested_action = 1;
        this->mode = ILL_GILL_MODE_CHASE_TARGET;
        this->phase = ILL_GILL_CHASE_TARGET_PHASE_APPROACH;
        this->clear_actor_flags((int)(0x04040000U));
        this->free_resources();
    }
}

void TObjEneIllGill::update_chase_target() {
    f32 r;
    s32 id;
    f32 d;
    s32 a;
    f32 t;
    this->clear_actor_flags(ACTOR_FLAG_UNTARGETABLE | ACTOR_FLAG_INVULNERABLE);
    r = movementParameters->move_speed;
    id = movementParameters->turn_speed;
    this->advance_animation();
    if (this->target != NULL) {
        switch (this->phase) {
        default:
        case 1:
            this->phase = ILL_GILL_CHASE_TARGET_PHASE_APPROACH;
        case ILL_GILL_CHASE_TARGET_PHASE_APPROACH: {
            Vec dir;
            this->body_center.y += 5.0f;
            d = enemy_move_toward(this, id, target->body_center, 0, 0.125f * r);
            VecCopy(&dir, (const Vec *)((u8 *)&target->body_center));
            subtract_vector(&dir, &body_center);
            a = angle_difference_abs(this->rotation.y, (s32)(RADIANS_TO_ANGLE * atan2_float(dir.x, dir.z)));
            if (a < this->attack_params->get_attack_angle()) {
                this->phase = ILL_GILL_CHASE_TARGET_PHASE_PURSUE;
            }
            break;
        }
        case ILL_GILL_CHASE_TARGET_PHASE_PURSUE: {
            this->body_center.y += 5.0f;
            enemy_pursue_point(this, id, target->body_center, r, 40.0f);
            d = horizontal_distance_squared(&move_destination, &body_center);
            t = r + this->bodies->radius;
            if (d < t * t) {
                if (this->targetId == NO_ENTITY_ID) {
                    this->target = NULL;
                } else {
                    this->phase = ILL_GILL_CHASE_TARGET_PHASE_APPROACH;
                }
            }
            break;
        }
        }
        t = movementParameters->search_range;
        if (t * t < d) {
            this->target = NULL;
        }
        if (this->is_passing_frame(0.0f)) {
            play_sound_effect(0x4003A34D, &position, 0, 0);
        }
        if (this->is_passing_frame(15.0f)) {
            play_sound_effect(0x4003A34D, &position, 0, 0);
        }
    }
    update_collisions();
    minimap_render_dot(&position, RADAR_ENEMY_COLOR, 1, 0);
}

s32 TObjEneIllGill::is_target_in_attack_range() {
    Vec v;
    f32 dist;
    s32 ang;
    f32 rad;
    u16 id;
    TObjChara *pl;

    if (this->target != NULL && this->attack_params != NULL &&
        !(this->target->actorFlags & (ACTOR_FLAG_DEAD | ACTOR_FLAG_HIDDEN))) {
        if (test_actor_flags(0x2000)) {
            this->attackType = 3;
            bind_enemy_combat_stats(NULL, ill_gill_combat_parameter_variants[this->attackType], NULL);
            return 1;
        }
        dist = calc_xz_distance_sq(this, this->target, &v);
        ang = angle_difference_abs(this->rotation.y, (s32)(RADIANS_TO_ANGLE * atan2_float(v.x, v.z)));
        pl = this->target;
        if (pl->bodies != NULL) {
            rad = pl->bodies->radius - 1.0;
        } else {
            rad = 10.0f;
        }
        id = pl->get_entity_id();
        if (id < FIRST_ENEMY_ID) {
            s32 i;
            pl = this->target;
            if (((TObjPlayer *)pl)->check_player_flag1() == 1 ||
                (enable_v2_features == 1 && pl->test_actor_flags(ACTOR_STATUS_FREEZE))) {
                this->attack_params = ill_gill_combat_parameter_variants[0];
                if (dist <= (rad + this->attack_params->get_attack_range()) *
                                (rad + this->attack_params->get_attack_range()) &&
                    ang <= this->attack_params->get_attack_angle()) {
                    this->attackType = 0;
                    bind_enemy_combat_stats(NULL, ill_gill_combat_parameter_variants[this->attackType], NULL);
                    return 1;
                }
                return 0;
            }
            for (i = 0; i < ARRAY_COUNT(ill_gill_combat_parameter_variants); i++) {
                f32 r2;
                s32 m;
                this->attack_params = ill_gill_combat_parameter_variants[i];
                r2 = (rad + this->attack_params->get_attack_range()) * (rad + this->attack_params->get_attack_range());
                m = this->attack_params->get_attack_angle();
                if (dist <= r2 && ang <= m) {
                    this->attackType = i;
                    bind_enemy_combat_stats(NULL, ill_gill_combat_parameter_variants[this->attackType], NULL);
                    return 1;
                }
            }
        } else if (id < FIRST_OBJECT_ID) {
            this->attack_params = ill_gill_combat_parameter_variants[0];
            if (dist <=
                    (rad + this->attack_params->get_attack_range()) * (rad + this->attack_params->get_attack_range()) &&
                ang <= this->attack_params->get_attack_angle()) {
                this->attackType = 0;
                bind_enemy_combat_stats(NULL, ill_gill_combat_parameter_variants[this->attackType], NULL);
                return 1;
            }
        }
    }
    return 0;
}

void TObjEneIllGill::run_attack_action() {
    switch (this->attackType) {
    default:
        this->attackType = 0;
    case 0:
    case 1:
        this->mode = ILL_GILL_MODE_WEAPON_ATTACK;
        this->phase = ILL_GILL_WEAPON_ATTACK_PHASE_TURN;
        this->requested_action = 1;
        break;
    case 2:
        this->mode = ILL_GILL_MODE_SHADOW_ATTACK;
        this->phase = ILL_GILL_SHADOW_ATTACK_PHASE_TURN;
        this->requested_action = 1;
        break;
    case 3:
        this->mode = ILL_GILL_MODE_CHARGE_ATTACK;
        this->phase = ILL_GILL_CHARGE_ATTACK_PHASE_AIM;
        this->requested_action = 7;
        this->chargeDistance = 0.0f;
        this->clear_charge_hits();
        break;
    }
    this->actorFlags |= 0x200000;
    this->actorFlags &= ~ACTOR_FLAG_UNTARGETABLE;
}

void TObjEneIllGill::update_weapon_attack() {
    f32 special_param;
    f32 damage;
    s32 angle_left;
    u16 target_id;
    TParticleCtrl *primary;
    TParticleCtrl *secondary;
    TParticleCtrl *tertiary;
    TObjPlayer *player;
    TObjChara *hit_target;
    TObjChara *chase_target;
    target_id = this->targetId;
    if (target_id < 0x1000U) {
        player = get_player_by_client_id(target_id);
        if ((player != NULL) && (player->get_floor() == get_current_floor())) {
            this->target = player;
        } else {
            this->target = NULL;
        }
    } else if (target_id < 0x4000U) {
        this->target = get_enemy_entity(target_id);
    } else {
        this->targetId = NO_ENTITY_ID;
        this->target = NULL;
    }
    this->clear_actor_flags(ACTOR_FLAG_UNTARGETABLE | ACTOR_FLAG_INVULNERABLE);
    {
        play_speed = illGillAttackBehavior->animationSpeed * action_table[requested_action].speed;
    }
    this->advance_animation();
    switch (this->phase) {
    default:
        this->phase = ILL_GILL_WEAPON_ATTACK_PHASE_TURN;
    case ILL_GILL_WEAPON_ATTACK_PHASE_TURN:
        chase_target = this->target;
        if (chase_target == NULL) {
            this->actorFlags = (s32)(this->actorFlags & 0xFFDFFFFF);
            this->actionTimer = 0;
        } else {
            Vec v = chase_target->body_center;
            subtract_vector(&v, &body_center);
            angle_left = this->turn_toward_direction((movementParameters->turn_speed), &v);
            apply_actor_gravity(this, (s32 *)(0), 0.0f);
            if (angle_left < this->attack_params->get_attack_angle()) {
                this->phase = ILL_GILL_WEAPON_ATTACK_PHASE_SWING;
                special_param = this->parameters[1];
                if (0.0f == special_param) {
                    if (random_ratio() > 0.35f) {
                        if (random_ratio() > 0.5f) {
                            this->weaponSpecial = ILL_GILL_WEAPON_SPECIAL_FREEZE;
                        } else {
                            this->weaponSpecial = ILL_GILL_WEAPON_SPECIAL_THUNDER;
                        }
                    } else {
                        this->weaponSpecial = ILL_GILL_WEAPON_SPECIAL_INSTANT_DEATH;
                    }
                } else {
                    this->weaponSpecial = (s32)special_param;
                }
                switch (this->weaponSpecial) {
                case ILL_GILL_WEAPON_SPECIAL_FREEZE:
                    this->requested_action = 2;
                    if (this->primaryEffect == 0U) {
                        this->primaryEffect = create_particle_emitter((&weaponEffectPosition), 30);
                    }
                    if (this->secondaryEffect == 0U) {
                        this->secondaryEffect = create_particle_emitter((&weaponEffectPosition), 31);
                    }
                    this->hitFrame = 30;
                    this->tertiaryEffect = NULL;
                    play_sound_effect(0x4003A352, &position, 0, 0);
                    break;
                case ILL_GILL_WEAPON_SPECIAL_THUNDER:
                    this->requested_action = 2;
                    if (this->primaryEffect == 0U) {
                        this->primaryEffect = create_particle_emitter((&weaponEffectPosition), 161);
                    }
                    if (this->secondaryEffect == 0U) {
                        this->secondaryEffect = create_particle_emitter((&weaponEffectPosition), 392);
                    }
                    this->hitFrame = 30;
                    this->tertiaryEffect = NULL;
                    play_sound_effect(0x4003A352, &position, 0, 0);
                    break;
                case ILL_GILL_WEAPON_SPECIAL_INSTANT_DEATH:
                default:
                    this->requested_action = 3;
                    if (this->primaryEffect == 0U) {
                        this->primaryEffect = create_particle_emitter((&weaponEffectPosition), 452);
                    }
                    if (this->secondaryEffect == 0U) {
                        this->secondaryEffect = create_particle_emitter((&weaponEffectPosition), 453);
                    }
                    if (this->tertiaryEffect == 0U) {
                        this->tertiaryEffect = create_particle_emitter((&weaponEffectPosition), 456);
                    }
                    this->hitFrame = 35;
                    play_sound_effect(0x4003A352, &position, 0, 0);
                    break;
                }
            }
        }
        break;
    case ILL_GILL_WEAPON_ATTACK_PHASE_SWING:
        apply_actor_gravity(this, (s32 *)(0), 0.0f);
        if (this->is_passing_frame(5.0f)) {
            play_sound_effect(0x4003A353, &position, 0, 0);
        }
        if (this->is_passing_frame((f32)((f32)this->hitFrame))) {
            this->hitFrame = 0;
            hit_target = this->target;
            if ((hit_target != NULL) && (hit_target->select_melee_contact_body(this, 1.0f) != 0)) {
                switch (this->weaponSpecial) {
                case ILL_GILL_WEAPON_SPECIAL_FREEZE:
                    set_model_id(WEAPON_SPECIAL_FREEZE);
                    set_model_param((int)((s16)illGillAttackBehavior->specialParameter));
                    ((TObjChara *)(this->target))->receive_weapon_special_attack(this, 0);
                    play_sound_effect(0x40039E54, &position, 0, 0);
                    break;
                case ILL_GILL_WEAPON_SPECIAL_THUNDER:
                    set_model_id(WEAPON_SPECIAL_THUNDER);
                    set_model_param((int)((s16)illGillAttackBehavior->specialParameter));
                    ((TObjChara *)(this->target))->receive_weapon_special_attack(this, 0);
                    play_sound_effect(0x40039E54, &position, 0, 0);
                    break;
                case ILL_GILL_WEAPON_SPECIAL_INSTANT_DEATH:
                    set_model_id(WEAPON_SPECIAL_INSTANT_DEATH);
                    set_model_param((int)((s16)illGillAttackBehavior->thirdSpecialParameter));
                    if (((TObjChara *)(this->target))->receive_weapon_special_attack(this, 0) <= 0.0f) {
                        ((TObjChara *)(this->target))->receive_physical_attack(this, 1.0f);
                    }
                    play_sound_effect(0x40039E55, &position, 0, 0);
                    break;
                default:
                    damage = ((TObjChara *)(this->target))->receive_physical_attack(this, 1.0f);
                    play_sound_effect(0x40039E54, &position, 0, 0);
                    ((TObjChara *)(this->target))->apply_knockback_from_attacker(this, damage);
                    break;
                }
            }
        }
        primary = this->primaryEffect;
        if ((primary != 0U) && ((TObject *)primary)->all_parents_unqueued_for_destruction()) {
            ((TParticleCtrl *)this->primaryEffect)->set_position(&weaponEffectPosition);
        }
        secondary = this->secondaryEffect;
        if ((secondary != 0U) && ((TObject *)secondary)->all_parents_unqueued_for_destruction()) {
            ((TParticleCtrl *)this->secondaryEffect)->set_position(&weaponEffectPosition);
        }
        tertiary = this->tertiaryEffect;
        if ((tertiary != 0U) && ((TObject *)tertiary)->all_parents_unqueued_for_destruction()) {
            ((TParticleCtrl *)this->tertiaryEffect)->set_position(&weaponEffectPosition);
        }
        if ((u32)this->action_flags != 4U) {
            this->phase = ILL_GILL_WEAPON_ATTACK_PHASE_REST;
            this->requested_action = 0;
            this->actionTimer = 30;
            this->free_resources();
        }
        break;
    case ILL_GILL_WEAPON_ATTACK_PHASE_REST:
        apply_actor_gravity(this, (s32 *)(0), 0.0f);
        this->actionTimer = (this->actionTimer - 1);
        if ((s32)this->actionTimer < 0) {
            this->actorFlags = (s32)(this->actorFlags & 0xFFDFFFFF);
            this->actionTimer = 0;
        }
        break;
    }
    update_collisions();
    minimap_render_dot(&position, RADAR_ENEMY_COLOR, 1, 0);
}

void TObjEneIllGill::free_resources() {
    if (this->primaryEffect != 0U) {
        TParticleCtrl::release(this->primaryEffect);
        this->primaryEffect = NULL;
    }
    if (this->secondaryEffect != 0U) {
        TParticleCtrl::release(this->secondaryEffect);
        this->secondaryEffect = NULL;
    }
    if (this->tertiaryEffect != 0U) {
        TParticleCtrl::release(this->tertiaryEffect);
        this->tertiaryEffect = NULL;
    }
}

void TObjEneIllGill::run_miss_reaction() {
    clear_actor_flags(ACTOR_FLAG_ATTACK_MISSED);
}

void TObjEneIllGill::update_state_6() {
    this->clear_actor_flags((int)(0x04040000U));
    this->advance_animation();
    if (!(this->actorFlags & ACTOR_FLAG_ON_GROUND)) {
        apply_actor_gravity(this, (s32 *)(0), 0.0f);
    }
    update_collisions();
    if (actionTimer-- < 0) {
        this->actorFlags = (s32)(this->actorFlags & ~ACTOR_FLAG_ATTACK_MISSED);
        this->actionTimer = (s32)this->resetTimer;
        this->referenceHp = (s16)this->hp;
    }
    minimap_render_dot(&position, RADAR_ENEMY_COLOR, 1, 0);
}

void TObjEneIllGill::run_hit_reaction() {
    if (requested_action == 2 || requested_action == 3) {
        this->referenceHp = (s16)this->hp;
        this->actorFlags = (s32)(this->actorFlags & ~ACTOR_FLAG_HIT);
        this->hit_flags = 0;
        bodies->flags = (s32)(bodies->flags & ~COLLISION_BODY_HIT);
        return;
    }
    if ((s16)this->mode != ILL_GILL_MODE_DAMAGE_RECOVERY) {
        this->mode = ILL_GILL_MODE_DAMAGE_RECOVERY;
        this->requested_action = 5;
        this->free_resources();
    }
    this->actorFlags = (s32)(this->actorFlags & ~ACTOR_FLAG_UNTARGETABLE);
    this->actorFlags = (s32)(this->actorFlags & 0xFFDFFFFF);
}

void TObjEneIllGill::update_damage_recovery() {
    this->clear_actor_flags(ACTOR_FLAG_UNTARGETABLE | ACTOR_FLAG_INVULNERABLE);
    this->advance_animation();
    this->velocity.z = 0.0f;
    this->velocity.x = 0.0f;
    apply_actor_gravity(this, (s32 *)(0), 0.0f);
    update_collisions();
    if (this->is_passing_frame(30.0f)) {
        play_sound_effect(0x4003A350, &position, 0, 0);
    }
    if (this->action_flags != 8) {
        this->actorFlags &= ~(ACTOR_FLAG_HIT | ACTOR_FLAG_HEAVY_DAMAGE);
        this->bodies->flags &= ~COLLISION_BODY_HIT;
        if ((f32)this->hp < 0.25f * (f32)this->hpmax) {
            this->actorFlags |= 0x2000;
            this->target = 0;
            this->targetId = NO_ENTITY_ID;
            VecCopy(&this->move_origin, (const Vec *)(&body_center));
            VecCopy(&move_destination, (const Vec *)(&body_center));
            this->chargeDistance = 0.0f;
        }
        this->referenceHp = this->hp;
    }
    minimap_render_dot(&position, RADAR_ENEMY_COLOR, 1, 0);
}

void TObjEneIllGill::run_death_reaction() {
    if ((s16)this->mode != ILL_GILL_MODE_DEATH_FALL) {
        this->mode = ILL_GILL_MODE_DEATH_FALL;
        this->phase = ILL_GILL_DEATH_FALL_PHASE_START;
        this->requested_action = 6;
        bodies->flags = (s32)(bodies->flags & ~(COLLISION_BODY_ENABLED | COLLISION_BODY_ENEMY));
        this->free_resources();
        spawn_particle_effect(&body_center, 242);
        refresh_lobby_state();
        this->send_entity_set_flags();
    }
}

void TObjEneIllGill::update_death_fall() {
    this->set_actor_flags(ACTOR_FLAG_UNTARGETABLE | ACTOR_FLAG_INVULNERABLE);
    this->advance_animation();
    switch (this->phase) {
    default:
        this->phase = ILL_GILL_DEATH_FALL_PHASE_START;
    case ILL_GILL_DEATH_FALL_PHASE_START:
        apply_actor_gravity(this, (s32 *)(0), 0.0f);
        if (this->is_passing_frame(10.0f)) {
            play_sound_effect(0x4003A351, &position, 0, 0);
            this->phase = ILL_GILL_DEATH_FALL_PHASE_SLIDE;
        }
        return;
        return;
    case ILL_GILL_DEATH_FALL_PHASE_SLIDE:
        this->body_center.y += 5.0f;
        move_with_wall_slide(this);
        velocity.x *= 0.5f;
        this->velocity.z *= 0.5f;
        if (this->is_passing_frame(30.0f)) {
            this->phase = ILL_GILL_DEATH_FALL_PHASE_FALL_DOWN;
            spawn_particle_effect(&position, 240);
            return;
        }
        break;
    case ILL_GILL_DEATH_FALL_PHASE_FALL_DOWN:
        if (this->is_passing_frame(52.0f)) {
            play_sound_effect(0x4003A358, &position, 0, 0);
            spawn_dead_spot_kind0_scale15(&position, 10);
            create_particle_emitter_pair(&position);
            this->phase = ILL_GILL_DEATH_FALL_PHASE_DELAY;
            this->deathTimer = 10;
            return;
        }
        break;
    case ILL_GILL_DEATH_FALL_PHASE_DELAY:
        if (--deathTimer < 0) {
            queue_destruction();
        }
        break;
    }
}

void TObjEneIllGill::capture_effect_positions(NJS_OBJECT *) {
    Vec *v;
    switch (illGillModelNodeIndex) {
    case 50:
        v = &illGillWeaponEffectPosition;
        v->x = 0.0f;
        v->y = 0.0f;
        v->z = 0.0f;
        transform_vec_by_camera(&ninja_camera, v, v);
        break;
    case 44:
        v = &illGillShadowEffectPosition;
        v->x = 0.0f;
        v->y = 0.0f;
        v->z = 0.0f;
        transform_vec_by_camera(&ninja_camera, v, v);
        break;
    case 40:
        v = &illGillChargeEffectPosition1;
        v->x = 0.0f;
        v->y = 0.0f;
        v->z = 0.0f;
        transform_vec_by_camera(&ninja_camera, v, v);
        break;
    case 27:
        v = &illGillChargeEffectPosition2;
        v->x = 0.0f;
        v->y = 0.0f;
        v->z = 0.0f;
        transform_vec_by_camera(&ninja_camera, v, v);
        break;
    }
    illGillModelNodeIndex++;
}

void TObjEneIllGill::update_shadow_attack() {
    TObjPlayer *pl;
    s32 a;
    if (this->targetId < 0x1000U) {
        pl = get_player_by_client_id(this->targetId);
        if (pl != NULL && pl->get_floor() == get_current_floor()) {
            this->target = pl;
        } else {
            this->target = NULL;
        }
    } else {
        this->targetId = NO_ENTITY_ID;
        this->target = NULL;
    }
    this->clear_actor_flags(ACTOR_FLAG_UNTARGETABLE | ACTOR_FLAG_INVULNERABLE);
    this->advance_animation();
    switch (this->phase) {
    case ILL_GILL_SHADOW_ATTACK_PHASE_TURN:
        if (this->target == NULL) {
            this->actorFlags &= ~0x00200000;
            this->actionTimer = 0;
        } else {
            Vec v;
            VecCopy(&v, (const Vec *)((u8 *)&target->body_center));
            subtract_vector(&v, &body_center);
            a = this->turn_toward_direction(movementParameters->turn_speed, &v);
            apply_actor_gravity(this, (s32 *)(0), 0.0f);
            if (a < ((AttackParams *)(ill_gill_combat_parameter_variants[2]))->get_attack_angle()) {
                this->phase = ILL_GILL_SHADOW_ATTACK_PHASE_WIND_UP;
                this->requested_action = 4;
                this->actionTimer = 0;
            }
        }
        break;
    case ILL_GILL_SHADOW_ATTACK_PHASE_WIND_UP:
        if (this->is_passing_frame(10.0f)) {
            this->phase = ILL_GILL_SHADOW_ATTACK_PHASE_CAST;
            this->requested_action = 4;
            this->actionTimer = 0;
            {
                Vec d = *(Vec *)((u8 *)&target->body_center);
                Angle3 ang;
                subtract_vector(&d, &shadowEffectPosition);
                ang.x = (s32)(RADIANS_TO_ANGLE * atan2_float(d.z, newton_sqrtf(d.x * d.x + d.y * d.y)));
                ang.y = 0;
                ang.z = -(s32)(RADIANS_TO_ANGLE * atan2_float(d.x, d.y));
                if (this->primaryEffect == 0U) {
                    this->primaryEffect =
                        (TParticleCtrl *)spawn_continuous_particle_with_direction(&shadowEffectPosition, &ang, 548);
                }
                spawn_directional_particle(&shadowEffectPosition, &ang, 547);
            }
        }
        break;
    case ILL_GILL_SHADOW_ATTACK_PHASE_CAST:
        play_persistent_sound(0x4003A356, this, &position, 0, 0);
        apply_actor_gravity(this, (s32 *)(0), 0.0f);
        if (this->target != NULL) {
            Vec w;
            VecCopy(&w, (const Vec *)((u8 *)&target->body_center));
            subtract_vector(&w, &body_center);
            a = angle_difference_abs(this->rotation.y, (s32)(RADIANS_TO_ANGLE * atan2_float(w.x, w.z)));
            if (a < ((AttackParams *)(ill_gill_combat_parameter_variants[2]))->get_attack_angle()) {
                VecCopy(&w, (const Vec *)((u8 *)&target->position));
                subtract_vector(&w, &shadowEffectPosition);
                atan2_float(w.z, newton_sqrtf(w.x * w.x + w.y * w.y));
                atan2_float(w.x, w.y);
                if (this->action_flags != 4 && !((TObjCollidable *)target)->test_actor_flags(ACTOR_FLAG_INVULNERABLE)) {
                    new TObjIllGillKage(tl_05, this->target);
                }
            } else {
                this->action_flags &= ~4;
            }
        } else {
            this->action_flags &= ~4;
        }
        if (this->action_flags != 4) {
            this->phase = ILL_GILL_SHADOW_ATTACK_PHASE_REST;
            this->requested_action = 0;
            this->actionTimer = 10;
        }
        break;
    case ILL_GILL_SHADOW_ATTACK_PHASE_REST:
        apply_actor_gravity(this, (s32 *)(0), 0.0f);
        this->actionTimer = this->actionTimer - 1;
        if (this->actionTimer < 0) {
            this->actorFlags &= ~0x00200000;
            this->actionTimer = 0;
            this->free_resources();
        }
        break;
    }
    this->update_collisions();
    minimap_render_dot(&position, RADAR_ENEMY_COLOR, 1, 0);
}

#pragma push
#pragma opt_common_subs off

void TObjEneIllGill::update_charge_attack() {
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
        this->actionTimer = 0;
        return;
    }
    switch (this->phase) {
    default:
        this->phase = ILL_GILL_CHARGE_ATTACK_PHASE_AIM;
    case ILL_GILL_CHARGE_ATTACK_PHASE_AIM:
        this->clear_actor_flags(ACTOR_FLAG_INVULNERABLE);
        this->clear_player_status_flag(0, COLLISION_BODY_IGNORE_ATTACK);
        {
            this->play_speed = 2.0f * this->action_table[this->requested_action].speed;
        }
        this->advance_animation();
        apply_actor_gravity(this, 0, 0.0f);
        if (this->target != NULL) {
            Vec v = this->target->body_center;
            s32 d;
            subtract_vector(&v, &this->body_center);
            d = this->turn_toward_direction((s32)(2.0f * (f32)this->movementParameters->turn_speed), &v);
            if (d < this->attack_params->get_attack_angle()) {
                s32 ang = (s32)(RADIANS_TO_ANGLE * atan2_float(v.x, v.z));
                this->chargeDistance =
                    30.0f + (newton_sqrtf(TObjPlayer::calc_distance_to_client(this, this->targetId, NULL)) +
                             this->get_collision_body_radius(0));
                if (this->chargeDistance < 100.0f) {
                    this->chargeDistance = 100.0f;
                }
                v.z = 0.0f;
                v.x = 0.0f;
                v.z = this->chargeDistance;
                push_matrix_from(identity_matrix);
                rotate_matrix_y(0, ang);
                rotate_vector_by_matrix(0, &v, &v);
                pop_matrices(1);
                vec3_add_to(&v, &this->body_center);
                if (select_enemy_destination(this, v, 1) != 0 ||
                    select_enemy_destination(this, this->target->body_center, 1) != 0) {
                    this->phase = ILL_GILL_CHARGE_ATTACK_PHASE_WIND_UP;
                    this->requested_action = 8;
                    this->set_actor_flags(ACTOR_FLAG_INVULNERABLE);
                    this->set_indexed_flags(0, COLLISION_BODY_IGNORE_ATTACK);
                    copy_position_if_valid(this, this->body_center);
                    this->actionTimer = 10;
                    play_sound_effect(0x4003A34E, &this->position, 0, 0);
                } else {
                    if (this->targetId == NO_ENTITY_ID) {
                        this->target = NULL;
                    } else {
                        this->phase = ILL_GILL_CHARGE_ATTACK_PHASE_RECOVER;
                        this->requested_action = 9;
                        this->actionTimer = illGillAttackBehavior->recoveryFrames;
                    }
                    this->clear_charge_hits();
                }
            }
        }
        break;
    case ILL_GILL_CHARGE_ATTACK_PHASE_WIND_UP: {
        this->set_actor_flags(ACTOR_FLAG_INVULNERABLE);
        this->set_indexed_flags(0, COLLISION_BODY_IGNORE_ATTACK);
        {
            Vec v = this->target->body_center;
            s32 d;
            subtract_vector(&v, &this->body_center);
            d = this->turn_toward_direction((s32)(2.0f * (f32)this->movementParameters->turn_speed), &v);
            if (d < this->attack_params->get_attack_angle()) {
                s32 ang = (s32)(RADIANS_TO_ANGLE * atan2_float(v.x, v.z));
                this->chargeDistance =
                    30.0f + (newton_sqrtf(TObjPlayer::calc_distance_to_client(this, this->targetId, NULL)) +
                             this->get_collision_body_radius(0));
                if (this->chargeDistance < 100.0f) {
                    this->chargeDistance = 100.0f;
                }
                v.z = 0.0f;
                v.x = 0.0f;
                v.z = this->chargeDistance;
                push_matrix_from(identity_matrix);
                rotate_matrix_y(0, ang);
                rotate_vector_by_matrix(0, &v, &v);
                pop_matrices(1);
                vec3_add_to(&v, &this->body_center);
                if (select_enemy_destination(this, v, 1) == 0 &&
                    select_enemy_destination(this, this->target->body_center, 1) == 0) {
                    if (this->targetId == NO_ENTITY_ID) {
                        this->target = NULL;
                    } else {
                        this->phase = ILL_GILL_CHARGE_ATTACK_PHASE_RECOVER;
                        this->requested_action = 9;
                        this->actionTimer = illGillAttackBehavior->recoveryFrames;
                    }
                    this->clear_charge_hits();
                }
            }
        }
        this->advance_animation();
        apply_actor_gravity(this, 0, 0.0f);
        this->actionTimer--;
        if (this->actionTimer < 0) {
            this->phase = ILL_GILL_CHARGE_ATTACK_PHASE_CHARGE;
            this->requested_action = 9;
            this->clear_actor_flags(ACTOR_FLAG_INVULNERABLE);
            this->clear_player_status_flag(0, COLLISION_BODY_IGNORE_ATTACK);
            if (this->primaryEffect == 0) {
                this->primaryEffect = create_particle_emitter(&this->chargeEffectPosition1, 546);
            }
            if (this->secondaryEffect == 0) {
                this->secondaryEffect = create_particle_emitter(&this->chargeEffectPosition2, 546);
            }
        }
        break;
    }
    case ILL_GILL_CHARGE_ATTACK_PHASE_CHARGE: {
        TObjChara **hit;
        TObjChara *p;
        s32 i;
        this->clear_actor_flags(ACTOR_FLAG_INVULNERABLE);
        this->clear_player_status_flag(0, COLLISION_BODY_IGNORE_ATTACK);
        {
            this->play_speed = this->action_table[this->requested_action].speed;
        }
        this->advance_animation();
        for (i = 0; i < ARRAY_COUNT(this->chargeHits); i++) {
            hit = &this->chargeHits[i];
            if (*hit == NULL) {
                p = (TObjChara *)TObjPlayer::get_player_data(i);
                if (p == NULL) {
                    break;
                }
                if (p->get_entity_id() >= FIRST_ENEMY_ID) {
                    break;
                }
                if (this->find_actor_body_contact(p, 10000.0f) != 0 && p->select_melee_contact_body(this, 1.0f) != 0) {
                    f32 dmg = p->receive_physical_attack(this, 1.0f);
                    p->set_actor_flags(ACTOR_FLAG_HEAVY_DAMAGE);
                    p->apply_knockback_from_attacker(this, 2.0f * dmg);
                    *hit = p;
                    if (!is_split_screen() && local_client_id == p->get_entity_id()) {
                        TCameraCtrl::set_shake_preset(CAMERA_SHAKE_HEAVY);
                    }
                }
            }
        }
        if (this->target != NULL) {
            EnemyMoveParams *prm = this->movementParameters;
            f32 spd = 4.5f * prm->move_speed;
            f32 d2;
            f32 t;
            s32 c;
            if (enable_v2_features == 1 && game_difficulty_selection == DIFFICULTY_ULTIMATE) {
                spd *= 2.0f;
            }
            this->enemy_turn_toward_dest((s32)(4.5f * (f32)prm->turn_speed));
            enemy_set_heading_velocity(spd, this, this->rotation.y);
            move_with_wall_slide(this);
            d2 = horizontal_distance_squared(&this->move_destination, &this->body_center);
            t = spd + this->bodies->radius;
            if (d2 < t * t || this->movementParameters->search_range * this->movementParameters->search_range < d2 ||
                120.0f < (f32)(c = this->chargeFrames)) {
                if (this->targetId == NO_ENTITY_ID) {
                    this->target = NULL;
                } else {
                    this->phase = ILL_GILL_CHARGE_ATTACK_PHASE_RECOVER;
                    this->requested_action = 9;
                    this->actionTimer = illGillAttackBehavior->recoveryFrames;
                    this->free_resources();
                }
                this->clear_charge_hits();
                this->chargeFrames = 0;
            } else {
                this->chargeFrames = c + 1;
            }
        }
        play_persistent_sound(0x4003A34F, this, &this->position, 0, 0);
        if (this->primaryEffect != 0 && ((TObject *)(this->primaryEffect))->all_parents_unqueued_for_destruction()) {
            ((TParticleCtrl *)this->primaryEffect)->set_position(&this->chargeEffectPosition1);
        }
        if (this->secondaryEffect != 0 && ((TObject *)(this->primaryEffect))->all_parents_unqueued_for_destruction()) {
            ((TParticleCtrl *)this->secondaryEffect)->set_position(&this->chargeEffectPosition2);
        }
        break;
    }
    case ILL_GILL_CHARGE_ATTACK_PHASE_RECOVER:
        this->clear_actor_flags(ACTOR_FLAG_INVULNERABLE);
        this->clear_player_status_flag(0, COLLISION_BODY_IGNORE_ATTACK);
        {
            this->play_speed = 2.0f * this->action_table[this->requested_action].speed;
        }
        this->advance_animation();
        apply_actor_gravity(this, 0, 0.0f);
        this->actionTimer--;
        if (this->actionTimer < 0) {
            this->clear_actor_flags(0x200000);
            this->actionTimer = 0;
            this->targetId = NO_ENTITY_ID;
            this->target = NULL;
        }
        break;
    }
    this->refresh_collision_body_centers();
    minimap_render_dot(&this->position, RADAR_ENEMY_COLOR, 1, 0);
}

#pragma pop

TObjIllGillKage::TObjIllGillKage(TObject *parent, TObjBase *target) : TObjBase(parent) {
    m_name = ill_gill_kage_class_name;
    if (target != NULL) {
        VecCopy(&position, &target->position);
        this->target_id = target->get_entity_id();
        this->timer = 180;
        this->state = ILL_GILL_KAGE_STATE_ATTACK;
    } else {
        this->target_id = NO_ENTITY_ID;
        ((TObject *)this)->queue_destruction();
    }
}

TObjIllGillKage::~TObjIllGillKage() {}

void TObjIllGillKage::render() {}

void TObjIllGillKage::run_task() {
    switch (this->state) {
    case ILL_GILL_KAGE_STATE_ATTACK:
        this->attack_target();
        return;
    case ILL_GILL_KAGE_STATE_SOUND:
        tick_persistent_sound();
        return;
    default:
        this->queue_destruction();
        return;
    }
}

void TObjIllGillKage::attack_target() {
    TObjPlayer *player;

    this->state = ILL_GILL_KAGE_STATE_SOUND;
    player = get_player_by_client_id(this->target_id);
    if ((player != NULL) && player->is_locally_controlled() && player->all_parents_unqueued_for_destruction() &&
        !player->test_actor_flags(ACTOR_FLAG_DEAD)) {
        TObjPlayer::play_effect(player, this->timer, 3);
    }
}

void TObjIllGillKage::tick_persistent_sound() {
    play_persistent_sound(0x4003A357, this, &position, 0, 0);
    if (timer-- < 0) {
        this->state = ILL_GILL_KAGE_STATE_DESTROY;
    }
}

void TObjIllGillKage::queue_destruction() {
    TObject::queue_destruction();
}
