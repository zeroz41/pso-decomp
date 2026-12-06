#include "pso/render/GinjaTextureEntryCopy.h"
#include "pso/object/base/ActorFlags.h"
#include "pso/system/memory.h"
#include "pso/system/EnemyBmlResource.h"
#include "pso/effect/particle/ParticleFactory.h"
#include <ginja/MotionContext.h>
#include "pso/npc/TObjNpcEnemy.h"
#include "pso/npc/NpcAnimationBinding.h"
#include "pso/enemy/shinowa/TObjEneMe3Shinowa.h"
#include "pso/enemy/shinowa/ShinowaData.h"
#include "pso/animation/SampledMotionPoints.h"
#include "pso/math/FloatRounding.h"
#include "pso/enemy/TObjEnemy.h"
#include <ginja/ChunkModelNodeCallback.h>
#include "pso/effect/TAttackTrace.h"
#include "pso/system/vector.h"
#include "types.h"
#include "pso/player/TObjPlayer.h"
#include "pso/system/NinjaTypes.h"
#include "pso/system/BmlResource.h"
#include <ginja/ChunkModelDraw.h>
#include <ginja/ProjectedStripDraw.h>
#include <ginja/DebugFont.h>
#include <ginja/MatrixOps.h>
#include "pso/object/base/TObjChara.h"
#include "pso/enemy/dd/TObjEneDD.h"
#include "pso/system/GameModeQueries.h"
#include "pso/effect/TBreakUpMdl.h"
#include "pso/enemy/dd/TObjEneDD_ST.h"
#include "pso/enemy/epsilon/TObjEneEpsilon.h"
#include "pso/enemy/shinowa/TObjEneMe3ShinowaMirage.h"
#include "pso/object/base/TObjMotion.h"
#include "pso/enemy/TObjEnemyColorFade.h"
#include <stddef.h>
#include "pso/effect/particle/TParticleCtrl.h"
#include "pso/boss/volopt/TBoss3Volopt.h"
#include "pso/boss/derolle/TObjBoss2Tunnel_Snapshot.h"
#include "pso/enemy/shinowa/TObjEneMe3ShinowaReal.h"
#include "pso/technique/TTecResta.h"
#include "pso/technique/TTecSifta.h"
#include <ginja/TextureState.h>
#include <ginja/MatrixReflect.h>
#include "pso/object/base/TObjCharaHelpers.h"
#include <ginja/AngleLookup.h>
#include "AngleUnits.h"
#include "pso/render/render_util.h"
#include <ginja/MatrixStack.h>
#include <ginja/MatrixVector.h>
#include "pso/render/MaterialColorFade.h"
#include <ginja/ChunkMaterialState.h>
#include "pso/system/SoundEffect.h"
#include "pso/object/base/ActorCollision.h"
#include "pso/system/task/TMainTask.h"
#include "pso/network/TLobby.h"
#include "pso/render/NinjaUtil.h"
#include "pso/enemy/deldepth/DelDepthData.h"
#include "pso/system/BmlResourceDescriptor.h"
#include "pso/boss/darkfalz/TOBoss4Rock.h"
#include "pso/ui/keyboard/SystemBootInit.h"
#include "pso/technique/TTecDeband.h"
#include "pso/map/CsnGroundQuery.h"
#include "pso/render/model_render_state.h"
#include <ginja/MatrixStack.h>
#include <ginja/MatrixTransforms.h>
#include "pso/boss/volopt/EnemyEffectHelpers.h"
#include "pso/object/base/TObjBase.h"
#include "pso/enemy/BattleParamTables.h"
#include "pso/object/base/EntityId.h"
#include "ArrayCount.h"
#include "pso/enemy/EnemyStateEvent.h"
#include "pso/enemy/EnemyRtIndex.h"
BmlResource *TObjEneMe3ShinowaMirage::bml_resource;
s32 TObjEneMe3ShinowaMirage::render_node_index;
TBreakUpMdlData *TObjEneMe3ShinowaMirage::breakup_model;
SampledMotionPoints *TObjEneMe3ShinowaMirage::sword_trail_a;
SampledMotionPoints *TObjEneMe3ShinowaMirage::sword_trail_b;
SampledMotionPoints *TObjEneMe3ShinowaMirage::attack_trail;

// Per-variant parameter tables fetched from TLobby (TObjEneMe3Stelth names the same four
// base/attack/resistance/behavior_params_by_variant).
Vec TObjEneMe3ShinowaMirage::node_origin;
__declspec(section ".data") player_stats *TObjEneMe3ShinowaMirage::base_params_by_variant[2];
__declspec(section ".data") AttackParams *TObjEneMe3ShinowaMirage::attack_params_by_variant[2];
__declspec(section ".data") ActorParamBlock *TObjEneMe3ShinowaMirage::resistance_params_by_variant[2];
__declspec(section ".data") TObjEneMe3ShinowaParams *TObjEneMe3ShinowaMirage::mirage_info_table[2];

// Copy of the model's texture list (the mirage swaps the first three texture addresses).
__declspec(section ".data") NJS_TEXLIST TObjEneMe3ShinowaMirage::alternate_texture_list;
Vec TObjEneMe3ShinowaMirage::body_node_position;
s32 *TObjEneMe3ShinowaMirage::material_color_pointers[4];

EnemyMoveParams TObjEneMe3ShinowaMirage::init_params = {
    225.0f,
    0.0f,
    0x600,
};

// clang-format off
CollisionBody shinowa_mirage_model_init_data[1] = {
    { { 0.0f, 0.0f, 0.0f }, 8.0f, 0.0f, COLLISION_SHAPE_SPHERE, COLLISION_BODY_ENABLED | COLLISION_BODY_LOW | COLLISION_BODY_ENEMY, { 0.0f, 0.0f, 0.0f }, 0.0f },
};
// clang-format on
extern "C" {

__declspec(section ".data") const char *bm_ene_me3_shinowa_model_names[2] = {
    shinowa_model,
    NULL,
};
}

const char *bm_ene_me3_shinowa_motion_names[11] = {
    shinowa_apper_motion,
    shinowa_backstep_motion,
    shinowa_damage_motion,
    shinowa_death_motion,
    shinowa_f_attack_motion,
    shinowa_sword_motion,
    shinowa_transform_motion,
    shinowa_t_wait_motion,
    shinowa_wait_motion,
    shinowa_walk_motion,
    NULL,
};

BmlResourceDescriptor shinowa_mirage_resource_descriptor = {
    shinowa_bml, bm_ene_me3_shinowa_model_names, bm_ene_me3_shinowa_motion_names, 1, 10,
};

TObjMotionAction shinowa_mirage_motion_param_table[11] = {
    { MOTION_MODE_LOOP, 0, 7, 0.5f, ACTION_NO_BLEND_IN },
    { MOTION_MODE_ONCE, 0, 0, 1.5f, ACTION_NO_BLEND_IN },
    { MOTION_MODE_ONCE, 0, 1, 0.8f, 0 },
    { MOTION_MODE_ONCE, 0, 2, 0.6f, 0 },
    { MOTION_MODE_ONCE, 0, 3, 0.6f, 0 },
    { MOTION_MODE_ONCE, 0, 4, 0.7f, 0 },
    { MOTION_MODE_ONCE, 0, 5, 1.0f, 0 },
    { MOTION_MODE_ONCE, 0, 6, 0.7f, 0 },
    { MOTION_MODE_LOOP, 0, 8, 0.5f, 0 },
    { MOTION_MODE_LOOP, 0, 9, 0.5f, 0 },
    { MOTION_MODE_ONCE, 0, 6, 0.7f, ACTION_NO_BLEND_IN },
};

const char *me3_shinowa_name = "TObjEneMe3Shinowa";
const char *TObjEneMe3ShinowaReal_class_name = "TObjEneMe3ShinowaReal";
// The mirage's name; its constructor stores it to m_name.
const char *TObjEneMe3ShinowaMirage::class_name = "TObjEneMe3ShinowaMirage";
// The motion binding load_shinowa_mirage_resources hands to TLobby::spawn_npc_enemy.
const NpcAnimationBinding shinowa_mirage_spawn_binding = { NULL, shinowa_mirage_motion_param_table, 8, 9, 11 };
// inferred: shadow scale handed to draw_ground_shadow by update_player_state_default
const Vec shinowa_shadow_scale = { 2.5f, 1.0f, 1.5f };

// Floor resource callback (inferred: load_shared_resources, the TObjEneMe3SinowZoa::load_resources twin):
// loads the shared Shinowa BML, a texture-list copy for the mirage, the per-variant parameter tables,
// the breakup model and the sampled claw-trail points.
void load_shinowa_mirage_resources() {
    const NJS_TEXLIST *src;
    s32 n;
    s32 i;
    TObjEneMe3ShinowaParams *info;
    NJS_OBJECT *root;
    NJS_CNK_MODEL *cnk;
    NJS_MOTION *motion;
    NJS_OBJECT *model;
    f32 step;
    NJS_MOTION *trail;

    TObjEneMe3ShinowaMirage::node_origin.x = 0.0f;
    TObjEneMe3ShinowaMirage::node_origin.y = 0.0f;
    TObjEneMe3ShinowaMirage::node_origin.z = 0.0f;
    if (TObjEneDD::check_v2_mode()) {
        TObjEneMe3ShinowaMirage::bml_resource =
            load_enemy_bml_resource_named(&shinowa_mirage_resource_descriptor, "bm_ene_me3_shinowa_a.bml");
    } else {
        TObjEneMe3ShinowaMirage::bml_resource = load_enemy_bml_resource(&shinowa_mirage_resource_descriptor);
    }
    src = TObjEneMe3ShinowaMirage::bml_resource->models->texlist;
    n = src->nbTexture;
    TObjEneMe3ShinowaMirage::alternate_texture_list.nbTexture = n;
    TObjEneMe3ShinowaMirage::alternate_texture_list.textures = new NJS_TEXNAME[n];
    for (i = 0; i < n; i++) {
        copy_ginja_texture_entry(&TObjEneMe3ShinowaMirage::alternate_texture_list.textures[i], &src->textures[i]);
    }
    for (i = 0; i < 3; i++) {
        TObjEneMe3ShinowaMirage::alternate_texture_list.textures[i + 3].texture =
            TObjEneMe3ShinowaMirage::alternate_texture_list.textures[i].texture;
    }
    for (s32 j = 0; j < 2; j++) {
        TObjEneMe3ShinowaMirage::base_params_by_variant[j] = register_boss(shinowa_mirage_base_param_ids[j]);
    }
    for (s32 j = 0; j < 2; j++) {
        TObjEneMe3ShinowaMirage::attack_params_by_variant[j] =
            dispatch_shared_handler_b(shinowa_mirage_attack_param_ids[j]);
    }
    for (s32 j = 0; j < 2; j++) {
        TObjEneMe3ShinowaMirage::resistance_params_by_variant[j] =
            register_object(shinowa_mirage_resistance_param_ids[j]);
    }
    for (s32 j = 0; j < 2; j++) {
        TObjEneMe3ShinowaMirage::mirage_info_table[j] =
            (TObjEneMe3ShinowaParams *)dispatch_shared_handler_a(shinowa_mirage_behavior_param_ids[j]);
    }
    info = TObjEneMe3ShinowaMirage::mirage_info_table[0];
    TObjEneMe3ShinowaMirage::set_slot_min_clamped_value(6, info->sword_motion_speed);
    TObjEneMe3ShinowaMirage::set_slot_min_clamped_value(3, info->damage_motion_speed);
    TObjEneMe3ShinowaMirage::render_node_index = 0;
    TObjEneMe3ShinowaMirage::body_node_position.x = 0.0f;
    TObjEneMe3ShinowaMirage::body_node_position.y = 0.0f;
    TObjEneMe3ShinowaMirage::body_node_position.z = 0.0f;
    root = TObjEneMe3ShinowaMirage::bml_resource->models->model;
    cnk = find_model_node(root, 9)->chunk_model;
    if (cnk != NULL) {
        TObjEneMe3ShinowaMirage::material_color_pointers[0] = (s32 *)(cnk->polygon_list + 2);
    } else {
        TObjEneMe3ShinowaMirage::material_color_pointers[0] = NULL;
    }
    cnk = find_model_node(root, 13)->chunk_model;
    if (cnk != NULL) {
        TObjEneMe3ShinowaMirage::material_color_pointers[1] = (s32 *)(cnk->polygon_list + 2);
    } else {
        TObjEneMe3ShinowaMirage::material_color_pointers[1] = NULL;
    }
    cnk = find_model_node(root, 38)->chunk_model;
    if (cnk != NULL) {
        TObjEneMe3ShinowaMirage::material_color_pointers[2] = (s32 *)(cnk->polygon_list + 2);
    } else {
        TObjEneMe3ShinowaMirage::material_color_pointers[2] = NULL;
    }
    motion = TObjEneMe3ShinowaMirage::bml_resource->motions[shinowa_mirage_motion_param_table[4].motion].motion;
    TBreakUpMdlData *breakup =
        new TBreakUpMdlData(TObjEneMe3ShinowaMirage::bml_resource->models->model, motion, motion->nbFrame - 1);
    TObjEneMe3ShinowaMirage::breakup_model = breakup;
    {
        Vec first;
        Vec second;
        BmlResource *res = TObjEneMe3ShinowaMirage::bml_resource;
        s32 idx = shinowa_mirage_motion_param_table[5].motion;
        model = (NJS_OBJECT *)res->models->model;
        first.x = 0.0f;
        first.y = 0.0f;
        first.z = 0.0f;
        second.x = -10.0f;
        second.y = 0.0f;
        second.z = 0.0f;
        trail = (NJS_MOTION *)res->motions[idx].motion;
        TObjEneMe3ShinowaMirage::attack_trail = new SampledMotionPoints(2, 16.0f, 26.0f, 0.7f);
        TObjEneMe3ShinowaMirage::attack_trail->sample_node_offsets(model, trail, 34, &first, &second);
        first.x = 0.0f;
        first.y = 0.0f;
        first.z = 0.0f;
        trail =
            (NJS_MOTION *)TObjEneMe3ShinowaMirage::bml_resource->motions[shinowa_mirage_motion_param_table[6].motion]
                .motion;
        step = TObjEneMe3ShinowaMirage::mirage_info_table[0]->sword_motion_speed;
        if (step < 0.1f) {
            step = 0.1f;
        }
        second.x = -10.0f;
        second.y = 0.0f;
        second.z = 0.0f;
        TObjEneMe3ShinowaMirage::sword_trail_a = new SampledMotionPoints(2, 6.0f, 14.0f, step);
        TObjEneMe3ShinowaMirage::sword_trail_a->sample_node_offsets(model, trail, 34, &first, &second);
        second.x = 10.0f;
        second.y = 0.0f;
        second.z = 0.0f;
        TObjEneMe3ShinowaMirage::sword_trail_b = new SampledMotionPoints(2, 17.0f, 23.0f, step);
        TObjEneMe3ShinowaMirage::sword_trail_b->sample_node_offsets(model, trail, 21, &first, &second);
    }
    {
        NpcAnimationBinding binding = shinowa_mirage_spawn_binding;
        binding.motions = TObjEneMe3ShinowaMirage::bml_resource->motions;
        TObjNpcEnemy::register_animated_chunk(0x26, TObjEneMe3ShinowaMirage::bml_resource->models->model,
                                              TObjEneMe3ShinowaMirage::bml_resource->models->texlist, &binding, 8.0f,
                                              0.0f);
        TObjNpcEnemy::register_animated_chunk(0x27, TObjEneMe3ShinowaMirage::bml_resource->models->model,
                                              &TObjEneMe3ShinowaMirage::alternate_texture_list, &binding, 8.0f, 0.0f);
    }
}

void *TObjEneMe3ShinowaMirage::create_real(EnemyPlacement *set_data) {
    return TObjEneMe3ShinowaReal::create(set_data);
}

void TObjEneMe3ShinowaMirage::free_shared_resources() {
    if (TObjEneMe3ShinowaMirage::sword_trail_b != 0) {
        delete TObjEneMe3ShinowaMirage::sword_trail_b;
        TObjEneMe3ShinowaMirage::sword_trail_b = 0;
    }
    if (TObjEneMe3ShinowaMirage::sword_trail_a != 0) {
        delete TObjEneMe3ShinowaMirage::sword_trail_a;
        TObjEneMe3ShinowaMirage::sword_trail_a = 0;
    }
    if (TObjEneMe3ShinowaMirage::attack_trail != 0) {
        delete TObjEneMe3ShinowaMirage::attack_trail;
        TObjEneMe3ShinowaMirage::attack_trail = 0;
    }
    if (TObjEneMe3ShinowaMirage::breakup_model != 0) {
        delete TObjEneMe3ShinowaMirage::breakup_model;
        TObjEneMe3ShinowaMirage::breakup_model = 0;
    }
    if (TObjEneMe3ShinowaMirage::alternate_texture_list.textures != 0) {
        delete[] TObjEneMe3ShinowaMirage::alternate_texture_list.textures;
        TObjEneMe3ShinowaMirage::alternate_texture_list.textures = 0;
    }
    if (TObjEneMe3ShinowaMirage::bml_resource != 0) {
        delete TObjEneMe3ShinowaMirage::bml_resource;
        TObjEneMe3ShinowaMirage::bml_resource = 0;
    }
}

void TObjEneMe3ShinowaMirage::set_slot_min_clamped_value(s32 slot, f32 speed) {
    if (speed < 0.1f) {
        speed = 0.1f;
    }
    shinowa_mirage_motion_param_table[slot].speed = speed;
}

TObjEneMe3Shinowa::TObjEneMe3Shinowa(TObject *parent) : TObjEneDD_ST(parent) {
    m_name = me3_shinowa_name;
}

#pragma push
#pragma opt_propagation off

void TObjEneMe3Shinowa::init_enemy() {
    init_position_vectors();
    select_gold_or_normal_variant();
    model = TObjEneMe3ShinowaMirage::bml_resource->models->model;
    init_model(shinowa_mirage_model_init_data, 1);
    motion_flags = 0;
    set_action_table(shinowa_mirage_motion_param_table);
    set_motion_list(TObjEneMe3ShinowaMirage::bml_resource->motions);
    requested_action = 0;
    set_animation(requested_action);
    set_requested_action(requested_action);
    reset_hp(TObjEneMe3ShinowaMirage::base_params_by_variant[kind_index],
             TObjEneMe3ShinowaMirage::attack_params_by_variant[kind_index],
             TObjEneMe3ShinowaMirage::resistance_params_by_variant[kind_index]);
    add_machine_attribute();
    movementParameters = &TObjEneMe3ShinowaMirage::init_params;
    wall_reach = 10.0f;
    enemy_init_acquire_period(30);
    enemy_init_validate_period(30);
    behavior_flags = 0;
    body_y = position.y;
    body_offset_y = 0.0f;
    material_color = 0;
    attack_count = 0;
    mirage_index = 0;
    normal_evp = evp;
    attack_traces[0] = TAttackTraceStrip::create((u32)0xFF0000FF, (u32)0xA08000A0);
    attack_traces[1] = TAttackTraceStrip::create((u32)0xFF0000FF, (u32)0xA08000A0);
    fade.reset_obstruction_fade();
    state_step = 0;
    state_timer = 0;
    target_angle = 0;
    move_speed = 0.0f;
    state_value = 0.0f;
    start_position.x = 0.0f;
    start_position.y = 0.0f;
    start_position.z = 0.0f;
    particle_emitters[0] = NULL;
    particle_emitters[1] = NULL;
}

#pragma pop

TObjEneMe3Shinowa::~TObjEneMe3Shinowa() {
    attack_traces[1]->queue_destruction();
    attack_traces[1] = NULL;
    attack_traces[0]->queue_destruction();
    attack_traces[0] = NULL;
    if (particle_emitters[0] != NULL) {
        particle_emitters[0]->queue_destruction();
        particle_emitters[0] = NULL;
    }
    if (particle_emitters[1] != NULL) {
        particle_emitters[1]->queue_destruction();
        particle_emitters[1] = NULL;
    }
    free_collision_body_parts(this);
}

void TObjEneMe3Shinowa::run_task() {
    if (check_demo_mode()) {
        update_mirage();
        return;
    }
    if (update_status_effects() != 4) {
        update_action_state();
    }
    copy_position_vector();
    submit_default_cursor_candidate();
    render_minimap_dot();
}

void TObjEneMe3Shinowa::refresh_target() {}

void TObjEneMe3Shinowa::run_death_reaction() {
    if (mode != SHINOWA_MODE_BREAK_APART) {
        transition_enemy_state(SHINOWA_MODE_BREAK_APART);
    }
}

void TObjEneMe3Shinowa::run_hit_reaction() {
    if (TObjEneDD::check_v2_mode()) {
        clear_attack_receipts();
        return;
    }
    if (behavior_flags & 1) {
        clear_attack_receipts();
        return;
    }
    if ((s16)mode != SHINOWA_MODE_DAMAGE) {
        transition_enemy_state(SHINOWA_MODE_DAMAGE);
    }
}

void TObjEneMe3Shinowa::run_miss_reaction() {}

void TObjEneMe3Shinowa::copy_position_vector() {
    VecCopy(&center, &body_center);
}

void TObjEneMe3Shinowa::update_body_colliders() {
    bodies->offset.y = body_offset_y + (body_center.y - position.y);
}

void TObjEneMe3Shinowa::demo_stub() {}

f32 TObjEneMe3Shinowa::get_node_world_y() {
    Vec v;
    NJS_OBJECT *node;
    v.x = 0.0f;
    v.y = 0.0f;
    v.z = 0.0f;
    push_matrix_from(identity_matrix);
    bind_motion_context((NJS_MOTION *)this->current_motion, this->frame);
    node = this->model;
    compose_motion_node_matrix(node);
    compose_motion_node_matrix(node->child);
    matrix_mult_vec(0, &v, &v);
    pop_matrix();
    return v.y;
}

s32 TObjEneMe3Shinowa::check_body_collision_at(s32 angle, f32 length) {
    length *= 0.5f;
    CollisionBody *body = bodies;
    s32 res;
    s32 a = rotation.y;
    s32 b = body->flags;
    body->offset.x = 0.0f;
    body->offset.z = length;
    body->radius = length;
    body->half_width = 8.0f;
    body->shape = COLLISION_SHAPE_BOX;
    body->flags = COLLISION_BODY_ENABLED | COLLISION_BODY_NO_RESPONSE_PLAYER | COLLISION_BODY_NO_RESPONSE_ENEMY |
                  COLLISION_BODY_NO_RESPONSE_OBJECT | COLLISION_BODY_NO_RESPONSE_ATTACK | COLLISION_BODY_ENEMY;
    rotation.y = angle;
    check_enemy_body_collisions(this);
    res = (body->flags &
           (COLLISION_BODY_TOUCHES_PLAYER | COLLISION_BODY_TOUCHES_ENEMY | COLLISION_BODY_TOUCHES_OBJECT)) != 0;
    copy_collision_body(body, shinowa_mirage_model_init_data);
    body->flags = b;
    rotation.y = a;
    return res;
}

s32 TObjEneMe3Shinowa::check_in_range(f32) {
    f32 facing;

    if (destination_distance > 25.0f) {
        return 0;
    }
    facing = destination_direction.z * cos_table_lookup(rotation.y);
    facing = __fmadds(destination_direction.x, sin_table_lookup(rotation.y), facing);
    if (facing < cos_table_lookup(0x1E00)) {
        return 0;
    }
    return 1;
}

void TObjEneMe3Shinowa::apply_sword_hits() {
    s32 late_hit;
    late_hit = is_passing_frame(19.0f);
    if (is_passing_frame(9.0f) || (late_hit != 0)) {
        if (enemy_check_target_valid() != 0) {
            if (current_target->select_melee_contact_body(this, 1.0f) != 0) {
                current_target->receive_physical_attack(this, 1.0f);
                current_target->apply_knockback_from_attacker(this, 3.0f);
                if ((late_hit != 0) && (random_ratio() <= 0.1666f)) {
                    TObjEneDD::inflict_confusion(this, current_target);
                }
            }
        }
        play_sound_effect(remap_sound_for_area(0x4003AD13), &position, 0, 0);
    }
}

void TObjEneMe3Shinowa::update_player_state_default() {
    if (!(behavior_flags & 0x80000)) {
        Vec stack = shinowa_shadow_scale;
        draw_ground_shadow(&stack, 0);
    }
}

s32 TObjEneMe3Shinowa::can_hit_same_target() {
    s16 mine;
    u8 ret;
    s16 theirs;
    ret = 0;
    if (!(behavior_flags & 0x10000)) {
        if (destination_distance > 100.0f && destination_distance < 150.0f) {
            mine = (s32)get_room();
            theirs = current_target->get_room();
            if (theirs == mine && check_body_collision_at(rotation.y, destination_distance - 20.0f) == 0) {
                ret = 1;
            }
        }
    }
    return ret;
}

void TObjEneMe3Shinowa::select_next_attack_state() {}

void TObjEneMe3Shinowa::halve_evp() {
    this->behavior_flags |= 0x10;
    this->evp = (s16)((s16)this->normal_evp / 2);
}

void TObjEneMe3ShinowaReal::consume_spawn_request() {
    behavior_flags &= 0xFFFFFFEF;
    evp = (s16)normal_evp;
}

s32 TObjEneMe3Shinowa::update_effect() {
    s16 cur_mode;

    cur_mode = mode;
    if (cur_mode == SHINOWA_MODE_FADE_APPEAR || cur_mode == SHINOWA_MODE_VANISH || (behavior_flags & 0x80000)) {
        fade.set_flags_and_apply_damage_color();
    }
    return 0;
}

void TObjEneMe3Shinowa::dispatch_if_active() {
    s16 cur_mode;

    cur_mode = mode;
    if (cur_mode == SHINOWA_MODE_FADE_APPEAR || cur_mode == SHINOWA_MODE_VANISH || (behavior_flags & 0x80000)) {
        fade.clear_flag_and_notify();
    }
}

void TObjEneMe3Shinowa::on_target_lost() {}

void TObjEneMe3Shinowa::apply_effect_pair() {
    Vec edge[2];
    Vec *entry;
    Vec *src;

    push_matrix();
    set_matrix_identity(0);
    post_translate_matrix(&position.x);
    rotate_matrix_y(0, rotation.y);
    entry = TObjEneMe3ShinowaMirage::sword_trail_a->lookup(frame);
    if (entry != NULL) {
        matrix_mult_vec_array(NULL, entry, edge, 2);
        attack_traces[0]->add_segment(&edge[0], &edge[1]);
    }
    src = TObjEneMe3ShinowaMirage::sword_trail_b->lookup(frame);
    if (src != NULL) {
        matrix_mult_vec_array(NULL, src, edge, 2);
        attack_traces[1]->add_segment(&edge[0], &edge[1]);
    }
    pop_matrix();
}

void TObjEneMe3Shinowa::update_by_distance() {
    f32 lim = 30.0f;
    if ((body_y - position.y) > lim) {
        set_colliders_contact_high();
        return;
    }
    set_colliders_contact_low();
}

void TObjEneMe3Shinowa::check_collisions() {
    update_body_colliders();
    check_object_collisions();
    check_enemy_body_collisions(this);
}

s32 TObjEneMe3Shinowa::is_mirage_enabled() {
    return parameters[0] < 1.0f;
}

s32 TObjEneMe3Shinowa::acquire_target(f32 range) {
    return select_and_apply_target(range);
}

s32 TObjEneMe3Shinowa::is_gold_enabled() {
    return parameters[1] >= 1.0f;
}

void TObjEneMe3Shinowa::select_gold_or_normal_variant() {
    if (is_gold_enabled()) {
        texlist = &TObjEneMe3ShinowaMirage::alternate_texture_list;
        initialize_enemy_state(RT_INDEX_SINOW_GOLD);
        kind_index = 1;
        return;
    }
    texlist = TObjEneMe3ShinowaMirage::bml_resource->models->texlist;
    initialize_enemy_state(RT_INDEX_SINOW_BEAT);
    kind_index = 0;
}

void TObjEneMe3Shinowa::cast_resta() {
    s32 f =
        TObjEneDD::clamp_frame_index(TObjEneMe3ShinowaMirage::mirage_info_table[this->kind_index]->support_tech_level);
    TTecResta::create(this, &this->position, f);
}

void TObjEneMe3Shinowa::dispatch_action(u32 state, s32 reason) {
    switch (state) {
    case SHINOWA_MODE_RESET:
        action(reason);
        return;
    case SHINOWA_MODE_FADE_APPEAR:
        state_fade_appear(reason);
        return;
    case SHINOWA_MODE_T_WAIT:
        state_t_wait(reason);
        return;
    case SHINOWA_MODE_DROP_APPEAR:
        state_drop_appear(reason);
        return;
    case SHINOWA_MODE_CHASE_TARGET:
        state_chase_target(reason);
        return;
    case SHINOWA_MODE_F_ATTACK:
        state_f_attack(reason);
        return;
    case SHINOWA_MODE_SWORD_ATTACK:
        state_sword_attack(reason);
        return;
    case SHINOWA_MODE_BACKSTEP:
        state_backstep(reason);
        return;
    case SHINOWA_MODE_SCATTER:
        state_scatter(reason);
        return;
    case SHINOWA_MODE_WAIT:
        state_wait(reason);
        return;
    case SHINOWA_MODE_VANISH:
        state_vanish(reason);
        return;
    case SHINOWA_MODE_CAST_SUPPORT:
        state_cast_support(reason);
        return;
    case SHINOWA_MODE_DAMAGE:
        state_damage(reason);
        return;
    case SHINOWA_MODE_BREAK_APART:
        state_break_apart(reason);
        return;
    case SHINOWA_MODE_SPLIT_MIRAGES:
        state_split_mirages(reason);
        return;
    case SHINOWA_MODE_FADE_OUT:
        state_fade_out(reason);
        return;
    case SHINOWA_MODE_TOGGLE_CLOAK:
        state_toggle_cloak(reason);
    default:
        return;
    }
}

void TObjEneMe3Shinowa::action(s32 mode) {
    switch (mode) {
    case ENEMY_STATE_ENTER:
        requested_action = 1;
        set_next_mode(SHINOWA_MODE_FADE_APPEAR);
        set_intangible();
        behavior_flags |= 2;
        behavior_flags &= 0xFFFFFFFE;
        if (TObjEneDD::check_v2_mode()) {
            behavior_flags &= 0xFFFCFFFF;
        }
        state_step = 0;
        VecCopy(&position, &home_position);
        VecCopy(&prev_position, &home_position);
        VecCopy(&body_center, &home_position);
        body_y = position.y;
        if (!(behavior_flags & 0x1000)) {
            material_color = 0;
        }
        attack_count = 0;
        return;
    case ENEMY_STATE_DECIDE:
        if (state_step > 5) {
            transition_enemy_state(SHINOWA_MODE_FADE_APPEAR);
        }
    case ENEMY_STATE_LEAVE:
        return;
    case ENEMY_STATE_UPDATE:
        state_step += 1;
        if (state_step == 1) {
            body_y = position.y;
            update_ground_contact();
            body_offset_y = body_y - position.y;
        }
        break;
    }
}

void TObjEneMe3Shinowa::state_fade_appear(s32 reason) {
    Vec pos;
    f32 y;
    switch (reason) {
    case ENEMY_STATE_ENTER:
        requested_action = 1;
        set_next_mode(SHINOWA_MODE_RESET);
        set_intangible();
        behavior_flags &= 0xFFFFFFFC;
        fade.start_fade_in();
        VecCopy(&pos, &position);
        y = body_y;
        pos.y = y - 20.0f;
        play_appear_effects(&pos);
        return;
    case ENEMY_STATE_DECIDE:
        if (fade.advance_toward_max() != 0) {
            transition_enemy_state(SHINOWA_MODE_T_WAIT);
        }
    case ENEMY_STATE_LEAVE:
    case ENEMY_STATE_UPDATE:
        return;
    }
}

void TObjEneMe3Shinowa::state_t_wait(s32 reason) {
    s32 step;
    s32 ene_dd_st;
    switch (reason) {
    case ENEMY_STATE_ENTER:
        this->requested_action = 0;
        this->set_next_mode(SHINOWA_MODE_DROP_APPEAR);
        this->set_intangible();
        this->behavior_flags &= 0xFFFFFFFC;
        this->state_step = 0;
        this->state_timer = 0;
        return;
    case ENEMY_STATE_DECIDE:
        if (this->state_step > 30) {
            this->transition_enemy_state(SHINOWA_MODE_DROP_APPEAR);
        }
        return;
    case ENEMY_STATE_UPDATE:
        this->advance_animation();
        step = this->state_step;
        if (step == 0) {
            if (this->update_linked_position(200.0f) != 0) {
                static const u32 color_mask = 0xFFFF00FF;
                this->state_step = 1;
                if (!(this->behavior_flags & 0x1000)) {
                    this->material_color = 0x1C00FFFF;
                }
                this->material_color &= color_mask;
                this->state_timer = 0;
            }
        } else {
            this->state_step = (step + 1);
            this->state_timer += 16;
            if (this->state_timer > 0xFF) {
                this->state_timer = 0xFF;
            }
            ene_dd_st = this->state_timer;
            this->material_color = (ene_dd_st << 24) | (this->material_color & 0x00FFFFFF);
            if (enemy_validate_retained_target() == 0) {
                this->state_step = 0;
                if (!(this->behavior_flags & 0x1000)) {
                    this->material_color = 0;
                }
            }
        }
        this->update_ground_contact();
        update_by_distance();
        this->check_collisions();
        this->body_offset_y = this->body_y - this->position.y;
        return;
    case ENEMY_STATE_LEAVE:
        if (!(this->behavior_flags & 0x1000)) {
            this->material_color = 0x1C00FFFF;
        }
        this->body_offset_y = 0.0f;
        break;
    }
}

void TObjEneMe3Shinowa::state_drop_appear(s32 reason) {
    f32 new_node_y;
    f32 node_world_y;

    switch (reason) {
    case ENEMY_STATE_ENTER:
        this->requested_action = 1;
        this->set_next_mode(SHINOWA_MODE_WAIT);
        this->clear_intangible();
        this->behavior_flags &= 0xFFFFFFFD;
        this->behavior_flags |= 1;
        this->state_step = SHINOWA_DROP_APPEAR_STEP_START;
        this->move_speed = 0.0f;
        if (this->enemy_has_live_target() != 0) {
            this->enemy_copy_target_destination();
            this->update_velocity();
            this->target_angle =
                (s32)(RADIANS_TO_ANGLE * atan2_float(this->destination_direction.x, this->destination_direction.z));
            return;
        }
        this->target_angle = (s32)this->rotation.y;
        return;
    case ENEMY_STATE_DECIDE:
        if (this->state_step == SHINOWA_DROP_APPEAR_STEP_DONE) {
            this->transition_enemy_state(SHINOWA_MODE_WAIT);
        }
        return;
    case ENEMY_STATE_UPDATE:
        switch (this->state_step) {
        case SHINOWA_DROP_APPEAR_STEP_START:
            node_world_y = this->get_node_world_y();
            this->advance_animation();
            this->state_value = this->get_node_world_y();
            this->body_y = this->body_y + (node_world_y - this->state_value);
            this->rotation.y += ANGLE_DEGREES(180);
            this->state_step = SHINOWA_DROP_APPEAR_STEP_FALL;
            this->body_offset_y = this->body_y - this->position.y;
            break;
        case SHINOWA_DROP_APPEAR_STEP_FALL:
            this->advance_animation();
            if (this->frame > 29.0f) {
                this->frame = 29.0f;
            }
            this->rotation.y = approach_angle_limited(this->rotation.y, this->target_angle, 0x800);
            this->move_speed = (f32)(this->move_speed - 0.3f);
            if (this->move_speed < -5.0f) {
                this->move_speed = -5.0f;
            }
            this->body_y = this->body_y + this->move_speed;
            new_node_y = this->get_node_world_y();
            this->body_y = this->body_y - (new_node_y - this->state_value);
            this->state_value = new_node_y;
            if (this->body_y < this->position.y) {
                this->body_y = this->position.y;
                this->state_step = SHINOWA_DROP_APPEAR_STEP_LAND;
                play_sound_effect(this->remap_sound_for_area(0x4003AD12), &this->position, 0, 0);
                spawn_particle_effect(&this->position, 243);
            }
            break;
        case SHINOWA_DROP_APPEAR_STEP_LAND:
            if (this->test_motion_held()) {
                this->requested_action = 8;
                this->state_step = SHINOWA_DROP_APPEAR_STEP_DONE;
                this->body_y = this->position.y;
                this->body_offset_y = 0.0f;
            }
            this->advance_animation();
            break;
        }
        this->update_ground_contact();
        update_by_distance();
        this->check_collisions();
        this->body_offset_y = this->body_y - this->position.y;
        return;
    case ENEMY_STATE_LEAVE:
        this->behavior_flags &= 0xFFFFFFFE;
        this->body_offset_y = 0.0f;
        break;
    }
}

void TObjEneMe3Shinowa::state_chase_target(s32 mode) {
    switch (mode) {
    case ENEMY_STATE_ENTER:
        requested_action = 9;
        set_next_mode(SHINOWA_MODE_CHASE_TARGET);
        clear_intangible();
        behavior_flags &= 0xFFFFFFFC;
        destination_distance = 300.0f;
        if (behavior_flags & 0x10) {
            move_speed = (f32)TObjEneMe3ShinowaMirage::mirage_info_table[kind_index]->weakened_walk_speed;
        } else {
            move_speed = (f32)TObjEneMe3ShinowaMirage::mirage_info_table[kind_index]->walk_speed;
        }
        state_value = 0.0f;
        return;
    case ENEMY_STATE_DECIDE:
        if (current_target == NULL) {
            on_target_lost();
            transition_enemy_state(SHINOWA_MODE_WAIT);
        } else if (check_in_range(state_value)) {
            transition_enemy_state(SHINOWA_MODE_SWORD_ATTACK);
        } else if (can_hit_same_target() != 0) {
            transition_enemy_state(SHINOWA_MODE_F_ATTACK);
        }
        break;
    case ENEMY_STATE_LEAVE:
        break;
    case ENEMY_STATE_UPDATE:
        advance_animation();
        if (update_linked_position(200.0f) != 0) {
            enemy_copy_target_destination();
            update_velocity();
            state_value = (f32)__fmadds(destination_direction.x, sin_table_lookup(rotation.y),
                                        destination_direction.z * cos_table_lookup(rotation.y));
            if (state_value < cos_table_lookup(0x1000)) {
                turn_toward_target_direction(1280);
                update_ground_contact();
            } else {
                enemy_turn_and_move_on_ground(1280, move_speed);
            }
            check_collisions();
        }
        break;
    }
}

void TObjEneMe3Shinowa::state_f_attack(s32 reason) {
    Vec trail[2];
    Vec v;
    f32 d;
    s32 angle;
    Vec *entry;
    switch (reason) {
    case ENEMY_STATE_ENTER:
        this->requested_action = 5;
        this->set_next_mode(SHINOWA_MODE_CHASE_TARGET);
        this->clear_intangible();
        this->behavior_flags &= ~3;
        this->behavior_flags |= 0x10000;
        this->state_step = SHINOWA_F_ATTACK_STEP_BLEND_IN;
        this->move_speed = 0.0f;
        this->attack_traces[0]->clear_segments();
        this->set_active();
        break;
    case ENEMY_STATE_DECIDE:
        if (this->state_step == SHINOWA_F_ATTACK_STEP_CANCEL || this->test_motion_held()) {
            if (this->update_ground_contact() == 0U) {
                this->transition_enemy_state(SHINOWA_MODE_VANISH);
            } else {
                this->transition_enemy_state(SHINOWA_MODE_CHASE_TARGET);
            }
        }
        break;
    case ENEMY_STATE_UPDATE:
        switch (this->state_step) {
        case SHINOWA_F_ATTACK_STEP_BLEND_IN:
            this->advance_animation();
            if (this->motion_flags & MOTION_BLEND_DONE) {
                this->state_step = SHINOWA_F_ATTACK_STEP_TURN;
            }
            this->update_ground_contact();
            this->check_collisions();
            break;
        case SHINOWA_F_ATTACK_STEP_TURN:
            this->advance_animation();
            if (validate_target() != 0) {
                this->enemy_copy_target_destination();
                this->update_velocity();
                angle =
                    (s32)(RADIANS_TO_ANGLE * atan2_float(this->destination_direction.x, this->destination_direction.z));
            } else {
                angle = this->rotation.y;
            }
            this->rotation.y = approach_angle_limited(this->rotation.y, angle, 0x1000);
            if (this->is_passing_frame(10.0f)) {
                this->state_step = SHINOWA_F_ATTACK_STEP_CHECK_PATH;
            }
            this->update_ground_contact();
            this->check_collisions();
            break;
        case SHINOWA_F_ATTACK_STEP_CHECK_PATH:
            this->advance_animation();
            if (validate_target() != 0) {
                this->enemy_copy_target_destination();
                this->update_velocity();
            }
            if (this->frame + this->play_speed >= 14.0f) {
                if (this->check_body_collision_at(this->rotation.y, this->destination_distance - 20.0f) != 0) {
                    this->state_step = SHINOWA_F_ATTACK_STEP_CANCEL;
                } else {
                    d = this->destination_distance - 20.0f;
                    VecCopy(&v, &this->position);
                    v.x = __fmadds(this->destination_direction.x, d, v.x);
                    v.y += 20.0f;
                    v.z = __fmadds(this->destination_direction.z, d, v.z);
                    if (csnVecterUnder(&v, 0x15) != 0U) {
                        this->state_step = SHINOWA_F_ATTACK_STEP_LEAP;
                        this->state_value = (this->destination_distance - 20.0f) / 12.857143f;
                        this->set_invulnerable();
                        play_sound_effect(this->remap_sound_for_area(0x4003AD11), &this->position, 0, 0);
                    } else {
                        this->state_step = SHINOWA_F_ATTACK_STEP_CANCEL;
                    }
                }
            }
            this->update_ground_contact();
            this->check_collisions();
            break;
        case SHINOWA_F_ATTACK_STEP_LEAP:
            this->advance_animation();
            if (this->frame + this->play_speed >= 23.0f) {
                this->state_step = SHINOWA_F_ATTACK_STEP_LAND;
                this->clear_invulnerable();
                play_sound_effect(this->remap_sound_for_area(0x4003AD12), &this->position, 0, 0);
                spawn_particle_effect(&this->position, 243);
            }
            this->move_with_wall_slide_commit(this->destination_direction.x, this->destination_direction.z,
                                              this->state_value);
            this->update_body_colliders();
            break;
        case SHINOWA_F_ATTACK_STEP_LAND:
            this->advance_animation();
            if (this->is_passing_frame(25.0f)) {
                if (this->enemy_check_target_valid() != 0) {
                    if (this->current_target->select_melee_contact_body(this, 1.0f) != 0) {
                        this->current_target->receive_physical_attack(this, 1.0f);
                        this->current_target->apply_knockback_from_attacker(this, 3.0f);
                    }
                }
                play_sound_effect(this->remap_sound_for_area(0x4003AD13), &this->position, 0, 0);
            }
            this->state_value *= 0.85f;
            this->move_with_wall_slide_on_ground(this->destination_direction.x, this->destination_direction.z,
                                                 this->state_value);
            this->check_collisions();
            break;
        }
        if (this->state_step != SHINOWA_F_ATTACK_STEP_BLEND_IN) {
            entry = TObjEneMe3ShinowaMirage::attack_trail->lookup(this->frame);
            if (entry != NULL) {
                push_matrix();
                set_matrix_identity(0);
                post_translate_matrix(&this->position.x);
                rotate_matrix_y(0, this->rotation.y);
                matrix_mult_vec_array(NULL, entry, trail, 2);
                pop_matrix();
                this->attack_traces[0]->add_segment(&trail[0], &trail[1]);
            }
        }
        break;
    case ENEMY_STATE_LEAVE:
        this->body_y = this->position.y;
        this->body_offset_y = 0.0f;
        this->clear_invulnerable();
        this->clear_active_flags();
        break;
    }
}

void TObjEneMe3Shinowa::state_sword_attack(s32 reason) {
    s32 angle;
    TObjEneMe3ShinowaParams *info;
    switch (reason) {
    case ENEMY_STATE_ENTER:
        this->requested_action = 6;
        this->set_next_mode(SHINOWA_MODE_SWORD_ATTACK);
        this->clear_intangible();
        this->behavior_flags &= ~3;
        this->behavior_flags |= 0x10000;
        this->state_step = SHINOWA_SWORD_ATTACK_STEP_SWING;
        this->state_timer = 0;
        this->attack_traces[0]->clear_segments();
        this->attack_traces[1]->clear_segments();
        break;
    case ENEMY_STATE_DECIDE:
        if (this->test_motion_held()) {
            this->select_next_attack_state();
        }
        break;
    case ENEMY_STATE_LEAVE:
        break;
    case ENEMY_STATE_UPDATE:
        this->advance_animation();
        switch (this->state_step) {
        case SHINOWA_SWORD_ATTACK_STEP_SWING:
            this->apply_sword_hits();
            if (this->frame < 20.0f) {
                if (validate_target() != 0) {
                    this->enemy_copy_target_destination();
                    this->update_velocity();
                    angle = (s32)(RADIANS_TO_ANGLE *
                                  atan2_float(this->destination_direction.x, this->destination_direction.z));
                } else {
                    angle = this->rotation.y;
                }
                this->rotation.y = approach_angle_limited(this->rotation.y, angle, 0x300);
                this->destination_direction.x = sin_table_lookup(this->rotation.y);
                this->destination_direction.z = cos_table_lookup(this->rotation.y);
            }
            this->apply_effect_pair();
            if (this->frame >= 0.0f && this->frame <= 5.0f) {
                info = TObjEneMe3ShinowaMirage::mirage_info_table[this->kind_index];
                move_to_shot_position(this->destination_direction.x, this->destination_direction.z, info->dist);
            } else {
                this->update_ground_contact();
            }
            if (this->frame >= 25.0f) {
                this->frame = 25.0f;
                this->state_step = SHINOWA_SWORD_ATTACK_STEP_HOLD;
            }
            break;
        case SHINOWA_SWORD_ATTACK_STEP_HOLD:
            this->state_timer++;
            if (this->state_timer <= TObjEneMe3ShinowaMirage::mirage_info_table[this->kind_index]->sword_hold_frames) {
                this->frame = 25.0f;
            }
            this->update_ground_contact();
            break;
        }
        this->check_collisions();
        break;
    }
}

void TObjEneMe3Shinowa::state_backstep(s32 reason) {
    switch (reason) {
    case ENEMY_STATE_ENTER:
        this->requested_action = 2;
        this->set_next_mode(SHINOWA_MODE_BACKSTEP);
        this->clear_intangible();
        this->behavior_flags &= ~3;
        this->attack_count = 0;
        this->state_step = SHINOWA_BACKSTEP_STEP_DONE;
        if (this->acquire_target(200.0f) != 0) {
            this->enemy_copy_target_destination();
            this->update_velocity();
            this->target_angle =
                (s32)(RADIANS_TO_ANGLE * atan2_float(this->destination_direction.x, this->destination_direction.z));
            if (this->check_body_collision_at(this->target_angle + ANGLE_DEGREES(180), 80.0f) == 0) {
                this->destination_direction.x *= -1.0f;
                this->destination_direction.z *= -1.0f;
                this->state_step = SHINOWA_BACKSTEP_STEP_TURN;
                this->move_speed = 7.111111f;
            }
        }
        this->set_active();
        return;
    case ENEMY_STATE_DECIDE:
        if (this->state_step == SHINOWA_BACKSTEP_STEP_DONE) {
            if (this->is_gold_enabled()) {
                this->transition_enemy_state(SHINOWA_MODE_CAST_SUPPORT);
            } else if ((this->behavior_flags & 0x20000) || !this->is_mirage_enabled()) {
                this->behavior_flags &= ~0x30000;
                if (TObjEneDD::check_v2_mode() && !this->is_mirage_enabled()) {
                    this->transition_enemy_state(SHINOWA_MODE_TOGGLE_CLOAK);
                } else {
                    this->transition_enemy_state(SHINOWA_MODE_CHASE_TARGET);
                }
            } else {
                this->behavior_flags |= 0x20000;
                this->transition_enemy_state(SHINOWA_MODE_SPLIT_MIRAGES);
            }
        }
        break;
    case ENEMY_STATE_UPDATE:
        this->advance_animation();
        switch (this->state_step) {
        case SHINOWA_BACKSTEP_STEP_TURN:
            this->rotation.y = approach_angle_limited(this->rotation.y, this->target_angle, ANGLE_DEGREES(70));
            if (this->frame + this->play_speed >= 15.0f) {
                this->state_step = SHINOWA_BACKSTEP_STEP_JUMP;
                this->set_invulnerable();
                play_sound_effect(this->remap_sound_for_area(0x4003AD11), &this->position, 0, 0);
            }
            this->update_ground_contact();
            this->check_collisions();
            return;
        case SHINOWA_BACKSTEP_STEP_JUMP:
            if (this->frame + this->play_speed >= 24.0f) {
                this->state_step = SHINOWA_BACKSTEP_STEP_LAND;
                this->clear_invulnerable();
                play_sound_effect(this->remap_sound_for_area(0x4003AD12), &this->position, 0, 0);
                spawn_particle_effect(&this->position, 243);
            }
            this->move_clamped_on_ground(this->destination_direction.x, this->destination_direction.z,
                                         this->move_speed);
            this->update_body_colliders();
            return;
        case SHINOWA_BACKSTEP_STEP_LAND:
            if (this->test_motion_held()) {
                this->state_step = SHINOWA_BACKSTEP_STEP_DONE;
            }
            this->update_ground_contact();
            this->check_collisions();
            return;
        }
        break;
    case ENEMY_STATE_LEAVE:
        this->clear_invulnerable();
        this->clear_active_flags();
        break;
    }
}

void TObjEneMe3Shinowa::state_scatter(s32 reason) {
    Vec save_pos;
    Vec save_center;
    Vec dest;
    Angle3 rot;
    f32 v;
    Vec *home = &this->start_position;

    switch (reason) {
    case ENEMY_STATE_ENTER: {
        this->behavior_flags &= ~3;
        this->clear_intangible();
        this->disable_body_collision();
        this->state_step = 0;
        this->state_timer = 0;
        this->move_speed = 1.0f;
        this->wall_reach = 30.0f;
        this->target_angle = ((this->mirage_index - (s32)floor_to_float(2.5f)) * ANGLE_DEGREES(72)) / 40;
        VecCopy(home, &this->position);
        this->particle_emitters[0] = NULL;
        this->particle_emitters[1] = NULL;
        this->set_active();
        break;
    }
    case ENEMY_STATE_DECIDE: {
        if (this->state_step >= 40) {
            halve_evp();
            s32 r = TObjEneDD::collect_target_candidates(this, 40000.0f);
            if (r > 0) {
                enemy_set_target_id(enemy_target_candidate_table[r - 1].id);
                this->transition_enemy_state(SHINOWA_MODE_CHASE_TARGET);
            } else {
                this->transition_enemy_state(SHINOWA_MODE_WAIT);
            }
        }
        break;
    }
    case ENEMY_STATE_UPDATE:
        this->advance_animation();
        this->state_step++;
        if (is_target_unobstructed_from(this->current_target) != 0) {
            if ((s16)this->get_room() == (s16)this->current_target->get_room()) {
                this->enemy_copy_target_destination();
            }
        }
        this->update_velocity();
        rotate_xz_pair_by_angle(&this->destination_direction.x, &this->destination_direction.z, this->target_angle);
        v = this->destination_distance;
        if (v > 80.0f) {
            v -= 3.0f;
            if (v < 80.0f) {
                v = 80.0f;
            }
        } else if (v < 80.0f) {
            v += 3.0f;
            if (v > 80.0f) {
                v = 80.0f;
            }
        }
        VecCopy(&save_pos, &this->position);
        VecCopy(&save_center, &this->body_center);
        VecCopy(&this->position, &this->destination);
        VecCopy(&this->body_center, &this->position);
        this->body_center.y += 20.0f;
        v *= this->move_speed;
        calc_wall_clamped_destination(&dest, -this->destination_direction.x, -this->destination_direction.z, v);
        if (this->update_actor_ground_y_at(&dest) == 0) {
            this->move_speed *= 0.8f;
            VecCopy(&this->position, &save_pos);
            VecCopy(&this->body_center, &save_center);
        } else {
            this->move_speed = 1.0f;
            VecCopy(&this->position, &save_pos);
            VecCopy(&this->body_center, &save_center);
            subtract_vector(&dest, &this->position);
            f32 len = normalize_vector_xz(&dest);
            this->move_clamped_on_ground(dest.x, dest.z, len);
        }
        this->rotation.y =
            (s32)(RADIANS_TO_ANGLE * atan2_float(this->destination_direction.x, this->destination_direction.z));
        if (this->target_angle != 0) {
            rot.x = 0;
            if (this->target_angle > 0) {
                rot.y = this->rotation.y;
            } else {
                rot.y = this->rotation.y - ANGLE_DEGREES(180);
            }
            rot.z = -ANGLE_DEGREES(90);
            if (this->particle_emitters[0] == NULL) {
                this->particle_emitters[0] = (TParticleCtrl *)create_particle_emitter(&this->position, 277);
                if (this->particle_emitters[0] != NULL) {
                    this->particle_emitters[0]->enable();
                    this->particle_emitters[0]->set_flags(2);
                }
            } else {
                this->particle_emitters[0]->set_direction(&rot);
                this->particle_emitters[0]->set_position(&this->position);
            }
            if (this->particle_emitters[1] == NULL) {
                this->particle_emitters[1] = (TParticleCtrl *)create_particle_emitter(&this->position, 278);
                if (this->particle_emitters[1] != NULL) {
                    this->particle_emitters[1]->enable();
                    this->particle_emitters[1]->set_flags(2);
                }
            } else {
                this->particle_emitters[1]->set_direction(&rot);
                this->particle_emitters[1]->set_position(&this->position);
            }
        }
        this->update_body_colliders();
        break;
    case ENEMY_STATE_LEAVE:
        this->enable_body_collision();
        this->wall_reach = 10.0f;
        if (this->particle_emitters[0] != NULL) {
            this->particle_emitters[0]->queue_destruction();
            this->particle_emitters[0] = NULL;
        }
        if (this->particle_emitters[1] != NULL) {
            this->particle_emitters[1]->queue_destruction();
            this->particle_emitters[1] = NULL;
        }
        this->clear_active_flags();
        break;
    }
}

void TObjEneMe3Shinowa::state_cast_support(s32 reason) {
    switch (reason) {
    case ENEMY_STATE_ENTER:
        requested_action = 7;
        set_next_mode(SHINOWA_MODE_CAST_SUPPORT);
        clear_intangible();
        behavior_flags &= ~3;
        state_step = SHINOWA_CAST_SUPPORT_STEP_CAST;
        state_timer = 0;
        break;
    case ENEMY_STATE_DECIDE:
        if (state_timer > TObjEneMe3ShinowaMirage::mirage_info_table[kind_index]->cast_duration) {
            transition_enemy_state(SHINOWA_MODE_CHASE_TARGET);
        }
        break;
    case ENEMY_STATE_LEAVE:
        break;
    case ENEMY_STATE_UPDATE:
        advance_animation();
        switch (state_step) {
        case SHINOWA_CAST_SUPPORT_STEP_CAST:
            if (test_motion_held()) {
                cast_resta();
                if (TObjEneDD::check_v2_mode()) {
                    state_step = SHINOWA_CAST_SUPPORT_STEP_SUPPORT;
                } else {
                    state_step = SHINOWA_CAST_SUPPORT_STEP_WAIT;
                }
                state_timer = 0;
            }
            break;
        case SHINOWA_CAST_SUPPORT_STEP_WAIT:
            state_timer++;
            break;
        case SHINOWA_CAST_SUPPORT_STEP_SUPPORT:
            state_timer++;
            if (state_timer == 5) {
                TTecSifta::create(this, &position,
                                  TObjEneDD::clamp_frame_index(
                                      TObjEneMe3ShinowaMirage::mirage_info_table[kind_index]->support_tech_level));
            } else if (state_timer == 10) {
                TTecDeband::create(this, &position,
                                   (s32)(TObjEneDD::clamp_frame_index(
                                       TObjEneMe3ShinowaMirage::mirage_info_table[kind_index]->support_tech_level)));
                state_step = SHINOWA_CAST_SUPPORT_STEP_WAIT;
                state_timer = 0;
            }
            break;
        }
        update_ground_contact();
        break;
    }
}

void TObjEneMe3Shinowa::state_wait(s32 reason) {
    switch (reason) {
    case ENEMY_STATE_ENTER:
        this->requested_action = 8;
        this->set_next_mode(SHINOWA_MODE_WAIT);
        this->behavior_flags &= ~3;
        this->set_intangible();
        this->attack_count = 0;
        this->state_step = 0;
        return;
    case ENEMY_STATE_DECIDE:
        if (this->update_linked_position(200.0f) != 0) {
            this->transition_enemy_state(SHINOWA_MODE_CHASE_TARGET);
        } else if (this->state_step >= 90) {
            this->transition_enemy_state(SHINOWA_MODE_VANISH);
        }
        return;
    case ENEMY_STATE_UPDATE:
        this->state_step++;
        this->advance_animation();
        this->update_ground_contact();
        break;
    case ENEMY_STATE_LEAVE:
        break;
    }
}

void TObjEneMe3Shinowa::state_vanish(s32 reason) {
    u32 flags;
    switch (reason) {
    case ENEMY_STATE_ENTER:
        this->requested_action = 7;
        this->set_next_mode(SHINOWA_MODE_CHASE_TARGET);
        this->set_intangible();
        this->behavior_flags &= ~3;
        flags = this->behavior_flags;
        if (flags & 0x80000) {
            this->behavior_flags = flags & ~0x80000;
            this->state_step = SHINOWA_VANISH_STEP_DONE;
            return;
        }
        this->fade.reset_color();
        this->state_step = SHINOWA_VANISH_STEP_FADE_OUT;
        return;
    case ENEMY_STATE_DECIDE:
        if (this->state_step == SHINOWA_VANISH_STEP_DONE) {
            this->transition_enemy_state(SHINOWA_MODE_RESET);
        }
    case ENEMY_STATE_LEAVE:
        return;
    case ENEMY_STATE_UPDATE:
        this->advance_animation();
        switch (this->state_step) {
        case SHINOWA_VANISH_STEP_MOTION_UNUSED:
            if (this->test_motion_held()) {
                this->state_step = SHINOWA_VANISH_STEP_FADE_OUT;
            }
            break;
        case SHINOWA_VANISH_STEP_FADE_OUT:
            if (this->fade.decay_value_toward_floor() != 0) {
                this->state_step = SHINOWA_VANISH_STEP_DONE;
            }
            break;
        }
        this->update_ground_contact();
        break;
    }
}

void TObjEneMe3Shinowa::state_damage(s32 reason) {
    Vec dir;
    f32 len;
    switch (reason) {
    case ENEMY_STATE_ENTER:
        this->requested_action = 3;
        this->advance_animation();
        this->set_active();
        break;
    case ENEMY_STATE_DECIDE:
        if (this->test_motion_held()) {
            this->transition_enemy_state(this->next_mode);
        }
        break;
    case ENEMY_STATE_UPDATE:
        this->advance_animation();
        VecCopy(&dir, &this->velocity);
        len = normalize_vector_xz(&dir);
        this->move_clamped_on_ground(dir.x, dir.z, len);
        this->velocity.x *= 0.8f;
        this->velocity.z *= 0.8f;
        this->check_collisions();
        break;
    case ENEMY_STATE_LEAVE:
        this->clear_attack_receipts();
        this->clear_active_flags();
        break;
    }
}

void TObjEneMe3Shinowa::state_break_apart(s32 reason) {
    Vec effect_pos;
    Vec pos;
    switch (reason) {
    case ENEMY_STATE_ENTER:
        requested_action = 4;
        refresh_and_send_entity_flags();
        disable_body_collision();
        behavior_flags &= ~3;
        state_step = SHINOWA_BREAK_APART_STEP_FALL_DOWN;
        break;
    case ENEMY_STATE_DECIDE:
    case ENEMY_STATE_LEAVE:
        break;
    case ENEMY_STATE_UPDATE:
        switch (state_step) {
        case SHINOWA_BREAK_APART_STEP_FALL_DOWN:
            advance_animation();
            if (is_passing_frame(13.0f) || is_passing_frame(25.0f)) {
                play_sound_effect(remap_sound_for_area(0x4003AD12), &position, 0, 0);
            }
            if (test_motion_held()) {
                state_step = SHINOWA_BREAK_APART_STEP_DELAY;
                state_timer = 0;
                effect_pos.x = 0.0f;
                effect_pos.y = 10.0f;
                effect_pos.z = 20.0f;
                rotate_y_and_translate(&effect_pos, &position, rotation.y);
                spawn_effect_f8(&effect_pos, 20);
            }
            break;
        case SHINOWA_BREAK_APART_STEP_DELAY:
            state_timer++;
            if (state_timer >= 20) {
                state_step = SHINOWA_BREAK_APART_STEP_DESTROY;
                behavior_flags |= 2;
                create_breakup_mdl(TObjEneMe3ShinowaMirage::breakup_model, &shinowa_mirage_breakup_params, texlist,
                                   &position, rotation.y);
                VecCopy(&pos, &position);
                pos.x = __fmadds(20.0f, sin_table_lookup(rotation.y), pos.x);
                pos.z = __fmadds(20.0f, cos_table_lookup(rotation.y), pos.z);
                trigger_dell_biter_events(&pos);
                play_sound_effect(remap_sound_for_area(0x4003AD16), &position, 0, 0);
            }
            update_ground_contact();
            break;
        case SHINOWA_BREAK_APART_STEP_DESTROY:
            queue_destruction();
            break;
        }
        break;
    }
}

void TObjEneMe3Shinowa::state_split_mirages(s32) {}

void TObjEneMe3Shinowa::state_fade_out(s32) {}

void TObjEneMe3Shinowa::state_toggle_cloak(s32) {}

void TObjEneMe3ShinowaMirage::advance_camera_ctrl_step(NJS_OBJECT *) {
    if ((s32)TObjEneMe3ShinowaMirage::render_node_index == 1) {
        forward_transform_to_view(&TObjEneMe3ShinowaMirage::node_origin, &TObjEneMe3ShinowaMirage::body_node_position);
    }
    TObjEneMe3ShinowaMirage::render_node_index += 1;
}

void TObjEneMe3Shinowa::render() {
    s32 detail;
    s32 draw;
    s32 i;
    if (check_demo_mode()) {
        render_demo();
        return;
    }
    is_gold_enabled();
    if (behavior_flags & 2) {
        detail = 0;
    } else if (is_online()) {
        detail = classify_actor_view_detail(view_detail_near_depth, view_detail_far_depth, 15.0f);
    } else if (update_object_view_visibility(400.0f, 15.0f) != 0) {
        detail = 1;
    } else {
        detail = 0;
    }
    if (detail != 0) {
        update_player_state_default();
        set_texture_list(texlist);
        update_secondary_light();
        saved_model_render_flags = model_render_flags;
        TObjEneDD::enable_model_depth_write();
        toggle_particle_effect();
        for (i = 0; i < 3; i++) {
            if (TObjEneMe3ShinowaMirage::material_color_pointers[i] != NULL) {
                *TObjEneMe3ShinowaMirage::material_color_pointers[i] = material_color;
            }
        }
        draw = 1;
        if ((update_effect() != 0) && (defer_render() != 0)) {
            draw = 0;
        }
        if (draw != 0) {
            push_matrix();
            post_translate_matrix(&position.x);
            translate_matrix(0, 0.0f, body_offset_y, 0.0f);
            rotate_matrix_y(0, rotation.y);
            TObjEneMe3ShinowaMirage::render_node_index = 0;
            set_chunk_model_node_callback(TObjEneMe3ShinowaMirage::advance_camera_ctrl_step);
            if (detail == 1) {
                TObjMotion::draw();
            } else {
                draw_motion_model();
            }
            set_chunk_model_node_callback(NULL);
            pop_matrix();
        }
        dispatch_if_active();
        model_render_flags = saved_model_render_flags;
        update_primary_light();
        VecCopy(&body_center, &TObjEneMe3ShinowaMirage::body_node_position);
    } else if ((get_main_phase() == MAIN_PHASE_ONLINE) || !is_split_screen()) {
        VecCopy(&body_center, &position);
    }
    end_effect_render();
}

void TObjEneMe3Shinowa::update_mirage() {
    if (get_target_info() != 0) {
        demo_stub();
        select_gold_or_normal_variant();
    }
}

#pragma push
#pragma pool_data off

// Debug viewer: the mirage and gold-texture switches, then the model posed in
// action parameters[2] at frame parameters[3] (unposed when mode is not 0).
void TObjEneMe3Shinowa::render_demo() {
    s32 gold;
    NJS_TEXNAME *textures;
    GinjaTextureState *saved_texaddr[3];
    s32 i;
    if (get_target_info() != 0) {
        if (is_mirage_enabled()) {
            debug_printf_at(pack_debug_text_position(0, 0), "MIRAGE:ENABLE");
        } else {
            debug_printf_at(pack_debug_text_position(0, 0), "MIRAGE:DISABLE");
        }
        if (is_gold_enabled()) {
            debug_printf_at(pack_debug_text_position(0, 1), "TEX:GOLD");
        } else {
            debug_printf_at(pack_debug_text_position(0, 1), "TEX:NORMAL");
        }
    }
    gold = is_gold_enabled();
    if (update_object_view_visibility(400.0f, 15.0f) != 0) {
        set_texture_list(texlist);
        toggle_particle_effect();
        if (gold != 0) {
            textures = texlist->textures;
            for (i = 0; i < ARRAY_COUNT(saved_texaddr); i++) {
                saved_texaddr[i] = textures[i + 3].texture;
            }
            for (i = 0; i < 3; i++) {
                textures[i + 3].texaddr = textures[i].texaddr;
            }
        }
        push_matrix();
        post_translate_matrix(&position.x);
        rotate_matrix_y(0, rotation.y);
        scale_matrix(0, 1.0f, 1.0f, 1.0f);
        for (i = 0; i < 3; i++) {
            if (TObjEneMe3ShinowaMirage::material_color_pointers[i] != NULL) {
                *TObjEneMe3ShinowaMirage::material_color_pointers[i] = 0xB000FFB0;
            }
        }
        if (mode == SHINOWA_MODE_RESET) {
            s32 action = (s32)parameters[2];
            NJS_MOTION *motion;
            f32 at_frame;
            if (action < 0) {
                action = 0;
            } else if (action >= 11) {
                action = 10;
            }
            motion = motion_list[action_table[action].motion].motion;
            at_frame = parameters[3];
            if (at_frame < 0.0f) {
                at_frame = 0.0f;
            } else if (at_frame > (motion->nbFrame - 1)) {
                at_frame = (motion->nbFrame - 1);
            }
            set_motion_packed_rotation();
            draw_model_motion(model, motion, at_frame);
            clear_motion_packed_rotation();
            current_motion = motion;
            frame = at_frame;
            print_float_padded(pack_debug_text_position(0, 4), 5, get_node_world_y());
        } else {
            model_render_flags &= ~0x400;
            draw_chunk_object(model);
        }
        pop_matrix();
        if (gold != 0) {
            textures = texlist->textures;
            for (i = 0; i < ARRAY_COUNT(saved_texaddr); i++) {
                textures[i + 3].texture = saved_texaddr[i];
            }
        }
        end_effect_render();
    }
}

#pragma pop

TObjEneMe3ShinowaReal *TObjEneMe3ShinowaReal::create(EnemyPlacement *set_data) {
    return new TObjEneMe3ShinowaReal(tl_04, set_data);
}

TObjEneMe3ShinowaReal::TObjEneMe3ShinowaReal(TObject *parent, EnemyPlacement *set_data) : TObjEneMe3Shinowa(parent) {
    s32 i;
    m_name = TObjEneMe3ShinowaReal_class_name;
    invoke_initialization_hook(set_data);
    demo_stub();
    init_enemy();
    mirage_index = 0;
    behavior_flags &= ~0x1000;
    for (i = 0; i < ARRAY_COUNT(mirage_ids); i++) {
        mirage_ids[i] = NO_ENTITY_ID;
    }
    mode = SHINOWA_MODE_RESET;
    dispatch_action(mode, ENEMY_STATE_ENTER);
}

TObjEneMe3ShinowaReal::~TObjEneMe3ShinowaReal() {}

void TObjEneMe3ShinowaReal::run_death_reaction() {
    try_spawn_mirages();
    TObjEneMe3Shinowa::run_death_reaction();
}

void TObjEneMe3ShinowaReal::run_hit_reaction() {
    try_spawn_mirages();
    TObjEneMe3Shinowa::run_hit_reaction();
}

void TObjEneMe3ShinowaReal::try_spawn_mirages() {
    if (behavior_flags & 0x10) {
        consume_spawn_request();
        spawn_mirages();
    }
}

u16 TObjEneMe3ShinowaReal::get_target_id() {
    return this->target_id;
}

TObjEneMe3ShinowaMirage *TObjEneMe3ShinowaReal::get_or_create_mirage(s32 index) {
    TObjEneMe3ShinowaMirage *mirage;
    if (mirage_ids[index] == NO_ENTITY_ID) {
        mirage = TObjEneMe3ShinowaMirage::create(this, (u16)(entity_id + index + 1), set_index + index + 1);
        if (mirage != NULL) {
            mirage_ids[index] = mirage->get_entity_id();
        }
    } else {
        mirage = (TObjEneMe3ShinowaMirage *)find_entity_by_id(mirage_ids[index]);
    }
    return mirage;
}

void TObjEneMe3ShinowaReal::select_next_attack_state() {
    attack_count++;
    if (attack_count >= 2) {
        try_spawn_mirages();
        transition_enemy_state(SHINOWA_MODE_BACKSTEP);
        return;
    }
    transition_enemy_state(SHINOWA_MODE_CHASE_TARGET);
}

void TObjEneMe3ShinowaReal::on_target_lost() {
    try_spawn_mirages();
}

void TObjEneMe3ShinowaReal::spawn_mirages() {
    int i;
    for (i = 0; i < 4; i++) {
        get_or_create_mirage(i)->init_mirage();
    }
}

void TObjEneMe3ShinowaReal::state_split_mirages(s32 mode) {
    s32 i;
    s32 n;
    Vec pos;
    switch (mode) {
    case ENEMY_STATE_ENTER:
        requested_action = 7;
        set_next_mode(SHINOWA_MODE_SPLIT_MIRAGES);
        clear_intangible();
        behavior_flags &= ~3;
        particle_emitters[0] = NULL;
        break;
    case ENEMY_STATE_DECIDE:
        if (test_motion_held()) {
            validate_counter = validate_period;
            i = 0;
            if (is_confused() || is_player_entity_id(target_id)) {
                if (is_target_unobstructed_from(current_target) != 0) {
                    i = 1;
                }
            } else {
                ((TObjEneDD_ST *)(this))->enemy_clear_target();
            }
            if (i == 1) {
                enemy_copy_target_destination();
                mirage_index = (s32)(5.0f * random_ratio());
                i = 0;
                n = 0;
                for (; i < 5; i++) {
                    if (mirage_index != i) {
                        get_or_create_mirage(n++)->activate_mirage(i);
                    }
                }
                transition_enemy_state(SHINOWA_MODE_SCATTER);
                play_sound_effect(remap_sound_for_area(0x4003AD15), &position, 0, 0);
            } else {
                try_spawn_mirages();
                transition_enemy_state(SHINOWA_MODE_CHASE_TARGET);
            }
        }
        break;
    case ENEMY_STATE_UPDATE:
        advance_animation();
        if (frame >= 12.0f) {
            if (particle_emitters[0] == NULL) {
                particle_emitters[0] = create_particle_emitter(&position, 276);
                if (particle_emitters[0] != NULL) {
                    particle_emitters[0]->enable();
                }
            } else {
                VecCopy(&pos, &position);
                pos.x = __fmadds(15.0f, sin_table_lookup(rotation.y), pos.x);
                pos.y += 17.0f;
                pos.z = __fmadds(15.0f, cos_table_lookup(rotation.y), pos.z);
                particle_emitters[0]->set_position(&pos);
            }
        }
        update_ground_contact();
        check_collisions();
        break;
    case ENEMY_STATE_LEAVE:
        if (particle_emitters[0] != NULL) {
            particle_emitters[0]->queue_destruction();
            particle_emitters[0] = NULL;
        }
        break;
    }
}

void TObjEneMe3ShinowaReal::state_toggle_cloak(s32 mode) {
    Vec pos;
    u32 flags;
    TParticleCtrl *emitter;
    switch (mode) {
    case ENEMY_STATE_ENTER:
        requested_action = 7;
        set_next_mode(SHINOWA_MODE_TOGGLE_CLOAK);
        clear_intangible();
        behavior_flags &= ~2;
        behavior_flags |= 1;
        state_step = SHINOWA_TOGGLE_CLOAK_STEP_MOTION;
        particle_emitters[0] = NULL;
        return;
    case ENEMY_STATE_DECIDE:
        if (state_step == SHINOWA_TOGGLE_CLOAK_STEP_DONE) {
            try_spawn_mirages();
            transition_enemy_state(SHINOWA_MODE_CHASE_TARGET);
        }
        return;
    case ENEMY_STATE_UPDATE:
        switch (state_step) {
        case SHINOWA_TOGGLE_CLOAK_STEP_MOTION:
            advance_animation();
            if (test_motion_held()) {
                flags = behavior_flags;
                if (flags & 0x80000) {
                    fade.reset_obstruction_fade();
                    state_step = SHINOWA_TOGGLE_CLOAK_STEP_FADE_IN;
                } else {
                    behavior_flags = flags | 0x80000;
                    fade.reset_color();
                    state_step = SHINOWA_TOGGLE_CLOAK_STEP_FADE_OUT;
                }
            }
            if (frame >= 12.0f) {
                if (particle_emitters[0] == NULL) {
                    particle_emitters[0] = create_particle_emitter(&position, 276);
                    emitter = particle_emitters[0];
                    if (emitter != NULL) {
                        emitter->enable();
                    }
                } else {
                    VecCopy(&pos, &position);
                    pos.x = __fmadds(15.0f, sin_table_lookup(rotation.y), pos.x);
                    pos.y += 17.0f;
                    pos.z = __fmadds(15.0f, cos_table_lookup(rotation.y), pos.z);
                    particle_emitters[0]->set_position(&pos);
                }
            }
            break;
        case SHINOWA_TOGGLE_CLOAK_STEP_FADE_IN:
            if (fade.advance_toward_max() != 0) {
                state_step = SHINOWA_TOGGLE_CLOAK_STEP_DONE;
                behavior_flags &= ~0x80000;
            }
            break;
        case SHINOWA_TOGGLE_CLOAK_STEP_FADE_OUT:
            if (fade.decay_value_toward_floor() != 0) {
                state_step = SHINOWA_TOGGLE_CLOAK_STEP_DONE;
            }
            break;
        }
        update_ground_contact();
        check_collisions();
        return;
    case ENEMY_STATE_LEAVE:
        emitter = particle_emitters[0];
        if (emitter != NULL) {
            emitter->queue_destruction();
            particle_emitters[0] = NULL;
        }
        break;
    }
}

TObjEneMe3ShinowaMirage *TObjEneMe3ShinowaMirage::create(TObjEneMe3ShinowaReal *owner, s32 entity_id, s32 set_index) {
    return new TObjEneMe3ShinowaMirage(tl_04, owner, entity_id, set_index);
}

TObjEneMe3ShinowaMirage::TObjEneMe3ShinowaMirage(TObject *parent, TObjEneMe3ShinowaReal *owner, s32 entity_id,
                                                 s32 set_index)
    : TObjEneMe3Shinowa(parent) {
    CollisionBody *body;

    m_name = TObjEneMe3ShinowaMirage::class_name;
    owner_id = owner->get_entity_id();
    init_common_from(owner);
    parameters[1] = owner->parameters[1];
    demo_stub();
    this->entity_id = entity_id;
    this->set_index = set_index;
    init_enemy();
    mirage_index = 0;
    behavior_flags |= 0x1000;
    set_mirage();
    material_color = 0xB000FFB0;
    position.y = -500.0f;
    prev_position.y = -500.0f;
    body = bodies;
    body->center.y = -500.0f;
    actorFlags |= ACTOR_FLAG_DEAD;
    fade_color.a = 0.0f;
    fade_color.r = 0.0f;
    fade_color.g = 0.0f;
    fade_color.b = 0.0f;
    fade.set_rate_from_divisor(0);
    fade.reset_color();
    mode = SHINOWA_MODE_SCATTER;
    dispatch_action(mode, ENEMY_STATE_ENTER);
}

TObjEneMe3ShinowaMirage::~TObjEneMe3ShinowaMirage() {}

void TObjEneMe3ShinowaMirage::run_task() {
    TObjCollidable *owner;

    if ((owner = find_entity_by_id(owner_id)) == NULL || !owner->all_parents_unqueued_for_destruction()) {
        queue_destruction();
        return;
    }
    if (!(behavior_flags & 0x100)) {
        TObjEneMe3Shinowa::run_task();
    }
}

void TObjEneMe3ShinowaMirage::run_death_reaction() {
    if (mode != SHINOWA_MODE_FADE_OUT) {
        transition_enemy_state(SHINOWA_MODE_FADE_OUT);
    }
}

void TObjEneMe3ShinowaMirage::run_hit_reaction() {
    if (mode != SHINOWA_MODE_FADE_OUT) {
        transition_enemy_state(SHINOWA_MODE_FADE_OUT);
    }
    clear_attack_receipts();
}

void TObjEneMe3ShinowaMirage::apply_sword_hits() {}

s32 TObjEneMe3ShinowaMirage::can_hit_same_target() {
    return 0;
}

void TObjEneMe3ShinowaMirage::select_next_attack_state() {
    transition_enemy_state(SHINOWA_MODE_CHASE_TARGET);
}

void TObjEneMe3ShinowaMirage::update_player_state_default() {}

void TObjEneMe3ShinowaMirage::activate_mirage(s32 index) {
    TObjEneMe3ShinowaReal *owner;

    owner = (TObjEneMe3ShinowaReal *)find_entity_by_id(owner_id);
    if (owner != NULL) {
        VecCopy(&position, &owner->position);
        VecCopy(&prev_position, &position);
        VecCopy(&bodies->center, &position);
        copy_xyz(&rotation, &owner->rotation);
        actorFlags &= ~ACTOR_FLAG_DEAD;
        actorFlags = ACTOR_FLAG_ENEMY;
        hp = hpmax;
        mirage_index = index;
        enemy_set_target_id(owner->get_target_id());
        fade_color.a = 0.0f;
        behavior_flags &= ~0x200;
        requested_action = 10;
        advance_animation();
        frame = (f32)(u32)(current_motion->nbFrame - 1);
        transition_enemy_state(SHINOWA_MODE_SCATTER);
        clear_mirage();
    }
}

void TObjEneMe3ShinowaMirage::init_mirage() {
    transition_enemy_state(SHINOWA_MODE_FADE_OUT);
}

void TObjEneMe3ShinowaMirage::set_mirage() {
    behavior_flags |= 0x100;
    disable_body_collision();
}

void TObjEneMe3ShinowaMirage::clear_mirage() {
    behavior_flags &= ~0x100;
    enable_body_collision();
}

s32 TObjEneMe3ShinowaMirage::update_effect() {
    model_render_flags |= 0x820;
    set_constant_material(&fade_color);
    set_chunk_material_override_pair(NJD_FST_MASK, NJD_FST_UA);
    return 0;
}

void TObjEneMe3ShinowaMirage::dispatch_if_active() {
    fade.clear_flag_and_notify();
}

void TObjEneMe3ShinowaMirage::apply_effect_pair() {}

void TObjEneMe3ShinowaMirage::render() {
    if (!(behavior_flags & 0x100)) {
        TObjEneMe3Shinowa::render();
    }
}

void TObjEneMe3ShinowaMirage::state_fade_out(s32 mode) {
    switch (mode) {
    case ENEMY_STATE_ENTER:
        behavior_flags &= ~3;
        behavior_flags |= 0x200;
        disable_body_collision();
        fade_color.a = 0.0f;
        return;
    case ENEMY_STATE_DECIDE:
        if (fade_color.a <= -1.0f) {
            behavior_flags &= ~0x200;
            set_mirage();
            position.y = -500.0f;
            prev_position.y = -500.0f;
            bodies->center.y = -500.0f;
            actorFlags |= ACTOR_FLAG_DEAD;
        }
    case ENEMY_STATE_LEAVE:
        return;
    case ENEMY_STATE_UPDATE:
        fade_color.a -= 0.1f;
        update_ground_contact();
        break;
    }
}
