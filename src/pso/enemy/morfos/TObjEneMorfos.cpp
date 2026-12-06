#include "pso/enemy/EnemyPlacement.h"
#include "pso/system/EnemyBmlResource.h"
#include "pso/effect/particle/ParticleFactory.h"
#include "types.h"
#include "pso/npc/TObjNpcEnemy.h"
#include "pso/npc/NpcAnimationBinding.h"
#include "pso/system/AreaSound.h"
#include "pso/camera/TCameraCtrl.h"
#include <ginja/ChunkModelDraw.h>
#include "pso/map/CsnQuery.h"
#include <ginja/MatrixStack.h>
#include "pso/system/vector.h"
#include "pso/enemy/dd/TObjEneDD.h"
#include "pso/system/GameModeQueries.h"
#include "pso/enemy/morfos/TObjEneMorfos.h"
#include "pso/effect/particle/TParticleCtrl.h"
#include "pso/enemy/recon/TObjEneRecon.h"
#include <ginja/TextureState.h>
#include "pso/player/TObjPlayer.h"
#include <ginja/MatrixReflect.h>
#include "pso/math/FloatRounding.h"
#include "pso/enemy/TObjEnemy.h"
#include <ginja/ChunkModelNodeCallback.h>
#include "pso/boss/volopt/EnemyEffectHelpers.h"
#include "pso/render/reflection.h"
#include <ginja/AngleLookup.h>
#include "pso/object/base/TObjChara.h"
#include "pso/enemy/dd/TObjEneDD_ST.h"
#include "pso/object/base/TObjMotion.h"
#include "pso/enemy/morfos/TObjEneMorfosGroundShot.h"
#include "pso/system/task/TObject.h"
#include "pso/render/MaterialShadeFade.h"
#include "pso/enemy/TObjEnemyColorFade.h"
#include <stddef.h>
#include "pso/boss/volopt/TBoss3Volopt.h"
#include "pso/boss/goldragon/TBoss8Dragon.h"
#include "pso/boss/derolle/TObjBoss2Tunnel.h"
#include "pso/enemy/sinowzoa/TObjEneMe3SinowZoa.h"
#include "pso/enemy/morfos/TObjEneMorfosArm.h"
#include "pso/enemy/berura/TObjEneRe7Berura.h"
#include "pso/render/RenderFadeState.h"
#include "pso/network/TLobby.h"
#include "pso/ui/hud/TNowLoading.h"
#include "pso/system/BmlResource.h"
#include "pso/system/BmlResourceDescriptor.h"
#include "pso/enemy/berura/TObjEneRe7BeruraPunch.h"
#include "pso/system/task/TMainTask.h"
#include "pso/ui/TLevelSelect.h"
#include "pso/render/GinjaUvScroll.h"
#include <avetcp/IPv6.h>
#include "pso/player/PlayerSlots.h"
#include "pso/system/NinjaTypes.h"
#include <ginja/MatrixStack.h>
#include "pso/system/SoundEffect.h"
#include <ginja/MatrixTransforms.h>
#include "pso/object/base/ActorCollision.h"
#include "pso/object/base/TObjCharaHelpers.h"
#include "pso/render/render_util.h"
#include "pso/render/model_render_state.h"
#include "pso/object/base/TObjBase.h"
#include "pso/object/TDeadSpot.h"
#include "pso/enemy/BattleParamTables.h"
#include "pso/audio/SoundRequests.h"
#include "AngleUnits.h"
#include "pso/object/base/EntityId.h"
#include "ArrayCount.h"
#include "pso/system/Difficulty.h"
#include "pso/enemy/EnemyStateEvent.h"
#include "pso/enemy/EnemyRtIndex.h"

// The boss, object and handler ids the Morfos registers, one each.
static const s32 morfos_boss_ids[1] = { 64 };
static const s32 morfos_object_ids[1] = { 64 };
static const s32 morfos_handler_a_ids[1] = { 64 };

extern BmlResource *morfos_instance;
extern s32 morfos_phase;
extern Vec *morfos_camera_path_cursor;

EnemyMoveParams morfos_movement_params = { 225.0f, 0.0f, 0x600, { 0, 0, 0, 0 } };
// clang-format off
CollisionBody morfos_collision_bodies[1] = {
    { { 0.0f, 0.0f, 0.0f }, 8.0f, 0.0f, COLLISION_SHAPE_SPHERE, COLLISION_BODY_ENABLED | COLLISION_BODY_LOW | COLLISION_BODY_ENEMY, { 0.0f, 0.0f, 0.0f }, 0.0f },
};
// clang-format on
const char *bm_ene_morfos_model_names[4] = {
    "kabe_arm.nj",
    "kabe_body.nj",
    "kabe_wall.nj",
    NULL,
};
const char *bm_ene_morfos_motion_names[7] = {
    "attack_kabe_arm.njm",
    "attack_kabe_body.njm",
    "beam_kabe_body.njm",
    "damage_kabe_body.njm",
    "dead_kabe_body.njm",
    "wait_kabe_body.njm",
    NULL,
};
BmlResourceDescriptor morfos_resource_descriptor = {
    "bm_ene_morfos.bml", bm_ene_morfos_model_names, bm_ene_morfos_motion_names, 3, 6,
};
const char *bm_ene_morfos_low_model_names[4] = {
    "lo_kabe_arm.nj",
    "lo_kabe_body.nj",
    "kabe_wall.nj",
    NULL,
};
const char *bm_ene_morfos_low_motion_names[7] = {
    "attack_kabe_arm.njm",
    "attack_kabe_body.njm",
    "beam_kabe_body.njm",
    "damage_kabe_body.njm",
    "dead_kabe_body.njm",
    "wait_kabe_body.njm",
    NULL,
};
BmlResourceDescriptor bm_ene_morfos_low_resource_descriptor = {
    "bm_ene_morfos_low.bml", bm_ene_morfos_low_model_names, bm_ene_morfos_low_motion_names, 3, 6,
};
TObjMotionAction morfos_motion_param_table[5] = {
    { MOTION_MODE_LOOP, 0, 5, 0.5f, 0 }, { MOTION_MODE_ONCE, 0, 1, 0.7f, 0 }, { MOTION_MODE_ONCE, 0, 2, 0.7f, 0 },
    { MOTION_MODE_ONCE, 0, 3, 0.7f, 0 }, { MOTION_MODE_ONCE, 0, 4, 0.7f, 0 },
};
const char *morfos_class_name = "TObjEneMorfos";

f32 morfos_zero_vector[3]; // zeroed by the resource loader, never read
AttackParams *morfos_attack_params[3];

void TObjEneMorfos::load_static_data() {
    BmlResource *mgr;
    s32 i;

    if (is_split_screen()) {
        mgr = load_enemy_bml_resource(&bm_ene_morfos_low_resource_descriptor);
    } else {
        mgr = load_enemy_bml_resource(&morfos_resource_descriptor);
    }
    morfos_instance = mgr;
    morfos_zero_vector[0] = 0.0f;
    morfos_zero_vector[1] = 0.0f;
    morfos_zero_vector[2] = 0.0f;
    morfos_phase = 0;
    morfos_camera_path_cursor = NULL;
    morfos_body_scroll_polygons = mgr->models[1].model->child->chunk_model->polygon_list;
    morfos_wall_scroll_polygons = mgr->models[2].model->chunk_model->polygon_list;
    morfos_body_scroll_tick = 0;
    morfos_wall_scroll_tick = 0;
    for (i = 0; i < 1; i++) {
        morfos_base_params[i] = register_boss(morfos_boss_ids[i]);
    }
    for (i = 0; i < 2; i++) {
        morfos_attack_params[i] = dispatch_shared_handler_b(morfos_attack_param_ids[i]);
    }
    for (i = 0; i < 1; i++) {
        morfos_resistance_params[i] = register_object(morfos_object_ids[i]);
    }
    for (i = 0; i < 1; i++) {
        (&morfos_param_table)[i] = (MorfosParams *)dispatch_shared_handler_a(morfos_handler_a_ids[i]);
    }
    TObjEneMorfosArm::init_global();
    {
        NpcAnimationBinding desc = { morfos_instance->motions, morfos_motion_param_table, 0, 0, 6 };
        TObjNpcEnemy::register_animated_chunk(0x4D, morfos_instance->models[1].model,
                                              morfos_instance->models[1].texlist, &desc, 8.0f, 0.0f);
    }
}

void *TObjEneMorfos::create(EnemyPlacement *set_data) {
    return new TObjEneMorfos((TObject *)tl_04, set_data);
}

void TObjEneMorfos::unload_static_data() {
    TObjEneMorfosArm::free_global();
    if (morfos_instance != NULL) {
        delete morfos_instance;
        morfos_instance = NULL;
    }
}

TObjEneMorfos::TObjEneMorfos(TObject *parent, EnemyPlacement *set_data) : TObjEneDD_ST(parent) {
    m_name = morfos_class_name;
    invoke_initialization_hook(set_data);
    init_target_offsets();
    init_instance();
    burst_emitter = NULL;
}

void TObjEneMorfos::init_instance() {
    s32 i;

    init_position_vectors();
    model = morfos_instance->models[1].model;
    this->texlist = morfos_instance->models[1].texlist;
    init_model(morfos_collision_bodies, 1);
    set_action_table(morfos_motion_param_table);
    set_motion_list(morfos_instance->motions);
    this->requested_action = 0;
    set_animation(this->requested_action);
    set_requested_action(this->requested_action);
    reset_hp(morfos_base_params[morfos_base_params_index[0]], morfos_attack_params[morfos_attack_params_index[0]],
             morfos_resistance_params[morfos_resistance_params_index[0]]);
    load_params();
    add_dark_attribute();
    this->movementParameters = &morfos_movement_params;
    initialize_enemy_state(RT_INDEX_MORFOS);
    this->wall_reach = 10.0f;
    enemy_init_acquire_period(60);
    enemy_init_validate_period(60);
    morfos_flags = 0;
    ground_attributes = 0;
    VecCopy(&reflection_point, &position);
    texture_scroll = 0;
    body_fade.reset_color();
    wall_fade.reset_color();
    for (i = 0; i < ARRAY_COUNT(part_fades); i++) {
        part_fades[i].activate_and_dispatch();
    }
    node_points[0].x = 0.0f;
    node_points[0].y = 0.0f;
    node_points[0].z = 0.0f;
    node_points[1].x = 0.0f;
    node_points[1].y = 0.0f;
    node_points[1].z = 0.0f;
    step = 0;
    this->counter = 0;
    this->target_angle = 0;
    burst_start_angle = 0;
    this->accum = 0.0f;
    pad_4C8 = 0.0f;
    this->walk_dir.x = 0.0f;
    walk_dir.y = 0.0f;
    this->walk_dir.z = 0.0f;
    this->set_intangible();
    this->mode = MORFOS_STATE_INIT;
    dispatch_action(this->mode, ENEMY_STATE_ENTER);
}

TObjEneMorfos::~TObjEneMorfos() {
    if (burst_emitter != NULL) {
        burst_emitter->queue_destruction();
        burst_emitter = NULL;
    }
    free_collision_body_parts(this);
}

void TObjEneMorfos::run_task() {
    if (check_demo_mode()) {
        this->run_demo_task();
        return;
    }
    if (this->update_status_effects() != 4) {
        this->update_action_state();
        if (morfos_body_scroll_tick != (s32)actor_frame_tick) {
            morfos_body_scroll_tick = actor_frame_tick;
            scroll_chunk_plist_uvs(morfos_body_scroll_polygons, (s16)((s16)texture_scroll), (s16)(0), (u16)(2U));
        }
        if (morfos_wall_scroll_tick != (s32)actor_frame_tick) {
            morfos_wall_scroll_tick = actor_frame_tick;
            scroll_chunk_plist_uvs(morfos_wall_scroll_polygons, (s16)(0), (s16)((f32)texture_scroll / 2.0f), (u16)(0U));
        }
    }
    this->set_hover_target_position();
    this->submit_default_cursor_candidate();
    this->render_minimap_dot();
    this->update_ground_probe();
}

void TObjEneMorfos::refresh_target() {}

void TObjEneMorfos::run_death_reaction() {
    if (this->mode != MORFOS_STATE_DEATH) {
        transition_enemy_state(MORFOS_STATE_DEATH);
    }
}

f32 TObjEneMorfos::receive_physical_attack(TObjChara *attacker, f32 scale) {
    Vec v;
    f32 ret = 0.0f;
    s32 d;
    if (attacker != NULL) {
        VecCopy(&v, &attacker->body_center);
        subtract_vector(&v, &body_center);
        d = angle_difference_abs(rotation.y, (s32)(RADIANS_TO_ANGLE * atan2_float(v.x, v.z)));
    } else {
        d = 0;
    }
    if (morfos_flags & 0x10) {
        if (d < ANGLE_DEGREES(90)) {
            spawn_particle_effect(node_points, 532);
            spawn_particle_effect(node_points, 538);
        } else {
            morfos_flags &= ~0x10;
            morfos_flags |= 0x20;
            ret = TObjChara::receive_physical_attack(attacker, scale);
        }
    } else {
        ret = TObjChara::receive_physical_attack(attacker, scale);
    }
    return ret;
}

void TObjEneMorfos::run_hit_reaction() {
    Vec v;
    TObjPlayer *pl;
    s32 d;
    if (this->mode == MORFOS_STATE_DAMAGE) {
        return;
    }
    pl = get_player_by_client_id(this->attacker_id);
    if (pl != 0) {
        VecCopy(&v, &pl->body_center);
        subtract_vector(&v, &body_center);
        d = angle_difference_abs(this->rotation.y, (s32)(RADIANS_TO_ANGLE * atan2_float(v.x, v.z)));
    } else {
        d = 0;
    }
    if (d < ANGLE_DEGREES(90)) {
        clear_attack_receipts();
        if (check_low_hp_trigger() == 0) {
            try_enter_low_hp_state();
        }
    } else if (morfos_flags & 4) {
        clear_attack_receipts();
    } else {
        transition_enemy_state(MORFOS_STATE_DAMAGE);
    }
}

void TObjEneMorfos::run_miss_reaction() {}

s32 TObjEneMorfos::check_low_hp_trigger() {
    if (!(morfos_flags & 0x10) && ((s16)this->hp <= (s32)((s16)this->hpmax / 2)) &&
        (this->random_ratio() <= wall_chance)) {
        morfos_flags = (s32)(morfos_flags | 0x10);
        return 1;
    }
    return 0;
}

s32 TObjEneMorfos::try_enter_low_hp_state() {
    if (((s16)this->hp <= (s32)((s16)this->hpmax / 2)) && (this->random_ratio() <= burst_chance)) {
        this->transition_enemy_state(MORFOS_STATE_ROTATING_PROJECTILE_BURST);
        return 1;
    }
    return 0;
}

s32 TObjEneMorfos::approach_value(s32 goal, s32 max_step) {
    s32 diff;
    s32 reached;

    reached = 0;
    diff = angle_diff_s16(this->rotation.y, goal);
    if (diff > max_step) {
        this->rotation.y = (s32)(this->rotation.y + max_step);
    } else if (diff < (s32)-max_step) {
        this->rotation.y = (s32)(this->rotation.y - max_step);
    } else {
        this->rotation.y = goal;
        reached = 1;
    }
    return reached;
}

void TObjEneMorfos::set_hover_target_position() {
    this->body_center.x = position.x;
    this->body_center.y = (f32)(20.0f + position.y);
    this->body_center.z = (f32)position.z;
    VecCopy(&center, &body_center);
}

void TObjEneMorfos::update_body_colliders() {
    this->bodies->offset.y = (f32)(this->body_center.y - position.y);
}

#pragma push
#pragma opt_common_subs off
#pragma opt_propagation off

void TObjEneMorfos::init_target_offsets() {
    if ((s32)this->variant <= 0) {
        can_walk = 1;
    } else {
        can_walk = 0;
    }
    walk_speed = (f32)(0.28f + parameters[0]);
    if (walk_speed < 0.1f) {
        walk_speed = 0.1f;
    }
    walk_duration = (f32)(20.0f + parameters[1]);
    if (walk_duration < 5.0f) {
        walk_duration = 5.0f;
    }
    wall_chance = (f32)(0.1f + parameters[2]);
    burst_chance = (f32)(0.1f + parameters[3]);
}

#pragma pop

void TObjEneMorfos::load_params() {
    morfos_projectile_speed = morfos_param_table->projectile_speed;
    morfos_param_table_speed_copy = morfos_param_table->projectile_speed_b;
}

s32 TObjEneMorfos::select_target_in_view() {
    Vec v;
    s32 n;
    TObjPlayer *p;
    u16 id;
    s32 i;
    f32 dz;
    f32 dx;
    f32 cosLim;
    f32 d;
    f32 best;
    best = 0.0f;
    id = NO_ENTITY_ID;
    cosLim = cos_table_lookup(ANGLE_DEGREES(15));
    dx = sin_table_lookup(rotation.y);
    dz = cos_table_lookup(rotation.y);
    n = TLobby::get_game_mode();
    for (i = 0; i < n; i++) {
        p = TObjPlayer::get_player_data(i);
        if (!p->is_alive()) {
            continue;
        }
        VecCopy(&v, &p->position);
        subtract_vector(&v, &body_center);
        v.y = 0.0f;
        d = normalize_vector_xz((&v));
        if (d < 400.0f && d > best && __fmadds(dx, v.x, dz * v.z) > cosLim &&
            csnLookAt(&body_center, &p->body_center) == 0) {
            id = p->get_entity_id();
            best = d;
        }
    }
    if (id != NO_ENTITY_ID) {
        enemy_set_target_id(id);
        return 1;
    }
    return 0;
}

void TObjEneMorfos::play_sound_in_band() {
    if (this->is_passing_frame(4.0f) || this->is_passing_frame(20.0f)) {
        play_sound_effect(0x4003A823, &position, 0, 0);
    }
}

s32 TObjEneMorfos::check_confused() {
    return is_confused() ? 1 : 0;
}

void TObjEneMorfos::dispatch_action(u32 state, s32 ev) {
    switch (state) {
    case MORFOS_STATE_INIT:
        this->handle_event_transition(ev);
        break;
    case MORFOS_STATE_FADE_IN:
        state_fade_in(ev);
        break;
    case MORFOS_STATE_APPEAR:
        this->state_appear(ev);
        break;
    case MORFOS_STATE_HIDDEN:
        state_hidden(ev);
        break;
    case MORFOS_STATE_FADE_OUT:
        state_fade_out(ev);
        break;
    case MORFOS_STATE_WALK:
        state_walk(ev);
        break;
    case MORFOS_STATE_ATTACK:
        state_attack(ev);
        break;
    case MORFOS_STATE_BEAM:
        state_beam(ev);
        break;
    case MORFOS_STATE_ROTATING_PROJECTILE_BURST:
        this->state_rotating_projectile_burst(ev);
        break;
    case MORFOS_STATE_PATROL:
        this->state_patrol(ev);
        break;
    case MORFOS_STATE_DAMAGE:
        state_damage(ev);
        break;
    case MORFOS_STATE_DEATH:
        this->state_death(ev);
        break;
    }
}

void TObjEneMorfos::handle_event_transition(s32 ev) {
    switch (ev) {
    case ENEMY_STATE_UPDATE:
        return;
    case ENEMY_STATE_DECIDE:
        transition_enemy_state(MORFOS_STATE_FADE_IN);
        break;
    }
}

void TObjEneMorfos::state_fade_in(s32 ev) {
    s32 wall_done;
    switch (ev) {
    case ENEMY_STATE_ENTER:
        this->requested_action = 0;
        this->set_intangible();
        morfos_flags = (s32)(morfos_flags & ~5);
        morfos_flags = (s32)(morfos_flags | 2);
        this->set_next_mode(MORFOS_STATE_APPEAR);
        body_fade.start_fade_in();
        wall_fade.start_fade_in();
        play_area_se_with_particle(&position);
        return;
    case ENEMY_STATE_DECIDE:
        wall_done = wall_fade.advance_toward_max();
        if ((body_fade.advance_toward_max() != 0) && (wall_done != 0)) {
            this->transition_enemy_state(MORFOS_STATE_APPEAR);
        }
        return;
    case ENEMY_STATE_UPDATE:
        this->advance_animation();
        this->update_ground_contact();
        this->update_body_colliders();
        return;
    case ENEMY_STATE_LEAVE:
        morfos_flags = (s32)(morfos_flags & 0xFFFFFFFD);
        break;
    }
}

void TObjEneMorfos::state_appear(s32 ev) {
    switch (ev) {
    case ENEMY_STATE_ENTER:
        this->requested_action = 0;
        this->set_intangible();
        morfos_flags = (s32)(morfos_flags & 0xFFFFFFF8);
        set_next_mode(MORFOS_STATE_WALK);
        texture_scroll = 0;
        step = MORFOS_APPEAR_STEP_WAIT_FOR_TARGET;
        this->accum = 0.0f;
        return;
    case ENEMY_STATE_DECIDE:
        if (((s32)step == MORFOS_APPEAR_STEP_DONE) && !check_confused()) {
            transition_enemy_state(MORFOS_STATE_WALK);
        }
        break;
    case ENEMY_STATE_UPDATE:
        switch (step) {
        case MORFOS_APPEAR_STEP_WAIT_FOR_TARGET:
            if (update_linked_position(400.0f) != 0) {
                step = MORFOS_APPEAR_STEP_SCROLL_TEXTURE;
                enemy_copy_target_destination();
                update_velocity();
            }
            break;
        case MORFOS_APPEAR_STEP_SCROLL_TEXTURE:
            this->accum += 0.5f;
            texture_scroll = (s32)floor_to_float(this->accum);
            if ((s32)texture_scroll >= 12) {
                texture_scroll = 12;
                step = MORFOS_APPEAR_STEP_DONE;
            }
            play_effect_if_v2(-0x100);
            break;
        }
        this->update_ground_contact();
        this->check_collisions();
        return;
    case ENEMY_STATE_LEAVE:
        texture_scroll = 12;
        this->clear_intangible();
        break;
    }
}

void TObjEneMorfos::state_hidden(s32 ev) {
    switch (ev) {
    case ENEMY_STATE_ENTER:
        this->requested_action = 0;
        this->set_intangible();
        morfos_flags = (s32)(morfos_flags & 0xFFFFFFF9);
        morfos_flags = (s32)(morfos_flags | 1);
        this->set_next_mode(MORFOS_STATE_HIDDEN);
        VecCopy(&position, &home_position);
        VecCopy(&prev_position, &position);
        VecCopy(&body_center, &position);
        body_fade.reset_color();
        wall_fade.reset_color();
        return;
    case ENEMY_STATE_DECIDE:
        if (this->update_linked_position(400.0f) != 0) {
            this->transition_enemy_state(MORFOS_STATE_FADE_IN);
        }
    case ENEMY_STATE_LEAVE:
    case ENEMY_STATE_UPDATE:
        return;
    }
}

void TObjEneMorfos::state_fade_out(s32 ev) {
    s32 current_step;
    s32 switch_step;
    s32 wall_done;

    switch (ev) {
    case ENEMY_STATE_ENTER:
        this->requested_action = 0;
        this->set_intangible();
        morfos_flags = (s32)(morfos_flags & 0xFFFFFFF8);
        this->set_next_mode(MORFOS_STATE_FADE_OUT);
        step = MORFOS_FADE_OUT_STEP_WAIT_FOR_TARGET;
        counter = 0;
        return;
    case ENEMY_STATE_DECIDE:
        if (!check_confused()) {
            current_step = step;
            if (current_step == MORFOS_FADE_OUT_STEP_TARGET_FOUND) {
                this->transition_enemy_state(MORFOS_STATE_WALK);
            } else if (current_step == MORFOS_FADE_OUT_STEP_FADED_OUT) {
                this->transition_enemy_state(MORFOS_STATE_HIDDEN);
            }
        }
        break;
    case ENEMY_STATE_LEAVE:
        break;
    case ENEMY_STATE_UPDATE:
        this->advance_animation();
        switch_step = step;
        switch (switch_step) {
        case MORFOS_FADE_OUT_STEP_WAIT_FOR_TARGET:
            if (this->update_linked_position(400.0f) != 0) {
                this->enemy_copy_target_destination();
                this->update_velocity();
                step = MORFOS_FADE_OUT_STEP_TARGET_FOUND;
            } else {
                counter = (s32)(counter + 1);
                if ((s32)counter > 60) {
                    counter = 0;
                    step = MORFOS_FADE_OUT_STEP_FADE_OUT;
                    body_fade.reset_color();
                    wall_fade.reset_color();
                    morfos_flags = (s32)(morfos_flags | 2);
                }
            }
            break;
        case MORFOS_FADE_OUT_STEP_FADE_OUT:
            wall_done = wall_fade.decay_value_toward_floor();
            if ((body_fade.decay_value_toward_floor() != 0) && (wall_done != 0)) {
                step = MORFOS_FADE_OUT_STEP_FADED_OUT;
            }
            break;
        }
        this->update_ground_contact();
        this->check_collisions();
        break;
    }
}

void TObjEneMorfos::state_walk(s32 ev) {
    switch (ev) {
    case ENEMY_STATE_ENTER:
        this->requested_action = 0;
        this->clear_intangible();
        morfos_flags = (s32)(morfos_flags & 0xFFFFFFF8);
        this->set_next_mode(MORFOS_STATE_WALK);
        step = 0;
        target_angle = 0;
        counter = MORFOS_WALK_STEP_PICK_DIRECTION;
        accum = 0.0f;
        walk_dir.x = 0.0f;
        walk_dir.y = 0.0f;
        walk_dir.z = 0.0f;
        return;
    case ENEMY_STATE_DECIDE:
        if (!check_confused()) {
            if (current_target == NULL) {
                this->transition_enemy_state(MORFOS_STATE_FADE_OUT);
            } else if (destination_distance <= 30.0f) {
                if (this->random_ratio() < 0.3f) {
                    this->transition_enemy_state(MORFOS_STATE_BEAM);
                } else {
                    this->transition_enemy_state(MORFOS_STATE_ATTACK);
                }
            } else if ((s32)counter == MORFOS_WALK_STEP_TARGET_IN_VIEW) {
                this->transition_enemy_state(MORFOS_STATE_BEAM);
            }
        }
        break;
    case ENEMY_STATE_LEAVE:
        break;
    case ENEMY_STATE_UPDATE:
        this->advance_animation();
        this->play_sound_in_band();
        if (this->update_linked_position(400.0f) != 0) {
            this->enemy_copy_target_destination();
            this->update_velocity();
        }
        switch (counter) {
        case MORFOS_WALK_STEP_PICK_DIRECTION:
            if (this->enemy_has_live_target() != 0) {
                target_angle = (s32)(u16)(s32)(RADIANS_TO_ANGLE * atan2_float((f32)(destination_direction.x),
                                                                              (f32)(destination_direction.z)));
            } else {
                target_angle = (s32)this->rotation.y;
            }
            counter = MORFOS_WALK_STEP_TURN;
        case MORFOS_WALK_STEP_TURN:
            if (this->approach_value(target_angle, morfos_param_table->turn_step) != 0) {
                counter = MORFOS_WALK_STEP_WALK;
                walk_dir.x = sin_table_lookup((int)(this->rotation.y));
                walk_dir.z = cos_table_lookup((int)(this->rotation.y));
            }
            this->update_ground_contact();
            break;
        case MORFOS_WALK_STEP_WALK:
            if (TObjEneDD::check_v2_mode()) {
                if (this->select_target_in_view() != 0) {
                    this->enemy_copy_target_destination();
                    this->update_velocity();
                    counter = MORFOS_WALK_STEP_TARGET_IN_VIEW;
                } else if (this->enemy_has_live_target() != 0) {
                    target_angle = (s32)(u16)(s32)(RADIANS_TO_ANGLE * atan2_float((f32)(destination_direction.x),
                                                                                  (f32)(destination_direction.z)));
                } else {
                    target_angle = (s32)this->rotation.y;
                }
                this->approach_value(target_angle, morfos_param_table->turn_step);
            } else {
                accum = (f32)(accum + walk_speed);
                if (accum >= walk_duration) {
                    accum = 0.0f;
                    step = (s32)(step + 1);
                    if (((s32)step >= 2) && (this->select_target_in_view() != 0)) {
                        step = 0;
                        this->enemy_copy_target_destination();
                        this->update_velocity();
                        counter = MORFOS_WALK_STEP_TARGET_IN_VIEW;
                    } else {
                        counter = MORFOS_WALK_STEP_PICK_DIRECTION;
                    }
                }
                if ((s32)can_walk == 1) {
                    this->move_clamped_on_ground((f32)(walk_dir.x), (f32)(walk_dir.z), (f32)(walk_speed));
                }
            }
            break;
        }
        this->check_collisions();
        break;
    }
}

void TObjEneMorfos::state_beam(s32 ev) {
    switch (ev) {
    case ENEMY_STATE_ENTER:
        this->clear_intangible();
        morfos_flags = (s32)(morfos_flags & 0xFFFFFFF8);
        this->set_next_mode(MORFOS_STATE_BEAM);
        if (this->enemy_has_live_target() != 0) {
            this->target_angle = (s32)(u16)((s32)(RADIANS_TO_ANGLE *
                                                  atan2_float(this->destination_direction.x, destination_direction.z)) +
                                            ANGLE_DEGREES(180));
            step = MORFOS_BEAM_STEP_TURN;
            this->counter = 0;
            this->requested_action = 0;
            play_sound_effect(0x4003A528, &position, 0, 0);
            return;
        }
        step = MORFOS_BEAM_STEP_DONE;
        return;
    case ENEMY_STATE_DECIDE:
        if (((s32)step == MORFOS_BEAM_STEP_DONE) && !check_confused()) {
            this->transition_enemy_state(MORFOS_STATE_WALK);
        }
        break;
    case ENEMY_STATE_LEAVE:
        break;
    case ENEMY_STATE_UPDATE:
        this->advance_animation();
        switch (step) {
        case MORFOS_BEAM_STEP_TURN:
            if (this->approach_value(this->target_angle, morfos_param_table->attack_turn_step) != 0) {
                step = MORFOS_BEAM_STEP_START_SHOT;
                this->requested_action = 2;
                spawn_particle_effect(node_points, 530);
            }
            break;
        case MORFOS_BEAM_STEP_START_SHOT:
            if (this->is_passing_frame(1.0f)) {
                step = MORFOS_BEAM_STEP_SHOOT;
            }
            break;
        case MORFOS_BEAM_STEP_SHOOT:
            if (this->is_passing_frame(6.0f)) {
                play_sound_effect(0x4003AD24, &position, 0, 0);
                new TObjEneMorfosGroundShot(node_points, (u16)(this->target_angle + ANGLE_DEGREES(180)), this);
                step = MORFOS_BEAM_STEP_END_SHOT;
            }
            break;
        case MORFOS_BEAM_STEP_END_SHOT:
            if (this->test_motion_held()) {
                this->requested_action = 0;
                this->counter = (this->counter + 1);
                if (this->enemy_has_live_target() != 0) {
                    if ((s32)this->counter >= 2) {
                        this->target_angle = (s32)(RADIANS_TO_ANGLE *
                                                   atan2_float(this->destination_direction.x, destination_direction.z));
                        step = MORFOS_BEAM_STEP_TURN_BACK;
                    } else {
                        this->requested_action = 0;
                        step = MORFOS_BEAM_STEP_WAIT;
                        step_timer = 0;
                    }
                } else if (this->select_target_in_view() != 0) {
                    this->enemy_copy_target_destination();
                    this->update_velocity();
                    if ((s32)this->counter >= 2) {
                        this->target_angle = (s32)(RADIANS_TO_ANGLE *
                                                   atan2_float(this->destination_direction.x, destination_direction.z));
                        step = MORFOS_BEAM_STEP_TURN_BACK;
                        play_sound_effect(0x4003A528, &position, 0, 0);
                    } else {
                        this->requested_action = 0;
                        step = MORFOS_BEAM_STEP_WAIT;
                        step_timer = 0;
                    }
                } else {
                    this->target_angle = (s32)(u16)(this->target_angle + ANGLE_DEGREES(180));
                    step = MORFOS_BEAM_STEP_TURN_BACK;
                }
            }
            break;
        case MORFOS_BEAM_STEP_WAIT:
            step_timer = (s32)(step_timer + 1);
            if ((s32)step_timer >= morfos_param_table->retreat_wait) {
                if (this->enemy_has_live_target() != 0) {
                    this->enemy_copy_target_destination();
                    this->update_velocity();
                    this->target_angle = (s32)(u16)((s32)(RADIANS_TO_ANGLE * atan2_float(this->destination_direction.x,
                                                                                         destination_direction.z)) +
                                                    ANGLE_DEGREES(180));
                    step = MORFOS_BEAM_STEP_TURN;
                    play_sound_effect(0x4003A528, &position, 0, 0);
                } else {
                    step = MORFOS_BEAM_STEP_DONE;
                }
            }
            break;
        case MORFOS_BEAM_STEP_TURN_BACK:
            if (this->approach_value(this->target_angle, morfos_param_table->attack_turn_step) != 0) {
                step = MORFOS_BEAM_STEP_DONE;
            }
            break;
        }
        this->update_ground_contact();
        this->check_collisions();
        break;
    }
}

#pragma push
#pragma opt_common_subs off

void TObjEneMorfos::state_rotating_projectile_burst(s32 ev) {
    s32 old;
    s32 n;
    s32 i;
    TObjPlayer *pl;
    switch (ev) {
    case ENEMY_STATE_ENTER:
        clear_intangible();
        morfos_flags &= ~3;
        morfos_flags |= 4;
        set_next_mode(MORFOS_STATE_WALK);
        target_angle = 0;
        burst_start_angle = 0;
        step = MORFOS_ROTATING_PROJECTILE_BURST_STEP_CHARGE;
        step_timer = 0;
        requested_action = 0;
        burst_emitter = create_particle_emitter(node_points, 266);
        break;
    case ENEMY_STATE_DECIDE:
        if (step == MORFOS_ROTATING_PROJECTILE_BURST_STEP_DONE && !check_confused()) {
            transition_enemy_state(MORFOS_STATE_WALK);
        }
        break;
    case ENEMY_STATE_UPDATE:
        advance_animation();
        switch (step) {
        case MORFOS_ROTATING_PROJECTILE_BURST_STEP_CHARGE:
            if (burst_emitter != NULL) {
                burst_emitter->set_position(node_points);
            }
            burst_start_angle = rotation.y;
            rotation.y = rotation.y + morfos_param_table->charge_spin_step;
            step_timer = step_timer + 1;
            if (step_timer >= morfos_param_table->charge_frames) {
                step = MORFOS_ROTATING_PROJECTILE_BURST_STEP_SPIN;
                counter = 0;
                if (burst_emitter != NULL) {
                    burst_emitter->queue_destruction();
                    burst_emitter = NULL;
                }
            }
            break;
        case MORFOS_ROTATING_PROJECTILE_BURST_STEP_SPIN: {
            old = rotation.y;
            rotation.y += morfos_param_table->attack_turn_step;
            n = TLobby::get_game_mode();
            for (i = 0; i < n; i++) {
                pl = TObjPlayer::get_player_data(i);
                if (pl->is_alive()) {
                    if (get_room() == pl->get_room()) {
                        enemy_copy_target_destination();
                        update_velocity();
                        target_angle = (u16)((s32)(RADIANS_TO_ANGLE *
                                                   atan2_float(destination_direction.x, destination_direction.z)) +
                                             ANGLE_DEGREES(180));
                        if (check_value_in_range(old, rotation.y, target_angle)) {
                            rotation.y = target_angle;
                            step = MORFOS_ROTATING_PROJECTILE_BURST_STEP_START_SHOT;
                            requested_action = 2;
                            break;
                        }
                    }
                }
            }
            if (step == MORFOS_ROTATING_PROJECTILE_BURST_STEP_SPIN &&
                check_value_in_range(old, rotation.y, burst_start_angle)) {
                step = MORFOS_ROTATING_PROJECTILE_BURST_STEP_START_SHOT;
                requested_action = 2;
            }
            break;
        }
        case MORFOS_ROTATING_PROJECTILE_BURST_STEP_START_SHOT:
            spawn_particle_effect(node_points, 530);
            if (is_passing_frame(1.0f)) {
                step = MORFOS_ROTATING_PROJECTILE_BURST_STEP_SHOOT;
            }
            break;
        case MORFOS_ROTATING_PROJECTILE_BURST_STEP_SHOOT:
            if (is_passing_frame(6.0f)) {
                play_sound_effect(0x4003AD24, &position, 0, 0);
                new TObjEneMorfosGroundShot(node_points, (u16)(rotation.y + ANGLE_DEGREES(180)), this);
                step = MORFOS_ROTATING_PROJECTILE_BURST_STEP_END_SHOT;
            }
            break;
        case MORFOS_ROTATING_PROJECTILE_BURST_STEP_END_SHOT:
            if (test_motion_held()) {
                requested_action = 0;
                counter = counter + 1;
                if (game_difficulty_selection == DIFFICULTY_ULTIMATE ||
                    game_difficulty_selection == DIFFICULTY_VERY_HARD) {
                    if (counter >= 5) {
                        step = MORFOS_ROTATING_PROJECTILE_BURST_STEP_DONE;
                        break;
                    }
                } else if (counter >= 4) {
                    step = MORFOS_ROTATING_PROJECTILE_BURST_STEP_DONE;
                    break;
                }
                burst_start_angle = rotation.y;
                rotation.y = rotation.y + morfos_param_table->attack_turn_step;
                step = MORFOS_ROTATING_PROJECTILE_BURST_STEP_SPIN;
            }
            break;
        }
        update_ground_contact();
        check_collisions();
        break;
    case ENEMY_STATE_LEAVE:
        if (burst_emitter != NULL) {
            burst_emitter->queue_destruction();
            burst_emitter = NULL;
        }
        break;
    }
}

#pragma pop

void TObjEneMorfos::state_attack(s32 ev) {
    switch (ev) {
    case ENEMY_STATE_ENTER:
        this->requested_action = 0;
        this->clear_intangible();
        morfos_flags = (s32)(morfos_flags & 0xFFFFFFF8);
        this->set_next_mode(MORFOS_STATE_ATTACK);
        step = MORFOS_ATTACK_STEP_TURN;
        this->counter = 0;
        break;
    case ENEMY_STATE_DECIDE:
        switch (step) {
        case MORFOS_ATTACK_STEP_TURN:
            if (!check_confused() && (this->current_target == NULL)) {
                this->transition_enemy_state(MORFOS_STATE_FADE_OUT);
            }
            break;
        case MORFOS_ATTACK_STEP_DONE:
            this->transition_enemy_state(MORFOS_STATE_WALK);
            break;
        }
        break;
    case ENEMY_STATE_LEAVE:
        break;
    case ENEMY_STATE_UPDATE:
        this->advance_animation();
        switch (step) {
        case MORFOS_ATTACK_STEP_TURN:
            if (enemy_validate_retained_target() != 0) {
                this->enemy_copy_target_destination();
                this->update_velocity();
                if (this->approach_value(
                        (s32)(RADIANS_TO_ANGLE * atan2_float(this->destination_direction.x, destination_direction.z)),
                        morfos_param_table->attack_turn_step) != 0) {
                    step = MORFOS_ATTACK_STEP_SWING;
                    this->requested_action = 1;
                    play_sound_effect(0x4003A725, &position, 0, 0);
                    TObjEneMorfosArm::create(this, this);
                } else if (destination_distance >= 30.0f) {
                    step = MORFOS_ATTACK_STEP_DONE;
                }
                this->play_sound_in_band();
            }
            break;
        case MORFOS_ATTACK_STEP_SWING:
            if (this->is_passing_frame(8.0f) && (this->enemy_check_target_valid() != 0)) {
                if (this->current_target->select_melee_contact_body(this, 1.0f) != 0) {
                    this->current_target->receive_physical_attack(this, 1.0f);
                    this->current_target->apply_knockback_from_attacker(this, 5.0f);
                }
            }
            if (this->test_motion_held()) {
                step = MORFOS_ATTACK_STEP_RECOVER;
                this->counter = 0;
                this->requested_action = 0;
            }
            break;
        case MORFOS_ATTACK_STEP_RECOVER:
            this->counter = (this->counter + 1);
            if ((s32)this->counter >= 50) {
                step = MORFOS_ATTACK_STEP_DONE;
                this->requested_action = 0;
            }
            break;
        }
        this->update_ground_contact();
        this->check_collisions();
        break;
    }
}

void TObjEneMorfos::state_patrol(s32 ev) {
    switch (ev) {
    case ENEMY_STATE_ENTER:
        this->requested_action = 0;
        this->clear_intangible();
        morfos_flags = (s32)(morfos_flags & 0xFFFFFFF8);
        set_next_mode(MORFOS_STATE_PATROL);
        step = 0;
        this->target_angle = (this->rotation.y + 0x3800);
        break;
    case ENEMY_STATE_DECIDE:
        if ((s32)this->rotation.y >= (s32)this->target_angle) {
            transition_enemy_state(MORFOS_STATE_BEAM);
        }
        break;
    case ENEMY_STATE_LEAVE:
        break;
    case ENEMY_STATE_UPDATE:
        advance_animation();
        if (!is_motion_blending()) {
            this->play_speed = 1.6f;
        }
        this->rotation.y += 0x280;
        update_ground_contact();
        this->check_collisions();
        break;
    }
}

void TObjEneMorfos::state_damage(s32 ev) {
    s32 flags;
    switch (ev) {
    case ENEMY_STATE_ENTER:
        this->requested_action = 3;
        this->clear_intangible();
        morfos_flags = (s32)(morfos_flags & 0xFFFFFFF8);
        this->advance_animation();
        this->set_active();
        return;
    case ENEMY_STATE_DECIDE:
        if (this->test_motion_held()) {
            flags = morfos_flags;
            if (flags & 0x20) {
                morfos_flags = (s32)(flags & 0xFFFFFFDF);
                if (this->try_enter_low_hp_state() == 0) {
                    this->transition_enemy_state((s32)((s32)((int)(this->next_mode))));
                }
            } else {
                if (this->check_low_hp_trigger() != 0) {
                    this->transition_enemy_state((s32)((s32)((int)(this->next_mode))));
                } else if (this->try_enter_low_hp_state() == 0) {
                    this->transition_enemy_state((s32)((s32)((int)(this->next_mode))));
                }
            }
        }
        break;
    case ENEMY_STATE_UPDATE:
        this->advance_animation();
        return;
    case ENEMY_STATE_LEAVE:
        this->clear_attack_receipts();
        this->clear_active_flags();
        break;
    }
}

void TObjEneMorfos::state_death(s32 ev) {
    s32 counter;
    s32 wall_done;

    switch (ev) {
    case ENEMY_STATE_ENTER:
        this->requested_action = 4;
        this->clear_intangible();
        morfos_flags = (s32)(morfos_flags & 0xFFFFFFF8);
        this->advance_animation();
        this->refresh_and_send_entity_flags();
        this->accum = (f32)texture_scroll;
        this->counter = MORFOS_DEATH_STEP_COLLAPSE;
        step = 0;
        wall_fade.init_death_params();
        play_sound_effect(0x4003A626, &position, 0, 0);
        return;
    case ENEMY_STATE_DECIDE:
        if ((s32)this->counter == MORFOS_DEATH_STEP_DONE) {
            queue_destruction();
        }
    case ENEMY_STATE_LEAVE:
        return;
    case ENEMY_STATE_UPDATE:
        counter = this->counter;
        switch (counter) {
        case MORFOS_DEATH_STEP_COLLAPSE:
            this->advance_animation();
            wall_done = wall_fade.decay_value_toward_floor();
            if (this->test_motion_held() && (wall_done != 0)) {
                create_particle_emitter_pair(&position);
                play_sound_effect(0x4003A830, &position, 0, 0);
                body_fade.start_fade_out();
                morfos_flags = (s32)(morfos_flags | 2);
                this->counter = MORFOS_DEATH_STEP_FADE_OUT;
                return;
            }
            break;
        case MORFOS_DEATH_STEP_FADE_OUT:
            if (body_fade.decay_value_toward_floor() != 0) {
                this->counter = MORFOS_DEATH_STEP_DONE;
                morfos_flags = (s32)(morfos_flags | 1);
                spawn_dead_spot_kind0_scale15(&position, 0);
                return;
            }
            break;
        default:
            this->counter = MORFOS_DEATH_STEP_DONE;
            break;
        }
        break;
    }
}

// inferred name, from its only user (get_camera_ctrl in record_camera_path_point).
static const Vec morfos_camera_path_origin = { 0.0f, 0.0f, 0.0f };

void TObjEneMorfos::record_camera_path_point(NJS_OBJECT *) {
    switch (morfos_phase) {
    case 6:
    case 10: {
        Vec pos = morfos_camera_path_origin;
        forward_transform_to_view(&pos, morfos_camera_path_cursor);
        morfos_camera_path_cursor++;
        break;
    }
    }
    morfos_phase += 1;
}

void TObjEneMorfos::render_part(s32 idx, s32 mode) {
    s32 vis;
    RenderFadeState *part;
    part = &part_fades[idx];
    part->update();
    vis = part->updateFromCamera(&body_center);
    set_texture_list(this->texlist);
    toggle_particle_effect();
    push_matrix();
    post_translate_matrix(&position.x);
    rotate_matrix_y(0, this->rotation.y);
    morfos_phase = 0;
    morfos_camera_path_cursor = node_points;
    set_chunk_model_node_callback(TObjEneMorfos::record_camera_path_point);
    if (morfos_flags & 2) {
        if (body_fade.has_visible_opacity()) {
            body_fade.set_flags_and_apply_damage_color();
            if ((s32)main_task.get_task_flags() & 0x200) {
                this->draw();
            }
            body_fade.clear_flag_and_notify();
        }
    } else if (vis != 0) {
        part->set_flags_and_apply_damage_color();
        if ((s32)main_task.get_task_flags() & 0x200) {
            this->draw();
        }
        part->clear_flag_and_notify();
    } else if (!((s32)main_task.get_task_flags() & 0x200)) {
        if (mode == 1) {
            this->draw();
        } else {
            draw_motion_model();
        }
    }
    set_chunk_model_node_callback(NULL);
    pop_matrix();
    update_primary_light();
    end_effect_render();
}

// inferred name: the draw_ground_shadow scale in render.
static const Vec morfos_render_shadow_scale = { 2.0f, 1.0f, 2.0f };

void TObjEneMorfos::render() {
    s32 cam;
    s32 vis;
    if (check_demo_mode()) {
        render_demo();
        return;
    }
    cam = 0;
    if (is_split_screen()) {
        cam = TCameraCtrl::get_camera_mode();
    }
    if (morfos_flags & 1) {
        vis = 0;
    } else if (is_online()) {
        vis = this->classify_actor_view_detail(view_detail_near_depth, view_detail_far_depth, 15.0f);
    } else if (this->update_object_view_visibility(400.0f, 15.0f) != 0) {
        vis = 1;
    } else {
        vis = 0;
    }
    if (vis != 0 && this->render_model_if_visible() == 0) {
        this->defer_render();
        this->render_part(cam, vis);
        if (this->mode != MORFOS_STATE_DEATH && !(ground_attributes & 0x4000)) {
            Vec v = morfos_render_shadow_scale;
            this->draw_ground_shadow(&v, 0);
        }
        this->update_secondary_light();
        saved_model_render_flags = model_render_flags;
        TObjEneDD::enable_model_depth_write();
        model_render_flags &= ~0x810;
        if (morfos_flags & 0x10) {
            this->draw_body();
        }
        model_render_flags = saved_model_render_flags;
    }
}

s32 TObjEneMorfos::render_model_if_visible() {
    if ((s32)main_task.get_task_flags() & 0x20) {
        if (push_reflection_matrix(&reflection_point) != 0) {
            set_texture_list(this->texlist);
            push_matrix();
            post_translate_matrix(&position.x);
            rotate_matrix_y(0, this->rotation.y);
            this->draw();
            pop_matrix();
            if (morfos_flags & 0x10) {
                this->draw_body();
            }
            restore_render_scissor(1);
        }
        return 1;
    }
    return 0;
}

#pragma push
#pragma opt_common_subs off

void TObjEneMorfos::draw_body() {
    if ((s32)main_task.get_task_flags() & 0x200) {
        set_texture_list(reinterpret_cast<NJS_TEXLIST *>(morfos_instance->models[2].texlist));
        push_matrix();
        post_translate_matrix(&node_points[0].x);
        rotate_matrix_y(0, (int)(rotation.y));
        if (morfos_flags & 2) {
            if (wall_fade.has_visible_opacity()) {
                wall_fade.set_flags_and_apply_damage_color();
                draw_chunk_model(morfos_instance->models[2].model->model);
                wall_fade.clear_flag_and_notify();
            }
        } else {
            draw_chunk_model(morfos_instance->models[2].model->model);
        }
        pop_matrix();
    }
}

#pragma pop

BmlResource *TObjEneMorfos::get_instance() {
    return morfos_instance;
}

s32 TObjEneMorfos::get_rotation_y() {
    return rotation.y;
}

Vec *TObjEneMorfos::get_arm_point() {
    return &node_points[1];
}

s32 TObjEneMorfos::check_value_in_range(s32 start, s32 end, s32 value) {
    u8 r;
    s32 d;
    s32 c;
    s32 b;
    s32 a;
    a = start & 0xFFFF;
    b = end & 0xFFFF;
    if (a > b) {
        c = value & 0xFFFF;
        r = 0;
        d = a - c;
        if ((d >= 0 && b - c >= 0) || (d <= 0 && b - c <= 0)) {
            r = 1;
        }
        return r;
    } else {
        u8 r2;
        s32 d2;
        s32 c2;
        c2 = value & 0xFFFF;
        r2 = 0;
        d2 = a - c2;
        if ((d2 <= 0 && b - c2 >= 0) || (d2 >= 0 && b - c2 <= 0)) {
            r2 = 1;
        }
        return r2;
    }
}

void TObjEneMorfos::update_ground_probe() {
    Vec probe;
    CsnHit *hit;
    if ((actor_frame_tick % 5) == 0) {
        VecCopy(&probe, &position);
        probe.y += 15.0f;
        hit = csnVectorUnder(&probe, ground_candidates.groups, 0x4000);
        if (hit != NULL) {
            ground_attributes = hit->hit_mask;
            VecCopy(&reflection_point, &hit->contact->point);
        } else {
            VecCopy(&reflection_point, &position);
        }
    }
    if (ground_attributes & 0x4000) {
        request_reflection_render();
    }
}

void TObjEneMorfos::run_demo_task() {
    if (get_target_info() != 0) {
        this->init_target_offsets();
    }
}

// inferred name: the draw_ground_shadow scale in render_demo.
static const Vec morfos_vfunc_106_shadow_scale = { 2.0f, 1.0f, 2.0f };

void TObjEneMorfos::render_demo() {
    s32 idx;
    f32 frame;
    NJS_MOTION *anim;
    get_target_info();
    if (update_object_view_visibility(400.0f, 15.0f) != 0) {
        if (mode != MORFOS_STATE_DEATH) {
            Vec v = morfos_vfunc_106_shadow_scale;
            draw_ground_shadow(&v, 0);
        }
        toggle_particle_effect();
        set_texture_list(texlist);
        push_matrix();
        post_translate_matrix(&position.x);
        rotate_matrix_y(0, rotation.y);
        idx = (s32)parameters[0];
        if (idx < 0) {
            idx = 0;
        } else if (idx >= 5) {
            idx = 4;
        }
        anim = motion_list[action_table[idx].motion].motion;
        frame = parameters[1];
        if (frame < 0.0f) {
            frame = 0.0f;
        } else if (frame > (anim->nbFrame - 1)) {
            frame = (f32)anim->nbFrame;
        }
        set_motion_packed_rotation();
        draw_model_motion(model, anim, frame);
        clear_motion_packed_rotation();
        pop_matrix();
        end_effect_render();
    }
}

player_stats *morfos_base_params[1];
ActorParamBlock *morfos_resistance_params[1];
MorfosParams *morfos_param_table;
BmlResource *morfos_instance;
s32 morfos_phase;
Vec *morfos_camera_path_cursor;
s16 *morfos_body_scroll_polygons;
s16 *morfos_wall_scroll_polygons;
s32 morfos_body_scroll_tick;
s32 morfos_wall_scroll_tick;
float morfos_projectile_speed;
float morfos_param_table_speed_copy;
