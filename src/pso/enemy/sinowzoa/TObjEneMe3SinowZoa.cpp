
#include "pso/effect/TBreakUpMdl.h"
#include "types.h"
#include "pso/npc/NpcAnimationBinding.h"
#include "pso/system/vector.h"
#include "pso/object/base/TObjMotion.h"
#include "pso/boss/volopt/TBoss3VoloptP01.h"
#include "pso/enemy/deldepth/DelDepthData.h"
#include "pso/enemy/sinowzoa/SinowZoaData.h"

// The Sinow Zoa code's constant objects; string objects are named after their contents.

extern const BreakUpParamRow sinow_zoa_breakup_params = { 20, 0.07f, 2.0f, 0.97f, 0.2f, 2.0f, 1.5f };
// Battle-param row ids for the two Sinow Zoa kinds, one list per table
// TObjEneMe3SinowZoa::load_resources reads.
extern const s32 sinow_zoa_stats_param_ids[2] = { 67, 68 };
extern const s32 sinow_zoa_attack_param_ids[2] = { 67, 68 };
extern const s32 sinow_zoa_resistance_param_ids[2] = { 67, 68 };
extern const s32 sinow_zoa_movement_param_ids[2] = { 67, 68 };
extern const char sinow_zoa_model[] = "me3_y_me3.nj";
extern const char sinow_zoa_t_wait_motion[] = "t_wait_me3_y_me3.njm";
extern const char sinow_zoa_apper_motion[] = "apper_me3_y_me3.njm";
extern const char sinow_zoa_backstep_motion[] = "backstep_me3_y_me3_1.njm";
extern const char sinow_zoa_bareta_motion[] = "bareta_me3_y_me3.njm";
extern const char sinow_zoa_damage_motion[] = "damage_me3_y_me3.njm";
extern const char sinow_zoa_death_motion[] = "death_me3_y_me3.njm";
extern const char sinow_zoa_f_attack_motion[] = "f_attack_me3_y_me3.njm";
extern const char sinow_zoa_sword_motion[] = "sword_me3_y_me3.njm";
extern const char sinow_zoa_transform_motion[] = "transform_me3_y_me3_1.njm";
extern const char sinow_zoa_wait_motion[] = "wait_me3_y_me3.njm";
extern const char sinow_zoa_walk_motion[] = "walk_me3_y_me3.njm";
extern const char sinow_zoa_bml[] = "bm_ene_me3_shinowa_zoa.bml";
extern const char sinow_zoa_low_model[] = "lo_me3_y_me3.nj";
extern const char sinow_zoa_low_bml[] = "bm_ene_me3_zoa_low.bml";
extern const char sinow_zoa_class_name[] = "TObjEneMe3SinowZoa";
extern const char sinow_zoa_real_class_name[] = "TObjEneMe3SinowZoaReal";
extern const NpcAnimationBinding sinow_zoa_attack_binding_desc_a = { NULL, me3_sinow_zoa_animation_descriptors, 9, 10,
                                                                     13 };
extern const NpcAnimationBinding sinow_zoa_attack_binding_desc_b = { NULL, me3_sinow_zoa_animation_descriptors, 0, 0,
                                                                     13 };
extern const Vec sinow_zoa_barta_origin_offset = { 0.0f, 0.0f, 0.0f };
extern const char sinow_zoa_debug_stelth_enable[] = "STELTH:ENABLE";
extern const char sinow_zoa_debug_stelth_disable[] = "STELTH:DISABLE";
extern const char sinow_zoa_debug_appear_ground[] = "APPEAR:GROUND";
extern const char sinow_zoa_debug_appear_roof[] = "APPEAR:ROOF";
extern const char sinow_zoa_debug_tecniq_attack[] = "TECNIQ ATTACK % (+0.4f)";
extern const char sinow_zoa_debug_stelth_on[] = "STELTH ON %     (+0.3f)";
extern const char sinow_zoa_debug_stelth_off[] = "STELTH OFF %    (+0.1f)";
extern const char sinow_zoa_debug_warp[] = "WARP %          (+0.5f)";
extern const char sinow_zoa_debug_tex_spigell[] = "TEX:SINOWA=SPIGELL";
extern const char sinow_zoa_debug_tex_berill[] = "TEX:SINOWA=BERILL";

#define TOBJECT_OUT_OF_LINE_HELPERS
#include <ginja/GinjaMaterialState.h>
#include "pso/system/memory.h"
#include "pso/enemy/EnemyMovement.h"
#include "pso/system/memory.h"
#include "pso/system/EnemyBmlResource.h"
#include "pso/system/BmlResource.h"
#include "pso/effect/particle/ParticleFactory.h"
#include "pso/boss/galgryphon/TBoss5Gryphon.h"
#include "pso/effect/GroundContactSound.h"
#include "pso/npc/TObjNpcEnemy.h"
#include "pso/npc/NpcAnimationBinding.h"
#include "types.h"
#include "pso/item/TItem.h"
#include "pso/technique/TTecZarua.h"
#include "pso/map/CsnQuery.h"
#include "pso/object/base/TObjMotion.h"
#include "pso/system/vector.h"
#include "pso/enemy/sinowzoa/TObjEneMe3SinowZoa.h"
#include "pso/effect/particle/TParticleCtrl.h"
#include "pso/enemy/dd/TObjEneDD.h"
#include "pso/system/GameModeQueries.h"
#include "pso/enemy/sinowzoa/TObjEneMe3SinowZoaReal.h"
#include <ginja/ChunkModelDraw.h>
#include "pso/enemy/dd/TObjEneDD_ST.h"
#include "pso/enemy/TObjEnemy.h"
#include "pso/enemy/gee/TObjEneMe1Gee.h"
#include "pso/enemy/shinowa/TObjEneMe3ShinowaReal.h"
#include "pso/technique/TTecGiBarta.h"
#include <ginja/TextureState.h>
#include "pso/player/TObjPlayer.h"
#include "pso/render/reflection.h"
#include <ginja/MatrixTransforms.h>
#include <ginja/MatrixStack.h>
#include "pso/enemy/recon/TObjEneRecon.h"
#include "pso/enemy/berura/TObjEneRe7Berura.h"
#include "pso/enemy/TAppearAlpha.h"
#include <ginja/MotionContext.h>
#include "pso/system/NinjaTypes.h"
#include "pso/object/base/TObjAction.h"
#include "pso/ui/hud/TRaderMapCore.h"
#include "pso/system/BmlResourceDescriptor.h"
#include <stddef.h>
#include "pso/boss/volopt/TBoss3Volopt.h"
#include "pso/boss/derolle/TObjBoss2Tunnel.h"
#include "pso/enemy/epsilon/TObjEneEpsilon.h"
#include "pso/system/scene/TScene.h"
#include "pso/technique/TTecResta.h"
#include "pso/technique/TTecSifta.h"
#include "pso/effect/TBreakUpMdl.h"
#include "pso/boss/volopt/TBoss3VoloptP01.h"
#include "pso/system/SoundEffect.h"
#include "pso/enemy/deldepth/DelDepthData.h"
#include "pso/enemy/sinowzoa/SinowZoaData.h"
#include "pso/network/TLobby.h"
#include "pso/render/NinjaUtil.h"
#include "pso/system/task/TMainTask.h"
#include <ginja/MatrixReflect.h>
#include "pso/object/base/ActorCollision.h"
#include <ginja/AngleLookup.h>
#include "pso/render/render_util.h"
#include "AngleUnits.h"
#include <ginja/GinjaView.h>

#include "pso/player/PlayerAttackParams.h"
#include "pso/boss/darkfalz/TOBoss4Rock.h"
#include "pso/camera/TCameraCtrl.h"
#include "pso/technique/TTecJelin.h"
#include "pso/technique/TTecRaBarta.h"
#include "pso/npc/TNpcPlayer.h"
#include "pso/npc/TargetPlayerLookup.h"
#include "pso/technique/TTecDeband.h"
#include <ginja/DebugFont.h>
#include "pso/render/model_render_state.h"
#include <ginja/MatrixStack.h>
#include <ginja/MatrixOps.h>
#include "pso/boss/volopt/EnemyEffectHelpers.h"
#include "pso/ui/TLevelSelect.h"
#include "pso/object/base/TObjBase.h"
#include "pso/enemy/BattleParamTables.h"
#include "pso/system/Difficulty.h"
#include "pso/enemy/EnemyStateEvent.h"
#include "pso/enemy/EnemyRtIndex.h"
#include "pso/object/base/ActorStatusFlags.h"

// load_resources fills these per kind (0 and 1) from get_battle_stats_params,
// get_battle_attack_params, get_battle_resistance_params and
// get_battle_movement_params.
Vec me3_sinow_zoa_zero_vector; // zeroed by the resource loader, never read
player_stats *sinow_zoa_stats_params[2];
AttackParams *sinow_zoa_attack_params[2];
ActorParamBlock *sinow_zoa_resistance_params[2];
TObjEneMe3SinowZoaParams *sinow_zoa_movement_params[2];
// The model texture list with textures 0-2 swapped for 3-5 (load_resources); init_variant
// installs it for the alternate form (named after the Stelth twin, load_shared_resources).
NJS_TEXLIST me3_sinow_zoa_alternate_texture_list;
Vec me3_sinow_zoa_body_node_position;
u32 *me3_sinow_zoa_material_color_pointers[4];

BmlResource *me3_sinow_zoa_bml_resource;
s32 me3_sinow_zoa_render_node_index;
TBreakUpMdlInfo *me3_sinow_zoa_breakup_model;

EnemyMoveParams TObjEneMe3SinowZoa_init_params = { 225.0f, 0.0f, 0x600, { 0, 0, 0, 0 } };
CollisionBody sinow_zoa_collision_parts = { { 0.0f, 0.0f, 0.0f },
                                            12.0f,
                                            0.0f,
                                            COLLISION_SHAPE_SPHERE,
                                            COLLISION_BODY_ENABLED | COLLISION_BODY_LOW | COLLISION_BODY_ENEMY,
                                            { 0.0f, 0.0f, 0.0f },
                                            0.0f };
const char *bm_ene_me3_shinowa_zoa_model_names[] = {
    sinow_zoa_model,
    NULL,
};
const char *bm_ene_me3_shinowa_zoa_motion_names[] = {
    sinow_zoa_t_wait_motion,    sinow_zoa_apper_motion, sinow_zoa_backstep_motion, sinow_zoa_bareta_motion,
    sinow_zoa_damage_motion,    sinow_zoa_death_motion, sinow_zoa_f_attack_motion, sinow_zoa_sword_motion,
    sinow_zoa_transform_motion, sinow_zoa_wait_motion,  sinow_zoa_walk_motion,     NULL,
};
BmlResourceDescriptor bm_ene_me3_shinowa_zoa_resource_descriptor = {
    sinow_zoa_bml, bm_ene_me3_shinowa_zoa_model_names, bm_ene_me3_shinowa_zoa_motion_names, 1, 11,
};
const char *bm_ene_me3_zoa_low_model_names[] = {
    sinow_zoa_low_model,
    NULL,
};
const char *bm_ene_me3_zoa_low_motion_names[] = {
    sinow_zoa_t_wait_motion,    sinow_zoa_apper_motion, sinow_zoa_backstep_motion, sinow_zoa_bareta_motion,
    sinow_zoa_damage_motion,    sinow_zoa_death_motion, sinow_zoa_f_attack_motion, sinow_zoa_sword_motion,
    sinow_zoa_transform_motion, sinow_zoa_wait_motion,  sinow_zoa_walk_motion,     NULL,
};
BmlResourceDescriptor bm_ene_me3_zoa_low_resource_descriptor = {
    sinow_zoa_low_bml, bm_ene_me3_zoa_low_model_names, bm_ene_me3_zoa_low_motion_names, 1, 11,
};
const char *me3_sinow_zoa_name = sinow_zoa_class_name;
const char *me3_sinow_zoa_real_name = sinow_zoa_real_class_name;
TObjMotionAction me3_sinow_zoa_animation_descriptors[13] = {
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

// load_resources (inferred): floor_resource_callbacks pairs it with free_resources.
void TObjEneMe3SinowZoa::load_resources() {
    s32 i;
    const NJS_TEXLIST *src;
    s32 count;
    NJS_OBJECT *model;
    NJS_CNK_MODEL *chunk;
    NJS_MOTION *motion;
    TBreakUpMdlInfo *breakup;
    TObjEneMe3SinowZoaParams *params;

    me3_sinow_zoa_zero_vector.x = 0.0f;
    me3_sinow_zoa_zero_vector.y = 0.0f;
    me3_sinow_zoa_zero_vector.z = 0.0f;
    if (is_split_screen()) {
        me3_sinow_zoa_bml_resource = load_enemy_bml_resource(&bm_ene_me3_zoa_low_resource_descriptor);
    } else {
        me3_sinow_zoa_bml_resource = load_enemy_bml_resource(&bm_ene_me3_shinowa_zoa_resource_descriptor);
    }
    src = me3_sinow_zoa_bml_resource->models->texlist;
    count = src->nbTexture;
    me3_sinow_zoa_alternate_texture_list.nbTexture = count;
    me3_sinow_zoa_alternate_texture_list.textures = new NJS_TEXNAME[count];
    for (i = 0; i < count; i++) {
        me3_sinow_zoa_alternate_texture_list.textures[i] = src->textures[i];
    }
    for (i = 0; i < 3; i++) {
        me3_sinow_zoa_alternate_texture_list.textures[i].texture =
            me3_sinow_zoa_alternate_texture_list.textures[i + 3].texture;
    }
    for (i = 0; i < 2; i++) {
        sinow_zoa_stats_params[i] = get_battle_stats_params(sinow_zoa_stats_param_ids[i]);
    }
    for (i = 0; i < 2; i++) {
        sinow_zoa_attack_params[i] = get_battle_attack_params(sinow_zoa_attack_param_ids[i]);
    }
    for (i = 0; i < 2; i++) {
        sinow_zoa_resistance_params[i] = get_battle_resistance_params(sinow_zoa_resistance_param_ids[i]);
    }
    for (i = 0; i < 2; i++) {
        sinow_zoa_movement_params[i] =
            (TObjEneMe3SinowZoaParams *)get_battle_movement_params(sinow_zoa_movement_param_ids[i]);
    }
    params = sinow_zoa_movement_params[0];
    set_entry_value_clamped(7, params->sword_motion_speed);
    set_entry_value_clamped(4, params->damage_motion_speed);
    me3_sinow_zoa_render_node_index = 0;
    me3_sinow_zoa_body_node_position.x = 0.0f;
    me3_sinow_zoa_body_node_position.y = 0.0f;
    me3_sinow_zoa_body_node_position.z = 0.0f;
    model = me3_sinow_zoa_bml_resource->models->model;
    chunk = find_model_node(model, 9)->chunk_model;
    if (chunk != NULL) {
        me3_sinow_zoa_material_color_pointers[0] = reinterpret_cast<u32 *>(chunk->polygon_list + 2);
    } else {
        me3_sinow_zoa_material_color_pointers[0] = NULL;
    }
    chunk = find_model_node(model, 13)->chunk_model;
    if (chunk != NULL) {
        me3_sinow_zoa_material_color_pointers[1] = reinterpret_cast<u32 *>(chunk->polygon_list + 2);
    } else {
        me3_sinow_zoa_material_color_pointers[1] = NULL;
    }
    chunk = find_model_node(model, 38)->chunk_model;
    if (chunk != NULL) {
        me3_sinow_zoa_material_color_pointers[2] = reinterpret_cast<u32 *>(chunk->polygon_list + 2);
    } else {
        me3_sinow_zoa_material_color_pointers[2] = NULL;
    }
    motion = me3_sinow_zoa_bml_resource->motions[me3_sinow_zoa_animation_descriptors[5].motion].motion;
    breakup = new TBreakUpMdlInfo(me3_sinow_zoa_bml_resource->models->model, motion, motion->nbFrame - 1);
    me3_sinow_zoa_breakup_model = breakup;
    {
        NpcAnimationBinding info = sinow_zoa_attack_binding_desc_a;
        info.motions = me3_sinow_zoa_bml_resource->motions;
        NpcAnimationBinding info_b = sinow_zoa_attack_binding_desc_b;
        info_b.motions = me3_sinow_zoa_bml_resource->motions;
        TObjNpcEnemy::register_animated_chunk(0x49, me3_sinow_zoa_bml_resource->models->model,
                                              me3_sinow_zoa_bml_resource->models->texlist, &info, 12.0f, 0.0f);
        TObjNpcEnemy::register_animated_chunk(0x4A, me3_sinow_zoa_bml_resource->models->model,
                                              &me3_sinow_zoa_alternate_texture_list, &info, 12.0f, 0.0f);
        TObjNpcEnemy::register_animated_chunk(0x4B, me3_sinow_zoa_bml_resource->models->model,
                                              me3_sinow_zoa_bml_resource->models->texlist, &info_b, 12.0f, 0.0f);
        TObjNpcEnemy::register_animated_chunk(0x4C, me3_sinow_zoa_bml_resource->models->model,
                                              &me3_sinow_zoa_alternate_texture_list, &info_b, 12.0f, 0.0f);
    }
}

TObjEnemy *TObjEneMe3SinowZoa::create_real(EnemyPlacement *set_data) {
    return TObjEneMe3SinowZoaReal::create_instance(set_data);
}

void TObjEneMe3SinowZoa::free_resources() {
    if (me3_sinow_zoa_breakup_model != NULL) {
        delete me3_sinow_zoa_breakup_model;
        me3_sinow_zoa_breakup_model = NULL;
    }
    if (me3_sinow_zoa_alternate_texture_list.textures != NULL) {
        delete[] me3_sinow_zoa_alternate_texture_list.textures;
        me3_sinow_zoa_alternate_texture_list.textures = NULL;
    }
    if (me3_sinow_zoa_bml_resource != 0) {
        delete me3_sinow_zoa_bml_resource;
        me3_sinow_zoa_bml_resource = NULL;
    }
}

void TObjEneMe3SinowZoa::set_entry_value_clamped(s32 index, f32 speed) {
    if (speed < 0.1f) {
        speed = 0.1f;
    }
    me3_sinow_zoa_animation_descriptors[index].speed = speed;
}

TObjEneMe3SinowZoa::TObjEneMe3SinowZoa(TObject *parent) : TObjEneDD_ST(parent) {
    m_name = me3_sinow_zoa_name;
}

void TObjEneMe3SinowZoaReal::init_enemy() {
    s32 kind;

    init_position_vectors();
    init_variant();
    model = me3_sinow_zoa_bml_resource->models->model;
    init_model(&sinow_zoa_collision_parts, 1);
    motion_flags = 0;
    this->set_action_table(me3_sinow_zoa_animation_descriptors);
    this->set_motion_list(me3_sinow_zoa_bml_resource->motions);
    set_animation(this->requested_action);
    kind = this->kind_index;
    reset_hp(sinow_zoa_stats_params[kind], sinow_zoa_attack_params[kind], sinow_zoa_resistance_params[kind]);
    this->add_machine_attribute();
    movementParameters = &TObjEneMe3SinowZoa_init_params;
    this->wall_reach = 10.0f;
    enemy_init_acquire_period(30);
    enemy_init_validate_period(30);
    this->behavior_flags = 0;
    this->floor_flags = 0;
    VecCopy(&floor_point, &position);
    this->body_y = (this->position.y);
    this->body_offset_y = 0.0f;
    material_color = 0;
    this->attack_count = 0;
    this->saved_evp = this->evp;
    fade.reset_obstruction_fade();
    this->state_step = 0;
    this->state_timer = 0;
    this->backstep_angle = 0;
    this->move_speed = 0.0f;
    this->state_values[0] = 0.0f;
    this->state_values[1] = 0.0f;
    this->state_values[2] = 0.0f;
    this->state_values[3] = 0.0f;
    owned_objects[0] = NULL;
    owned_objects[1] = NULL;
    if (this->stealthed == 1) {
        set_collision_body_flags(0, COLLISION_BODY_NO_LOCK_ON);
    } else {
        this->clear_collision_body_flags(0, COLLISION_BODY_NO_LOCK_ON);
    }
}

TObjEneMe3SinowZoa::~TObjEneMe3SinowZoa() {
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

void TObjEneMe3SinowZoa::run_task() {
    s32 flags;
    if (check_demo_mode()) {
        this->setup_move();
        return;
    }
    if (this->update_status_effects() != 4) {
        this->update_action_state();
    }
    update_stealth_fade();
    this->copy_pos_with_height_offset();
    this->update_body_colliders();
    flags = this->behavior_flags;
    if (flags & 0x40000) {
        this->behavior_flags = flags & ~0x40000;
    } else {
        submit_default_cursor_candidate();
    }
    if ((this->stealthed == 0) || fade.has_partial_opacity()) {
        this->render_minimap_dot();
    }
    if (this->floor_flags & 0x4000) {
        request_reflection_render();
    }
}

void TObjEneMe3SinowZoa::update_stealth_fade() {
    s32 flags;
    if (actorFlags & (ACTOR_STATUS_SHOCK | ACTOR_STATUS_FREEZE)) {
        if ((this->stealthed != 0) || ((flags = this->behavior_flags) & 0x100000) || (flags & 4)) {
            this->behavior_flags |= 4;
            if (fade.advance_toward_max() != 0) {
                this->stealthed = 0;
                this->behavior_flags &= ~0x100004;
                this->behavior_flags |= 0x40000;
                clear_collision_body_flags(0, COLLISION_BODY_NO_LOCK_ON);
            }
        }
        if (this->mode == MODE_STEALTH_ON) {
            transition_enemy_state(MODE_STEALTH_OFF);
        }
    } else {
        flags = this->behavior_flags;
        if (!(flags & 0x100000) && !(flags & 4) && fade.has_partial_opacity()) {
            if (this->stealthed != 0) {
                if (fade.decay_value_toward_floor() != 0) {
                    this->behavior_flags |= 0x40000;
                    set_collision_body_flags(0, COLLISION_BODY_NO_LOCK_ON);
                }
            } else if (fade.advance_toward_max() != 0) {
                this->behavior_flags |= 0x40000;
                clear_collision_body_flags(0, COLLISION_BODY_NO_LOCK_ON);
            }
        }
    }
}

void TObjEneMe3SinowZoa::refresh_target() {}

void TObjEneMe3SinowZoa::run_death_reaction() {
    if (this->mode != MODE_DEATH) {
        transition_enemy_state(MODE_DEATH);
    }
}

void TObjEneMe3SinowZoa::run_hit_reaction() {
    if (this->behavior_flags & 1) {
        clear_attack_receipts();
        if ((this->stealthed == 1) && (random_ratio() <= this->stealth_off_chance)) {
            transition_enemy_state(MODE_STEALTH_OFF);
        }
    } else if (this->mode != MODE_KNOCKBACK) {
        transition_enemy_state(MODE_KNOCKBACK);
    }
}

void TObjEneMe3SinowZoa::run_miss_reaction() {}

void TObjEneMe3SinowZoa::copy_pos_with_height_offset() {
    VecCopy(&body_center, &position);
    this->body_center.y += 12.0f + this->body_offset_y;
    VecCopy(&center, &position);
}

void TObjEneMe3SinowZoa::update_body_colliders() {
    bodies->offset.y = this->body_center.y - this->position.y;
}

void TObjEneMe3SinowZoa::set_intangible() {
    TObjEneDD::set_intangible();
    add_immunity_flags(ACTOR_STATUS_PARALYSIS | ACTOR_STATUS_SHOCK | ACTOR_STATUS_FREEZE);
}

void TObjEneMe3SinowZoa::clear_intangible() {
    TObjEneDD::clear_intangible();
    remove_immunity_flags(ACTOR_STATUS_PARALYSIS | ACTOR_STATUS_SHOCK | ACTOR_STATUS_FREEZE);
}

void TObjEneMe3SinowZoa::setup_move_bounds() {
    if (starts_stealthed()) {
        this->stealthed = 1;
    } else {
        this->stealthed = 0;
    }
    this->fade_in_start = is_outside_visible_range();
    if (this->fade_in_start == 1) {
        this->requested_action = 2;
    } else {
        this->requested_action = 0;
    }
    this->technique_chance = 0.4f + this->parameters[2];
    this->stealth_on_chance = 0.3f + this->parameters[1];
    this->stealth_off_chance = 0.1f + this->parameters[4];
    this->warp_chance = 0.5f + this->parameters[3];
    this->texture_variant = this->variant;
}

f32 TObjEneMe3SinowZoa::get_node_height() {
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

// Parameter names as in the Stelth twin's test_body_collision: a facing and the distance to test.
s32 TObjEneMe3SinowZoa::check_body_collision_at(s32 angle, f32 distance) {
    CollisionBody *body = bodies;
    u8 res;
    s32 rot = rotation.y;
    u32 flags = body->flags;
    distance *= 0.5f;
    body->offset.x = 0.0f;
    body->offset.z = distance;
    body->radius = distance;
    body->half_width = 12.0f;
    body->shape = COLLISION_SHAPE_BOX;
    body->flags = COLLISION_BODY_ENABLED | COLLISION_BODY_NO_RESPONSE_PLAYER | COLLISION_BODY_NO_RESPONSE_ENEMY |
                  COLLISION_BODY_NO_RESPONSE_OBJECT | COLLISION_BODY_NO_RESPONSE_ATTACK | COLLISION_BODY_ENEMY;
    rotation.y = angle;
    check_enemy_body_collisions();
    res = (body->flags &
           (COLLISION_BODY_TOUCHES_PLAYER | COLLISION_BODY_TOUCHES_ENEMY | COLLISION_BODY_TOUCHES_OBJECT)) != 0;
    *body = sinow_zoa_collision_parts;
    body->flags = flags;
    rotation.y = rot;
    return res;
}

s32 TObjEneMe3SinowZoa::is_in_sword_range(f32) {
    f32 facing;
    if (fabs_float(current_target->position.y - position.y) >= 20.0f) {
        if (random_ratio() <= warp_chance) {
            transition_enemy_state(MODE_WARP);
        } else {
            return 0;
        }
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

void TObjEneMe3SinowZoa::attack_and_unequip() {
    f32 d;
    s32 near;
    TObjPlayer *pl;
    near = is_passing_frame(23.0f);
    if (is_passing_frame(15.0f) || near != 0) {
        if (enemy_check_target_valid() != 0) {
            if (current_target->select_melee_contact_body(this, 1.0f) != 0) {
                d = current_target->receive_physical_attack(this, 1.0f);
                current_target->apply_knockback_from_attacker(this, 3.0f);
                if (d > 0.0f) {
                    if (is_alternate_variant()) {
                        pl = (TObjPlayer *)current_target;
                        TItem *held;
                        if (pl->is_locally_controlled() && (held = pl->get_equipped_weapon()) != 0) {
                            pl->send_6x26_unequip_item(held->get_item_id());
                            pl->get_hand_joint_position(&hand_position);
                            spawn_particle_effect(&hand_position, 464);
                        }
                    } else if (near != 0 && this->random_ratio() <= 0.1666f) {
                        TObjEneDD::inflict_confusion(this, current_target);
                    }
                }
            }
        }
        play_sound_effect(0x4003AA2B, &position, 0, 0);
    }
}

void TObjEneMe3SinowZoa::update_player_state_default() {}

s32 TObjEneMe3SinowZoa::is_target_in_range() {
    f32 distance;
    u8 in_range;

    in_range = 0;
    if (!(this->behavior_flags & 0x10000)) {
        distance = this->destination_distance;
        if ((distance > 50.0f) && (distance < 150.0f) &&
            (this->check_body_collision_at(this->rotation.y, distance - 20.0f) == 0)) {
            in_range = 1;
        }
    }
    return in_range;
}

void TObjEneMe3SinowZoa::select_next_attack_state() {}

s32 TObjEneMe3SinowZoa::try_run_effect_m6() {
    if (this->behavior_flags & 4) {
        fade.set_flags_and_apply_damage_color();
        return 1;
    }
    return 0;
}

s32 TObjEneMe3SinowZoa::try_run_effect_m7() {
    if (this->behavior_flags & 4) {
        fade.clear_flag_and_notify();
        return 1;
    }
    return 0;
}

void TObjEneMe3SinowZoa::on_target_lost() {}

void TObjEneMe3SinowZoa::apply_effect_pair() {}

void TObjEneMe3SinowZoa::update_distance_state() {
    f32 thr = 30.0f;
    if ((this->body_y - this->position.y) > thr) {
        set_colliders_contact_high();
        return;
    }
    set_colliders_contact_low();
}

void TObjEneMe3SinowZoa::check_collisions() {
    update_body_colliders();
    check_player_collisions();
    check_enemy_body_collisions();
    update_object_contact_flags();
}

s32 TObjEneMe3SinowZoa::starts_stealthed() {
    return parameters[0] < 2.0f;
}

s32 TObjEneMe3SinowZoa::is_outside_visible_range() {
    return parameters[0] < 1.0f || (parameters[0] >= 2.0f && parameters[0] < 3.0f);
}

s32 TObjEneMe3SinowZoa::acquire_target(f32 range) {
    return select_and_apply_target(range);
}

s32 TObjEneMe3SinowZoa::is_alternate_variant() {
    u8 r = this->texture_variant >= 1;
    return r;
}

void TObjEneMe3SinowZoa::init_variant() {
    if (is_alternate_variant()) {
        texlist = &me3_sinow_zoa_alternate_texture_list;
        initialize_enemy_state(RT_INDEX_SINOW_ZELE);
        this->kind_index = 1;
        return;
    }
    texlist = me3_sinow_zoa_bml_resource->models->texlist;
    initialize_enemy_state(RT_INDEX_SINOW_ZOA);
    this->kind_index = 0;
}

void TObjEneMe3SinowZoa::cast_technique() {
    s32 lv;
    lv = clamp_frame_index(sinow_zoa_movement_params[kind_index]->support_tech_level);
    if (is_alternate_variant()) {
        if (game_difficulty_selection == DIFFICULTY_ULTIMATE) {
            TTecSifta::create(this, &position,
                              clamp_frame_index(sinow_zoa_movement_params[kind_index]->support_tech_level));
            TTecDeband::create(this, &position,
                               clamp_frame_index(sinow_zoa_movement_params[kind_index]->support_tech_level));
        } else {
            TTecZarua::create_instance(this, &position, &position,
                                       clamp_frame_index(sinow_zoa_movement_params[kind_index]->support_tech_level));
            TTecJelin::create(this, &position, &position,
                              clamp_frame_index(sinow_zoa_movement_params[kind_index]->support_tech_level));
        }
    } else {
        TTecResta::create(this, &position, lv);
    }
}

void TObjEneMe3SinowZoa::dispatch_action(u32 state, s32 mode) {
    switch (state) {
    case MODE_RESET:
        state_reset(mode);
        return;
    case MODE_FADE_IN:
        state_fade_in(mode);
        return;
    case MODE_AMBUSH:
        state_ambush(mode);
        return;
    case MODE_CHASE:
        state_chase(mode);
        return;
    case MODE_REVEAL:
        state_reveal(mode);
        return;
    case MODE_APPEAR:
        state_appear(mode);
        return;
    case MODE_CHASE_TARGET:
        state_chase_target(mode);
        return;
    case MODE_F_ATTACK:
        state_f_attack(mode);
        return;
    case MODE_SWORD:
        state_sword(mode);
        return;
    case MODE_BACKSTEP:
        state_backstep(mode);
        return;
    case MODE_WAIT:
        state_wait(mode);
        return;
    case MODE_VANISH:
        state_vanish(mode);
        return;
    case MODE_CAST_TECHNIQUE:
        state_cast_technique(mode);
        return;
    case MODE_KNOCKBACK:
        state_knockback(mode);
        return;
    case MODE_DEATH:
        state_death(mode);
        return;
    case MODE_WARP:
        state_warp(mode);
        return;
    case MODE_CAST_BARTA:
        state_cast_barta(mode);
        return;
    case MODE_STEALTH_ON:
        state_stealth_on(mode);
        return;
    case MODE_STEALTH_OFF:
        state_stealth_off(mode);
    default:
        return;
    }
}

void TObjEneMe3SinowZoa::state_reset(s32 mode) {
    switch (mode) {
    case ENEMY_STATE_ENTER:
        if (this->fade_in_start == 1) {
            this->requested_action = 2;
            set_next_mode(MODE_FADE_IN);
        } else {
            this->requested_action = 0;
            set_next_mode(MODE_AMBUSH);
        }
        set_intangible();
        this->behavior_flags |= 2;
        this->behavior_flags &= ~0x100005;
        if (check_v2_mode()) {
            this->behavior_flags &= ~0x10000;
        }
        this->state_step = 0;
        VecCopy(&position, &home_position);
        VecCopy(&prev_position, &home_position);
        VecCopy(&body_center, &home_position);
        this->body_y = this->position.y;
        this->material_color = 0;
        this->attack_count = 0;
        return;
    case ENEMY_STATE_DECIDE:
        if (this->state_step > 5) {
            if (this->fade_in_start == 1) {
                this->transition_enemy_state(MODE_FADE_IN);
            } else {
                this->transition_enemy_state(MODE_AMBUSH);
            }
        }
    case ENEMY_STATE_LEAVE:
        return;
    case ENEMY_STATE_UPDATE:
        this->state_step += 1;
        if (this->state_step == 1) {
            this->body_y = this->position.y;
            update_ground_contact();
            this->body_offset_y = this->body_y - this->position.y;
        }
        break;
    }
}

void TObjEneMe3SinowZoa::state_fade_in(s32 mode) {
    Vec v;
    f32 t;
    switch (mode) {
    case ENEMY_STATE_ENTER:
        this->requested_action = 2;
        this->set_next_mode(MODE_RESET);
        this->set_intangible();
        this->behavior_flags &= ~0x100002;
        this->behavior_flags |= 5;
        this->fade.start_fade_in();
        VecCopy(&v, &this->position);
        t = this->body_y;
        v.y = t - 20.0f;
        if (this->stealthed == 0) {
            play_appear_effects(&v);
        } else {
            create_timed_particle_emitter(&this->position, 121, 0, 15);
        }
        break;
    case ENEMY_STATE_DECIDE:
        if (this->fade.advance_toward_max() != 0) {
            if (this->stealthed == 1) {
                this->transition_enemy_state(MODE_CHASE);
            } else {
                this->transition_enemy_state(MODE_WAIT);
            }
        }
        break;
    case ENEMY_STATE_UPDATE:
        if (this->fade.get_color()->a >= -0.75f) {
            this->advance_animation();
        }
        this->update_ground_contact();
        this->check_collisions();
        break;
    case ENEMY_STATE_LEAVE:
        this->behavior_flags &= ~4;
        break;
    }
}

void TObjEneMe3SinowZoa::state_chase(s32 mode) {
    s32 timer;

    switch (mode) {
    case ENEMY_STATE_ENTER:
        this->requested_action = 9;
        this->set_next_mode(MODE_WAIT);
        this->clear_intangible();
        this->behavior_flags &= ~0x100007;
        this->state_step = 0;
        this->state_timer = 0;
        this->state_values[0] = 0.0f;
        return;
    case ENEMY_STATE_DECIDE:
        if (this->acquire_target(200.0f) != 0) {
            if (this->destination_distance <= 40.0f) {
                this->transition_enemy_state(MODE_WAIT);
                return;
            }
            timer = this->state_timer - 1;
            this->state_timer = timer;
            if ((timer <= 0) && (this->is_target_in_range() != 0)) {
                this->state_timer = 60;
                if (this->random_ratio() <= 0.01f) {
                    this->transition_enemy_state(MODE_F_ATTACK);
                    return;
                }
            }
        } else if (this->state_step >= 3600) {
            this->transition_enemy_state(MODE_WAIT);
            return;
        }
        break;
    case ENEMY_STATE_LEAVE:
        break;
    case ENEMY_STATE_UPDATE:
        (this->state_step)++;
        this->advance_animation();
        if (this->update_target_acquisition(200.0f) != 0) {
            this->enemy_copy_target_destination();
            this->update_velocity();
            this->state_values[0] = __fmadds(this->destination_direction.x, sin_table_lookup(this->rotation.y),
                                             this->destination_direction.z * cos_table_lookup(this->rotation.y));
            if (this->state_values[0] < cos_table_lookup(0x1000)) {
                this->turn_toward_target_direction(1280);
                this->update_ground_contact();
            }
        }
        this->check_collisions();
        break;
    }
}

void TObjEneMe3SinowZoa::state_ambush(s32 mode) {
    Vec v;
    switch (mode) {
    case ENEMY_STATE_ENTER:
        this->requested_action = 0;
        this->set_next_mode(MODE_RESET);
        this->set_intangible();
        this->behavior_flags |= 7;
        this->fade.start_fade_in();
        VecCopy(&v, &this->position);
        v.y = this->body_y - 10.0f;
        play_appear_effects(&v);
        break;
    case ENEMY_STATE_DECIDE:
        if (this->fade.advance_toward_max() != 0) {
            this->transition_enemy_state(MODE_REVEAL);
            break;
        }
    case ENEMY_STATE_UPDATE:
        break;
    case ENEMY_STATE_LEAVE:
        this->behavior_flags &= ~0x4;
        break;
    }
}

void TObjEneMe3SinowZoa::state_reveal(s32 mode) {
    // inferred: clears the green byte of the ARGB colour material_color
    static const u32 color_mask = 0xFFFF00FF;
    switch (mode) {
    case ENEMY_STATE_ENTER:
        this->requested_action = 0;
        set_next_mode(MODE_APPEAR);
        this->set_intangible();
        this->behavior_flags &= ~0x100007;
        this->state_step = 0;
        this->state_timer = 0;
        break;
    case ENEMY_STATE_DECIDE:
        if (this->state_step > 30) {
            this->transition_enemy_state(MODE_APPEAR);
        }
        break;
    case ENEMY_STATE_UPDATE:
        advance_animation();
        if (this->state_step == 0) {
            if (update_target_acquisition(200.0f) != 0) {
                this->state_step = 1;
                this->material_color = 0x1C00FFFF;
                this->material_color &= color_mask;
                this->state_timer = 0;
            }
        } else {
            (this->state_step)++;
            this->state_timer += 16;
            if (this->state_timer > 0xFF) {
                this->state_timer = 0xFF;
            }
            this->material_color = (this->state_timer << 24) | (this->material_color & 0xFFFFFF);
            if (enemy_validate_retained_target() == 0) {
                this->state_step = 0;
                this->material_color = 0;
            }
        }
        this->update_ground_contact();
        update_distance_state();
        this->check_collisions();
        this->body_offset_y = this->body_y - this->position.y;
        break;
    case ENEMY_STATE_LEAVE:
        this->material_color = 0x1C00FFFF;
        this->body_offset_y = 0.0f;
        break;
    }
}

void TObjEneMe3SinowZoa::state_appear(s32 mode) {
    f32 height;
    f32 node_height;

    switch (mode) {
    case ENEMY_STATE_ENTER:
        this->requested_action = 1;
        this->set_next_mode(MODE_WAIT);
        this->clear_intangible();
        this->behavior_flags &= ~0x100006;
        this->behavior_flags |= 1;
        this->state_step = APPEAR_STEP_START;
        this->move_speed = 0.0f;
        if (this->enemy_has_live_target() != 0) {
            this->enemy_copy_target_destination();
            this->update_velocity();
        }
        break;
    case ENEMY_STATE_DECIDE:
        if (this->state_step == APPEAR_STEP_DONE) {
            this->transition_enemy_state(MODE_WAIT);
        }
        break;
    case ENEMY_STATE_UPDATE:
        switch (this->state_step) {
        case APPEAR_STEP_START:
            node_height = this->get_node_height();
            this->advance_animation();
            this->state_values[0] = this->get_node_height();
            this->body_y += node_height - this->state_values[0];
            this->state_step = APPEAR_STEP_FALL;
            this->body_offset_y = this->body_y - this->position.y;
            break;
        case APPEAR_STEP_FALL:
            this->advance_animation();
            if (this->frame > 29.0f) {
                this->frame = 29.0f;
            }
            this->move_speed -= 0.3f;
            if (this->move_speed < -5.0f) {
                this->move_speed = -5.0f;
            }
            this->body_y += this->move_speed;
            height = this->get_node_height();
            this->body_y -= height - this->state_values[0];
            this->state_values[0] = height;
            if (this->body_y < this->position.y) {
                this->body_y = this->position.y;
                this->state_step = APPEAR_STEP_LAND;
                play_sound_effect(0x4003A82A, &this->position, 0, 0);
                this->check_and_notify();
            }
            break;
        case APPEAR_STEP_LAND:
            if (this->test_motion_held()) {
                this->requested_action = 9;
                this->state_step = APPEAR_STEP_DONE;
                this->body_y = this->position.y;
                this->body_offset_y = 0.0f;
            }
            this->advance_animation();
            break;
        }
        this->update_ground_contact();
        this->update_distance_state();
        this->check_collisions();
        this->body_offset_y = this->body_y - this->position.y;
        break;
    case ENEMY_STATE_LEAVE:
        this->behavior_flags &= ~0x1;
        this->body_offset_y = 0.0f;
        break;
    }
}

void TObjEneMe3SinowZoa::state_chase_target(s32 mode) {
    switch (mode) {
    case ENEMY_STATE_ENTER:
        this->requested_action = 10;
        this->set_next_mode(MODE_CHASE_TARGET);
        this->clear_intangible();
        this->behavior_flags &= ~0x100007;
        this->destination_distance = 300.0f;
        this->move_speed = sinow_zoa_movement_params[this->kind_index]->walk_speed;
        this->state_values[0] = 0.0f;
        return;
    case ENEMY_STATE_DECIDE:
        if (this->current_target == NULL) {
            this->on_target_lost();
            this->transition_enemy_state(MODE_WAIT);
            return;
        }
        if (is_in_sword_range(state_values[0]) != 0) {
            this->transition_enemy_state(MODE_SWORD);
            return;
        }
        if (this->is_target_in_range() != 0) {
            this->transition_enemy_state(MODE_F_ATTACK);
        }
    case ENEMY_STATE_LEAVE:
        return;
    case ENEMY_STATE_UPDATE:
        this->advance_animation();
        if (this->update_target_acquisition(200.0f) != 0) {
            this->enemy_copy_target_destination();
            this->update_velocity();
            spawn_footstep_effects();
            this->state_values[0] = __fmadds(this->destination_direction.x, sin_table_lookup(this->rotation.y),
                                             this->destination_direction.z * cos_table_lookup(this->rotation.y));
            if (this->state_values[0] < cos_table_lookup(0x1000)) {
                this->turn_toward_target_direction(1280);
                this->update_ground_contact();
            } else {
                enemy_turn_and_move_on_ground(1280, this->move_speed);
            }
            this->check_collisions();
        }
        break;
    }
}

void TObjEneMe3SinowZoa::state_f_attack(s32 mode) {
    switch (mode) {
    case ENEMY_STATE_ENTER:
        this->requested_action = 6;
        this->set_next_mode(MODE_CHASE_TARGET);
        this->clear_intangible();
        this->behavior_flags &= ~0x100007;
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
        switch ((u32)this->state_step) {
        case F_ATTACK_STEP_BLEND_IN:
            this->advance_animation();
            if (this->motion_flags & MOTION_BLEND_DONE) {
                this->state_step = F_ATTACK_STEP_TURN;
            }
            this->update_ground_contact();
            this->check_collisions();
            break;
        case F_ATTACK_STEP_TURN: {
            s32 target;
            this->advance_animation();
            if (validate_target() != 0) {
                this->enemy_copy_target_destination();
                this->update_velocity();
                target =
                    (s32)(RADIANS_TO_ANGLE * atan2_float(this->destination_direction.x, this->destination_direction.z));
            } else {
                target = this->rotation.y;
            }
            this->rotation.y = approach_angle_limited(this->rotation.y, target, 0x1000);
            if (this->is_passing_frame(10.0f)) {
                this->state_step = F_ATTACK_STEP_CHECK_PATH;
            }
            this->update_ground_contact();
            this->check_collisions();
            break;
        }
        case F_ATTACK_STEP_CHECK_PATH:
            this->advance_animation();
            if (validate_target() != 0) {
                this->enemy_copy_target_destination();
                this->update_velocity();
            }
            if (this->frame + this->play_speed >= 14.0f) {
                if (this->check_body_collision_at(this->rotation.y, this->destination_distance - 20.0f) != 0) {
                    this->state_step = F_ATTACK_STEP_CANCEL;
                } else {
                    Vec v;
                    f32 d = this->destination_distance - 20.0f;
                    VecCopy(&v, &this->position);
                    v.x = __fmadds(this->destination_direction.x, d, v.x);
                    v.y += 20.0f;
                    v.z = __fmadds(this->destination_direction.z, d, v.z);
                    if (csnVecterUnder(&v, 0x15) != 0) {
                        if (this->room == find_section_at_position(&v)) {
                            if (this->stealthed != 0) {
                                this->fade.set_rate(0.05f);
                                this->fade.reset_obstruction_fade();
                                this->behavior_flags |= 0x100000;
                                this->behavior_flags |= 0x40000;
                                this->clear_collision_body_flags(0, COLLISION_BODY_NO_LOCK_ON);
                                this->state_step = F_ATTACK_STEP_UNSTEALTH;
                            } else {
                                this->state_step = F_ATTACK_STEP_LEAP;
                            }
                            this->state_values[0] = (this->destination_distance - 20.0f) / 12.857143f;
                            this->set_invulnerable();
                            play_sound_effect(0x4003A82C, &this->position, 0, 0);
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
        case F_ATTACK_STEP_UNSTEALTH:
            if (this->fade.advance_timer(0.2f) != 0) {
                this->state_step = F_ATTACK_STEP_LEAP;
            }
        case F_ATTACK_STEP_LEAP:
            this->advance_animation();
            if (this->frame + this->play_speed >= 23.0f) {
                if (this->behavior_flags & 0x100000) {
                    this->state_step = F_ATTACK_STEP_RESTEALTH;
                } else {
                    this->state_step = F_ATTACK_STEP_LAND;
                }
                this->clear_invulnerable();
                play_sound_effect(0x4003A82A, &this->position, 0, 0);
                this->check_and_notify();
            }
            this->move_with_wall_slide_commit(this->destination_direction.x, this->destination_direction.z,
                                              this->state_values[0]);
            break;
        case F_ATTACK_STEP_RESTEALTH:
            if (this->frame > 15.0f && this->fade.decay_value_toward_floor() != 0) {
                this->behavior_flags &= ~0x100000;
                this->state_step = F_ATTACK_STEP_LAND;
                this->behavior_flags |= 0x40000;
                this->set_collision_body_flags(0, COLLISION_BODY_NO_LOCK_ON);
            }
        case F_ATTACK_STEP_LAND:
            this->advance_animation();
            if (this->is_passing_frame(25.0f) && this->enemy_check_target_valid() != 0) {
                if (this->current_target->select_melee_contact_body(this, 1.0f) != 0) {
                    this->current_target->receive_physical_attack(this, 1.0f);
                    this->current_target->apply_knockback_from_attacker(this, 3.0f);
                }
            }
            this->state_values[0] *= 0.85f;
            this->move_with_wall_slide_on_ground(this->destination_direction.x, this->destination_direction.z,
                                                 this->state_values[0]);
            this->check_collisions();
            break;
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

void TObjEneMe3SinowZoa::state_sword(s32 mode) {
    s32 target_angle;
    f32 cur_frame;

    switch (mode) {
    case ENEMY_STATE_ENTER:
        this->requested_action = 7;
        this->set_next_mode(MODE_WARP);
        this->clear_intangible();
        this->behavior_flags &= ~0x100007;
        this->behavior_flags |= 0x10000;
        this->behavior_flags |= 0x40000;
        this->clear_collision_body_flags(0, COLLISION_BODY_NO_LOCK_ON);
        if (this->stealthed != 0) {
            this->fade.set_rate(0.05f);
            this->fade.reset_obstruction_fade();
            this->behavior_flags |= 0x100000;
            this->state_step = SWORD_STEP_UNSTEALTH;
        } else {
            this->state_step = SWORD_STEP_SWING;
        }
        this->state_timer = 0;
        return;
    case ENEMY_STATE_DECIDE:
        if (this->state_step == SWORD_STEP_DONE) {
            this->behavior_flags |= 0x80000;
            this->select_next_attack_state();
        }
        return;
    case ENEMY_STATE_UPDATE:
        switch (this->state_step) {
        case SWORD_STEP_UNSTEALTH:
            if (this->fade.advance_timer(0.2f) != 0) {
                this->state_step = SWORD_STEP_SWING;
            }
        case SWORD_STEP_SWING:
            this->advance_animation();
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
            if (cur_frame >= 0.0f && cur_frame <= 5.0f) {
                TObjEneMe3SinowZoaParams *rec = sinow_zoa_movement_params[this->kind_index];
                this->move_to_shot_position(this->destination_direction.x, this->destination_direction.z,
                                            rec->sword_lunge_speed);
            } else {
                this->update_ground_contact();
            }
            if (this->test_motion_held()) {
                this->state_step = SWORD_STEP_HOLD;
            }
            break;
        case SWORD_STEP_HOLD:
            this->state_timer += 1;
            if (this->state_timer >= sinow_zoa_movement_params[this->kind_index]->sword_hold_frames) {
                if (this->behavior_flags & 0x100000) {
                    this->state_step = SWORD_STEP_RESTEALTH;
                } else {
                    this->state_step = SWORD_STEP_DONE;
                }
            }
            this->update_ground_contact();
            break;
        case SWORD_STEP_RESTEALTH:
            if (this->fade.decay_value_toward_floor() != 0) {
                this->state_step = SWORD_STEP_DONE;
                this->behavior_flags |= 0x40000;
                this->set_collision_body_flags(0, COLLISION_BODY_NO_LOCK_ON);
            }
            break;
        }
        this->check_collisions();
        break;
    case ENEMY_STATE_LEAVE:
        break;
    }
}

void TObjEneMe3SinowZoa::state_backstep(s32 mode) {
    s32 zero;

    switch (mode) {
    case ENEMY_STATE_ENTER:
        this->requested_action = 3;
        this->set_next_mode(MODE_CHASE_TARGET);
        this->clear_intangible();
        zero = 0;
        this->behavior_flags &= ~0x100007;
        this->attack_count = zero;
        this->state_step = BACKSTEP_STEP_DONE;
        if (this->acquire_target(200.0f) != 0) {
            this->enemy_copy_target_destination();
            this->update_velocity();
            this->backstep_angle =
                (s32)(RADIANS_TO_ANGLE * atan2_float(this->destination_direction.x, this->destination_direction.z));
            if (this->check_body_collision_at(this->backstep_angle + ANGLE_DEGREES(180), 80.0f) == 0) {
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
            } else if (this->random_ratio() <= this->technique_chance) {
                if (this->is_alternate_variant()) {
                    if (this->random_ratio() > sinow_zoa_movement_params[this->kind_index]->support_tech_chance) {
                        this->transition_enemy_state(MODE_CAST_BARTA);
                    } else {
                        this->transition_enemy_state(MODE_CAST_TECHNIQUE);
                    }
                } else {
                    this->transition_enemy_state(MODE_CAST_BARTA);
                }
            } else if (this->random_ratio() <= this->warp_chance) {
                this->transition_enemy_state(MODE_WARP);
            } else {
                this->transition_enemy_state(MODE_CHASE_TARGET);
            }
        }
        break;
    case ENEMY_STATE_UPDATE:
        this->advance_animation();
        switch (this->state_step) {
        case BACKSTEP_STEP_TURN:
            this->rotation.y = approach_angle_limited(this->rotation.y, this->backstep_angle, ANGLE_DEGREES(70));
            if ((this->frame + this->play_speed) >= 15.0f) {
                this->state_step = BACKSTEP_STEP_JUMP;
                this->set_invulnerable();
                play_sound_effect(0x4003A829, &this->position, 0, 0);
            }
            this->update_ground_contact();
            this->check_collisions();
            return;
        case BACKSTEP_STEP_JUMP:
            if ((this->frame + this->play_speed) >= 24.0f) {
                this->state_step = BACKSTEP_STEP_LAND;
                this->clear_invulnerable();
                play_sound_effect(0x4003A82A, &this->position, 0, 0);
                this->check_and_notify();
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

void TObjEneMe3SinowZoa::state_cast_technique(s32 mode) {
    switch (mode) {
    case ENEMY_STATE_ENTER:
        (this->requested_action) = 8;
        this->set_next_mode(MODE_CAST_TECHNIQUE);
        this->clear_intangible();
        (this->behavior_flags) &= ~0x100007;
        if ((this->stealthed) != 0) {
            this->fade.set_rate(0.05f);
            this->fade.reset_obstruction_fade();
            (this->behavior_flags) |= 0x100000;
            (this->behavior_flags) |= 0x40000;
            this->clear_collision_body_flags(0, COLLISION_BODY_NO_LOCK_ON);
            (this->state_step) = CAST_TECHNIQUE_STEP_UNSTEALTH;
        } else {
            (this->state_step) = CAST_TECHNIQUE_STEP_CAST;
        }
        (this->state_timer) = 0;
        break;
    case ENEMY_STATE_DECIDE:
        if ((this->state_timer) > sinow_zoa_movement_params[(this->kind_index)]->cast_duration) {
            this->transition_enemy_state(MODE_CHASE_TARGET);
        }
        break;
    case ENEMY_STATE_LEAVE:
        break;
    case ENEMY_STATE_UPDATE:
        this->advance_animation();
        switch ((this->state_step)) {
        case CAST_TECHNIQUE_STEP_UNSTEALTH:
            this->advance_animation();
            if (this->fade.advance_timer(0.2f) != 0) {
                (this->state_step) = CAST_TECHNIQUE_STEP_CAST;
            }
        case CAST_TECHNIQUE_STEP_CAST:
            if (this->test_motion_held()) {
                cast_technique();
                if (check_v2_mode()) {
                    (this->state_step) = CAST_TECHNIQUE_STEP_SUPPORT;
                } else if ((this->behavior_flags) & 0x100000) {
                    (this->state_step) = CAST_TECHNIQUE_STEP_RESTEALTH;
                } else {
                    (this->state_step) = CAST_TECHNIQUE_STEP_WAIT;
                }
                (this->state_timer) = 0;
            }
            break;
        case CAST_TECHNIQUE_STEP_WAIT:
            (this->state_timer)++;
            break;
        case CAST_TECHNIQUE_STEP_SUPPORT:
            (this->state_timer)++;
            if ((this->state_timer) == 5) {
                TTecSifta::create(this, &this->position,
                                  clamp_frame_index(sinow_zoa_movement_params[(this->kind_index)]->support_tech_level));
            } else if ((this->state_timer) == 10) {
                TTecDeband::create(
                    this, &this->position,
                    clamp_frame_index(sinow_zoa_movement_params[(this->kind_index)]->support_tech_level));
                if ((this->behavior_flags) & 0x100000) {
                    (this->state_step) = CAST_TECHNIQUE_STEP_RESTEALTH;
                } else {
                    (this->state_step) = CAST_TECHNIQUE_STEP_WAIT;
                }
                (this->state_timer) = 0;
            }
            break;
        case CAST_TECHNIQUE_STEP_RESTEALTH:
            if (this->fade.decay_value_toward_floor() != 0) {
                (this->state_step) = CAST_TECHNIQUE_STEP_WAIT;
                (this->behavior_flags) |= 0x40000;
                this->set_collision_body_flags(0, COLLISION_BODY_NO_LOCK_ON);
            }
            break;
        }
        this->update_ground_contact();
        break;
    }
}

void TObjEneMe3SinowZoa::state_wait(s32 mode) {
    switch (mode) {
    case ENEMY_STATE_ENTER:
        this->requested_action = 9;
        set_next_mode(MODE_WAIT);
        this->behavior_flags &= ~0x100007;
        this->set_intangible();
        this->attack_count = 0;
        this->state_step = 0;
        break;
    case ENEMY_STATE_DECIDE:
        if (update_target_acquisition(200.0f) != 0) {
            this->transition_enemy_state(MODE_CHASE_TARGET);
        } else if (this->state_step >= 90) {
            this->transition_enemy_state(MODE_VANISH);
        }
        break;
    case ENEMY_STATE_LEAVE:
        break;
    case ENEMY_STATE_UPDATE:
        (this->state_step)++;
        advance_animation();
        this->update_ground_contact();
        this->check_collisions();
        break;
    }
}

void TObjEneMe3SinowZoa::state_vanish(s32 mode) {
    switch (mode) {
    case ENEMY_STATE_ENTER:
        this->requested_action = 8;
        this->set_next_mode(MODE_CHASE_TARGET);
        this->set_intangible();
        this->behavior_flags &= ~0x100003;
        this->behavior_flags |= 4;
        this->fade.set_rate_from_divisor(30);
        this->fade.reset_color();
        this->state_step = VANISH_STEP_FADE_OUT;
        break;
    case ENEMY_STATE_DECIDE:
        if (this->state_step == VANISH_STEP_DONE) {
            this->transition_enemy_state(MODE_RESET);
        }
        break;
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
        break;
    case ENEMY_STATE_LEAVE:
        this->behavior_flags &= ~0x4;
        break;
    }
}

void TObjEneMe3SinowZoa::state_knockback(s32 mode) {
    Vec v;
    f32 len;
    switch (mode) {
    case ENEMY_STATE_ENTER:
        this->requested_action = 4;
        this->advance_animation();
        this->set_active();
        play_sound_effect(0x4003A82D, &this->position, 0, 0);
        this->behavior_flags &= ~0x100007;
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
        VecCopy(&v, &velocity);
        len = normalize_vector_xz(&v);
        this->move_clamped_on_ground(v.x, v.z, len);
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

void TObjEneMe3SinowZoa::state_death(s32 mode) {
    Vec v;
    Vec p;
    this->stealthed = 0;
    switch (mode) {
    case ENEMY_STATE_DECIDE:
    case ENEMY_STATE_LEAVE:
        break;
    case ENEMY_STATE_ENTER:
        this->requested_action = 5;
        this->refresh_and_send_entity_flags();
        this->disable_body_collision();
        this->behavior_flags &= ~0x100007;
        this->state_step = DEATH_STEP_FALL_DOWN;
        break;
    case ENEMY_STATE_UPDATE:
        switch (this->state_step) {
        case DEATH_STEP_FALL_DOWN:
            this->advance_animation();
            if (this->is_passing_frame(18.0f) || this->is_passing_frame(28.0f)) {
                play_sound_effect(0x4003A82A, &this->position, 0, 0);
            }
            if (this->test_motion_held()) {
                this->state_step = DEATH_STEP_DELAY;
                this->state_timer = 0;
                v.x = 0.0f;
                v.y = 10.0f;
                v.z = 20.0f;
                rotate_y_and_translate(&v, &this->position, this->rotation.y);
                spawn_effect_f8(&v, 20);
            }
            break;
        case DEATH_STEP_DELAY:
            this->state_timer += 1;
            if (this->state_timer >= 20) {
                this->state_step = DEATH_STEP_DESTROY;
                this->behavior_flags |= 2;
                create_breakup_mdl(me3_sinow_zoa_breakup_model, &sinow_zoa_breakup_params, this->texlist,
                                   &this->position, this->rotation.y);
                VecCopy(&p, &this->position);
                p.x = __fmadds(20.0f, sin_table_lookup(this->rotation.y), p.x);
                p.z = __fmadds(20.0f, cos_table_lookup(this->rotation.y), p.z);
                trigger_dell_biter_events(&p);
                play_sound_effect(0x4003AD2E, &this->position, 0, 0);
            }
            this->update_ground_contact();
            break;
        case DEATH_STEP_DESTROY:
            this->queue_destruction();
            break;
        }
        break;
    }
}

void TObjEneMe3SinowZoa::state_warp(s32 mode) {
    Vec v;
    Vec pos;
    Vec tmp;
    s32 d[3];
    s32 i;

    switch (mode) {
    case ENEMY_STATE_ENTER:
        this->requested_action = 12;
        this->set_next_mode(MODE_WARP);
        this->set_intangible();
        this->behavior_flags &= ~0x100006;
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
                    if (this->random_ratio() > sinow_zoa_movement_params[this->kind_index]->support_tech_chance) {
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
                play_sound_effect(0x4003AD2F, &this->position, 0, 0);
                this->fade.set_rate_from_divisor(30);
                VecCopy(&v, &this->position);
                v.y = this->body_y - 20.0f;
                this->state_step = WARP_STEP_FADE_OUT;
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
                    d[0] = (s32)(3.0f * this->random_ratio()) - 1;
                    d[1] = (s32)(2.0f * this->random_ratio()) - 1;
                    if (d[1] <= d[0]) {
                        d[1]++;
                    }
                    d[2] = -(d[0] + d[1]);
                    for (i = 0; i < 3; i++) {
                        s32 ang;
                        VecCopy(&pos, &this->current_target->position);
                        ang = this->current_target->rotation.y + ((d[i] + 1) << 14);
                        pos.x = __fmadds(20.0f, cos_table_lookup(ang), pos.x);
                        pos.z = __fnmsubs(20.0f, sin_table_lookup(ang), pos.z);
                        pos.y += 5.0f;
                        VecCopy(&tmp, &pos);
                        tmp.x += pos.x - this->current_target->position.x;
                        tmp.z += pos.z - this->current_target->position.z;
                        if (check_move_collision(&tmp) == 0 &&
                            csnVector(&this->current_target->position, &tmp, 0x88E0) == 0 &&
                            csnVectorUnder(&pos, this->ground_candidates.groups, 0x15) != 0 &&
                            this->room == find_section_at_position(&pos)) {
                            VecCopy(&this->position, &pos);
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

void TObjEneMe3SinowZoa::render() {
    s32 detail;
    s32 draw;
    s32 i;

    if (check_demo_mode()) {
        this->render_demo();
        return;
    }
    is_alternate_variant();
    if (this->behavior_flags & 2) {
        detail = 0;
    } else if (is_online()) {
        detail = this->classify_actor_view_detail(view_detail_near_depth, view_detail_far_depth, 15.0f);
    } else if (this->update_object_view_visibility(400.0f, 15.0f) != 0) {
        detail = 1;
    } else {
        detail = 0;
    }
    if (detail != 0) {
        if (this->render_model_if_visible() != 0) {
            return;
        }
        this->update_secondary_light();
        saved_model_render_flags = model_render_flags;
        saved_chunk_polygon_flags_and_mask = chunk_polygon_flags_and_mask;
        saved_chunk_polygon_flags_or_mask = chunk_polygon_flags_or_mask;
        saved_model_draw_color = model_material_color;
        if (!(this->floor_flags & 0x4000)) {
            this->update_player_state_default();
            enable_model_depth_write();
        }
        toggle_particle_effect();
        set_texture_list(this->texlist);
        for (i = 0; i < 3; i++) {
            if (me3_sinow_zoa_material_color_pointers[i] != NULL) {
                *me3_sinow_zoa_material_color_pointers[i] = this->material_color;
            }
        }
        draw = 1;
        if (this->try_run_effect_m6() != 0) {
            if (defer_render() != 0) {
                draw = 0;
            } else if (this->stealthed != 0) {
                draw = 0;
            }
        } else if (this->fade.has_partial_opacity()) {
            this->fade.set_flags_and_apply_damage_color();
            if (defer_render() != 0) {
                draw = 0;
            }
        } else if (this->stealthed != 0) {
            draw = 0;
        }
        if (draw != 0) {
            push_matrix();
            post_translate_matrix(&this->position.x);
            translate_matrix(0, 0.0f, this->body_offset_y, 0.0f);
            rotate_matrix_y(0, this->rotation.y);
            me3_sinow_zoa_render_node_index = 0;
            if (detail == 1) {
                this->draw();
            } else {
                this->draw_motion_model();
            }
            pop_matrix();
        }
        if (this->try_run_effect_m7() == 0 && this->fade.has_partial_opacity()) {
            this->fade.clear_flag_and_notify();
        }
        model_material_color = saved_model_draw_color;
        chunk_polygon_flags_and_mask = saved_chunk_polygon_flags_and_mask;
        chunk_polygon_flags_or_mask = saved_chunk_polygon_flags_or_mask;
        model_render_flags = saved_model_render_flags;
        this->update_primary_light();
    }
    end_effect_render();
}

void TObjEneMe3SinowZoa::setup_move() {
    if (get_target_info() != 0) {
        setup_move_bounds();
        init_variant();
    }
}

s32 TObjEneMe3SinowZoa::render_model_if_visible() {
    if (main_task.get_task_flags() & 0x20) {
        if (push_reflection_matrix(&this->floor_point) != 0) {
            set_texture_list(this->texlist);
            push_matrix();
            post_translate_matrix(&this->position.x);
            translate_matrix(0, 0.0f, this->body_offset_y, 0.0f);
            rotate_matrix_y(0, this->rotation.y);
            this->draw();
            pop_matrix();
            restore_render_scissor(1);
        }
        return 1;
    }
    return 0;
}

void TObjEneMe3SinowZoa::render_demo() {
    GinjaTextureState *save[3];
    s32 flag;
    NJS_MOTION *motion;
    f32 frame;
    if (get_target_info() != 0) {
        if (starts_stealthed()) {
            debug_printf_at(pack_debug_text_position(0, 2), sinow_zoa_debug_stelth_enable);
        } else {
            debug_printf_at(pack_debug_text_position(0, 2), sinow_zoa_debug_stelth_disable);
        }
        if (is_outside_visible_range()) {
            debug_printf_at(pack_debug_text_position(15, 2), sinow_zoa_debug_appear_ground);
        } else {
            debug_printf_at(pack_debug_text_position(15, 2), sinow_zoa_debug_appear_roof);
        }
        queue_debug_text(pack_debug_text_position(0, 4), sinow_zoa_debug_tecniq_attack);
        queue_debug_text(pack_debug_text_position(0, 3), sinow_zoa_debug_stelth_on);
        queue_debug_text(pack_debug_text_position(0, 6), sinow_zoa_debug_stelth_off);
        queue_debug_text(pack_debug_text_position(0, 5), sinow_zoa_debug_warp);
        if (is_alternate_variant()) {
            debug_printf_at(pack_debug_text_position(0, 9), sinow_zoa_debug_tex_spigell);
        } else {
            debug_printf_at(pack_debug_text_position(0, 9), sinow_zoa_debug_tex_berill);
        }
    }
    flag = is_alternate_variant();
    if (update_object_view_visibility(400.0f, 15.0f) != 0) {
        set_texture_list(texlist);
        toggle_particle_effect();
        if (flag != 0) {
            NJS_TEXNAME *parts = texlist->textures;
            s32 i;
            for (i = 0; i < 3; i++) {
                save[i] = parts[i].texture;
            }
            for (i = 0; i < 3; i++) {
                parts[i].texture = parts[i + 3].texture;
            }
        }
        push_matrix();
        post_translate_matrix(&position.x);
        rotate_matrix_y(0, rotation.y);
        scale_matrix(0, 1.0f, 1.0f, 1.0f);
        {
            s32 i;
            for (i = 0; i < 3; i++) {
                if (me3_sinow_zoa_material_color_pointers[i] != NULL) {
                    *me3_sinow_zoa_material_color_pointers[i] = 0xB000FFB0;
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
            motion = motion_list[action_table[idx].motion].motion;
            frame = parameters[3];
            if (frame < 0.0f) {
                frame = 0.0f;
            } else if (frame > (motion->nbFrame - 1)) {
                frame = (motion->nbFrame - 1);
            }
            set_motion_packed_rotation();
            draw_model_motion(model, motion, frame);
            clear_motion_packed_rotation();
            current_motion = motion;
            this->frame = frame;
            frame = get_node_height();
            print_float_padded(pack_debug_text_position(0, 7), 5, frame);
        } else {
            model_render_flags &= ~0x400;
        }
        pop_matrix();
        if (flag != 0) {
            s32 i;
            NJS_TEXNAME *parts = texlist->textures;
            for (i = 0; i < 3; i++) {
                parts[i].texture = save[i];
            }
        }
        end_effect_render();
    }
}

void TObjEneMe3SinowZoa::state_stealth_on(s32 mode) {
    switch (mode) {
    case ENEMY_STATE_ENTER:
        this->requested_action = 12;
        this->set_next_mode(MODE_CHASE_TARGET);
        this->clear_intangible();
        this->behavior_flags &= ~0x100002;
        this->behavior_flags |= 5;
        this->fade.set_rate_from_divisor(30);
        play_sound_effect(0x4003AD2F, &this->position, 0, 0);
        this->state_step = STEALTH_ON_STEP_MOTION;
        break;
    case ENEMY_STATE_DECIDE:
        if ((this->state_step == STEALTH_ON_STEP_FADE_OUT) && (this->fade.decay_value_toward_floor() != 0)) {
            this->stealthed = 1;
            this->transition_enemy_state(MODE_CHASE_TARGET);
            this->behavior_flags &= ~5;
            this->behavior_flags |= 0x40000;
            this->set_collision_body_flags(0, COLLISION_BODY_NO_LOCK_ON);
            break;
        }
    case ENEMY_STATE_LEAVE:
        break;
    case ENEMY_STATE_UPDATE:
        this->advance_animation();
        if (this->test_motion_held()) {
            this->state_step = STEALTH_ON_STEP_FADE_OUT;
        }
        this->update_ground_contact();
        this->check_collisions();
        break;
    }
}

void TObjEneMe3SinowZoa::state_stealth_off(s32 mode) {
    switch (mode) {
    case ENEMY_STATE_ENTER:
        this->requested_action = 11;
        this->set_next_mode(MODE_CHASE_TARGET);
        this->clear_intangible();
        this->behavior_flags &= ~0x100002;
        this->behavior_flags |= 5;
        this->fade.set_rate_from_divisor(30);
        this->stealthed = 0;
        this->behavior_flags |= 0x40000;
        this->clear_collision_body_flags(0, COLLISION_BODY_NO_LOCK_ON);
        this->state_step = STEALTH_OFF_STEP_MOTION;
        break;
    case ENEMY_STATE_DECIDE:
        if ((this->state_step == STEALTH_OFF_STEP_FADE_IN) && (this->fade.advance_toward_max() != 0)) {
            this->transition_enemy_state(MODE_CHASE_TARGET);
            this->behavior_flags &= ~5;
            break;
        }
    case ENEMY_STATE_LEAVE:
        break;
    case ENEMY_STATE_UPDATE:
        this->advance_animation();
        if (this->test_motion_held()) {
            this->state_step = STEALTH_OFF_STEP_FADE_IN;
        }
        this->update_ground_contact();
        this->check_collisions();
        break;
    }
}

void TObjEneMe3SinowZoa::state_cast_barta(s32 mode) {
    s32 angle;
    Vec diff;
    Vec out;
    switch (mode) {
    case ENEMY_STATE_LEAVE:
        break;
    case ENEMY_STATE_ENTER:
        this->requested_action = 10;
        this->set_next_mode(MODE_CHASE_TARGET);
        this->clear_intangible();
        this->behavior_flags &= ~0x100007;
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
        switch (this->state_step) {
        case CAST_BARTA_STEP_AIM:
        default:
            if (this->current_target == NULL) {
                this->transition_enemy_state(MODE_CHASE_TARGET);
                break;
            }
            if (select_enemy_destination(this->destination, 1) != 0) {
                copy_position_if_valid(this->body_center);
                this->body_center.y += 5.0f;
                angle = enemy_turn_toward_dest(this->movementParameters->turn_speed);
                enemy_set_heading_velocity(this->movementParameters->move_speed, this, this->rotation.y);
                move_with_wall_slide();
            } else {
                VecCopy(&diff, &this->destination);
                subtract_vector(&diff, &this->body_center);
                angle = this->turn_toward_direction(this->movementParameters->turn_speed, &diff);
            }
            if (angle < 0x100) {
                if (this->stealthed != 0) {
                    this->fade.set_rate(0.05f);
                    this->fade.reset_obstruction_fade();
                    this->behavior_flags |= 0x100000;
                    this->behavior_flags |= 0x40000;
                    this->clear_collision_body_flags(0, COLLISION_BODY_NO_LOCK_ON);
                    this->state_step = CAST_BARTA_STEP_UNSTEALTH;
                } else {
                    this->state_step = CAST_BARTA_STEP_CAST;
                }
                this->requested_action = 8;
            } else {
                this->requested_action = 10;
            }
            break;
        case CAST_BARTA_STEP_UNSTEALTH:
            this->advance_animation();
            if (this->fade.advance_timer(0.2f) != 0) {
                this->state_step = CAST_BARTA_STEP_CAST;
            }
        case CAST_BARTA_STEP_CAST:
            this->advance_animation();
            if (this->test_motion_held()) {
                this->state_timer = 0;
                this->state_step = CAST_BARTA_STEP_WAIT;
            }
            if (this->is_passing_frame(10.0f)) {
                this->advance_animation();
                push_matrix_from(identity_matrix);
                post_translate_matrix(&this->position.x);
                rotate_matrix_y(0, this->rotation.y);
                set_motion_packed_rotation();
                this->calc_joint_matrices(10.0f);
                clear_motion_packed_rotation();
                pop_matrix();
                push_matrix_from(anim_model_matrix_array[3]);
                Vec offset = sinow_zoa_barta_origin_offset;
                matrix_mult_vec(0, &offset, &out);
                pop_matrix();
                if (this->current_target != NULL) {
                    VecCopy(&diff, &this->destination);
                    subtract_vector(&diff, &this->body_center);
                    angle = this->turn_toward_direction(this->movementParameters->turn_speed, &diff);
                } else {
                    angle = this->attack_params->attack_angle;
                }
                if (angle < this->attack_params->attack_angle / 2 && this->current_target != NULL) {
                    if (game_difficulty_selection == DIFFICULTY_ULTIMATE) {
                        TTecRaBarta::create(
                            this, &out, &this->position,
                            clamp_frame_index(sinow_zoa_movement_params[this->kind_index]->attack_tech_level));
                    } else {
                        TTecGiBarta::create_ex(
                            this, &out, this->rotation.y,
                            clamp_frame_index(sinow_zoa_movement_params[this->kind_index]->attack_tech_level));
                    }
                } else if (this->behavior_flags & 0x100000) {
                    this->state_step = CAST_BARTA_STEP_RESTEALTH;
                } else {
                    this->state_step = CAST_BARTA_STEP_DONE;
                }
            }
            break;
        case CAST_BARTA_STEP_WAIT:
            if (++this->state_timer >= 40) {
                if (this->behavior_flags & 0x100000) {
                    this->state_step = CAST_BARTA_STEP_RESTEALTH;
                } else {
                    this->state_step = CAST_BARTA_STEP_DONE;
                }
            }
            break;
        case CAST_BARTA_STEP_RESTEALTH:
            if (this->fade.decay_value_toward_floor() != 0) {
                this->state_step = CAST_BARTA_STEP_DONE;
                this->behavior_flags |= 0x40000;
                this->set_collision_body_flags(0, COLLISION_BODY_NO_LOCK_ON);
            }
            break;
        }
        break;
    }
    update_collisions();
}

s32 TObjEneMe3SinowZoa::check_move_collision(const Vec *pos) {
    CollisionBody *body;
    u32 r;
    u32 saved;
    Vec saved_position;
    body = this->bodies;
    saved = body->flags;
    body->flags = COLLISION_BODY_ENABLED | COLLISION_BODY_NO_RESPONSE_PLAYER | COLLISION_BODY_NO_RESPONSE_ENEMY |
                  COLLISION_BODY_NO_RESPONSE_OBJECT | COLLISION_BODY_NO_RESPONSE_ATTACK | COLLISION_BODY_ENEMY;
    VecCopy(&saved_position, &this->position);
    VecCopy(&this->position, pos);
    clear_hit_actors();
    this->check_collisions();
    this->update_object_contact_flags();
    if (body->flags & COLLISION_BODY_TOUCHES_PLAYER) {
        if (get_valid_target_player(this->current_target->get_entity_id()) == 0) {
            VecCopy(&this->position, &saved_position);
            clear_hit_actors();
            return 1;
        }
    }
    if ((body->flags & COLLISION_BODY_TOUCHES_ENEMY) && get_valid_target_player(this->entity_id) == 0) {
        VecCopy(&this->position, &saved_position);
        clear_hit_actors();
        return 1;
    }
    r = (body->flags & COLLISION_BODY_TOUCHES_OBJECT) != 0;
    VecCopy(&this->position, &saved_position);
    clear_hit_actors();
    *body = sinow_zoa_collision_parts;
    body->flags = saved;
    return r;
}

f32 TObjEneMe3SinowZoa::receive_direct_attack(TObjBase *source, DirectAttackPayload payload, CollisionBody *collider,
                                              s32, s32) {
    f32 damage = TObjAction::receive_direct_attack(source, payload, collider, -1, -1);
    if (this->stealthed == 1 && random_ratio() <= this->stealth_off_chance) {
        transition_enemy_state(MODE_STEALTH_OFF);
    } else if (mode == MODE_CHASE) {
        transition_enemy_state(MODE_CHASE_TARGET);
    }
    return damage;
}

TObjEnemy *TObjEneMe3SinowZoaReal::create_instance(EnemyPlacement *set_data) {
    return new TObjEneMe3SinowZoaReal(tl_04, set_data);
}

TObjEneMe3SinowZoaReal::TObjEneMe3SinowZoaReal(TObject *parent, EnemyPlacement *set_data) : TObjEneMe3SinowZoa(parent) {
    m_name = me3_sinow_zoa_real_name;
    invoke_initialization_hook(set_data);
    setup_move_bounds();
    init_enemy();
    mode = MODE_RESET;
    dispatch_action(mode, ENEMY_STATE_ENTER);
}

TObjEneMe3SinowZoaReal::~TObjEneMe3SinowZoaReal() {}

void TObjEneMe3SinowZoaReal::run_death_reaction() {
    TObjEneMe3SinowZoa::run_death_reaction();
}

void TObjEneMe3SinowZoaReal::run_hit_reaction() {
    TObjEneMe3SinowZoa::run_hit_reaction();
}

void TObjEneMe3SinowZoaReal::select_next_attack_state() {
    this->attack_count += 1;
    if ((this->attack_count >= 2) || (this->random_ratio() < 0.5f)) {
        transition_enemy_state(MODE_BACKSTEP);
        return;
    }
    transition_enemy_state(MODE_CHASE_TARGET);
}

void TObjEneMe3SinowZoaReal::on_target_lost() {}

void TObjEneMe3SinowZoa::spawn_footstep_effects() {
    if (this->is_passing_frame(12.0f) || this->is_passing_frame(28.0f)) {
        this->check_floor_contact(&this->position);
    }
}

// dead-stripped; reconstructed from its pooled literals as in the Stelth twin: 23.0f is pooled
// between check_floor_contact's 1.0f and spawn_footstep_effects's 12.0f, before its first live user.
void TObjEneMe3SinowZoa::spawn_ground_effect_on_frame_23() {
    if (is_passing_frame(23.0f)) {
        check_floor_contact(&position);
    }
}

void TObjEneMe3SinowZoa::check_and_notify() {
    s32 x;
    x = check_floor_contact(&position);
    if (x == 0) {
        spawn_particle_effect(&position, 243);
    }
}

s32 TObjEneMe3SinowZoa::check_floor_contact(const Vec *origin) {
    Vec v;
    CsnHit *hit;
    TParticleCtrl *p;
    VecCopy(&v, origin);
    v.y += 15.0f;
    hit = csnVectorUnder(&v, this->ground_candidates.groups, 0x4007);
    if (hit != NULL) {
        this->floor_flags = hit->contact->flags;
        if (this->floor_flags & 0x4000) {
            VecCopy(&this->floor_point, &hit->contact->point);
        } else {
            VecCopy(&this->floor_point, &this->position);
        }
        if (hit->hit_mask & 4) {
            play_ground_contact_sound(&this->position);
            p = spawn_particle_effect(&hit->contact[2].point, 73);
            if (p != 0) {
                attach_particle_model(p, TParticleCtrl::get_particle_model(2), TParticleCtrl::get_instance(), 0, 1,
                                      1.0f);
            }
            spawn_particle_effect(&hit->contact[2].point, 164);
            return 1;
        }
        if (hit->hit_mask & 2) {
            play_ground_contact_sound(&this->position);
            p = spawn_particle_effect(&hit->contact[3].point, 73);
            if (p != 0) {
                attach_particle_model(p, TParticleCtrl::get_particle_model(2), TParticleCtrl::get_instance(), 0, 1,
                                      1.0f);
            }
            spawn_particle_effect(&hit->contact[3].point, 164);
            return 1;
        }
    }
    return 0;
}
