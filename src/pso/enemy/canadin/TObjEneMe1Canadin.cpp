#include "AngleUnits.h"
#include "pso/system/EnemyBmlResource.h"
#include "pso/math/FloatRounding.h"
#include "pso/npc/TObjNpcEnemy.h"
#include "pso/npc/NpcAnimationBinding.h"
#include "pso/enemy/canadin/TObjEneMe1Canadin.h"
#include "pso/system/task/TMainTask.h"
#include "pso/enemy/TObjEnemy.h"
#include <ginja/ChunkModelNodeCallback.h>
#include "pso/system/vector.h"
#include "pso/system/NinjaTypes.h"
#include "types.h"
#include "pso/enemy/epsilon/TObjEneEpsilon.h"
#include "pso/boss/DragonAttackParams.h"
#include "pso/enemy/dd/TObjEneDD.h"
#include "pso/system/GameModeQueries.h"
#include "pso/enemy/dd/TObjEneDD_ST.h"
#include "pso/player/TObjPlayer.h"
#include "pso/object/base/TObjChara.h"
#include "pso/enemy/bringer/TObjEneDf2Bringer_Eff_Rush.h"
#include "pso/object/base/TObjMotion.h"
#include "pso/effect/TBreakUpMdl.h"
#include "pso/network/TLobby.h"
#include "pso/system/BmlResource.h"
#include "pso/system/BmlResourceDescriptor.h"
#include "pso/render/NinjaUtil.h"
#include "pso/render/AltModel.h"

#include "pso/enemy/TObjEnemyColorFade.h"
#include <stddef.h>

#include "pso/enemy/canadin/TObjEneMe1CanadinLeader.h"
#include "pso/enemy/canadin/TObjEneMe1Canadin_EffDischarge.h"
#include "pso/enemy/canadin/TObjEneMe1Canadin_EffLine.h"
#include "pso/system/task/TObject.h"
#include "pso/effect/particle/TParticleCtrl.h"
#include "pso/boss/volopt/TBoss3Volopt.h"
#include "pso/boss/goldragon/TBoss8Dragon.h"
#include "pso/boss/derolle/TObjBoss2Tunnel_Snapshot.h"

#include "pso/enemy/gee/TObjEneMe1Gee.h"
#include "pso/enemy/sinowzoa/TObjEneMe3SinowZoa.h"
#include "pso/enemy/panarms/TObjEnePanarms.h"
#include "pso/enemy/berura/TObjEneRe7Berura.h"
#include "pso/ui/hud/TNowLoading.h"
#include <ginja/TextureState.h>
#include <ginja/MatrixReflect.h>
#include "pso/system/SoundEffect.h"
#include "pso/player/PlayerCommands.h"
#include "pso/object/base/ActorCollision.h"
#include <stdlib.h>
#include "pso/render/render_util.h"
#include <ginja/ProjectedStripDraw.h>
#include <ginja/MatrixStack.h>
#include <ginja/AngleLookup.h>
#include <ginja/MatrixOps.h>
#include "pso/boss/volopt/EnemyEffectHelpers.h"
#include "pso/object/base/TObjCharaHelpers.h"
#include <ginja/MatrixTransforms.h>
#include <ginja/DebugFont.h>
#include <ginja/MatrixVector.h>
#include "pso/render/model_render_state.h"
#include <ginja/MatrixStack.h>
#include "pso/object/base/TObjBase.h"
#include "pso/player/PlayerSlots.h"
#include "pso/enemy/BattleParamTables.h"
#include "pso/object/base/EntityId.h"
#include "ArrayCount.h"
#include "fused.h"
#include "pso/enemy/EnemyStateEvent.h"
#include "pso/enemy/EnemyRtIndex.h"

extern "C" {
// inferred: the BML resource load_resources reads through bm_ene_me1_mb_resource_descriptor
BmlResource *bm_ene_me1_mb_resource;
// inferred: node counter of the render callback (df2_bringer_render_node_index twin)
u32 me1_canadin_render_node_index;
Vec *me1_canadin_render_point_cursor;

TBreakUpMdlData *canadin_leader_breakup_model;
TBreakUpMdlData *canadin_breakup_model;
// Colour words of the first material chunk (polygon_list + 2) of nodes 3 and 2 of the leader and member models;
// apply_model_color writes core_color_packed into them.
s32 *canadin_leader_node3_diffuse;
s32 *canadin_leader_node2_diffuse;
s32 *canadin_node3_diffuse;
s32 *canadin_node2_diffuse;

EnemyMoveParams canadin_setup_param_block = { 225.0f, 0.0f, 0x600 };
CollisionBody canadin_collision_body = { { 0.0f, 0.0f, 0.0f },
                                         8.0f,
                                         0.0f,
                                         COLLISION_SHAPE_SPHERE,
                                         COLLISION_BODY_ENABLED | COLLISION_BODY_LOW | COLLISION_BODY_ENEMY };
// The Canadin's two models and six motions, and the archive that holds them.
const char *bm_ene_me1_mb_model_names[3] = { "me1n_y_mb.nj", "me1_y_mb.nj", NULL };
const char *bm_ene_me1_mb_motion_names[7] = { "change02_me1_y_mb.njm",
                                              "change01_me1_y_mb.njm",
                                              "damage01_me1_y_mb.njm",
                                              "damage02_me1_y_mb.njm",
                                              "wait01_me1_y_mb.njm",
                                              "wait02_me1_y_mb.njm",
                                              NULL };
BmlResourceDescriptor bm_ene_me1_mb_resource_descriptor = { "bm_ene_me1_mb.bml", bm_ene_me1_mb_model_names,
                                                            bm_ene_me1_mb_motion_names, 2, 6 };
const Vec canadin_node3_axis = { 0.0f, 0.0f, 1.0f };
const Vec canadin_node2_axis = { 0.0f, -1.0f, 0.0f };
const NJS_ARGB canadin_formation_reset_vec4 = { 1.0f, 0.0f, 0.2f, 1.0f };
const NJS_ARGB me1_canadin_map_core_default_vec4 = { 1.0f, 1.0f, 0.0f, 0.2f };
const NJS_ARGB canadin_formation_fade_start_color = { 1.0f, 0.2f, 1.0f, 0.0f };
TObjMotionAction canadin_action_table[7] = {
    { MOTION_MODE_LOOP, 0, 4, 0.2f, 0 },  { MOTION_MODE_LOOP, 0, 5, 0.2f, 0 },  { MOTION_MODE_CHAIN, 1, 1, 0.5f, 0 },
    { MOTION_MODE_CHAIN, 0, 0, 0.5f, 0 }, { MOTION_MODE_CHAIN, 0, 2, 0.7f, 0 }, { MOTION_MODE_CHAIN, 1, 3, 0.6f, 0 },
    { MOTION_MODE_ONCE, 0, 1, 0.5f, 0 },
};
const char *canadin_leader_fade_sequence_table[5] = {
    "ababaababaabbababbabbbbc",           "abbabbababc", "ababaaabbaaabbbabbabababbbbc", "abaaabababbac",
    "ababababaabbaabbababaabaabaaabbbbc",
};
const DragonAttackParams canadin_discharge_attack_params = { 3, 5.0f, 3.0f, { 3.0f, 1 } };
const DragonAttackParams canadin_self_destruct_attack_params = { 3, 10.0f, 20.0f, { 3.0f, 1 } };
const char *me1_canadin_class_name = "TObjEneMe1Canadin";
const char *me1_canadin_leader_class_name = "TObjEneMe1CanadinLeader";
player_stats *canadin_boss_stat_handle_table[3];
AttackParams *canadin_shared_handler_b_table[3];
ActorParamBlock *canadin_object_handle_table[3];
TObjEneMe1CanadinParams *canadin_shared_handler_a_table[3];
Vec canadin_node_origin;
}

// Motion setup passed to TLobby::spawn_npc_enemy: (motions, animation table, 0, 0x70000).

// Floor load: loads the Canadin archive, the per-difficulty stats and the breakup models, and spawns the
// two NPC copies.
void TObjEneMe1Canadin::load_resources() {
    s32 i;
    NJS_OBJECT *model;
    NJS_OBJECT *model2;

    canadin_node_origin.x = 0.0f;
    canadin_node_origin.y = 0.0f;
    canadin_node_origin.z = 0.0f;
    if (TObjEneDD::check_v2_mode()) {
        bm_ene_me1_mb_resource =
            load_enemy_bml_resource_named(&bm_ene_me1_mb_resource_descriptor, "bm_ene_me1_mb_a.bml");
    } else {
        bm_ene_me1_mb_resource = load_enemy_bml_resource(&bm_ene_me1_mb_resource_descriptor);
    }
    for (i = 0; i < ARRAY_COUNT(canadin_boss_stat_handle_table); i++) {
        canadin_boss_stat_handle_table[i] = register_boss(canadin_base_stat_ids[i]);
        canadin_shared_handler_b_table[i] = dispatch_shared_handler_b(canadin_attack_stat_ids[i]);
        canadin_object_handle_table[i] = register_object(canadin_resist_stat_ids[i]);
        canadin_shared_handler_a_table[i] = (TObjEneMe1CanadinParams *)dispatch_shared_handler_a(canadin_param_ids[i]);
    }
    me1_canadin_render_node_index = 0;
    canadin_leader_breakup_model = new TBreakUpMdlData(bm_ene_me1_mb_resource->models[1].model);
    canadin_breakup_model = new TBreakUpMdlData(bm_ene_me1_mb_resource->models[0].model);
    model = bm_ene_me1_mb_resource->models[1].model;
    canadin_leader_node3_diffuse = (s32 *)(find_model_node(model, 3)->chunk_model->polygon_list + 2);
    canadin_leader_node2_diffuse = (s32 *)(find_model_node(model, 2)->chunk_model->polygon_list + 2);
    model2 = bm_ene_me1_mb_resource->models[0].model;
    canadin_node3_diffuse = (s32 *)(find_model_node(model2, 3)->chunk_model->polygon_list + 2);
    canadin_node2_diffuse = (s32 *)(find_model_node(model2, 2)->chunk_model->polygon_list + 2);
    init_alt_model();
    s16 ids[2] = { 0x17, 0x18 };
    NpcAnimationBinding params = { bm_ene_me1_mb_resource->motions, canadin_action_table, 0, 0, 7 };
    for (i = 0; i < 2; i++) {
        TObjNpcEnemy::register_animated_chunk(ids[i], bm_ene_me1_mb_resource->models[i].model,
                                              bm_ene_me1_mb_resource->models[1].texlist, &params, 8.0f, 15.0f);
    }
}

void *TObjEneMe1Canadin::create(EnemyPlacement *set_data) {
    return new TObjEneMe1Canadin(tl_04, set_data, 0);
}

TObjEneMe1Canadin *TObjEneMe1CanadinLeader::create_canadin(TObjEneMe1Canadin *leader, Vec *position, s32 id,
                                                           s32 index) {
    return new TObjEneMe1Canadin(tl_04, leader, position, id, index);
}

// Floor teardown: frees the two breakup models and the Canadin archive.
void TObjEneMe1Canadin::free_resources() {
    if (canadin_breakup_model != NULL) {
        delete canadin_breakup_model;
        canadin_breakup_model = NULL;
    }
    if (canadin_leader_breakup_model != NULL) {
        delete canadin_leader_breakup_model;
        canadin_leader_breakup_model = NULL;
    }
    if (bm_ene_me1_mb_resource != NULL) {
        delete bm_ene_me1_mb_resource;
        bm_ene_me1_mb_resource = NULL;
    }
}

TObjEneMe1Canadin::TObjEneMe1Canadin(TObject *parent, EnemyPlacement *set_data, s32 kind) : TObjEneDD_ST(parent) {
    m_name = me1_canadin_class_name;
    invoke_initialization_hook(set_data);
    status_flags = 0;
    apply_parameters();
    this->leader = this;
    this->kind = kind;
    setup_enemy();
}

TObjEneMe1Canadin::TObjEneMe1Canadin(TObject *parent, TObjEneMe1Canadin *leader, Vec *pos, s32 id, s32 sub_id)
    : TObjEneDD_ST(parent) {
    m_name = me1_canadin_class_name;
    this->leader = leader;
    init_common_from(this->leader);
    entity_id = id;
    set_index = sub_id;
    this->leader->calc_move_vector(&position);
    VecCopy(&position, pos);
    rotation.y = this->leader->rotation.y;
    status_flags = 0;
    this->kind = 1;
    setup_enemy();
}

void TObjEneMe1Canadin::setup_enemy() {
    s32 i;

    init_position_vectors();
    this->select_model();
    init_model(&canadin_collision_body, 1);
    set_action_table(canadin_action_table);
    set_motion_list(bm_ene_me1_mb_resource->motions);
    requested_action = 0;
    set_animation(requested_action);
    set_requested_action(requested_action);
    reset_hp(canadin_boss_stat_handle_table[kind], canadin_shared_handler_b_table[kind],
             canadin_object_handle_table[kind]);
    add_machine_attribute();
    movementParameters = &canadin_setup_param_block;
    initialize_enemy_state(RT_INDEX_CANADINE);
    wall_reach = 10.0f;
    enemy_init_acquire_period(45);
    enemy_init_validate_period(45);
    set_active();
    actorFlags |= 0x01000000;
    kind_params = canadin_shared_handler_a_table[kind];
    fade.reset_color();
    upper_hover_height = 45.0f;
    hover_height = 15.0f;
    random_hover_height = __fmadds(5.0f, (1.0f / 32768.0f) * (f32)rand(), 15.0f);
    hover_offset = hover_height;
    hover_y = position.y + hover_offset;
    move_action = 4;
    attack_delay = 0;
    attack_count = 0;
    eff_light = new TObjEneMe1Canadin_EffLight(this, 5);
    pad_40c = 0;
    alt_model_color = 0;
    for (i = 0; i < ARRAY_COUNT(node_points); i++) {
        VecCopy(&node_points[i], &position);
    }
    attack_pattern = 0;
    stage = 0;
    stage_timer = 0;
    stage_counter = 0;
    pad_47c = 0;
    orbit_angle_step = 0;
    work_speed = 0.0f;
    orbit_radius = 0.0f;
    orbit_radius_step = 0.0f;
    work_point.x = 0.0f;
    work_point.y = 0.0f;
    work_point.z = 0.0f;
    eff_line = 0;
    particle_emitter = 0;
    copy_argb(&core_color, (NJS_ARGB *)&me1_canadin_map_core_default_vec4);
    core_color.a = 0.0f;
    fade_mode = CANADIN_FADE_NONE;
    core_color_packed = 0;
    fade_sequence = 0;
    fade_step_timer = 0;
    fade_cursor = 0;
    copy_pos();
    TObjEneDD::set_part_position(this, &bodies->offset, 0);
    mode = CANADIN_STATE_SPAWN;
    dispatch_action(mode, ENEMY_STATE_ENTER);
    if (leader != NULL) {
        leader_id = leader->get_entity_id();
    } else {
        leader_id = NO_ENTITY_ID;
    }
}

TObjEneMe1Canadin::~TObjEneMe1Canadin() {
    if (particle_emitter != NULL) {
        particle_emitter->queue_destruction();
        particle_emitter = NULL;
    }
    eff_light->queue_destruction();
    eff_light = NULL;
    free_collision_body_parts(this);
}

void TObjEneMe1Canadin::run_task() {
    if (check_demo_mode()) {
        run_demo_task();
        return;
    }
    if (kind == 1) {
        leader = (TObjEneMe1Canadin *)find_entity_by_id(leader_id);
        if (leader == NULL || !leader->all_parents_unqueued_for_destruction()) {
            queue_destruction();
            return;
        }
    }
    if (update_status_effects() != 4) {
        update_action_state();
        update_fade_sequence();
    }
    copy_pos();
    submit_default_cursor_candidate();
    render_minimap_dot();
}

void TObjEneMe1Canadin::refresh_target() {}

void TObjEneMe1Canadin::run_death_reaction() {
    if ((mode != CANADIN_STATE_DEAD) && (mode != CANADIN_STATE_VANISH)) {
        transition_enemy_state(CANADIN_STATE_DEAD);
    }
}

void TObjEneMe1Canadin::run_hit_reaction() {
    if (mode != CANADIN_STATE_HURT) {
        transition_enemy_state(CANADIN_STATE_HURT);
    }
}

void TObjEneMe1Canadin::run_miss_reaction() {}

void TObjEneMe1Canadin::copy_pos() {
    body_center.x = (f32)position.x;
    body_center.y = (f32)hover_y;
    body_center.z = (f32)position.z;
    VecCopy(&center, &body_center);
}

void TObjEneMe1Canadin::update_body_colliders() {
    hover_offset = (f32)(hover_y - position.y);
    if (hover_offset < 30.0f) {
        set_colliders_contact_low();
    } else {
        set_colliders_contact_high();
    }
    bodies->offset.y = hover_offset;
}

void TObjEneMe1Canadin::apply_parameters() {
    if ((s32)floor_to_float(parameters[0]) == 0) {
        set_in_fighter();
        return;
    }
    set_out_fighter();
}

void TObjEneMe1Canadin::select_model() {
    model = bm_ene_me1_mb_resource->models[0].model;
    texlist = bm_ene_me1_mb_resource->models[1].texlist;
}

void TObjEneMe1Canadin::calc_move_vector(Vec *out) {
    s32 angle;
    f32 x;
    f32 dist;

    angle = TObjEneDD::get_random_scaled();
    f32 ratio = random_ratio();
    dist = __fmadds(30.0f, ratio, 10.0f);
    x = dist * sin_table_lookup(angle);
    out->x = x;
    out->y = 0.0f;
    out->z = (f32)(dist * cos_table_lookup(angle));
    vec3_add_to(out, &position);
}

CsnHit *TObjEneMe1Canadin::move_xz_on_ground(const Vec *arg) {
    CsnHit *result = TObjEneDD::move_xz_on_ground(arg);
    if (result == NULL) {
        status_flags &= ~0x1000000;
    } else {
        status_flags |= 0x01000000;
    }
    return result;
}

void TObjEneMe1Canadin::approach_hover_y(f32 height) {
    f32 delta;
    delta = height - hover_y;
    status_flags &= ~0x80000;
    if (delta >= 0.5f) {
        hover_y += 0.5f;
    } else if (delta <= -0.5f) {
        hover_y -= 0.5f;
    } else {
        hover_y = height;
        status_flags |= 0x80000;
    }
}

void TObjEneMe1Canadin::approach_upper_hover_height() {
    approach_hover_y(position.y + upper_hover_height);
}

void TObjEneMe1Canadin::hover_toward(f32 height) {
    Vec pos;
    approach_hover_y(height);
    VecCopy(&pos, &position);
    pos.y = hover_y;
    move_xz_on_ground(&pos);
}

void TObjEneMe1Canadin::update_hover_height() {
    hover_toward(hover_height + position.y);
}

void TObjEneMe1Canadin::update_upper_hover_height() {
    hover_toward(upper_hover_height + position.y);
}

void TObjEneMe1Canadin::update_angle() {
    rotation.y = approach_angle_limited(
        rotation.y, (s32)(RADIANS_TO_ANGLE * atan2_float(destination_direction.x, destination_direction.z)), 0x400);
    rotation.y = (s32)(s16)rotation.y;
}

void TObjEneMe1Canadin::update_move() {
    if (enemy_has_live_target() != 0) {
        enemy_copy_target_destination();
        update_velocity();
        update_angle();
    }
}

void TObjEneMe1Canadin::select_next_attack_state() {
    if (status_flags & 0x100) {
        transition_enemy_state(CANADIN_STATE_MELEE_ATTACK);
        return;
    }
    if (kind == 0) {
        if (attack_pattern < 2) {
            transition_enemy_state(CANADIN_STATE_RANGED_ATTACK);
            attack_pattern += 1;
            return;
        }
        transition_enemy_state(CANADIN_STATE_MELEE_ATTACK);
        attack_pattern = 0;
        return;
    }
    transition_enemy_state(CANADIN_STATE_RANGED_ATTACK);
}

void TObjEneMe1Canadin::check_collisions() {
    TObjEneDD::check_collisions();
}

void TObjEneMe1Canadin::set_melee_body_flags() {
    bodies->flags |= COLLISION_BODY_IGNORE_PLAYER | COLLISION_BODY_IGNORE_ENEMY;
}

void TObjEneMe1Canadin::clear_melee_body_flags() {
    bodies->flags &= ~(COLLISION_BODY_IGNORE_PLAYER | COLLISION_BODY_IGNORE_ENEMY);
}

s32 TObjEneMe1Canadin::find_attack_target(f32 *out, f32 squared_range) {
    TargetCandidate list[5];
    s32 found;
    s32 count;
    TObjChara *player;
    s32 i;
    found = 0;
    *out = -1.0f;
    count = collect_enemy_target_candidates(list, squared_range);
    for (i = 0; i < count; i++) {
        player = get_player_by_client_id(list[i].id);
        if (player != current_target) {
            leader = (TObjEneMe1Canadin *)find_entity_by_id(leader_id);
            if (leader->can_member_attack_target(player)) {
                *out = newton_sqrtf(list[i].dist);
                found = 1;
                set_target_player(player);
                break;
            }
        }
    }
    return found;
}

s32 TObjEneMe1Canadin::check_target() {
    f32 dist;
    s32 in_range;

    in_range = 0;
    if (destination_distance < 70.0f) {
        in_range = 1;
        leader = (TObjEneMe1Canadin *)find_entity_by_id(leader_id);
        if (!leader->can_member_attack_target(current_target) && (find_attack_target(&dist, 22500.0f) != 0) &&
            (dist > 70.0f)) {
            in_range = 0;
        }
    }
    return in_range;
}

void TObjEneMe1Canadin::advance_state_4_to_5() {
    if (move_action == 4) {
        requested_action = 2;
        move_action = 5;
    }
}

void TObjEneMe1Canadin::advance_state_5_to_4() {
    if (this->move_action == 5) {
        this->requested_action = 3;
        this->move_action = 4;
    }
}

s32 TObjEneMe1Canadin::is_hover_low() {
    return hover_offset < 20.0f;
}

void TObjEneMe1Canadin::spawn_members() {}

s32 TObjEneMe1Canadin::check_retreat_trigger() {
    if (status_flags & 0x20) {
        status_flags &= 0xFFFFFFDF;
        transition_enemy_state(CANADIN_STATE_SELF_DESTRUCT);
        pad_40c = 0;
        return 1;
    }
    if (status_flags & 0x40) {
        status_flags &= 0xFFFFFFBF;
        transition_enemy_state(CANADIN_STATE_VANISH);
        return 1;
    }
    return 0;
}

s32 TObjEneMe1Canadin::try_trigger_action() {
    if (current_target == NULL) {
        transition_enemy_state(CANADIN_STATE_RETURN_HOME);
        return 1;
    }
    return 0;
}

void TObjEneMe1Canadin::noop() {}

s32 TObjEneMe1Canadin::acquire_target(f32 range) {
    return select_and_apply_target(range);
}

void TObjEneMe1Canadin::update_fade_sequence() {
    switch (this->fade_mode) {
    case CANADIN_FADE_NONE:
        break;
    case CANADIN_FADE_OUT:
        if (this->core_color.a > 0.0f) {
            this->core_color.a = this->core_color.a - 0.06f;
        } else {
            this->core_color.a = 0.0f;
            this->fade_mode = CANADIN_FADE_NONE;
        }
        this->pack_color_rgba();
        break;
    case CANADIN_FADE_IN:
        if (this->core_color.a < 1.0f) {
            this->core_color.a += 0.06f;
        } else {
            this->core_color.a = 1.0f;
            this->fade_mode = CANADIN_FADE_NONE;
        }
        this->pack_color_rgba();
        break;
    case CANADIN_FADE_SEQUENCE:
        this->fade_step_timer++;
        if ((f32)this->fade_step_timer >= 2.0f) {
            this->fade_step_timer = 0;
            switch (((s8 **)canadin_leader_fade_sequence_table)[this->fade_sequence][this->fade_cursor++]) {
            case 'b':
                this->core_color.a = 0.0f;
                break;
            case 'c':
                this->fade_mode = CANADIN_FADE_NONE;
                copy_argb(&this->core_color, (NJS_ARGB *)&canadin_formation_reset_vec4);
                break;
            case 'a':
                this->core_color.a = 1.0f;
                break;
            }
            this->pack_color_rgba();
        }
        break;
    }
}

void TObjEneMe1Canadin::start_fade_sequence(s32 sequence) {
    set_core_color(&canadin_formation_fade_start_color);
    fade_mode = CANADIN_FADE_SEQUENCE;
    fade_sequence = sequence;
    fade_step_timer = 2;
    fade_cursor = 0;
}

void TObjEneMe1Canadin::set_core_color(const NJS_ARGB *color) {
    copy_argb(&core_color, (NJS_ARGB *)color);
    pack_color_rgba();
}

void TObjEneMe1Canadin::pack_color_rgba() {
    core_color_packed = ((u8)(u32)(255.0f * core_color.g) << 24) | ((u8)(u32)(255.0f * core_color.b) << 16) |
                        ((u8)(u32)(0.8f * (255.0f * core_color.a)) << 8) | (u8)(u32)(255.0f * core_color.r);
}

void TObjEneMe1Canadin::apply_model_color() {
    *canadin_node3_diffuse = core_color_packed;
    *canadin_node2_diffuse = core_color_packed;
}

int TObjEneMe1Canadin::has_no_members() {
    return 1;
}

void TObjEneMe1Canadin::wake_leader() {
    if (mode == CANADIN_STATE_HOVER) {
        leader = (TObjEneMe1Canadin *)find_entity_by_id(leader_id);
        leader->order_activation_now();
    }
}

int TObjEneMe1Canadin::is_activated() {
    return (status_flags >> 15) & 0x1;
}

void TObjEneMe1Canadin::set_in_fighter() {
    status_flags |= 0x100;
    status_flags &= ~0x200;
}

void TObjEneMe1Canadin::set_out_fighter() {
    status_flags |= 0x200;
    status_flags &= ~0x100;
}

s32 TObjEneMe1Canadin::has_status_flag(s32 mask) {
    return (status_flags & mask) != 0;
}

TObjChara *TObjEneMe1Canadin::get_attacking_target() {
    if (status_flags & 0x40000) {
        return current_target;
    }
    return NULL;
}

void TObjEneMe1Canadin::remove_member(TObjEneMe1Canadin *) {}

int TObjEneMe1Canadin::can_member_attack_target(TObjChara *) {
    return 1;
}

void TObjEneMe1Canadin::order_activation_now() {
    attack_delay = 0;
    status_flags |= 1;
}

void TObjEneMe1Canadin::order_activation(TObjChara *target, s32 delay) {
    set_target_player(target);
    attack_delay = delay;
    status_flags |= 1;
}

void TObjEneMe1Canadin::start_formation() {
    status_flags |= 0x2;
}

void TObjEneMe1Canadin::order_attack() {
    status_flags |= 0x4;
}

void TObjEneMe1Canadin::set_flag3c8_bit8() {
    status_flags |= 0x8;
}

void TObjEneMe1Canadin::release_from_formation() {
    status_flags |= 0x100000 | 4;
}

void TObjEneMe1Canadin::set_flag3c8_bit20() {
    status_flags |= 0x20;
}

void TObjEneMe1Canadin::set_flag3c8_bit40() {
    status_flags |= 0x40;
}

void TObjEneMe1Canadin::deliver_discharge_attack(Vec *pos) {
    DragonAttackParams params = canadin_discharge_attack_params;
    params.attack.power = kind_params->ranged_power;
    TObjEneDD::setup(this, pos, &params);
}

// The state names are read from the bodies and shared with the Gee's twin states (Gee state n + 1
// from state 2 on; the Gee has a second appear state at 2, the Canadin a self-destruct at 10):
// spawn (spawns the members), appear (fade-in), hover (until the leader orders the activation, status 1),
// activate (after attack_delay the core lights up, status 0x8000), rise (to upper_hover_height),
// formation (waits for the leader's attack order, status 4), ranged/melee attack, orbit (circles the
// target, orbit_angle_step), regroup (back to home_position, tells the leader, status 8), self-destruct
// (spins 150 frames, hp = 0), vanish, return home, motion test (steps through every action), move forward.
void TObjEneMe1Canadin::dispatch_action(u32 which, s32 arg) {
    switch (which) {
    case CANADIN_STATE_SPAWN:
        state_spawn(arg);
        break;
    case CANADIN_STATE_APPEAR:
        state_appear(arg);
        break;
    case CANADIN_STATE_HOVER:
        state_hover(arg);
        break;
    case CANADIN_STATE_ACTIVATE:
        state_activate(arg);
        break;
    case CANADIN_STATE_RISE:
        state_rise(arg);
        break;
    case CANADIN_STATE_FORMATION:
        state_formation(arg);
        break;
    case CANADIN_STATE_RANGED_ATTACK:
        state_ranged_attack(arg);
        break;
    case CANADIN_STATE_MELEE_ATTACK:
        state_melee_attack(arg);
        break;
    case CANADIN_STATE_ORBIT:
        state_orbit(arg);
        break;
    case CANADIN_STATE_REGROUP:
        state_regroup(arg);
        break;
    case CANADIN_STATE_SELF_DESTRUCT:
        state_self_destruct(arg);
        break;
    case CANADIN_STATE_VANISH:
        state_vanish(arg);
        break;
    case CANADIN_STATE_HURT:
        hurt_state(arg);
        break;
    case CANADIN_STATE_DEAD:
        state_dead(arg);
        break;
    case CANADIN_STATE_RETURN_HOME:
        state_return_home(arg);
        break;
    case CANADIN_STATE_MOTION_TEST:
        state_motion_test(arg);
        break;
    case CANADIN_STATE_MOVE_FORWARD:
        state_move_forward(arg);
        break;
    }
}

void TObjEneMe1Canadin::state_spawn(s32 msg) {
    switch (msg) {
    case ENEMY_STATE_ENTER:
        requested_action = 0;
        set_next_mode(CANADIN_STATE_HOVER);
        this->set_intangible();
        status_flags |= 0x400000;
        move_action = 4;
        fade_mode = CANADIN_FADE_OUT;
        stage = 0;
        return;
    case ENEMY_STATE_DECIDE:
        if (stage >= 4) {
            if (kind == 0) {
                status_flags |= 0x100000;
            }
            transition_enemy_state(CANADIN_STATE_APPEAR);
        }
    case ENEMY_STATE_LEAVE:
        return;
    case ENEMY_STATE_UPDATE:
        stage += 1;
        if (stage == 2) {
            this->spawn_members();
        }
        status_flags &= ~0x1000000;
        break;
    }
}

void TObjEneMe1Canadin::state_appear(s32 msg) {
    switch (msg) {
    case ENEMY_STATE_ENTER:
        this->requested_action = 0;
        this->set_next_mode(CANADIN_STATE_HOVER);
        this->status_flags &= ~0x400000;
        this->set_intangible();
        this->actorFlags |= 0x01000000;
        this->move_action = 4;
        this->fade_mode = CANADIN_FADE_OUT;
        this->fade.start_fade_in();
        play_appear_effects(&this->position);
        return;
    case ENEMY_STATE_DECIDE:
        if (this->fade.advance_toward_max() != 0) {
            this->transition_enemy_state(CANADIN_STATE_HOVER);
        }
    case ENEMY_STATE_LEAVE:
        return;
    case ENEMY_STATE_UPDATE:
        this->advance_animation();
        if (this->kind == 2) {
            this->hover_toward(25.0f + this->position.y);
        } else {
            this->update_hover_height();
        }
        this->update_body_colliders();
        break;
    }
}

void TObjEneMe1Canadin::state_hover(s32 msg) {
    switch (msg) {
    case ENEMY_STATE_ENTER:
        requested_action = 0;
        set_next_mode(CANADIN_STATE_HOVER);
        status_flags &= ~0x400000;
        this->set_intangible();
        actorFlags &= ~0x1000000;
        move_action = 4;
        fade_mode = CANADIN_FADE_OUT;
        break;
    case ENEMY_STATE_DECIDE:
        if (this->check_retreat_trigger() == 0) {
            if (status_flags & 1) {
                status_flags &= 0xFFFFFFFE;
                transition_enemy_state(CANADIN_STATE_ACTIVATE);
            } else if (enemy_has_live_target() != 0) {
                transition_enemy_state(CANADIN_STATE_ACTIVATE);
            }
        }
        break;
    case ENEMY_STATE_UPDATE:
        advance_animation();
        if (kind != 1) {
            update_linked_position(200.0f);
        }
        if (kind == 2) {
            hover_toward(25.0f + position.y);
        } else {
            update_hover_height();
        }
        this->check_collisions();
        break;
    case ENEMY_STATE_LEAVE:
    case 1:
        break;
    }
}

void TObjEneMe1Canadin::state_activate(s32 msg) {
    switch (msg) {
    case ENEMY_STATE_ENTER:
        advance_state_5_to_4();
        set_next_mode(CANADIN_STATE_ACTIVATE);
        status_flags &= ~0x400000;
        this->clear_intangible();
        actorFlags &= ~0x1000000;
        {
            const f32 *p = (const f32 *)&canadin_formation_reset_vec4;
            core_color.r = p[1];
            core_color.g = p[2];
            core_color.b = p[3];
            pack_color_rgba();
        }
        stage = CANADIN_ACTIVATE_STAGE_DELAY;
        return;
    case ENEMY_STATE_DECIDE:
        if (this->check_retreat_trigger() == 0) {
            if (status_flags & 2) {
                status_flags &= ~2;
                if (kind == 1) {
                    transition_enemy_state(CANADIN_STATE_FORMATION);
                } else {
                    transition_enemy_state(CANADIN_STATE_RISE);
                }
            }
        }
    case 1:
        return;
    case ENEMY_STATE_UPDATE:
        advance_animation();
        update_linked_position(200.0f);
        switch (stage) {
        case CANADIN_ACTIVATE_STAGE_UNUSED:
            break;
        case CANADIN_ACTIVATE_STAGE_DELAY:
            attack_delay -= 1;
            if (attack_delay <= 0) {
                fade_mode = CANADIN_FADE_IN;
                stage = CANADIN_ACTIVATE_STAGE_FADE_IN;
                play_sound_effect(0x4003B21A, &body_center, 0, 0);
            }
            break;
        case CANADIN_ACTIVATE_STAGE_FADE_IN:
            if (fade_mode == CANADIN_FADE_NONE) {
                status_flags |= 0x8000;
                switch (kind) {
                case 0:
                    this->start_formation();
                case 1:
                    stage = CANADIN_ACTIVATE_STAGE_DONE;
                    break;
                }
            }
            update_move();
            break;
        case CANADIN_ACTIVATE_STAGE_DONE:
            update_move();
            break;
        }
        update_hover_height();
        this->check_collisions();
        return;
    case ENEMY_STATE_LEAVE:
        this->clear_invulnerable();
        break;
    }
}

void TObjEneMe1Canadin::state_rise(s32 msg) {
    switch (msg) {
    case ENEMY_STATE_ENTER:
        advance_state_5_to_4();
        set_next_mode(CANADIN_STATE_RISE);
        status_flags &= ~0x400000;
        this->clear_intangible();
        actorFlags |= 0x01000000;
        return;
    case ENEMY_STATE_DECIDE:
        if (status_flags & 0x80000) {
            attack_count = 0;
            this->select_next_attack_state();
        }
        return;
    case ENEMY_STATE_LEAVE:
        break;
    case ENEMY_STATE_UPDATE:
        advance_animation();
        update_linked_position(200.0f);
        update_move();
        this->update_upper_hover_height();
        this->check_collisions();
        noop();
        break;
    }
}

void TObjEneMe1Canadin::state_formation(s32 msg) {
    switch (msg) {
    case ENEMY_STATE_ENTER:
        advance_state_5_to_4();
        set_next_mode(CANADIN_STATE_FORMATION);
        status_flags &= ~0x400000;
        this->clear_intangible();
        actorFlags |= 0x01000000;
        stage = CANADIN_FORMATION_STAGE_WAIT;
        return;
    case ENEMY_STATE_DECIDE:
        if ((this->check_retreat_trigger() == 0) && (stage == CANADIN_FORMATION_STAGE_DONE)) {
            attack_count = 0;
            this->select_next_attack_state();
        }
    case ENEMY_STATE_LEAVE:
    case 1:
        return;
    case ENEMY_STATE_UPDATE:
        advance_animation();
        update_linked_position(200.0f);
        switch (stage) {
        case CANADIN_FORMATION_STAGE_WAIT:
            if (status_flags & 4) {
                status_flags &= 0xFFFFFFFB;
                if (has_status_flag(0x200)) {
                    stage = CANADIN_FORMATION_STAGE_FADE;
                    start_fade_sequence(1);
                } else {
                    stage = CANADIN_FORMATION_STAGE_HOVER;
                    advance_state_4_to_5();
                    start_fade_sequence(3);
                }
            }
            update_move();
            update_upper_hover_height();
            break;
        case CANADIN_FORMATION_STAGE_FADE:
            if (fade_mode == CANADIN_FADE_NONE) {
                stage = CANADIN_FORMATION_STAGE_DONE;
            }
            update_move();
            update_upper_hover_height();
            break;
        case CANADIN_FORMATION_STAGE_HOVER:
            update_move();
            if (fade_mode != CANADIN_FADE_NONE) {
                update_upper_hover_height();
            } else {
                hover_toward(position.y + random_hover_height);
                if (status_flags & 0x80000) {
                    stage = CANADIN_FORMATION_STAGE_DONE;
                }
            }
            break;
        }
        this->check_collisions();
        noop();
        break;
    }
}

void TObjEneMe1Canadin::state_ranged_attack(s32 msg) {
    Vec *pos;
    pos = &this->work_point;
    switch (msg) {
    case ENEMY_STATE_ENTER:
        this->set_next_mode(CANADIN_STATE_RANGED_ATTACK);
        this->status_flags |= 0x10000;
        this->status_flags &= ~0x400000;
        this->clear_intangible();
        this->actorFlags |= 0x01000000;
        this->set_core_color(&canadin_formation_reset_vec4);
        this->stage = CANADIN_RANGED_ATTACK_STAGE_APPROACH;
        this->stage_timer = 0;
        this->eff_line = 0;
        this->particle_emitter = 0;
        break;
    case ENEMY_STATE_DECIDE:
        if (this->check_retreat_trigger() == 0 && this->try_trigger_action() == 0 &&
            this->stage == CANADIN_RANGED_ATTACK_STAGE_DONE) {
            if (this->status_flags & 0x100000) {
                this->transition_enemy_state(CANADIN_STATE_ORBIT);
            } else {
                this->transition_enemy_state(CANADIN_STATE_REGROUP);
            }
        }
        break;
    case ENEMY_STATE_UPDATE:
        this->advance_animation();
        if (this->stage == CANADIN_RANGED_ATTACK_STAGE_APPROACH) {
            if (this->update_linked_position(200.0f) == 0) {
                break;
            }
        } else if (validate_target() == 0) {
            break;
        }
        this->enemy_copy_target_destination();
        switch (this->stage) {
        case CANADIN_RANGED_ATTACK_STAGE_APPROACH:
            this->update_velocity();
            if (this->check_target() != 0) {
                this->stage = CANADIN_RANGED_ATTACK_STAGE_START_AIM;
                this->status_flags |= 0x40000;
                this->advance_state_4_to_5();
            } else {
                this->advance_state_5_to_4();
            }
            enemy_turn_and_move_xz_slide(512, 0.5f);
            break;
        case CANADIN_RANGED_ATTACK_STAGE_START_AIM:
            this->update_velocity();
            this->update_angle();
            if (this->requested_action == 1) {
                this->stage = CANADIN_RANGED_ATTACK_STAGE_AIM;
                this->set_core_color(&me1_canadin_map_core_default_vec4);
                VecCopy(pos, &this->destination);
                this->eff_line = new TObjEneMe1Canadin_EffLine(this, this->node_points, pos);
                play_sound_effect(0x4002B71B, &this->body_center, 0, 0);
                play_sound_effect(0x4002B51E, &this->body_center, 0, 0);
            }
            break;
        case CANADIN_RANGED_ATTACK_STAGE_AIM: {
            Vec v;
            this->update_velocity();
            this->update_angle();
            VecCopy(&v, &this->destination);
            subtract_vector(&v, pos);
            if (normalize_vector_xz(&v) < 0.6f) {
                VecCopy(pos, &this->destination);
            } else {
                pos->x = __fmadds(0.6f, v.x, pos->x);
                pos->y = __fmadds(0.6f, v.y, pos->y);
                pos->z = __fmadds(0.6f, v.z, pos->z);
            }
            if (this->particle_emitter == 0) {
                this->particle_emitter = create_particle_emitter(this->node_points, 247);
                if (this->particle_emitter != 0) {
                    this->particle_emitter->enable();
                }
            } else {
                this->particle_emitter->set_position(this->node_points);
            }
            this->stage_timer++;
            if (this->stage_timer > this->kind_params->aim_time) {
                this->stage = CANADIN_RANGED_ATTACK_STAGE_SHOOT;
                this->stage_timer = 0;
                this->eff_line->queue_destruction();
                this->eff_line = 0;
                if (this->particle_emitter != 0) {
                    this->particle_emitter->queue_destruction();
                    this->particle_emitter = 0;
                }
            }
            break;
        }
        case CANADIN_RANGED_ATTACK_STAGE_SHOOT:
            this->stage_timer++;
            if (this->stage_timer >= this->kind_params->fire_delay) {
                this->stage = CANADIN_RANGED_ATTACK_STAGE_WAIT;
                this->stage_timer = 0;
                this->status_flags &= ~0x40000;
                this->set_core_color(&canadin_formation_reset_vec4);
                this->attack_count++;
                new TObjEneMe1Canadin_EffDischarge(this, this->node_points, pos);
                play_sound_effect(0x4002A408, &this->body_center, 0, 0);
            }
            break;
        case CANADIN_RANGED_ATTACK_STAGE_WAIT:
            this->stage_timer++;
            if (this->stage_timer > this->kind_params->shot_interval) {
                this->stage_timer = 0;
                if (this->attack_count >= this->kind_params->shots_per_attack) {
                    this->stage = CANADIN_RANGED_ATTACK_STAGE_DONE;
                } else {
                    this->stage = CANADIN_RANGED_ATTACK_STAGE_APPROACH;
                }
            }
            break;
        }
        this->approach_upper_hover_height();
        this->check_collisions();
        this->noop();
        break;
    case ENEMY_STATE_LEAVE:
        this->status_flags &= ~0x40000;
        this->set_core_color(&canadin_formation_reset_vec4);
        if (this->eff_line != 0) {
            this->eff_line->queue_destruction();
            this->eff_line = 0;
        }
        if (this->particle_emitter != 0) {
            this->particle_emitter->queue_destruction();
            this->particle_emitter = 0;
        }
        break;
    }
}

#pragma push
#pragma optimization_level 3
#pragma fp_contract on

void TObjEneMe1Canadin::state_melee_attack(s32 msg) {
    switch (msg) {
    case ENEMY_STATE_ENTER:
        this->advance_state_4_to_5();
        this->set_next_mode(CANADIN_STATE_MELEE_ATTACK);
        this->status_flags &= ~0x400000;
        this->clear_intangible();
        this->actorFlags &= ~0x1000000;
        this->status_flags &= ~0x80000;
        this->stage = CANADIN_MELEE_ATTACK_STAGE_WAIT;
        this->stage_timer = 40;
        this->stage_counter = 0;
        this->work_speed = 0.0f;
        this->orbit_radius = 0.0f;
        break;
    case ENEMY_STATE_DECIDE:
        if (this->check_retreat_trigger() == 0 && this->try_trigger_action() == 0 &&
            this->stage == CANADIN_MELEE_ATTACK_STAGE_DONE) {
            this->transition_enemy_state(CANADIN_STATE_ORBIT);
        }
        break;
    case ENEMY_STATE_UPDATE:
        this->advance_animation();
        if (this->stage == CANADIN_MELEE_ATTACK_STAGE_WAIT) {
            if (this->update_linked_position(200.0f) == 0) {
                break;
            }
        } else if (validate_target() == 0) {
            break;
        }
        switch (this->stage) {
        case CANADIN_MELEE_ATTACK_STAGE_DONE:
            break;
        case CANADIN_MELEE_ATTACK_STAGE_WAIT: {
            f32 d;
            this->enemy_copy_target_destination();
            this->update_velocity();
            this->update_angle();
            this->stage_timer++;
            if (this->stage_timer > 40) {
                this->stage_timer = 0;
                this->stage = CANADIN_MELEE_ATTACK_STAGE_DASH;
                if (this->status_flags & 0x40000) {
                    if (this->destination_distance < 40.0f) {
                        this->stage = CANADIN_MELEE_ATTACK_STAGE_APPROACH;
                        this->set_core_color(&me1_canadin_map_core_default_vec4);
                    }
                } else if (this->destination_distance < 100.0f) {
                    this->leader = (TObjEneMe1Canadin *)find_entity_by_id(this->leader_id);
                    if (this->leader->can_member_attack_target(this->current_target)) {
                        this->status_flags |= 0x40000;
                    } else if (this->find_attack_target(&d, 10000.0f) != 0) {
                        if (d < 100.0f) {
                            this->status_flags |= 0x40000;
                        }
                    } else {
                        this->stage = CANADIN_MELEE_ATTACK_STAGE_DONE;
                    }
                }
            }
            this->hover_toward(this->position.y + this->hover_offset);
            break;
        }
        case CANADIN_MELEE_ATTACK_STAGE_DASH:
            if (this->stage_timer == 0) {
                f32 s, c, inv, len;
                this->enemy_copy_target_destination();
                this->update_velocity();
                len = 1800.0f;
                inv = 1.0f / newton_sqrtf(len);
                c = 30.0f * inv;
                s = 30.0f * inv;
                len *= inv;
                if (this->stage_counter == 1) {
                    this->stage_counter = 0;
                    s *= -1.0f;
                } else {
                    this->stage_counter = 1;
                }
                {
                    f32 nx, nz;
                    nx = FUSED_MUL_ADD(this->destination_direction.x, c, this->destination_direction.z * s);
                    nz = FUSED_MUL_SUB(this->destination_direction.z, c, this->destination_direction.x * s);
                    this->destination_direction.x = nx;
                    this->destination_direction.z = nz;
                }
                this->work_speed = 0.25f * len;
                this->orbit_radius = 0.25f * (this->hover_height - this->hover_offset);
                play_sound_effect(0x4003AD18, &this->body_center, 0, 0);
            }
            this->set_melee_body_flags();
            this->stage_timer++;
            if (this->stage_timer >= 4) {
                this->stage_timer = 0;
                this->stage = CANADIN_MELEE_ATTACK_STAGE_WAIT;
                this->clear_melee_body_flags();
            }
            this->hover_y += this->orbit_radius;
            this->move_to_wall_clamped_destination(this->destination_direction.x, this->destination_direction.z,
                                                   this->work_speed);
            this->eff_light->push_history_entry(1.2f, this->node_points, this->core_color_packed);
            break;
        case CANADIN_MELEE_ATTACK_STAGE_APPROACH:
            this->enemy_copy_target_destination();
            this->update_velocity();
            this->update_angle();
            this->approach_hover_y(this->position.y + this->hover_height);
            if (this->destination_distance < 18.0f) {
                if (this->is_hover_low()) {
                    this->stage_timer = 0;
                    this->stage = CANADIN_MELEE_ATTACK_STAGE_STRIKE;
                }
            } else {
                if (this->destination_distance > 40.0f) {
                    this->stage = CANADIN_MELEE_ATTACK_STAGE_DASH;
                }
                enemy_turn_and_move_xz_clamped(512, this->kind_params->melee_speed);
            }
            this->noop();
            break;
        case CANADIN_MELEE_ATTACK_STAGE_STRIKE:
            this->enemy_copy_target_destination();
            this->update_velocity();
            this->update_angle();
            this->stage_timer++;
            if (this->stage_timer == 20) {
                Vec v;
                VecCopy(&v, &this->node_points[5]);
                vec3_add_to(&v, &this->node_points[6]);
                v.x *= 0.5f;
                v.y *= 0.5f;
                v.z *= 0.5f;
                create_timed_particle_emitter(&v, 275, 0, 20);
            } else if (this->stage_timer == 25) {
                this->attack_count++;
                if (this->is_hover_low() && this->current_target->select_melee_contact_body(this, 1.0f) != 0) {
                    this->current_target->receive_physical_attack(this, 1.0f);
                    this->current_target->apply_knockback_from_attacker(this, 3.0f);
                    if ((s32)is_player_entity_id(this->current_target->get_entity_id()) != 0 &&
                        is_target_android(this->current_target) && this->random_ratio() < 0.05f) {
                        this->current_target->apply_shock_status();
                        this->current_target->sync_enemy_state(0);
                    }
                }
                play_sound_effect(0x4003B219, &this->body_center, 0, 0);
            } else if (this->stage_timer > 50) {
                if (this->attack_count >= 3) {
                    this->stage = CANADIN_MELEE_ATTACK_STAGE_DONE;
                } else {
                    this->stage_timer = 0;
                    if (this->destination_distance < 13.0f) {
                        this->stage = CANADIN_MELEE_ATTACK_STAGE_STRIKE;
                    } else if (this->destination_distance < 40.0f) {
                        this->stage = CANADIN_MELEE_ATTACK_STAGE_APPROACH;
                    } else {
                        this->stage = CANADIN_MELEE_ATTACK_STAGE_DASH;
                        this->set_core_color(&canadin_formation_reset_vec4);
                        if (this->destination_distance > 100.0f) {
                            this->status_flags &= ~0x40000;
                        }
                    }
                }
            }
            this->update_hover_height();
            break;
        }
        this->check_collisions();
        break;
    case ENEMY_STATE_LEAVE:
        this->status_flags &= ~0x40000;
        this->set_core_color(&canadin_formation_reset_vec4);
        this->clear_melee_body_flags();
        break;
    }
}

#pragma fp_contract reset
#pragma pop

void TObjEneMe1Canadin::state_orbit(s32 msg) {
    Vec *dir = &this->work_point;
    switch (msg) {
    case ENEMY_STATE_ENTER:
        this->advance_state_4_to_5();
        this->set_next_mode(CANADIN_STATE_ORBIT);
        this->status_flags &= ~0x400000;
        this->clear_intangible();
        this->attack_count = 0;
        this->stage = CANADIN_ORBIT_STAGE_CIRCLE;
        this->set_melee_body_flags();
        this->stage_timer = 0;
        this->stage_counter = 0;
        this->orbit_angle_step = 0;
        this->work_speed = 0.0f;
        this->orbit_radius = 0.0f;
        this->orbit_radius_step = 0.0f;
        dir->x = 0.0f;
        dir->y = 0.0f;
        dir->z = 0.0f;
        break;
    case ENEMY_STATE_DECIDE:
        if (this->check_retreat_trigger() == 0 && this->try_trigger_action() == 0 && this->stage_counter >= 4) {
            this->select_next_attack_state();
        }
        break;
    case ENEMY_STATE_UPDATE:
        this->advance_animation();
        if (this->update_linked_position(200.0f) != 0) {
            switch (this->stage) {
            case CANADIN_ORBIT_STAGE_CIRCLE: {
                if (this->stage_timer == 0) {
                    f32 t;
                    this->enemy_copy_target_destination();
                    this->update_velocity();
                    t = 8192.0f * calc_elapsed_scaled();
                    if (t >= 0.0f) {
                        t += 12288.0f;
                    } else {
                        t -= 12288.0f;
                    }
                    t *= 0.125f;
                    this->orbit_angle_step = t;
                    dir->x = -this->destination_direction.x;
                    dir->z = -this->destination_direction.z;
                    this->work_speed = 0.125f * (this->upper_hover_height - this->hover_offset);
                    this->orbit_radius_step = 0.125f * (70.0f - this->destination_distance);
                    this->orbit_radius = this->destination_distance;
                }
                this->stage_timer++;
                if (this->stage_timer >= 8) {
                    this->stage_counter++;
                    this->stage = CANADIN_ORBIT_STAGE_WAIT;
                    this->clear_melee_body_flags();
                }
                this->hover_y += this->work_speed;
                rotate_xz_pair_by_angle(&dir->x, &dir->z, this->orbit_angle_step);
                {
                    Vec v;
                    f32 c;
                    this->orbit_radius += this->orbit_radius_step;
                    v.x = __fmadds(dir->x, this->orbit_radius, this->destination.x);
                    v.z = __fmadds(dir->z, this->orbit_radius, this->destination.z);
                    subtract_vector(&v, &this->position);
                    c = normalize_vector_xz(&v);
                    this->move_to_wall_clamped_destination(v.x, v.z, c);
                }
                this->rotation.y = (s32)(RADIANS_TO_ANGLE * atan2_float(dir->x, dir->z)) + ANGLE_DEGREES(180);
                this->eff_light->push_history_entry(0.8f, this->node_points, this->core_color_packed);
                break;
            }
            case CANADIN_ORBIT_STAGE_WAIT:
                this->enemy_copy_target_destination();
                this->update_velocity();
                this->update_angle();
                this->update_upper_hover_height();
                this->stage_timer++;
                if (this->stage_timer > 30) {
                    this->stage_timer = 0;
                    this->stage = CANADIN_ORBIT_STAGE_CIRCLE;
                }
                break;
            }
            this->check_collisions();
        }
        break;
    case ENEMY_STATE_LEAVE:
        this->clear_melee_body_flags();
        break;
    }
}

void TObjEneMe1Canadin::state_regroup(s32 msg) {
    switch (msg) {
    case ENEMY_STATE_ENTER:
        advance_state_5_to_4();
        set_next_mode(CANADIN_STATE_REGROUP);
        status_flags &= ~0x400000;
        set_intangible();
        actorFlags |= 0x01000000;
        if (kind == 1) {
            leader = (TObjEneMe1Canadin *)find_entity_by_id(leader_id);
            leader->set_flag3c8_bit8();
        }
        attack_count = 0;
        return;
    case ENEMY_STATE_DECIDE:
        if ((check_retreat_trigger() == 0) && (destination_distance < 1.0f)) {
            transition_enemy_state(CANADIN_STATE_FORMATION);
        }
    case ENEMY_STATE_LEAVE:
        return;
    case ENEMY_STATE_UPDATE:
        advance_animation();
        set_target_destination(&home_position);
        update_velocity();
        update_angle();
        approach_upper_hover_height();
        move_with_wall_slide_commit(destination_direction.x, destination_direction.z, 0.8f);
        update_body_colliders();
        noop();
        break;
    }
}

void TObjEneMe1Canadin::hurt_state(s32 msg) {
    f32 t;
    Vec v;
    f32 f;
    switch (msg) {
    case ENEMY_STATE_ENTER:
        this->requested_action = this->move_action;
        this->advance_animation();
        this->wake_leader();
        this->status_flags &= ~0x400000;
        this->clear_intangible();
        this->actorFlags &= ~0x1000000;
        this->stage = 0;
        if (this->hover_y > 5.0f + (this->position.y + this->hover_height)) {
            this->stage_timer = CANADIN_HURT_STAGE_DROP;
        } else {
            this->stage_timer = CANADIN_HURT_STAGE_WAIT;
        }
        this->orbit_radius = this->work_speed = 0.0f;
        break;
    case ENEMY_STATE_DECIDE:
        if (this->stage_timer == CANADIN_HURT_STAGE_DONE) {
            this->transition_enemy_state(this->next_mode);
        }
        break;
    case ENEMY_STATE_UPDATE:
        this->advance_animation();
        VecCopy(&v, (const Vec *)&this->velocity.x);
        f = normalize_vector_xz(&v);
        this->move_with_wall_slide_on_ground(v.x, v.z, f);
        f *= 0.5f;
        this->velocity.x = v.x * f;
        this->velocity.z = v.z * f;
        switch (this->stage_timer) {
        case CANADIN_HURT_STAGE_DROP:
            this->work_speed -= 0.13f;
            if (this->work_speed < -4.0f) {
                this->work_speed = -4.0f;
            }
            this->hover_y += this->work_speed;
            if (this->hover_y < 12.0f + (this->position.y + this->hover_height)) {
                this->stage_timer = CANADIN_HURT_STAGE_BRAKE;
                if (this->work_speed > -2.0f) {
                    this->work_speed = -2.0f;
                }
                this->orbit_radius = this->work_speed * this->work_speed / 30.0f;
            }
            break;
        case CANADIN_HURT_STAGE_BRAKE:
            this->work_speed += this->orbit_radius;
            this->hover_y += this->work_speed;
            if (this->work_speed >= 0.0f) {
                if (this->hover_y > this->position.y + this->hover_height) {
                    this->hover_y = this->position.y + this->hover_height;
                    this->stage = 0;
                    this->stage_timer = CANADIN_HURT_STAGE_WAIT;
                }
            }
            break;
        case CANADIN_HURT_STAGE_WAIT:
            this->stage++;
            if (this->stage >= this->kind_params->hurt_wait_time) {
                this->stage_timer = CANADIN_HURT_STAGE_DONE;
            }
            break;
        }
        this->check_collisions();
        break;
    case ENEMY_STATE_LEAVE:
        clear_attack_receipts();
        if (this->move_action == 5) {
            this->requested_action = 1;
        } else {
            this->requested_action = 0;
        }
        break;
    }
}

void TObjEneMe1Canadin::state_self_destruct(s32 msg) {
    switch (msg) {
    case ENEMY_STATE_ENTER:
        this->advance_state_4_to_5();
        this->set_next_mode(CANADIN_STATE_SELF_DESTRUCT);
        this->clear_intangible();
        this->status_flags &= ~0x400000;
        this->status_flags |= 0x200000;
        this->actorFlags |= 0x01000000;
        this->alt_model_color = 0xFFFF8080;
        break;
    case ENEMY_STATE_DECIDE:
        if (this->stage >= 150) {
            this->transition_enemy_state(CANADIN_STATE_DEAD);
            this->hp = 0;
            this->actorFlags |= ACTOR_FLAG_DEAD;
            play_sound_effect(0x4003AD1F, &this->body_center, 0, 0);
        }
        break;
    case 1:
        break;
    case ENEMY_STATE_UPDATE: {
        this->advance_animation();
        if (this->update_linked_position(200.0f) != 0) {
            this->enemy_copy_target_destination();
        }
        this->update_velocity();
        this->approach_hover_y(this->position.y + this->hover_height);
        enemy_turn_and_move_xz_clamped(512, 0.68f);
        this->rotation.z += ANGLE_DEGREES(45);
        this->stage++;
        if (this->stage >= 150) {
            DragonAttackParams c = canadin_self_destruct_attack_params;
            TObjEneMe1CanadinParams *t = this->kind_params;
            c.attack.power = t->self_destruct_power;
            setup_attack_at_owner(this, &c);
            this->status_flags |= 0x800000;
        }
        if (this->stage % 10 < 5) {
            this->alt_model_color = 0xFFFF0000;
        } else {
            this->alt_model_color = 0xFF000000;
        }
        play_persistent_sound(0x4003B71D, this, &this->body_center, 0, 0);
        this->check_collisions();
        break;
    }
    case ENEMY_STATE_LEAVE:
        this->rotation.z = 0;
        break;
    }
}

void TObjEneMe1Canadin::state_vanish(s32 msg) {
    switch (msg) {
    case ENEMY_STATE_ENTER:
        this->requested_action = 0;
        this->set_next_mode(CANADIN_STATE_VANISH);
        this->set_intangible();
        this->status_flags &= ~0x400000;
        this->actorFlags |= ACTOR_FLAG_DEAD;
        if (this->kind == 1) {
            this->leader = (TObjEneMe1Canadin *)find_entity_by_id(this->leader_id);
            this->leader->remove_member(this);
        } else {
            this->send_entity_set_flags();
        }
        create_timed_particle_emitter(&this->body_center, 279, 0, 25);
        create_timed_particle_emitter(&this->body_center, 280, 25, 15);
        this->fade.set_rate_from_divisor(25);
        this->fade.reset_color();
        play_sound_effect(0x4003AD18, &this->body_center, 0, 0);
        return;
    case ENEMY_STATE_DECIDE:
        if ((this->fade.decay_value_toward_floor() != 0) && this->has_no_members()) {
            this->queue_destruction();
        }
    case ENEMY_STATE_LEAVE:
    case ENEMY_STATE_UPDATE:
        return;
    }
}

void TObjEneMe1Canadin::state_return_home(s32 msg) {
    switch (msg) {
    case ENEMY_STATE_ENTER:
        this->set_next_mode(CANADIN_STATE_RETURN_HOME);
        this->status_flags &= ~0x400000;
        this->clear_intangible();
        this->stage = CANADIN_RETURN_HOME_STAGE_WAIT;
        return;
    case ENEMY_STATE_DECIDE:
        if (this->stage == CANADIN_RETURN_HOME_STAGE_DONE) {
            this->select_next_attack_state();
        }
    case ENEMY_STATE_LEAVE:
        return;
    case ENEMY_STATE_UPDATE:
        this->advance_animation();
        if (this->update_linked_position(200.0f) != 0) {
            this->stage = CANADIN_RETURN_HOME_STAGE_DONE;
        }
        switch (this->stage) {
        case CANADIN_RETURN_HOME_STAGE_WAIT:
            this->stage_timer += 1;
            if (this->stage_timer >= 60) {
                this->stage = CANADIN_RETURN_HOME_STAGE_RETURN;
                this->advance_state_5_to_4();
            }
            this->hover_toward(this->position.y + this->hover_offset);
            break;
        case CANADIN_RETURN_HOME_STAGE_RETURN:
            this->set_target_destination(&this->home_position);
            this->update_velocity();
            this->update_angle();
            this->approach_upper_hover_height();
            if (this->destination_distance > 2.0f) {
                this->move_with_wall_slide_commit(this->destination_direction.x, this->destination_direction.z, 0.8f);
            }
            break;
        }
        this->check_collisions();
        this->noop();
        break;
    }
}

void TObjEneMe1Canadin::state_dead(s32 msg) {
    Vec pos;
    switch (msg) {
    case ENEMY_STATE_ENTER:
        if (kind == 1) {
            leader = (TObjEneMe1Canadin *)find_entity_by_id(leader_id);
            leader->remove_member(this);
        }
        create_breakup_mdl(canadin_breakup_model, NULL, texlist, &body_center, rotation.y);
        status_flags |= 0x400000;
        VecCopy(&pos, &body_center);
        pos.y -= 5.0f;
        trigger_dell_biter_events(&pos);
        refresh_and_send_entity_flags();
        play_sound_effect(0x4003AA1E, &body_center, 0, 0);
        return;
    case ENEMY_STATE_UPDATE:
        queue_destruction();
    case ENEMY_STATE_DECIDE:
    case ENEMY_STATE_LEAVE:
        return;
    }
}

void TObjEneMe1Canadin::state_motion_test(s32 msg) {
    switch (msg) {
    case ENEMY_STATE_ENTER:
        requested_action = 0;
        stage = 0;
        return;
    case ENEMY_STATE_UPDATE:
        advance_animation();
        stage += 1;
        if (stage > 90) {
            stage = 0;
            requested_action = (requested_action + 1);
            if ((s16)requested_action >= 7) {
                requested_action = 0;
            }
        }
    case ENEMY_STATE_DECIDE:
    case ENEMY_STATE_LEAVE:
    case 1:
        return;
    }
}

void TObjEneMe1Canadin::state_move_forward(s32 msg) {
    switch (msg) {
    case ENEMY_STATE_ENTER:
        requested_action = 0;
        hover_y = (f32)(position.y + hover_height);
        work_speed = sin_table_lookup(rotation.y);
        orbit_radius = cos_table_lookup(rotation.y);
        return;
    case ENEMY_STATE_UPDATE:
        advance_animation();
        hover_y = (f32)(position.y + hover_height);
        body_center.y = (f32)hover_y;
        move_with_wall_slide_commit(work_speed, orbit_radius, 0.2f);
    case ENEMY_STATE_DECIDE:
    case ENEMY_STATE_LEAVE:
    case 1:
        return;
    }
}

void canadin_capture_node_points(NJS_OBJECT *) {
    Vec *pos;
    switch (me1_canadin_render_node_index) {
    case 2:
    case 3:
        push_matrix();
        forward_split_screen_view_matrix();
        pos = me1_canadin_render_point_cursor;
        me1_canadin_render_point_cursor = pos + 1;
        matrix_mult_vec(0, &canadin_node_origin, pos);
        pos = me1_canadin_render_point_cursor;
        me1_canadin_render_point_cursor = pos + 1;
        rotate_vector_by_matrix(0, pos, pos);
        pop_matrix();
        break;
    case 6:
    case 11:
    case 14:
        pos = me1_canadin_render_point_cursor;
        me1_canadin_render_point_cursor = pos + 1;
        forward_transform_to_view(&canadin_node_origin, pos);
        break;
    }
    me1_canadin_render_node_index += 1;
}

void TObjEneMe1Canadin::render() {
    s32 detail;
    s32 draw_now;
    if (check_demo_mode()) {
        render_demo();
        return;
    }
    if (status_flags & 0x400000) {
        detail = 0;
    } else if (is_online()) {
        detail = classify_actor_view_detail(view_detail_near_depth, view_detail_far_depth, 15.0f);
    } else if (update_object_view_visibility(400.0f, 15.0f) != 0) {
        detail = 1;
    } else {
        detail = 0;
    }
    if (detail != 0) {
        if (status_flags & 0x01000000) {
            draw_ground_shadow(0, 0);
        }
        update_secondary_light();
        set_texture_list(texlist);
        saved_model_render_flags = model_render_flags;
        TObjEneDD::enable_model_depth_write();
        toggle_particle_effect();
        apply_model_color();
        push_matrix();
        post_translate_matrix(&position.x);
        translate_matrix(0, 0.0f, hover_offset, 0.0f);
        rotate_matrix_y(0, rotation.y);
        draw_now = 1;
        if ((mode == CANADIN_STATE_APPEAR) || (mode == CANADIN_STATE_VANISH)) {
            fade.set_flags_and_apply_damage_color();
            if (defer_render() != 0) {
                draw_now = 0;
            }
        }
        if (draw_now != 0) {
            if ((s16)mode != CANADIN_STATE_SELF_DESTRUCT) {
                me1_canadin_render_node_index = 0;
                me1_canadin_render_point_cursor = node_points;
                VecCopy(&node_points[3], &canadin_node3_axis);
                VecCopy(&node_points[1], &canadin_node2_axis);
                set_chunk_model_node_callback(canadin_capture_node_points);
                if (detail == 1) {
                    draw();
                } else {
                    draw_motion_model();
                }
                set_chunk_model_node_callback(NULL);
            } else {
                rotate_matrix_z(NULL, rotation.z);
                me1_canadin_render_node_index = -1;
                me1_canadin_render_point_cursor = node_points;
                VecCopy(&node_points[3], &canadin_node3_axis);
                VecCopy(&node_points[1], &canadin_node2_axis);
                set_chunk_model_node_callback(canadin_capture_node_points);
                this->draw_with_alt_model(alt_model_color);
                set_chunk_model_node_callback(NULL);
            }
        }
        if ((mode == CANADIN_STATE_APPEAR) || (mode == CANADIN_STATE_VANISH)) {
            fade.clear_flag_and_notify();
        }
        pop_matrix();
        end_effect_render();
        model_render_flags = saved_model_render_flags;
        update_primary_light();
        return;
    }
    VecCopy(&node_points[3], &canadin_node3_axis);
    VecCopy(&node_points[1], &canadin_node2_axis);
    VecCopy(&node_points[2], &body_center);
    VecCopy(&node_points[0], &body_center);
    VecCopy(&node_points[4], &body_center);
    VecCopy(&node_points[5], &body_center);
    VecCopy(&node_points[6], &body_center);
}

void TObjEneMe1Canadin::run_demo_task() {
    if (get_target_info() != 0) {
        this->apply_parameters();
    }
}

#pragma pool_data off

void TObjEneMe1Canadin::render_demo() {
    if (((s32)get_target_info() != 0) && (kind == 0)) {
        if (status_flags & 0x100) {
            queue_debug_text((s32)(pack_debug_text_position(0, 0)), "TYPE:IN FIGHTER");
        } else if (status_flags & 0x200) {
            queue_debug_text((s32)(pack_debug_text_position(0, 0)), "TYPE:OUT FIGHTER");
        } else {
            queue_debug_text((s32)(pack_debug_text_position(0, 0)), "TYPE:UNKOWN");
        }
    }
    if (update_object_view_visibility(400.0f, 15.0f) != 0) {
        draw_ground_shadow(0, 0);
        toggle_particle_effect();
        set_texture_list(texlist);
        push_matrix();
        post_translate_matrix(&position.x);
        rotate_matrix_y(0, rotation.y);
        TObjEneDD::enable_model_depth_write();
        draw_chunk_object(model);
        pop_matrix();
        end_effect_render();
    }
}

#pragma pool_data reset

void *TObjEneMe1CanadinLeader::create(EnemyPlacement *set_data) {
    return new TObjEneMe1CanadinLeader(tl_04, set_data);
}

TObjEneMe1CanadinLeader::TObjEneMe1CanadinLeader(TObject *parent, EnemyPlacement *set_data)
    : TObjEneMe1Canadin(parent, set_data, 2) {
    s32 i;

    m_name = me1_canadin_leader_class_name;
    select_model();
    upper_hover_height += 10.0f;
    member_total = ARRAY_COUNT(members);
    member_count = 0;
    for (i = 0; i < ARRAY_COUNT(members); i++) {
        members[i] = 0;
    }
    formation_state = CANADIN_FORMATION_STATE_NONE;
    initialize_enemy_state(RT_INDEX_CANANE);
}

TObjEneMe1CanadinLeader::~TObjEneMe1CanadinLeader() {}

void TObjEneMe1CanadinLeader::run_task() {
    if (check_demo_mode()) {
        run_demo_task();
        return;
    }
    if (update_status_effects() != 4) {
        update_action_state();
        update_fade_sequence();
        update_formation_state();
    }
    copy_pos();
    submit_default_cursor_candidate();
    render_minimap_dot();
}

void TObjEneMe1CanadinLeader::select_model() {
    model = bm_ene_me1_mb_resource->models[1].model;
    texlist = bm_ene_me1_mb_resource->models[1].texlist;
}

void TObjEneMe1CanadinLeader::select_next_attack_state() {
    switch (attack_pattern) {
    case 0:
    case 1:
        attack_pattern++;
        transition_enemy_state(CANADIN_STATE_RANGED_ATTACK);
        break;
    case 2:
        attack_pattern = 0;
        transition_enemy_state(CANADIN_STATE_MELEE_ATTACK);
        break;
    }
}

void TObjEneMe1CanadinLeader::spawn_members() {
    s32 id;
    s32 sub;
    s32 angle;
    s32 n;
    s32 i;
    s32 j;
    Vec v;
    n = (s32)ceil_to_float((f32)member_total / (f32)kind_params->group_size);
    if (n < 1) {
        n = 1;
    }
    angle = rotation.y;
    id = (entity_id + 1) & 0xFFFF;
    sub = set_index + 1;
    for (i = 0; i < n; i++) {
        v.x = 40.0f * sin_table_lookup(angle);
        v.y = 0.0f;
        v.z = 40.0f * cos_table_lookup(angle);
        vec3_add_to(&v, &position);
        angle += ANGLE_DEGREES(360) / member_total;
        members[i] = create_canadin(this, &v, id++, sub++);
        members[i]->set_out_fighter();
        member_count++;
    }
    for (j = n; j < member_total; j++) {
        v.x = 40.0f * sin_table_lookup(angle);
        v.y = 0.0f;
        v.z = 40.0f * cos_table_lookup(angle);
        vec3_add_to(&v, &position);
        angle += ANGLE_DEGREES(360) / member_total;
        members[j] = create_canadin(this, &v, id++, sub++);
        members[j]->set_in_fighter();
        member_count++;
    }
}

s32 TObjEneMe1CanadinLeader::check_retreat_trigger() {
    s32 i;
    if (status_flags & 0x40) {
        status_flags &= ~0x40;
        transition_enemy_state(CANADIN_STATE_VANISH);
        for (i = 0; i < member_count; i++) {
            members[i]->set_flag3c8_bit40();
        }
        return 1;
    }
    return 0;
}

void TObjEneMe1CanadinLeader::remove_member(TObjEneMe1Canadin *member) {
    s32 i;
    for (i = 0; i < member_count; i++) {
        if (members[i] == member) {
            member_count--;
            TObjEneMe1Canadin *t = members[member_count];
            members[member_count] = member;
            members[i] = t;
            break;
        }
    }
    if (formation_state == CANADIN_FORMATION_STATE_FIRST_WAVE_OUT) {
        s32 k = ceil_to_float((f32)member_total / (f32)kind_params->group_size);
        if (member_count <= member_total - k) {
            leader = (TObjEneMe1Canadin *)find_entity_by_id(leader_id);
            leader->set_flag3c8_bit8();
        }
    }
    if (!(status_flags & 0x100000) && member_count <= member_total / 2) {
        status_flags |= 0x10;
    }
    if (member_count <= 2) {
        status_flags |= 0x40;
    }
}

int TObjEneMe1CanadinLeader::can_member_attack_target(TObjChara *) {
    s32 n = 0;
    s32 i;
    for (i = 0; i < member_count; i++) {
        if (members[i]->get_attacking_target() == current_target) {
            n++;
        }
    }
    if (TObjEneDD::check_v2_mode()) {
        return n < 4;
    }
    return n < 2;
}

void TObjEneMe1CanadinLeader::apply_model_color() {
    *canadin_leader_node3_diffuse = core_color_packed;
    *canadin_leader_node2_diffuse = core_color_packed;
}

int TObjEneMe1CanadinLeader::has_no_members() {
    return (u8)(member_count <= 0);
}

void TObjEneMe1CanadinLeader::update_formation_state() {
    s32 i;
    s32 j;
    if (this->status_flags & 0x10) {
        this->status_flags &= ~0x10;
        this->formation_state = CANADIN_FORMATION_STATE_SIGNAL_RELEASE;
    }
    switch (this->formation_state) {
    case CANADIN_FORMATION_STATE_SIGNAL_FIRST_WAVE:
        this->start_fade_sequence(0);
        this->formation_state = CANADIN_FORMATION_STATE_ORDER_FIRST_WAVE;
        play_sound_effect(0x4003AD1B, &this->body_center, 0, 0);
        break;
    case CANADIN_FORMATION_STATE_ORDER_FIRST_WAVE:
        if (this->fade_mode == CANADIN_FADE_NONE) {
            this->formation_state = CANADIN_FORMATION_STATE_FIRST_WAVE_OUT;
            this->status_flags &= ~8;
            copy_argb(&this->core_color, (NJS_ARGB *)&canadin_formation_reset_vec4);
            for (i = 0; i < this->member_count; i++) {
                if (this->members[i]->has_status_flag(0x200)) {
                    this->members[i]->order_attack();
                }
            }
        }
        break;
    case CANADIN_FORMATION_STATE_FIRST_WAVE_OUT:
        if (this->status_flags & 8) {
            this->formation_state = CANADIN_FORMATION_STATE_SIGNAL_SECOND_WAVE;
        }
        break;
    case CANADIN_FORMATION_STATE_SIGNAL_SECOND_WAVE:
        this->start_fade_sequence(2);
        this->formation_state = CANADIN_FORMATION_STATE_ORDER_SECOND_WAVE;
        play_sound_effect(0x4003AD1C, &this->body_center, 0, 0);
        break;
    case CANADIN_FORMATION_STATE_ORDER_SECOND_WAVE:
        if (this->fade_mode == CANADIN_FADE_NONE) {
            copy_argb(&this->core_color, (NJS_ARGB *)&canadin_formation_reset_vec4);
            this->formation_state = CANADIN_FORMATION_STATE_SECOND_WAVE_OUT;
            for (i = 0; i < this->member_count; i++) {
                if (this->members[i]->has_status_flag(0x100)) {
                    this->members[i]->order_attack();
                }
            }
        }
        break;
    case CANADIN_FORMATION_STATE_SECOND_WAVE_OUT:
        break;
    case CANADIN_FORMATION_STATE_SIGNAL_RELEASE:
        this->start_fade_sequence(4);
        this->formation_state = CANADIN_FORMATION_STATE_RELEASE;
        play_sound_effect(0x4003AD1B, &this->body_center, 0, 0);
        break;
    case CANADIN_FORMATION_STATE_RELEASE:
        if (this->fade_mode == CANADIN_FADE_NONE) {
            this->formation_state = CANADIN_FORMATION_STATE_RELEASED;
            copy_argb(&this->core_color, (NJS_ARGB *)&canadin_formation_reset_vec4);
            for (j = 0; j < this->member_count; j++) {
                this->members[j]->release_from_formation();
            }
            this->release_from_formation();
        }
        break;
    case CANADIN_FORMATION_STATE_NONE:
    case CANADIN_FORMATION_STATE_RELEASED:
        break;
    }
}

void TObjEneMe1CanadinLeader::state_activate(s32 msg) {
    s32 k;
    s32 i;
    s32 j;

    switch (msg) {
    case ENEMY_STATE_ENTER: {
        advance_state_5_to_4();
        set_next_mode(CANADIN_STATE_ACTIVATE);
        clear_intangible();
        const f32 *p = (const f32 *)&canadin_formation_reset_vec4;
        core_color.r = p[1];
        core_color.g = p[2];
        core_color.b = p[3];
        stage = CANADIN_ACTIVATE_STAGE_DELAY;
        for (k = 2, i = 0; i < member_count; k += 2, i++) {
            members[i]->order_activation(current_target, k);
        }
        break;
    }
    case ENEMY_STATE_DECIDE:
        if (status_flags & 2) {
            status_flags &= ~2;
            formation_state = CANADIN_FORMATION_STATE_SIGNAL_FIRST_WAVE;
            transition_enemy_state(CANADIN_STATE_RISE);
        }
        break;
    case ENEMY_STATE_UPDATE:
        advance_animation();
        update_linked_position(200.0f);
        switch (stage) {
        case CANADIN_ACTIVATE_STAGE_DELAY:
            attack_delay--;
            if (attack_delay <= 0) {
                fade_mode = CANADIN_FADE_IN;
                stage = CANADIN_ACTIVATE_STAGE_FADE_IN;
                play_sound_effect(0x4003B21A, &body_center, 0, 0);
            }
            break;
        case CANADIN_ACTIVATE_STAGE_FADE_IN:
            if (fade_mode == CANADIN_FADE_NONE) {
                status_flags |= 0x8000;
                for (j = 0; j < member_count; j++) {
                    if (!members[j]->is_activated()) {
                        break;
                    }
                }
                if (j == member_count) {
                    start_formation();
                    s32 m;
                    for (m = 0; m < member_count; m++) {
                        members[m]->start_formation();
                    }
                }
            }
            update_move();
            break;
        }
        hover_toward(25.0f + position.y);
        check_collisions();
        break;
    case ENEMY_STATE_LEAVE:
        clear_invulnerable();
        break;
    }
}

void TObjEneMe1CanadinLeader::state_rise(s32 mode) {
    switch (mode) {
    case ENEMY_STATE_ENTER:
        advance_state_5_to_4();
        set_next_mode(CANADIN_STATE_RISE);
        clear_intangible();
        break;
    case ENEMY_STATE_DECIDE:
        if (status_flags & 4) {
            select_next_attack_state();
        }
        break;
    case ENEMY_STATE_UPDATE:
        advance_animation();
        update_linked_position(200.0f);
        update_move();
        update_upper_hover_height();
        check_collisions();
        break;
    case ENEMY_STATE_LEAVE:
        break;
    }
}

void TObjEneMe1CanadinLeader::state_dead(s32 mode) {
    s32 i;
    switch (mode) {
    case ENEMY_STATE_ENTER:
        create_breakup_mdl(canadin_leader_breakup_model, NULL, texlist, &body_center, rotation.y);
        for (i = 0; i < member_count; i++) {
            members[i]->set_flag3c8_bit20();
        }
        status_flags |= 0x400000;
        play_sound_effect(0x4003B71D, &body_center, 0, 0);
        refresh_lobby_state();
        break;
    case ENEMY_STATE_UPDATE:
        if (has_no_members()) {
            send_entity_set_flags();
            queue_destruction();
        }
        break;
    case ENEMY_STATE_LEAVE:
        actorFlags &= ~ACTOR_FLAG_HIT;
        break;
    case 1:
        return;
    case ENEMY_STATE_DECIDE:
        return;
    }
}
