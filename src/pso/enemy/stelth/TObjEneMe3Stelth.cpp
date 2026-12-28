#include "pso/system/memory.h"
#include "pso/enemy/EnemyMovement.h"
#include "pso/player/PlayerAttackParams.h"
#include "pso/system/EnemyBmlResource.h"
#include "pso/effect/particle/ParticleFactory.h"
#include <ginja/GinjaMaterialState.h>
#include "pso/effect/GroundContactSound.h"
#include <stddef.h>
#include <ginja/TextureState.h>
#include "types.h"
#include "pso/render/TEffParticleModelListCtrl.h"
#include "pso/item/TItem.h"
#include "pso/boss/galgryphon/TBoss5Gryphon.h"
#include "pso/map/CsnQuery.h"
#include "pso/object/base/TObjMotion.h"
#include "pso/system/vector.h"
#include "pso/enemy/stelth/TObjEneMe3Stelth.h"
#include "AngleUnits.h"
#include "pso/system/BmlResourceDescriptor.h"
#include "pso/npc/TObjNpcEnemy.h"
#include "pso/npc/NpcAnimationBinding.h"
#include "pso/enemy/stelth/StelthData.h"
#include "pso/effect/particle/TParticleCtrl.h"
#include "pso/system/SoundEffect.h"
#include "pso/object/base/TObjAction.h"
#include "pso/enemy/dd/TObjEneDD.h"
#include "pso/system/GameModeQueries.h"
#include "pso/enemy/stelth/TObjEneMe3StelthReal.h"
#include <ginja/ChunkModelDraw.h>
#include "pso/enemy/sinowzoa/TObjEneMe3SinowZoa.h"
#include "pso/enemy/dd/TObjEneDD_ST.h"
#include "pso/enemy/TObjEnemy.h"
#include "pso/enemy/shinowa/TObjEneMe3ShinowaReal.h"
#include "pso/technique/TTecGiFoie.h"
#include "pso/technique/TTecRaFoie.h"
#include "pso/player/TObjPlayer.h"
#include <ginja/MotionContext.h>
#include "pso/animation/SampledMotionPoints.h"
#include "pso/system/NinjaTypes.h"
#include "pso/system/BmlResource.h"
#include <ginja/ChunkMaterialState.h>
#include "pso/render/NinjaUtil.h"
#include "pso/enemy/epsilon/TObjEneEpsilon.h"
#include "pso/ui/hud/TRaderMapCore.h"
#include "pso/render/TFadeBase.h"
#include "pso/render/CameraCapture.h"
#include "pso/effect/TBreakUpMdl.h"
#include "pso/boss/volopt/TBoss3Volopt.h"
#include "pso/boss/derolle/TObjBoss2Tunnel.h"
#include "pso/enemy/gee/TObjEneMe1Gee.h"
#include "pso/enemy/berura/TObjEneRe7Berura.h"
#include "pso/enemy/TAppearAlpha.h"
#include "pso/network/TLobby.h"
#include "pso/object/trap/TOTrapAncient02.h"
#include "pso/system/scene/TScene.h"
#include "pso/technique/TTecResta.h"
#include "pso/technique/TTecSifta.h"
#include <ginja/GinjaMaterial.h>
#include <ginja/ModelDrawContext.h>
#include "pso/system/task/TMainTask.h"
#include <ginja/GinjaView.h>
#include <ginja/MatrixTransforms.h>
#include <ginja/MatrixStack.h>
#include <ginja/MatrixStack.h>
#include <ginja/DebugFont.h>
#include <ginja/MatrixOps.h>
#include <ginja/MatrixReflect.h>
#include <ginja/AngleLookup.h>
#include "pso/render/model_render_state.h"
#include "pso/render/render_util.h"
#include <ginja/MatrixVector.h>
#include "pso/object/base/ActorCollision.h"
#include "pso/boss/darkfalz/TOBoss4Rock.h"
#include "pso/npc/TNpcPlayer.h"
#include "pso/npc/TargetPlayerLookup.h"
#include "pso/technique/TTecDeband.h"
#include "pso/ui/TLevelSelect.h"
#include "pso/boss/volopt/EnemyEffectHelpers.h"
#include "pso/render/TEffParticleModelListCtrl.h"
#include "pso/object/base/TObjBase.h"
#include "pso/ui/frontend/TAdEnterPasswordGC.h"
#include "pso/enemy/BattleParamTables.h"
#include "pso/object/base/EntityId.h"
#include "pso/system/Difficulty.h"
#include "pso/enemy/EnemyStateEvent.h"
#include "pso/enemy/EnemyRtIndex.h"
#include "pso/object/base/ActorStatusFlags.h"
#include "pso/boss/volopt/TBoss3VoloptP01.h"
#include "pso/enemy/deldepth/DelDepthData.h"

// The Stelth code's constant objects; string objects are named after their contents.

extern const NJS_ARGB me3_stelth_offset_vec = { -0.8f, 0.0f, 0.0f, 0.0f };
extern const BreakUpParamRow me3_stelth_breakup_params = { 20, 0.07f, 2.0f, 0.97f, 0.2f, 2.0f, 1.5f };
// Battle-param row ids, one list per table TObjEneMe3Stelth::load_shared_resources reads.
extern const s32 stelth_stats_param_ids[2] = { 6, 19 };
extern const s32 stelth_attack_param_ids[2] = { 6, 71 };
extern const s32 stelth_resistance_param_ids[2] = { 6, 19 };
extern const s32 stelth_movement_param_ids[2] = { 6, 16 };
extern const char stelth_model[] = "me3_y_me3.gj";
extern const char stelth_t_wait_motion[] = "t_wait_me3_y_me3.njm";
extern const char stelth_apper_motion[] = "apper_me3_y_me3.njm";
extern const char stelth_backstep_motion[] = "backstep_me3_y_me3_1.njm";
extern const char stelth_bareta_motion[] = "bareta_me3_y_me3.njm";
extern const char stelth_damage_motion[] = "damage_me3_y_me3.njm";
extern const char stelth_death_motion[] = "death_me3_y_me3.njm";
extern const char stelth_f_attack_motion[] = "f_attack_me3_y_me3.njm";
extern const char stelth_sword_motion[] = "sword_me3_y_me3.njm";
extern const char stelth_transform_motion[] = "transform_me3_y_me3_1.njm";
extern const char stelth_wait_motion[] = "wait_me3_y_me3.njm";
extern const char stelth_walk_motion[] = "walk_me3_y_me3.njm";
extern const char stelth_bml[] = "bm_ene_me3_stelthshinowa.bml";
extern const char stelth_low_model[] = "lo_me3_y_me3.gj";
extern const char stelth_low_bml[] = "bm_ene_me3_beril_low.bml";
extern const char stelth_class_name[] = "TObjEneMe3Stelth";
extern const char stelth_real_class_name[] = "TObjEneMe3StelthReal";
extern const NpcAnimationBinding stelth_attack_binding_desc_a = { NULL, me3_stelth_animation_descriptors, 9, 10, 13 };
extern const NpcAnimationBinding stelth_attack_binding_desc_b = { NULL, me3_stelth_animation_descriptors, 0, 0, 13 };
extern const NJS_ARGB stelth_render_color_a = { -0.8f, 0.0f, 0.0f, 0.0f };
extern const NJS_ARGB stelth_render_color_b = { 0.5f, 0.0f, 0.0f, 0.0f };
extern const NJS_ARGB me3_stelth_render_color = { 0.5f, 0.0f, 0.0f, 0.0f };
extern const NJS_ARGB me3_stelth_secondary_render_color = { 0.5f, 0.0f, 0.0f, 0.0f };
extern const Vec stelth_foie_origin_offset = { 0.0f, 0.0f, 0.0f };
extern const char stelth_debug_stelth_enable[] = "STELTH:ENABLE";
extern const char stelth_debug_stelth_disable[] = "STELTH:DISABLE";
extern const char stelth_debug_appear_ground[] = "APPEAR:GROUND";
extern const char stelth_debug_appear_roof[] = "APPEAR:ROOF";
extern const char stelth_debug_tecniq_attack[] = "TECNIQ ATTACK % (+0.4f)";
extern const char stelth_debug_stelth_on[] = "STELTH ON %     (+0.3f)";
extern const char stelth_debug_stelth_off[] = "STELTH OFF %    (+0.1f)";
extern const char stelth_debug_warp[] = "WARP %          (+0.5f)";
extern const char stelth_debug_tex_spigell[] = "TEX:SINOWA=SPIGELL";
extern const char stelth_debug_tex_berill[] = "TEX:SINOWA=BERILL";

// Class names the two constructors store in m_name (.sdata).
const char *me3_stelth_class_name = stelth_class_name;
const char *me3_stelth_real_class_name = stelth_real_class_name;

extern StelthBehaviorParams *stelth_movement_params[];
extern CollisionBody me3_stelth_collision_body_template;
BmlResource *me3_stelth_bml_resource;
s32 me3_stelth_render_node_index;
TBreakUpMdlInfo *me3_stelth_breakup_model;
SampledMotionPoints *me3_stelth_trail_buffer;
s32 stelth_projection_texture_handle;
f32 me3_stelth_zero_vector[3]; // zeroed by the resource loader, never read
player_stats *stelth_stats_params[2];
AttackParams *stelth_attack_params[2];
ActorParamBlock *stelth_resistance_params[2];
StelthBehaviorParams *stelth_movement_params[2];
NJS_TEXLIST me3_stelth_alternate_texture_list;
f32 me3_stelth_body_node_position[3];
u32 *me3_stelth_material_color_pointers[4];

EnemyMoveParams me3_stelth_shared_params = { 225.0f, 0.0f, 0x600, { 0, 0, 0, 0 } };
CollisionBody me3_stelth_collision_body_template = {
    { 0.0f, 0.0f, 0.0f },
    8.0f,
    0.0f,
    COLLISION_SHAPE_SPHERE,
    COLLISION_BODY_ENABLED | COLLISION_BODY_LOW | COLLISION_BODY_ENEMY,
    { 0.0f, 0.0f, 0.0f },
    0.0f,
};
const char *stelth_model_names[2] = {
    stelth_model,
    NULL,
};
const char *stelth_motion_names[12] = {
    stelth_t_wait_motion,    stelth_apper_motion, stelth_backstep_motion, stelth_bareta_motion,
    stelth_damage_motion,    stelth_death_motion, stelth_f_attack_motion, stelth_sword_motion,
    stelth_transform_motion, stelth_wait_motion,  stelth_walk_motion,     NULL,
};
BmlResourceDescriptor stelth_bml_resource_desc = {
    stelth_bml, stelth_model_names, stelth_motion_names, 1, 11,
};
const char *stelth_low_model_names[2] = {
    stelth_low_model,
    NULL,
};
const char *stelth_low_motion_names[12] = {
    stelth_t_wait_motion,    stelth_apper_motion, stelth_backstep_motion, stelth_bareta_motion,
    stelth_damage_motion,    stelth_death_motion, stelth_f_attack_motion, stelth_sword_motion,
    stelth_transform_motion, stelth_wait_motion,  stelth_walk_motion,     NULL,
};
BmlResourceDescriptor me3_stelth_bml_resource_desc = {
    stelth_low_bml, stelth_low_model_names, stelth_low_motion_names, 1, 11,
};
TObjMotionAction me3_stelth_animation_descriptors[13] = {
    { MOTION_MODE_LOOP, 0, 0, 0.5f, ACTION_NO_BLEND_IN },
    { MOTION_MODE_ONCE, 0, 1, 0.7f, ACTION_NO_BLEND_IN },
    { MOTION_MODE_LOOP, 0, 9, 0.5f, ACTION_NO_BLEND_IN },
    { MOTION_MODE_ONCE, 0, 2, 0.8f, 0 },
    { MOTION_MODE_ONCE, 0, 4, 0.4f, 0 },
    { MOTION_MODE_ONCE, 0, 5, 0.6f, 0 },
    { MOTION_MODE_ONCE, 0, 6, 0.7f, 0 },
    { MOTION_MODE_ONCE, 0, 7, 1.0f, 0 },
    { MOTION_MODE_ONCE, 0, 8, 1.0f, 0 },
    { MOTION_MODE_LOOP, 0, 9, 0.5f, 0 },
    { MOTION_MODE_LOOP, 0, 10, 1.1f, 0 },
    { MOTION_MODE_ONCE, 0, 3, 0.7f, 0 },
    { MOTION_MODE_ONCE, 0, 8, 1.0f, 0 },
};

void TObjEneMe3Stelth::draw_model() {
    this->draw_ginja_motion_model();
}

void TObjAction::add_immunity_flags(s32 mask) {
    this->immunity_flags = (s16)(this->immunity_flags | mask);
}

void TObjAction::remove_immunity_flags(s32 mask) {
    this->immunity_flags = (s16)(this->immunity_flags & ~mask);
}

void TObjEneMe3Stelth::load_shared_resources() {
    s32 i;
    const NJS_TEXLIST *src;
    s32 n;
    StelthBehaviorParams *d;
    NJS_OBJECT *m;
    NJS_CNK_MODEL *q;
    NJS_MOTION *motion;

    me3_stelth_zero_vector[0] = 0.0f;
    me3_stelth_zero_vector[1] = 0.0f;
    me3_stelth_zero_vector[2] = 0.0f;
    if (is_split_screen()) {
        me3_stelth_bml_resource = load_enemy_bml_resource(&me3_stelth_bml_resource_desc);
    } else {
        me3_stelth_bml_resource = load_enemy_bml_resource(&stelth_bml_resource_desc);
    }
    src = me3_stelth_bml_resource->models->texlist;
    n = src->nbTexture;
    me3_stelth_alternate_texture_list.nbTexture = n;
    me3_stelth_alternate_texture_list.textures = new NJS_TEXNAME[n];
    for (i = 0; i < n; i++) {
        me3_stelth_alternate_texture_list.textures[i] = src->textures[i];
    }
    for (i = 0; i < 3; i++) {
        me3_stelth_alternate_texture_list.textures[i].texture =
            me3_stelth_alternate_texture_list.textures[i + 3].texture;
    }
    for (i = 0; i < 2; i++) {
        stelth_stats_params[i] = get_battle_stats_params(stelth_stats_param_ids[i]);
    }
    for (i = 0; i < 2; i++) {
        stelth_attack_params[i] = get_battle_attack_params(stelth_attack_param_ids[i]);
    }
    for (i = 0; i < 2; i++) {
        stelth_resistance_params[i] = get_battle_resistance_params(stelth_resistance_param_ids[i]);
    }
    for (i = 0; i < 2; i++) {
        stelth_movement_params[i] = (StelthBehaviorParams *)get_battle_movement_params(stelth_movement_param_ids[i]);
    }
    d = stelth_movement_params[0];
    set_slot_min_clamped_value(7, d->sword_motion_speed);
    set_slot_min_clamped_value(4, d->damage_motion_speed);
    me3_stelth_render_node_index = 0;
    me3_stelth_body_node_position[0] = 0.0f;
    me3_stelth_body_node_position[1] = 0.0f;
    me3_stelth_body_node_position[2] = 0.0f;
    m = me3_stelth_bml_resource->models->model;
    q = find_model_node(m, 9)->chunk_model;
    if (q != NULL) {
        me3_stelth_material_color_pointers[0] = (u32 *)(q->polygon_list + 2);
    } else {
        me3_stelth_material_color_pointers[0] = 0;
    }
    q = find_model_node(m, 13)->chunk_model;
    if (q != NULL) {
        me3_stelth_material_color_pointers[1] = (u32 *)(q->polygon_list + 2);
    } else {
        me3_stelth_material_color_pointers[1] = 0;
    }
    q = find_model_node(m, 38)->chunk_model;
    if (q != NULL) {
        me3_stelth_material_color_pointers[2] = (u32 *)(q->polygon_list + 2);
    } else {
        me3_stelth_material_color_pointers[2] = 0;
    }
    motion = me3_stelth_bml_resource->motions[me3_stelth_animation_descriptors[5].motion].motion;
    if (is_split_screen()) {
        me3_stelth_breakup_model =
            new TBreakUpMdlInfo(me3_stelth_bml_resource->models->model, motion, (f32)(motion->nbFrame - 1));
    } else {
        me3_stelth_breakup_model = new TBreakUpMdlInfo((long)(saddr)me3_stelth_bml_resource->models->model,
                                                       (long)motion, (f32)(motion->nbFrame - 1));
    }
    {
        Vec va;
        Vec vb;
        NJS_OBJECT *mdl;
        NJS_MOTION *trail_motion;
        BmlResource *r = me3_stelth_bml_resource;
        s32 idx = me3_stelth_animation_descriptors[6].motion;
        mdl = r->models->model;
        va.x = 0.0f;
        va.y = 0.0f;
        va.z = 0.0f;
        vb.x = -10.0f;
        vb.y = 0.0f;
        vb.z = 0.0f;
        trail_motion = r->motions[idx].motion;
        me3_stelth_trail_buffer = new SampledMotionPoints(2, 16.0f, 26.0f, 0.7f);
        me3_stelth_trail_buffer->sample_node_offsets(mdl, trail_motion, 34, &va, &vb);
    }
    {
        NpcAnimationBinding a = stelth_attack_binding_desc_a;
        a.motions = me3_stelth_bml_resource->motions;
        NpcAnimationBinding b = stelth_attack_binding_desc_b;
        b.motions = me3_stelth_bml_resource->motions;
        TObjNpcEnemy::register_animated_ginja(0x2B, me3_stelth_bml_resource->models->model,
                                              me3_stelth_bml_resource->models->texlist, &a, 8.0f, 0.0f);
        TObjNpcEnemy::register_animated_ginja(0x2D, me3_stelth_bml_resource->models->model,
                                              me3_stelth_bml_resource->models->texlist, &b, 8.0f, 0.0f);
    }
}

TObjEnemy *TObjEneMe3Stelth::create_real(EnemyPlacement *set_data) {
    return TObjEneMe3StelthReal::create(set_data);
}

void TObjEneMe3Stelth::free_shared_resources() {
    if (me3_stelth_trail_buffer != NULL) {
        delete me3_stelth_trail_buffer;
        me3_stelth_trail_buffer = NULL;
    }
    if (me3_stelth_breakup_model != NULL) {
        delete me3_stelth_breakup_model;
        me3_stelth_breakup_model = NULL;
    }
    if (me3_stelth_alternate_texture_list.textures != NULL) {
        delete[] me3_stelth_alternate_texture_list.textures;
        me3_stelth_alternate_texture_list.textures = NULL;
    }
    if (me3_stelth_bml_resource != NULL) {
        delete me3_stelth_bml_resource;
        me3_stelth_bml_resource = NULL;
    }
}

void TObjEneMe3Stelth::set_slot_min_clamped_value(s32 index, f32 speed) {
    if (speed < 0.1f) {
        speed = 0.1f;
    }
    me3_stelth_animation_descriptors[index].speed = speed;
}

TObjEneMe3Stelth::TObjEneMe3Stelth(TObject *parent) : TObjEneDD_ST(parent) {
    m_name = me3_stelth_class_name;
}

void TObjEneMe3StelthReal::init_common() {
    BmlModelEntry *entry;
    f32 y;
    s32 v;

    init_position_vectors();
    init_variant();
    entry = me3_stelth_bml_resource->models;
    model = entry->model;
    init_model(&me3_stelth_collision_body_template, 1);
    motion_flags = 0;
    set_action_table(me3_stelth_animation_descriptors);
    set_motion_list(me3_stelth_bml_resource->motions);
    set_animation(requested_action);
    v = variant_index;
    reset_hp(stelth_stats_params[v], stelth_attack_params[v], stelth_resistance_params[v]);
    add_machine_attribute();
    movementParameters = &me3_stelth_shared_params;
    wall_reach = 10.0f;
    enemy_init_acquire_period(30);
    enemy_init_validate_period(30);
    behavior_flags = 0;
    y = position.y;
    body_y = y;
    body_offset_y = 0.0f;
    material_color = 0;
    attack_count = 0;
    saved_evp = evp;
    fade.reset_obstruction_fade();
    state_step = 0;
    state_timer = 0;
    backstep_angle = 0;
    move_speed = 0.0f;
    state_values[0] = 0.0f;
    state_values[1] = 0.0f;
    state_values[2] = 0.0f;
    state_values[3] = 0.0f;
    owned_objects[0] = NULL;
    owned_objects[1] = NULL;
    projection_scroll = 0;
    if (stealthed == 1) {
        set_collision_body_flags(0, COLLISION_BODY_NO_LOCK_ON);
        return;
    }
    clear_collision_body_flags(0, COLLISION_BODY_NO_LOCK_ON);
}

TObjEneMe3Stelth::~TObjEneMe3Stelth() {
    if (owned_objects[0] != NULL) {
        owned_objects[0]->queue_destruction();
        owned_objects[0] = NULL;
    }
    if (owned_objects[1] != NULL) {
        owned_objects[1]->queue_destruction();
        owned_objects[1] = NULL;
    }
    free_collision_body_parts();
}

void TObjEneMe3Stelth::run_task() {
    s32 flags;
    if (check_demo_mode()) {
        setup_move();
        return;
    }
    if (update_status_effects() != 4) {
        update_action_state();
    }
    copy_pos_with_height_offset();
    update_body_colliders();
    flags = behavior_flags;
    if (flags & 0x40000) {
        behavior_flags = flags & ~0x40000;
        return;
    }
    submit_default_cursor_candidate();
}

void TObjEneMe3Stelth::refresh_target() {}

void TObjEneMe3Stelth::run_death_reaction() {
    if (mode != MODE_DEATH) {
        transition_enemy_state(MODE_DEATH);
    }
}

void TObjEneMe3Stelth::run_hit_reaction() {
    if (behavior_flags & 1) {
        clear_attack_receipts();
        if (stealthed == 1 && random_ratio() <= stealth_off_chance) {
            transition_enemy_state(MODE_STEALTH_OFF);
        }
    } else if (mode != MODE_KNOCKBACK) {
        transition_enemy_state(MODE_KNOCKBACK);
    }
}

void TObjEneMe3Stelth::run_miss_reaction() {}

void TObjEneMe3Stelth::copy_pos_with_height_offset() {
    VecCopy(&body_center, &position);
    body_center.y += 12.0f + body_offset_y;
    VecCopy(&center, &body_center);
}

void TObjEneMe3Stelth::update_body_colliders() {
    bodies->offset.y = body_center.y - position.y;
}

void TObjEneMe3Stelth::setup_move_bounds() {
    if (starts_stealthed()) {
        stealthed = 1;
    } else {
        stealthed = 0;
    }
    fade_in_start = is_angle_in_range();
    if (fade_in_start == 1) {
        requested_action = 2;
    } else {
        requested_action = 0;
    }
    technique_chance = 0.4f + parameters[2];
    stealth_on_chance = 0.3f + parameters[1];
    stealth_off_chance = 0.1f + parameters[4];
    warp_chance = 0.5f + parameters[3];
    texture_variant = variant;
}

f32 TObjEneMe3Stelth::get_node_world_y() {
    Vec v;
    NJS_OBJECT *node;
    v.x = 0.0f;
    v.y = 0.0f;
    v.z = 0.0f;
    push_matrix_from(identity_matrix);
    bind_motion_context(current_motion, frame);
    node = model;
    compose_motion_node_matrix(node);
    compose_motion_node_matrix(node->child);
    matrix_mult_vec(0, &v, &v);
    pop_matrix();
    return v.y;
}

// inferred parameter names: the callers pass a facing (rotation_y, backstep_angle + 180 degrees) and the
// distance to test, which becomes a body of radius half that distance, centred half that far ahead.
s32 TObjEneMe3Stelth::test_body_collision(s32 angle, f32 distance) {
    CollisionBody *s = bodies;
    u8 res;
    s32 a = rotation.y;
    s32 b = s->flags;
    distance *= 0.5f;
    s->offset.x = 0.0f;
    s->offset.z = distance;
    s->radius = distance;
    s->half_width = 8.0f;
    s->shape = COLLISION_SHAPE_BOX;
    s->flags = 0x9D01;
    rotation.y = angle;
    check_enemy_body_collisions();
    res = (s->flags & 0x380000) != 0;
    *s = me3_stelth_collision_body_template;
    s->flags = b;
    rotation.y = a;
    return res;
}

s32 TObjEneMe3Stelth::is_in_sword_range(f32) {
    f32 facing;
    if (fabs_float(current_target->position.y - position.y) >= 20.0f) {
        return 0;
    }
    if (destination_distance > 25.0f) {
        return 0;
    }
    facing = __fmadds(destination_direction.x, sin_table_lookup(rotation.y),
                      destination_direction.z * cos_table_lookup(rotation.y));
    if (facing < cos_table_lookup(0x1E00)) {
        return 0;
    }
    return 1;
}

void TObjEneMe3Stelth::attack_and_unequip() {
    s32 near = is_passing_frame(23.0f);
    if (!is_passing_frame(15.0f) && near == 0) {
        return;
    }
    if (enemy_check_target_valid() != 0 && current_target->select_melee_contact_body(this, 1.0f) != 0) {
        f32 d = current_target->receive_physical_attack(this, 1.0f);
        current_target->apply_knockback_from_attacker(this, 3.0f);
        if (d > 0.0f) {
            if (is_alternate_variant()) {
                TObjPlayer *t = (TObjPlayer *)current_target;
                TItem *held;
                if (t->is_locally_controlled() && (held = t->get_equipped_weapon()) != 0) {
                    t->send_6x26_unequip_item(held->get_item_id());
                    t->get_hand_joint_position(&hand_position);
                    spawn_particle_effect(&hand_position, 464);
                }
            } else if (near != 0 && random_ratio() <= 0.1666f) {
                TObjEneDD::inflict_confusion(this, current_target);
            }
        }
    }
    play_sound_effect(0x3AA37, &position, 0, 0);
}

void TObjEneMe3Stelth::update_player_state_default() {}

s32 TObjEneMe3Stelth::check_target_in_range() {
    f32 distance;
    u8 in_range;

    in_range = 0;
    if (!(behavior_flags & 0x10000)) {
        distance = destination_distance;
        if ((distance > 100.0f) && (distance < 150.0f) && (test_body_collision(rotation.y, distance - 20.0f) == 0)) {
            in_range = 1;
        }
    }
    return in_range;
}

void TObjEneMe3Stelth::select_next_attack_state() {}

s32 TObjEneMe3Stelth::apply_fade_if_flag_4() {
    if (behavior_flags & 4) {
        fade.set_flags_and_apply_damage_color();
        return 1;
    }
    return 0;
}

s32 TObjEneMe3Stelth::clear_fade_if_flag_4() {
    if (behavior_flags & 4) {
        fade.clear_flag_and_notify();
        return 1;
    }
    return 0;
}

void TObjEneMe3Stelth::on_target_lost() {}

void TObjEneMe3Stelth::set_intangible() {
    TObjEneDD::set_intangible();
    add_immunity_flags(ACTOR_STATUS_PARALYSIS | ACTOR_STATUS_SHOCK | ACTOR_STATUS_FREEZE);
}

void TObjEneMe3Stelth::clear_intangible() {
    TObjEneDD::clear_intangible();
    remove_immunity_flags(ACTOR_STATUS_PARALYSIS | ACTOR_STATUS_SHOCK | ACTOR_STATUS_FREEZE);
}

void TObjEneMe3Stelth::apply_effect_pair() {}

void TObjEneMe3Stelth::update_distance_state() {
    if (body_y - position.y > 30.0f) {
        set_colliders_contact_high();
        return;
    }
    set_colliders_contact_low();
}

void TObjEneMe3Stelth::check_collisions() {
    update_body_colliders();
    check_player_collisions();
    check_enemy_body_collisions();
    update_object_contact_flags();
}

s32 TObjEneMe3Stelth::starts_stealthed() {
    return parameters[0] < 2.0f;
}

s32 TObjEneMe3Stelth::is_angle_in_range() {
    return parameters[0] < 1.0f || (parameters[0] >= 2.0f && parameters[0] < 3.0f);
}

s32 TObjEneMe3Stelth::acquire_target(f32 f) {
    return select_and_apply_target(f);
}

s32 TObjEneMe3Stelth::is_alternate_variant() {
    return texture_variant >= 1;
}

void TObjEneMe3Stelth::init_variant() {
    if (is_alternate_variant()) {
        texlist = &me3_stelth_alternate_texture_list;
        initialize_enemy_state(RT_INDEX_SINOW_SPIGELL);
        variant_index = 1;
        return;
    }
    texlist = me3_stelth_bml_resource->models->texlist;
    initialize_enemy_state(RT_INDEX_SINOW_BERILL);
    variant_index = 0;
}

void TObjEneMe3Stelth::create_resta_effect() {
    s32 f = clamp_frame_index(stelth_movement_params[this->variant_index]->support_tech_level);
    TTecResta::create(this, &this->position, f);
}

void TObjEneMe3Stelth::dispatch_action(u32 state, s32 reason) {
    switch (state) {
    case MODE_RESET:
        state_reset(reason);
        break;
    case MODE_FADE_IN:
        state_fade_in(reason);
        break;
    case MODE_AMBUSH:
        state_ambush(reason);
        break;
    case MODE_CHASE:
        state_chase(reason);
        break;
    case MODE_REVEAL:
        state_reveal(reason);
        break;
    case MODE_APPEAR:
        state_appear(reason);
        break;
    case MODE_CHASE_TARGET:
        state_chase_target(reason);
        break;
    case MODE_F_ATTACK:
        state_f_attack(reason);
        break;
    case MODE_SWORD:
        state_sword(reason);
        break;
    case MODE_BACKSTEP:
        state_backstep(reason);
        break;
    case MODE_WAIT:
        state_wait(reason);
        break;
    case MODE_VANISH:
        state_vanish(reason);
        break;
    case MODE_CAST_TECHNIQUE:
        state_cast_technique(reason);
        break;
    case MODE_KNOCKBACK:
        state_knockback(reason);
        break;
    case MODE_DEATH:
        state_death(reason);
        break;
    case MODE_WARP:
        state_warp(reason);
        break;
    case MODE_CAST_BARTA:
        state_cast_barta(reason);
        break;
    case MODE_STEALTH_ON:
        state_stealth_on(reason);
        break;
    case MODE_STEALTH_OFF:
        state_stealth_off(reason);
        break;
    }
    if (stealthed != 1 || ((s32)state != MODE_FADE_IN && (s32)state != MODE_CHASE)) {
        render_minimap_dot();
    }
}

void TObjEneMe3Stelth::state_reset(s32 reason) {
    switch (reason) {
    case ENEMY_STATE_ENTER:
        if (fade_in_start == 1) {
            requested_action = 2;
            set_next_mode(MODE_FADE_IN);
        } else {
            requested_action = 0;
            set_next_mode(MODE_AMBUSH);
        }
        set_intangible();
        behavior_flags |= 2;
        behavior_flags &= ~1;
        if (check_v2_mode()) {
            behavior_flags &= ~0x10000;
        }
        state_step = 0;
        VecCopy(&position, &home_position);
        VecCopy(&prev_position, &home_position);
        VecCopy(&body_center, &home_position);
        body_y = position.y;
        material_color = 0;
        attack_count = 0;
        return;
    case ENEMY_STATE_DECIDE:
        if (state_step > 5) {
            if (fade_in_start == 1) {
                transition_enemy_state(MODE_FADE_IN);
            } else {
                transition_enemy_state(MODE_AMBUSH);
            }
        }
    case ENEMY_STATE_LEAVE:
        return;
    case ENEMY_STATE_UPDATE:
        state_step++;
        if (state_step == 1) {
            body_y = position.y;
            update_ground_contact();
            body_offset_y = body_y - position.y;
        }
        break;
    }
}

void TObjEneMe3Stelth::state_fade_in(s32 reason) {
    Vec v;
    switch (reason) {
    case ENEMY_STATE_ENTER:
        requested_action = 2;
        set_next_mode(MODE_RESET);
        set_intangible();
        behavior_flags &= ~2;
        behavior_flags |= 5;
        fade.start_fade_in();
        VecCopy(&v, &position);
        v.y = body_y - 20.0f;
        if (stealthed == 0) {
            play_appear_effects(&v);
        } else {
            create_timed_particle_emitter(&position, 121, 0, 15);
        }
        break;
    case ENEMY_STATE_DECIDE:
        if (fade.advance_toward_max() != 0) {
            if (stealthed == 1) {
                transition_enemy_state(MODE_CHASE);
            } else {
                transition_enemy_state(MODE_WAIT);
            }
        }
        break;
    case ENEMY_STATE_UPDATE:
        if (fade.get_color()->a >= -0.75f) {
            advance_animation();
        }
        update_ground_contact();
        break;
    case ENEMY_STATE_LEAVE:
        behavior_flags &= ~4;
        break;
    }
}

void TObjEneMe3Stelth::state_chase(s32 mode) {
    s32 timer;
    switch (mode) {
    case ENEMY_STATE_ENTER:
        requested_action = 9;
        set_next_mode(MODE_WAIT);
        clear_intangible();
        behavior_flags &= ~7;
        state_step = 0;
        state_timer = 0;
        state_values[0] = 0.0f;
        break;
    case ENEMY_STATE_DECIDE:
        if (update_target_acquisition(200.0f) != 0) {
            if (destination_distance <= 40.0f) {
                transition_enemy_state(MODE_WAIT);
                break;
            }
            timer = state_timer - 1;
            state_timer = timer;
            if ((timer <= 0) && (check_target_in_range() != 0)) {
                state_timer = 60;
                if (random_ratio() <= 0.01f) {
                    transition_enemy_state(MODE_F_ATTACK);
                    break;
                }
            }
        } else {
            if (state_step >= 3600) {
                transition_enemy_state(MODE_WAIT);
                break;
            }
        case ENEMY_STATE_LEAVE:
            break;
        }
        break;
    case ENEMY_STATE_UPDATE:
        state_step++;
        advance_animation();
        if (update_target_acquisition(200.0f) != 0) {
            enemy_copy_target_destination();
            update_velocity();
            state_values[0] = __fmadds(destination_direction.x, sin_table_lookup(rotation.y),
                                       destination_direction.z * cos_table_lookup(rotation.y));
            if (state_values[0] < cos_table_lookup(0x1000)) {
                turn_toward_target_direction(1280);
                update_ground_contact();
            }
        }
        check_collisions();
        break;
    }
}

void TObjEneMe3Stelth::state_ambush(s32 reason) {
    Vec pos;
    switch (reason) {
    case ENEMY_STATE_ENTER:
        this->requested_action = 0;
        this->set_next_mode(MODE_RESET);
        this->set_intangible();
        this->behavior_flags |= 7;
        this->fade.start_fade_in();
        VecCopy(&pos, &this->position);
        pos.y = this->body_y - 10.0f;
        play_appear_effects(&pos);
        break;
    case ENEMY_STATE_DECIDE:
        if (this->fade.advance_toward_max() != 0) {
            this->transition_enemy_state(MODE_REVEAL);
            break;
        }
    case ENEMY_STATE_UPDATE:
        break;
    case ENEMY_STATE_LEAVE:
        this->behavior_flags &= ~4;
        break;
    }
}

void TObjEneMe3Stelth::state_reveal(s32 reason) {
    s32 t;
    switch (reason) {
    case ENEMY_STATE_ENTER:
        requested_action = 0;
        set_next_mode(MODE_APPEAR);
        set_intangible();
        behavior_flags &= ~7;
        state_step = 0;
        state_timer = 0;
        break;
    case ENEMY_STATE_DECIDE:
        if (state_step > 30) {
            transition_enemy_state(MODE_APPEAR);
        }
        break;
    case ENEMY_STATE_UPDATE:
        advance_animation();
        if (state_step == 0) {
            if (update_target_acquisition(200.0f) != 0) {
                state_step = 1;
                static const u32 color_mask = 0xFFFF00FF;
                material_color = 0x1C00FFFF;
                material_color &= color_mask;
                state_timer = 0;
            }
        } else {
            state_step += 1;
            state_timer += 16;
            if (state_timer > 0xFF) {
                state_timer = 0xFF;
            }
            t = state_timer;
            material_color = (t << 24) | (material_color & 0x00FFFFFF);
            if (enemy_validate_retained_target() == 0) {
                state_step = 0;
                material_color = 0;
            }
        }
        update_ground_contact();
        update_distance_state();
        check_collisions();
        body_offset_y = body_y - position.y;
        break;
    case ENEMY_STATE_LEAVE:
        material_color = 0x1C00FFFF;
        body_offset_y = 0.0f;
        break;
    }
}

void TObjEneMe3Stelth::state_appear(s32 reason) {
    f32 node_world_y;
    f32 node_height;

    switch (reason) {
    case ENEMY_STATE_ENTER:
        requested_action = 1;
        set_next_mode(MODE_WAIT);
        clear_intangible();
        behavior_flags &= ~6;
        behavior_flags |= 1;
        state_step = APPEAR_STEP_START;
        move_speed = 0.0f;
        if (enemy_has_live_target() != 0) {
            enemy_copy_target_destination();
            update_velocity();
        }
        break;
    case ENEMY_STATE_DECIDE:
        if (state_step == APPEAR_STEP_DONE) {
            transition_enemy_state(MODE_WAIT);
        }
        break;
    case ENEMY_STATE_UPDATE:
        switch (state_step) {
        case APPEAR_STEP_START:
            node_height = get_node_world_y();
            advance_animation();
            state_values[0] = get_node_world_y();
            body_y = body_y + (node_height - state_values[0]);
            state_step = APPEAR_STEP_FALL;
            body_offset_y = body_y - position.y;
            break;
        case APPEAR_STEP_FALL:
            advance_animation();
            if (frame > 29.0f) {
                frame = 29.0f;
            }
            move_speed -= 0.3f;
            if (move_speed < -5.0f) {
                move_speed = -5.0f;
            }
            body_y = body_y + move_speed;
            node_world_y = get_node_world_y();
            body_y = body_y - (node_world_y - state_values[0]);
            state_values[0] = node_world_y;
            if (body_y < position.y) {
                body_y = position.y;
                state_step = APPEAR_STEP_LAND;
                play_hit_effect();
            }
            break;
        case APPEAR_STEP_LAND:
            if (test_motion_held()) {
                requested_action = 9;
                state_step = APPEAR_STEP_DONE;
                body_y = position.y;
                body_offset_y = 0.0f;
            }
            advance_animation();
            break;
        }
        update_ground_contact();
        update_distance_state();
        check_collisions();
        body_offset_y = body_y - position.y;
        break;
    case ENEMY_STATE_LEAVE:
        behavior_flags &= ~1;
        body_offset_y = 0.0f;
        break;
    }
}

void TObjEneMe3Stelth::state_chase_target(s32 mode) {
    switch (mode) {
    case ENEMY_STATE_ENTER:
        requested_action = 10;
        set_next_mode(MODE_CHASE_TARGET);
        clear_intangible();
        behavior_flags &= ~7;
        destination_distance = 300.0f;
        move_speed = stelth_movement_params[variant_index]->walk_speed;
        state_values[0] = 0.0f;
        return;
    case ENEMY_STATE_DECIDE:
        if (current_target == NULL) {
            on_target_lost();
            transition_enemy_state(MODE_WAIT);
            return;
        }
        if (is_in_sword_range(state_values[0]) != 0) {
            transition_enemy_state(MODE_SWORD);
            return;
        }
        if (check_target_in_range() != 0) {
            transition_enemy_state(MODE_F_ATTACK);
        }
    case ENEMY_STATE_LEAVE:
        return;
    case ENEMY_STATE_UPDATE:
        advance_animation();
        if (update_target_acquisition(200.0f) != 0) {
            enemy_copy_target_destination();
            update_velocity();
            spawn_footstep_effects();
            state_values[0] = __fmadds(destination_direction.x, sin_table_lookup(rotation.y),
                                       destination_direction.z * cos_table_lookup(rotation.y));
            if (state_values[0] < cos_table_lookup(0x1000)) {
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

void TObjEneMe3Stelth::state_f_attack(s32 reason) {
    Vec v;
    Vec points[2];
    f32 t;
    s32 ang;
    Vec *entry;
    switch (reason) {
    case ENEMY_STATE_ENTER:
        this->requested_action = 6;
        this->set_next_mode(MODE_CHASE_TARGET);
        this->clear_intangible();
        this->behavior_flags &= ~7;
        this->behavior_flags |= 0x10000;
        this->state_step = F_ATTACK_STEP_BLEND_IN;
        this->move_speed = 0.0f;
        this->set_active();
        break;
    case ENEMY_STATE_DECIDE:
        if (this->state_step == F_ATTACK_STEP_CANCEL || this->test_motion_held()) {
            if (this->update_ground_contact() == 0) {
                this->transition_enemy_state(MODE_VANISH);
            } else {
                this->transition_enemy_state(MODE_CHASE_TARGET);
            }
        }
        break;
    case ENEMY_STATE_UPDATE:
        switch (this->state_step) {
        case F_ATTACK_STEP_BLEND_IN:
            this->advance_animation();
            if (this->motion_flags & MOTION_BLEND_DONE) {
                this->state_step = F_ATTACK_STEP_TURN;
            }
            this->update_ground_contact();
            this->check_collisions();
            break;
        case F_ATTACK_STEP_TURN:
            this->advance_animation();
            if (validate_target() != 0) {
                this->enemy_copy_target_destination();
                this->update_velocity();
                ang =
                    (s32)(RADIANS_TO_ANGLE * atan2_float(this->destination_direction.x, this->destination_direction.z));
            } else {
                ang = this->rotation.y;
            }
            this->rotation.y = approach_angle_limited(this->rotation.y, ang, 0x1000);
            if (this->is_passing_frame(10.0f)) {
                this->state_step = F_ATTACK_STEP_CHECK_PATH;
            }
            this->update_ground_contact();
            this->check_collisions();
            break;
        case F_ATTACK_STEP_CHECK_PATH:
            this->advance_animation();
            if (validate_target() != 0) {
                this->enemy_copy_target_destination();
                this->update_velocity();
            }
            if (this->frame + this->play_speed >= 14.0f) {
                if (this->test_body_collision(this->rotation.y, this->destination_distance - 20.0f) != 0) {
                    this->state_step = F_ATTACK_STEP_CANCEL;
                } else {
                    t = this->destination_distance - 20.0f;
                    VecCopy(&v, &this->position);
                    v.x = __fmadds(this->destination_direction.x, t, v.x);
                    v.y += 20.0f;
                    v.z = __fmadds(this->destination_direction.z, t, v.z);
                    if (csnVecterUnder(&v, 0x15) != 0) {
                        if (this->room == find_section_at_position(&v)) {
                            this->state_step = F_ATTACK_STEP_LEAP;
                            this->state_values[0] = (this->destination_distance - 20.0f) / 12.857143f;
                            this->set_invulnerable();
                            play_sound_effect(0x3A835, &this->position, 0, 0);
                        } else {
                            this->state_step = F_ATTACK_STEP_CANCEL;
                        }
                    } else {
                        this->state_step = F_ATTACK_STEP_CANCEL;
                    }
                }
            }
            this->update_ground_contact();
            this->check_collisions();
            break;
        case F_ATTACK_STEP_LEAP:
            this->advance_animation();
            if (this->frame + this->play_speed >= 23.0f) {
                this->state_step = F_ATTACK_STEP_LAND;
                this->clear_invulnerable();
                this->play_hit_effect();
            }
            this->move_with_wall_slide_commit(this->destination_direction.x, this->destination_direction.z,
                                              this->state_values[0]);
            this->check_collisions();
            break;
        case F_ATTACK_STEP_LAND:
            this->advance_animation();
            if (this->is_passing_frame(25.0f)) {
                if (this->enemy_check_target_valid() != 0) {
                    if (this->current_target->select_melee_contact_body(this, 1.0f) != 0) {
                        this->current_target->receive_physical_attack(this, 1.0f);
                        this->current_target->apply_knockback_from_attacker(this, 3.0f);
                    }
                }
                play_sound_effect(0x3A838, &this->position, 0, 0);
            }
            this->state_values[0] *= 0.85f;
            this->move_with_wall_slide_on_ground(this->destination_direction.x, this->destination_direction.z,
                                                 this->state_values[0]);
            this->check_collisions();
            break;
        }
        if (this->state_step != F_ATTACK_STEP_BLEND_IN) {
            entry = me3_stelth_trail_buffer->lookup(this->frame);
            if (entry != NULL) {
                push_matrix();
                set_matrix_identity(0);
                post_translate_matrix((f32 *)&this->position);
                rotate_matrix_y(0, this->rotation.y);
                matrix_mult_vec_array(NULL, entry, points, 2);
                pop_matrix();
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

void TObjEneMe3Stelth::state_sword(s32 reason) {
    s32 target_angle;
    f32 cur_frame;
    switch (reason) {
    case ENEMY_STATE_ENTER:
        this->requested_action = 7;
        this->set_next_mode(MODE_WARP);
        this->clear_intangible();
        this->behavior_flags &= ~7;
        this->behavior_flags |= 0x10000;
        this->state_step = SWORD_STEP_SWING;
        this->state_timer = 0;
        return;
    case ENEMY_STATE_DECIDE:
        if (this->test_motion_held()) {
            this->select_next_attack_state();
        }
    case ENEMY_STATE_LEAVE:
        return;
    case ENEMY_STATE_UPDATE:
        this->advance_animation();
        switch (this->state_step) {
        case SWORD_STEP_SWING:
            this->attack_and_unequip();
            if (this->frame < 20.0f) {
                if (validate_target() != 0) {
                    this->enemy_copy_target_destination();
                    this->update_velocity();
                    target_angle = (s32)(RADIANS_TO_ANGLE *
                                         atan2_float(this->destination_direction.x, this->destination_direction.z));
                } else {
                    target_angle = this->rotation.y;
                }
                this->rotation.y = approach_angle_limited(this->rotation.y, target_angle, 0x300);
                this->destination_direction.x = sin_table_lookup(this->rotation.y);
                this->destination_direction.z = cos_table_lookup(this->rotation.y);
            }
            this->apply_effect_pair();
            spawn_footstep_effects();
            cur_frame = this->frame;
            if ((cur_frame >= 0.0f) && (cur_frame <= 5.0f)) {
                move_to_shot_position(this->destination_direction.x, this->destination_direction.z,
                                      stelth_movement_params[this->variant_index]->sword_lunge_speed);
            } else {
                this->update_ground_contact();
            }
            if (this->frame >= 25.0f) {
                this->frame = 25.0f;
                this->state_step = SWORD_STEP_HOLD;
            }
            break;
        case SWORD_STEP_HOLD:
            this->state_timer++;
            if (this->state_timer <= stelth_movement_params[this->variant_index]->sword_hold_frames) {
                this->frame = 25.0f;
            }
            this->update_ground_contact();
            break;
        }
        this->check_collisions();
        break;
    }
}

void TObjEneMe3Stelth::state_backstep(s32 reason) {
    switch (reason) {
    case ENEMY_STATE_ENTER:
        this->requested_action = 3;
        this->set_next_mode(MODE_CHASE_TARGET);
        this->clear_intangible();
        this->behavior_flags &= ~7;
        this->attack_count = 0;
        this->state_step = BACKSTEP_STEP_DONE;
        if (this->acquire_target(200.0f) != 0) {
            this->enemy_copy_target_destination();
            this->update_velocity();
            this->backstep_angle =
                (s32)(RADIANS_TO_ANGLE * atan2_float(this->destination_direction.x, this->destination_direction.z));
            if (this->test_body_collision(this->backstep_angle + ANGLE_DEGREES(180), 80.0f) == 0) {
                this->destination_direction.x *= -1.0f;
                this->destination_direction.z *= -1.0f;
                this->state_step = BACKSTEP_STEP_TURN;
                this->move_speed = 7.111111f;
            }
        }
        this->set_active();
        return;
    case ENEMY_STATE_DECIDE:
        if (this->state_step == BACKSTEP_STEP_DONE) {
            if ((this->stealthed == 0) && (this->random_ratio() <= this->stealth_on_chance)) {
                this->transition_enemy_state(MODE_STEALTH_ON);
                return;
            }
            if (this->random_ratio() <= this->technique_chance) {
                if (this->is_alternate_variant()) {
                    if (this->random_ratio() > stelth_movement_params[this->variant_index]->support_tech_chance) {
                        this->transition_enemy_state(MODE_CAST_BARTA);
                        return;
                    }
                    this->transition_enemy_state(MODE_CAST_TECHNIQUE);
                    return;
                }
                this->transition_enemy_state(MODE_CAST_BARTA);
                return;
            }
            if (this->random_ratio() <= this->warp_chance) {
                this->transition_enemy_state(MODE_WARP);
                return;
            }
            this->transition_enemy_state(MODE_CHASE_TARGET);
        }
        return;
    case ENEMY_STATE_UPDATE:
        this->advance_animation();
        switch (this->state_step) {
        case BACKSTEP_STEP_TURN:
            this->rotation.y = approach_angle_limited(this->rotation.y, this->backstep_angle, ANGLE_DEGREES(70));
            if ((this->frame + this->play_speed) >= 15.0f) {
                this->state_step = BACKSTEP_STEP_JUMP;
                this->set_invulnerable();
                play_sound_effect(0x3A835, &this->position, 0, 0);
            }
            this->update_ground_contact();
            this->check_collisions();
            return;
        case BACKSTEP_STEP_JUMP:
            if ((this->frame + this->play_speed) >= 24.0f) {
                this->state_step = BACKSTEP_STEP_LAND;
                this->clear_invulnerable();
                this->play_hit_effect();
            }
            this->move_clamped_on_ground(this->destination_direction.x, this->destination_direction.z,
                                         this->move_speed);
            return;
        case BACKSTEP_STEP_LAND:
            if (this->test_motion_held()) {
                this->state_step = BACKSTEP_STEP_DONE;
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

void TObjEneMe3Stelth::state_cast_technique(s32 reason) {
    switch (reason) {
    case ENEMY_STATE_ENTER:
        requested_action = 8;
        set_next_mode(MODE_CAST_TECHNIQUE);
        clear_intangible();
        behavior_flags &= ~6;
        behavior_flags |= 1;
        state_step = CAST_TECHNIQUE_STEP_CAST;
        state_timer = 0;
        return;
    case ENEMY_STATE_DECIDE:
        if (state_timer > stelth_movement_params[variant_index]->cast_duration) {
            transition_enemy_state(MODE_CHASE_TARGET);
        }
    case ENEMY_STATE_LEAVE:
        return;
    case ENEMY_STATE_UPDATE:
        advance_animation();
        switch (state_step) {
        case CAST_TECHNIQUE_STEP_CAST:
            if (test_motion_held()) {
                create_resta_effect();
                if (check_v2_mode()) {
                    state_step = CAST_TECHNIQUE_STEP_SUPPORT;
                } else {
                    state_step = CAST_TECHNIQUE_STEP_WAIT;
                }
                state_timer = 0;
            }
            break;
        case CAST_TECHNIQUE_STEP_WAIT:
            state_timer++;
            break;
        case CAST_TECHNIQUE_STEP_SUPPORT:
            state_timer++;
            if (state_timer == 5) {
                TTecSifta::create(this, &position,
                                  clamp_frame_index(stelth_movement_params[variant_index]->support_tech_level));
            } else if (state_timer == 10) {
                TTecDeband::create(this, &position,
                                   (s32)(clamp_frame_index(stelth_movement_params[variant_index]->support_tech_level)));
                state_step = CAST_TECHNIQUE_STEP_WAIT;
                state_timer = 0;
            }
            break;
        }
        update_ground_contact();
        break;
    }
}

void TObjEneMe3Stelth::state_wait(s32 mode) {
    switch (mode) {
    case ENEMY_STATE_ENTER:
        this->requested_action = 9;
        this->set_next_mode(MODE_WAIT);
        this->behavior_flags &= ~7;
        this->set_intangible();
        this->attack_count = 0;
        this->state_step = 0;
        break;
    case ENEMY_STATE_DECIDE:
        if (this->update_target_acquisition(200.0f) != 0) {
            this->transition_enemy_state(MODE_CHASE_TARGET);
        } else if (this->state_step >= 90) {
            this->transition_enemy_state(MODE_VANISH);
        }
        break;
    case ENEMY_STATE_LEAVE:
        break;
    case ENEMY_STATE_UPDATE:
        this->state_step++;
        this->advance_animation();
        this->update_ground_contact();
        this->check_collisions();
        break;
    }
}

void TObjEneMe3Stelth::state_vanish(s32 reason) {
    switch (reason) {
    case ENEMY_STATE_ENTER:
        this->requested_action = 8;
        this->set_next_mode(MODE_CHASE_TARGET);
        this->set_intangible();
        this->behavior_flags &= ~3;
        this->behavior_flags |= 4;
        this->fade.reset_color();
        this->state_step = VANISH_STEP_FADE_OUT;
        return;
    case ENEMY_STATE_DECIDE:
        if (this->state_step == VANISH_STEP_DONE) {
            this->transition_enemy_state(MODE_RESET);
        }
        return;
    case ENEMY_STATE_UPDATE:
        this->advance_animation();
        switch (this->state_step) {
        case VANISH_STEP_MOTION_UNUSED:
            if (this->test_motion_held()) {
                this->state_step = VANISH_STEP_FADE_OUT;
            }
            break;
        case VANISH_STEP_FADE_OUT:
            if (this->fade.decay_value_toward_floor() != 0) {
                this->state_step = VANISH_STEP_DONE;
            }
            break;
        }
        this->update_ground_contact();
        return;
    case ENEMY_STATE_LEAVE:
        this->behavior_flags &= ~4;
        break;
    }
}

void TObjEneMe3Stelth::state_knockback(s32 reason) {
    Vec v;
    f32 c;
    switch (reason) {
    case ENEMY_STATE_ENTER:
        this->requested_action = 4;
        this->advance_animation();
        this->set_active();
        play_sound_effect(0x3A839, &this->position, 0, 0);
        break;
    case ENEMY_STATE_DECIDE:
        if (this->test_motion_held()) {
            if (this->stealthed == 1 && this->random_ratio() <= this->stealth_off_chance) {
                this->transition_enemy_state(MODE_STEALTH_OFF);
            } else {
                this->transition_enemy_state(this->next_mode);
            }
        }
        break;
    case ENEMY_STATE_UPDATE:
        this->advance_animation();
        VecCopy(&v, &this->velocity);
        c = normalize_vector_xz(&v);
        this->move_clamped_on_ground(v.x, v.z, c);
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

void TObjEneMe3Stelth::state_death(s32 reason) {
    Vec ofs;
    Vec v;
    switch (reason) {
    case ENEMY_STATE_ENTER:
        requested_action = 5;
        refresh_and_send_entity_flags();
        disable_body_collision();
        behavior_flags &= ~0xF;
        state_step = DEATH_STEP_FALL_DOWN;
        break;
    case ENEMY_STATE_DECIDE:
        break;
    case ENEMY_STATE_UPDATE:
        switch (state_step) {
        case DEATH_STEP_FALL_DOWN:
            advance_animation();
            if (is_passing_frame(18.0f) || is_passing_frame(28.0f)) {
                play_sound_effect(0x3A836, &position, 0, 0);
            }
            if (test_motion_held()) {
                state_step = DEATH_STEP_DELAY;
                state_timer = 0;
                ofs.x = 0.0f;
                ofs.y = 10.0f;
                ofs.z = 20.0f;
                rotate_y_and_translate(&ofs, &position, rotation.y);
                spawn_effect_f8(&ofs, 20);
            } else if (is_passing_frame(2.0f)) {
                behavior_flags |= 8;
            } else if (is_passing_frame(6.0f)) {
                behavior_flags &= ~8;
                stealthed = 0;
            }
            break;
        case DEATH_STEP_DELAY:
            state_timer++;
            if (state_timer >= 20) {
                state_step = DEATH_STEP_DESTROY;
                behavior_flags |= 2;
                create_breakup_mdl(me3_stelth_breakup_model, &me3_stelth_breakup_params, texlist, &position,
                                   rotation.y);
                VecCopy(&v, (const Vec *)&position);
                v.x = __fmadds(20.0f, sin_table_lookup(rotation.y), v.x);
                v.z = __fmadds(20.0f, cos_table_lookup(rotation.y), v.z);
                trigger_dell_biter_events(&v);
                play_sound_effect(0x3AD3A, &position, 0, 0);
            }
            update_ground_contact();
            break;
        case DEATH_STEP_DESTROY:
            queue_destruction();
            break;
        }
        break;
    case ENEMY_STATE_LEAVE:
        behavior_flags &= ~8;
        break;
    }
}

void TObjEneMe3Stelth::state_warp(s32 reason) {
    Vec v;
    Vec p;
    Vec q;
    s32 arr[3];
    s32 i;
    s32 ang;
    switch (reason) {
    case ENEMY_STATE_ENTER:
        this->requested_action = 12;
        this->set_next_mode(MODE_WARP);
        this->set_intangible();
        this->behavior_flags &= ~6;
        this->behavior_flags |= 1;
        this->state_step = WARP_STEP_MOTION;
        break;
    case ENEMY_STATE_DECIDE:
        if (this->state_step == WARP_STEP_DONE) {
            this->stealthed = 1;
            this->behavior_flags |= 0x40000;
            this->set_collision_body_flags(0, COLLISION_BODY_NO_LOCK_ON);
            if (this->random_ratio() <= this->technique_chance) {
                if (this->is_alternate_variant()) {
                    if (this->random_ratio() > stelth_movement_params[this->variant_index]->support_tech_chance) {
                        this->transition_enemy_state(MODE_CAST_BARTA);
                    } else {
                        this->transition_enemy_state(MODE_CAST_TECHNIQUE);
                    }
                } else {
                    this->transition_enemy_state(MODE_CAST_BARTA);
                }
            } else {
                this->transition_enemy_state(MODE_FADE_IN);
            }
        }
        break;
    case ENEMY_STATE_UPDATE:
        switch (this->state_step) {
        case WARP_STEP_MOTION:
            this->advance_animation();
            if (this->test_motion_held()) {
                this->behavior_flags |= 4;
                this->fade.reset_color();
                VecCopy(&v, &this->position);
                v.y = this->body_y - 20.0f;
                this->state_step = WARP_STEP_FADE_OUT;
                play_sound_effect(0x3B23B, &this->position, 0, 0);
            }
            this->update_ground_contact();
            this->check_collisions();
            break;
        case WARP_STEP_FADE_OUT:
            if (this->fade.decay_value_toward_floor() != 0) {
                this->behavior_flags |= 2;
                if (this->update_target_acquisition(200.0f) != 0) {
                    if (this->current_target == NULL) {
                        break;
                    }
                    arr[0] = (s32)(3.0f * this->random_ratio()) - 1;
                    arr[1] = (s32)(2.0f * this->random_ratio()) - 1;
                    if (arr[1] <= arr[0]) {
                        arr[1]++;
                    }
                    arr[2] = -(arr[0] + arr[1]);
                    for (i = 0; i < 3; i++) {
                        VecCopy(&p, &this->current_target->position);
                        ang = this->current_target->rotation.y + ((arr[i] + 1) << 14);
                        p.x = __fmadds(20.0f, cos_table_lookup(ang), p.x);
                        p.z = __fnmsubs(20.0f, sin_table_lookup(ang), p.z);
                        p.y += 5.0f;
                        VecCopy(&q, &p);
                        q.x += p.x - this->current_target->position.x;
                        q.z += p.z - this->current_target->position.z;
                        if (check_move_collision(&q) == 0 &&
                            csnVector(&this->current_target->position, &q, 0x88E0) == 0 &&
                            csnVectorUnder(&p, this->ground_candidates.groups, 0x15) != 0 &&
                            find_section_at_position(&p) == this->room) {
                            VecCopy(&this->position, &p);
                            this->rotation.y = ang + ANGLE_DEGREES(270);
                            break;
                        }
                    }
                }
                this->state_step = WARP_STEP_DONE;
            }
            break;
        }
        break;
    case ENEMY_STATE_LEAVE:
        this->behavior_flags &= ~4;
        break;
    }
}

void TObjEneMe3Stelth::add_instance(NJS_OBJECT *node) {
    load_projection_tex_matrix(stelth_projection_texture_handle);
    me3_stelth_render_node_index = me3_stelth_render_node_index + 1;
}

void TObjEneMe3Stelth::render() {
    s32 detail;
    s32 draw;
    if (check_demo_mode()) {
        draw_with_debug_info();
        return;
    }
    is_alternate_variant();
    if (behavior_flags & 2) {
        detail = 0;
    } else if (is_online()) {
        detail = classify_actor_view_detail(view_detail_near_depth, view_detail_far_depth, 15.0f);
    } else if (update_object_view_visibility(400.0f, 15.0f) != 0) {
        detail = 1;
    } else {
        detail = 0;
    }
    if (stealthed != 0 && !is_split_screen() && TEffParticleModelListCtrl::enqueue_in_instance(this) != 0) {
        return;
    }
    if (detail != 0) {
        update_player_state_default();
        update_secondary_light();
        saved_model_render_flags = model_render_flags;
        enable_model_depth_write();
        toggle_particle_effect();
        saved_chunk_polygon_flags_and_mask = chunk_polygon_flags_and_mask;
        saved_chunk_polygon_flags_or_mask = chunk_polygon_flags_or_mask;
        saved_model_draw_color = model_material_color;
        if (is_split_screen()) {
            s32 i;
            for (i = 0; i < 3; i++) {
                if (me3_stelth_material_color_pointers[i] != 0) {
                    *me3_stelth_material_color_pointers[i] = material_color;
                }
            }
            draw = 1;
            if (stealthed != 0) {
                if (behavior_flags & 8) {
                    fade.set_flags_and_apply_damage_color();
                } else {
                    model_render_flags |= 0x820;
                    NJS_ARGB c = stelth_render_color_a;
                    set_constant_material(&c);
                    set_chunk_material_override_pair(NJD_FST_MASK, NJD_FST_UA);
                }
                if (defer_render() != 0) {
                    draw = 0;
                }
            } else if (apply_fade_if_flag_4() != 0) {
                if (defer_render() != 0) {
                    draw = 0;
                }
            } else {
                model_render_flags |= 0x820;
                NJS_ARGB c = stelth_render_color_b;
                set_constant_material(&c);
                set_chunk_material_override_pair(NJD_FST_MASK, NJD_FST_UA);
            }
            if (draw != 0) {
                set_texture_list(texlist);
                push_matrix();
                post_translate_matrix(&position.x);
                translate_matrix(0, 0.0f, body_offset_y, 0.0f);
                rotate_matrix_y(0, rotation.y);
                me3_stelth_render_node_index = 0;
                if (detail == 1) {
                    TObjMotion::draw();
                } else {
                    draw_motion_model();
                }
                pop_matrix();
            }
            if (stealthed != 0) {
                if (behavior_flags & 8) {
                    fade.clear_flag_and_notify();
                }
            } else {
                clear_fade_if_flag_4();
            }
        } else {
            s32 i;
            if (stealthed != 0) {
                begin_effect_render();
                if (behavior_flags & 8) {
                    setup_capture_blend_tev();
                    model_render_flags |= 0x8021;
                    NJS_ARGB c = me3_stelth_render_color;
                    set_constant_material(&c);
                    set_color_blend_mode(1, 4, 5, 0);
                } else {
                    setup_particle_tev(0);
                }
            } else {
                model_render_flags |= 0x8021;
                NJS_ARGB c = me3_stelth_secondary_render_color;
                set_constant_material(&c);
                set_color_blend_mode(1, 4, 5, 0);
            }
            set_texture_list(texlist);
            for (i = 0; i < 3; i++) {
                if (me3_stelth_material_color_pointers[i] != 0) {
                    *me3_stelth_material_color_pointers[i] = material_color;
                }
            }
            apply_fade_if_flag_4();
            push_matrix();
            post_translate_matrix(&position.x);
            translate_matrix(0, 0.0f, body_offset_y, 0.0f);
            rotate_matrix_y(0, rotation.y);
            me3_stelth_render_node_index = 0;
            projection_scroll += 0x222;
            stelth_projection_texture_handle = projection_scroll;
            set_model_node_callback(add_instance);
            if (stealthed != 0) {
                set_ginja_draw_list_mask(3);
            }
            if (detail == 1) {
                draw_ginja_motion_model();
            } else {
                draw_model();
            }
            if (stealthed != 0) {
                set_ginja_draw_list_mask(2);
            }
            set_model_node_callback(0);
            pop_matrix();
            clear_fade_if_flag_4();
            if (stealthed != 0) {
                reset_particle_tev();
            }
        }
        model_material_color = saved_model_draw_color;
        chunk_polygon_flags_and_mask = saved_chunk_polygon_flags_and_mask;
        chunk_polygon_flags_or_mask = saved_chunk_polygon_flags_or_mask;
        end_effect_render();
        model_render_flags = saved_model_render_flags;
        update_primary_light();
    }
    end_effect_render();
}

void TObjEneMe3Stelth::setup_move() {
    if (get_target_info() != 0) {
        setup_move_bounds();
        init_variant();
    }
}

void TObjEneMe3Stelth::draw_with_debug_info() {
    GinjaTextureState *save[3];
    s32 flag;
    NJS_MOTION *motion;
    f32 frame;
    if (get_target_info() != 0) {
        if (starts_stealthed()) {
            debug_printf_at(pack_debug_text_position(0, 2), stelth_debug_stelth_enable);
        } else {
            debug_printf_at(pack_debug_text_position(0, 2), stelth_debug_stelth_disable);
        }
        if (is_angle_in_range()) {
            debug_printf_at(pack_debug_text_position(15, 2), stelth_debug_appear_ground);
        } else {
            debug_printf_at(pack_debug_text_position(15, 2), stelth_debug_appear_roof);
        }
        queue_debug_text(pack_debug_text_position(0, 4), stelth_debug_tecniq_attack);
        queue_debug_text(pack_debug_text_position(0, 3), stelth_debug_stelth_on);
        queue_debug_text(pack_debug_text_position(0, 6), stelth_debug_stelth_off);
        queue_debug_text(pack_debug_text_position(0, 5), stelth_debug_warp);
        if (is_alternate_variant()) {
            debug_printf_at(pack_debug_text_position(0, 9), stelth_debug_tex_spigell);
        } else {
            debug_printf_at(pack_debug_text_position(0, 9), stelth_debug_tex_berill);
        }
    }
    flag = is_alternate_variant();
    if (update_object_view_visibility(400.0f, 15.0f) != 0) {
        set_texture_list(texlist);
        toggle_particle_effect();
        if (flag != 0) {
            NJS_TEXNAME *textures = texlist->textures;
            s32 i;
            for (i = 0; i < 3; i++) {
                save[i] = textures[i].texture;
            }
            for (i = 0; i < 3; i++) {
                textures[i].texture = textures[i + 3].texture;
            }
        }
        push_matrix();
        post_translate_matrix((f32 *)&position);
        rotate_matrix_y(0, rotation.y);
        scale_matrix(0, 1.0f, 1.0f, 1.0f);
        {
            s32 i;
            for (i = 0; i < 3; i++) {
                if (me3_stelth_material_color_pointers[i] != NULL) {
                    *me3_stelth_material_color_pointers[i] = 0xB000FFB0;
                }
            }
        }
        if (mode == MODE_RESET) {
            s32 idx = requested_action;
            if (idx < 0) {
                idx = 0;
            } else if (idx >= 13) {
                idx = 12;
            }
            motion = (NJS_MOTION *)motion_list[action_table[idx].motion].motion;
            frame = parameters[3];
            if (frame < 0.0f) {
                frame = 0.0f;
            } else if (frame > (motion->nbFrame - 1)) {
                frame = (motion->nbFrame - 1);
            }
            set_ginja_draw_list_mask(3);
            set_motion_packed_rotation();
            draw_ginja_model_with_motion(model, motion, frame);
            clear_motion_packed_rotation();
            set_ginja_draw_list_mask(1);
            current_motion = motion;
            this->frame = frame;
            frame = get_node_world_y();
            print_float_padded(pack_debug_text_position(0, 7), 5, frame);
        } else {
            model_render_flags &= ~0x400;
        }
        pop_matrix();
        if (flag != 0) {
            s32 i;
            NJS_TEXNAME *textures = texlist->textures;
            for (i = 0; i < 3; i++) {
                textures[i].texture = save[i];
            }
        }
        end_effect_render();
    }
}

void TObjEneMe3Stelth::state_stealth_on(s32 mode) {
    switch (mode) {
    case ENEMY_STATE_ENTER:
        this->requested_action = 12;
        this->set_next_mode(MODE_CHASE_TARGET);
        this->clear_intangible();
        this->behavior_flags &= ~0xE;
        this->behavior_flags |= 1;
        this->state_step = STEALTH_ON_STEP_START;
        play_sound_effect(0x3B23B, &this->position, 0, 0);
        return;
    case ENEMY_STATE_DECIDE:
        if (this->state_step == STEALTH_ON_STEP_DONE) {
            this->transition_enemy_state(MODE_CHASE_TARGET);
            this->behavior_flags &= ~1;
            this->behavior_flags |= 0x40000;
            this->set_collision_body_flags(0, COLLISION_BODY_NO_LOCK_ON);
        }
        return;
    case ENEMY_STATE_UPDATE:
        this->advance_animation();
        if (this->test_motion_held()) {
            this->state_step = STEALTH_ON_STEP_DONE;
        } else if (is_split_screen()) {
            switch (this->state_step) {
            case STEALTH_ON_STEP_START:
                if (this->is_passing_frame(4.0f)) {
                    this->behavior_flags |= 8;
                    this->fade.reset_obstruction_fade();
                    this->state_step = STEALTH_ON_STEP_FADE;
                }
                break;
            case STEALTH_ON_STEP_FADE:
                if (this->fade.advance_timer(0.2f) != 0) {
                    this->behavior_flags &= ~8;
                    this->stealthed = 0;
                    this->state_step = STEALTH_ON_STEP_FADED;
                }
                break;
            }
        } else if (this->is_passing_frame(25.0f)) {
            this->behavior_flags |= 8;
            this->stealthed = 1;
        } else if (this->is_passing_frame(29.0f)) {
            this->behavior_flags &= ~8;
        }
        this->update_ground_contact();
        this->check_collisions();
        return;
    case ENEMY_STATE_LEAVE:
        this->behavior_flags &= ~8;
        break;
    }
}

void TObjEneMe3Stelth::state_stealth_off(s32 reason) {
    switch (reason) {
    case ENEMY_STATE_ENTER:
        this->requested_action = 11;
        this->set_next_mode(MODE_CHASE_TARGET);
        this->clear_intangible();
        this->behavior_flags &= ~0xE;
        this->behavior_flags |= 1;
        this->behavior_flags |= 0x40000;
        this->clear_collision_body_flags(0, COLLISION_BODY_NO_LOCK_ON);
        this->state_step = STEALTH_OFF_STEP_START;
        play_sound_effect(0x3B23B, &this->position, 0, 0);
        break;
    case ENEMY_STATE_DECIDE:
        if (this->state_step == STEALTH_OFF_STEP_DONE) {
            this->transition_enemy_state(MODE_CHASE_TARGET);
            this->behavior_flags &= ~1;
        }
        break;
    case ENEMY_STATE_UPDATE:
        this->advance_animation();
        if (this->test_motion_held()) {
            this->state_step = STEALTH_OFF_STEP_DONE;
        } else if (is_split_screen()) {
            switch (this->state_step) {
            case STEALTH_OFF_STEP_START:
                if (this->is_passing_frame(4.0f)) {
                    this->behavior_flags |= 8;
                    NJS_ARGB q = me3_stelth_offset_vec;
                    this->fade.copy_color(&q);
                    this->state_step = STEALTH_OFF_STEP_FADE;
                }
                break;
            case STEALTH_OFF_STEP_FADE:
                if (this->fade.decay_value_toward_floor() != 0) {
                    this->behavior_flags &= ~8;
                    this->stealthed = 0;
                    this->state_step = STEALTH_OFF_STEP_FADED;
                }
                break;
            }
        } else if (this->is_passing_frame(4.0f)) {
            this->behavior_flags |= 8;
        } else if (this->is_passing_frame(6.0f)) {
            this->behavior_flags &= ~8;
            this->stealthed = 0;
        }
        this->update_ground_contact();
        this->check_collisions();
        break;
    case ENEMY_STATE_LEAVE:
        this->behavior_flags &= ~8;
        this->stealthed = 0;
        break;
    }
}

void TObjEneMe3Stelth::state_cast_barta(s32 reason) {
    Vec d;
    Vec out;
    s32 r;
    switch (reason) {
    case ENEMY_STATE_ENTER:
        this->requested_action = 10;
        this->set_next_mode(MODE_CHASE_TARGET);
        this->clear_intangible();
        this->behavior_flags &= ~0x7;
        this->behavior_flags |= 0x10000;
        this->enemy_copy_target_destination();
        this->state_step = CAST_BARTA_STEP_AIM;
        break;
    case ENEMY_STATE_DECIDE:
        if (this->state_step == CAST_BARTA_STEP_DONE) {
            this->transition_enemy_state(MODE_CHASE_TARGET);
        }
        break;
    case ENEMY_STATE_UPDATE:
        this->update_prev_position();
        switch (this->state_step) {
        case CAST_BARTA_STEP_AIM:
        default:
            if (this->current_target == NULL) {
                this->transition_enemy_state(MODE_CHASE_TARGET);
                break;
            }
            {
                if (select_enemy_destination(this->destination, 1) != 0) {
                    copy_position_if_valid(this->body_center);
                    this->body_center.y += 5.0f;
                    r = enemy_turn_toward_dest(this->movementParameters->turn_speed);
                    enemy_set_heading_velocity(this->movementParameters->move_speed, this, this->rotation.y);
                    move_with_wall_slide();
                } else {
                    VecCopy(&d, &this->destination);
                    subtract_vector(&d, &this->body_center);
                    r = this->turn_toward_direction(this->movementParameters->turn_speed, &d);
                }
            }
            if (r < 256) {
                this->state_step = CAST_BARTA_STEP_CAST;
                this->requested_action = 8;
            } else {
                this->requested_action = 10;
            }
            break;
        case CAST_BARTA_STEP_CAST:
            this->advance_animation();
            if (this->test_motion_held()) {
                this->state_timer = 0;
                this->state_step = CAST_BARTA_STEP_WAIT;
            }
            if (this->is_passing_frame(10.0f)) {
                this->advance_animation();
                push_matrix_from(identity_matrix);
                post_translate_matrix((f32 *)&this->position);
                rotate_matrix_y(0, this->rotation.y);
                set_motion_packed_rotation();
                this->calc_joint_matrices(10.0f);
                clear_motion_packed_rotation();
                pop_matrix();
                push_matrix_from(anim_model_matrix_array[3]);
                Vec offset = stelth_foie_origin_offset;
                matrix_mult_vec(0, &offset, &out);
                pop_matrix();
                if (this->current_target != NULL) {
                    VecCopy(&d, &this->destination);
                    subtract_vector(&d, &this->body_center);
                    r = this->turn_toward_direction(this->movementParameters->turn_speed, &d);
                } else {
                    r = this->attack_params->attack_angle;
                }
                if (r < this->attack_params->attack_angle / 2 && this->current_target != NULL) {
                    if (game_difficulty_selection == DIFFICULTY_ULTIMATE) {
                        TTecRaFoie::create(
                            this, &out, &this->destination,
                            clamp_frame_index(stelth_movement_params[this->variant_index]->attack_tech_level));
                    } else {
                        TTecGiFoie::create(
                            this, &out,
                            clamp_frame_index(stelth_movement_params[this->variant_index]->attack_tech_level));
                    }
                } else {
                    this->state_step = CAST_BARTA_STEP_DONE;
                }
            }
            break;
        case CAST_BARTA_STEP_WAIT:
            if (++this->state_timer >= 60) {
                this->state_step = CAST_BARTA_STEP_DONE;
            }
            break;
        }
        break;
    case ENEMY_STATE_LEAVE:
        break;
    }
    update_collisions();
}

s32 TObjEneMe3Stelth::check_move_collision(Vec *pos) {
    CollisionBody *body;
    s32 result;
    u32 saved;
    Vec sp;
    body = this->bodies;
    saved = body->flags;
    body->flags = COLLISION_BODY_ENABLED | COLLISION_BODY_NO_RESPONSE_PLAYER | COLLISION_BODY_NO_RESPONSE_ENEMY |
                  COLLISION_BODY_NO_RESPONSE_OBJECT | COLLISION_BODY_NO_RESPONSE_ATTACK | COLLISION_BODY_ENEMY;
    VecCopy(&sp, &this->position);
    VecCopy(&this->position, pos);
    clear_hit_actors();
    this->check_collisions();
    if ((body->flags & COLLISION_BODY_TOUCHES_PLAYER) &&
        get_valid_target_player(this->current_target->get_entity_id()) == 0) {
        VecCopy(&this->position, &sp);
        clear_hit_actors();
        return 1;
    }
    if ((body->flags & COLLISION_BODY_TOUCHES_ENEMY) && get_valid_target_player(this->entity_id) == 0) {
        VecCopy(&this->position, &sp);
        clear_hit_actors();
        return 1;
    }
    result = (body->flags & COLLISION_BODY_TOUCHES_OBJECT) != 0;
    VecCopy(&this->position, &sp);
    clear_hit_actors();
    *body = me3_stelth_collision_body_template;
    body->flags = saved;
    return result;
}

f32 TObjEneMe3Stelth::receive_direct_attack(TObjBase *source, DirectAttackPayload payload, CollisionBody *collider, s32,
                                            s32) {
    if (stealthed == 1 && source->get_entity_id() < FIRST_ENEMY_ID && random_ratio() <= stealth_off_chance) {
        transition_enemy_state(MODE_STEALTH_OFF);
    } else if (mode == MODE_CHASE) {
        transition_enemy_state(MODE_CHASE_TARGET);
    }
    return TObjAction::receive_direct_attack(source, payload, collider, -1, -1);
}

TObjEnemy *TObjEneMe3StelthReal::create(EnemyPlacement *set_data) {
    return new TObjEneMe3StelthReal(tl_04, set_data);
}

TObjEneMe3StelthReal::TObjEneMe3StelthReal(TObject *parent, EnemyPlacement *set_data) : TObjEneMe3Stelth(parent) {
    m_name = me3_stelth_real_class_name;
    invoke_initialization_hook(set_data);
    setup_move_bounds();
    init_common();
    mode = MODE_RESET;
    dispatch_action(mode, ENEMY_STATE_ENTER);
}

TObjEneMe3StelthReal::~TObjEneMe3StelthReal() {}

void TObjEneMe3StelthReal::run_death_reaction() {
    TObjEneMe3Stelth::run_death_reaction();
}

void TObjEneMe3StelthReal::run_hit_reaction() {
    TObjEneMe3Stelth::run_hit_reaction();
}

void TObjEneMe3StelthReal::select_next_attack_state() {
    attack_count = attack_count + 1;
    if (attack_count >= 2 || random_ratio() < 0.5f) {
        transition_enemy_state(MODE_BACKSTEP);
        return;
    }
    transition_enemy_state(MODE_CHASE_TARGET);
}

void TObjEneMe3StelthReal::on_target_lost() {}

void TObjEneMe3Stelth::spawn_footstep_effects() {
    if (this->is_passing_frame(12.0f) || this->is_passing_frame(28.0f)) {
        this->try_spawn_ground_effect(&this->position);
    }
}

// Plays the ground effect on motion frame 23, like spawn_footstep_effects. Dead-stripped from the
// game: only its 23.0f literal remains.
void TObjEneMe3Stelth::spawn_ground_effect_on_frame_23() {
    if (is_passing_frame(23.0f)) {
        try_spawn_ground_effect(&position);
    }
}

void TObjEneMe3Stelth::play_hit_effect() {
    if (try_spawn_ground_effect(&position) != 0) {
        play_sound_effect(0x3A836, &position, 0, 0);
        return;
    }
    spawn_particle_effect(&position, 243);
    play_sound_effect(0x3A836, &position, 0, 0);
}

s32 TObjEneMe3Stelth::try_spawn_ground_effect(const Vec *origin) {
    Vec pos;
    TParticleCtrl *effect;
    CsnHit *hit;
    VecCopy(&pos, origin);
    pos.y += 15.0f;
    hit = csnVectorUnder(&pos, ground_candidates.groups, 0x15);
    if (hit != NULL && (hit->hit_mask & 4)) {
        effect = spawn_particle_effect(&hit->contact[2].point, 73);
        if (effect != NULL) {
            attach_particle_model(effect, TParticleCtrl::get_particle_model(2), TParticleCtrl::get_instance(), 0, 1,
                                  1.0f);
        }
        spawn_particle_effect(&hit->contact[2].point, 164);
        play_ground_contact_sound(&position);
        return 1;
    }
    return 0;
}
