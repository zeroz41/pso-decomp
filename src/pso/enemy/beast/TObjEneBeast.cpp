#pragma defer_codegen off
#include "pso/player/TPlyDispData.h"
#include "pso/object/TDeadSpot.h"
#include "pso/system/memory.h"
#include "pso/system/EnemyBmlResource.h"
#include "pso/system/BmlResource.h"
#include "pso/animation/SampledMotionPoints.h"
#include "pso/npc/TObjNpcEnemy.h"
#include "pso/npc/NpcAnimationBinding.h"
#include "pso/enemy/TObjEnemy.h"
#include "pso/enemy/TObjEnemyCustom.h"
#include "pso/enemy/beast/TObjEneBeastBase.h"
#include "pso/enemy/balclaw/TObjEneBalClaw.h"
#include "pso/enemy/balclaw/TObjEneBalClawClaw.h"
#include "pso/enemy/beast/TObjEneBeast.h"
#include "pso/object/base/TObjChara.h"
#include "pso/object/base/TObjMotion.h"
#include "pso/object/TObjControl.h"
#include "pso/boss/darkfalz/TOBoss4Rock.h"
#include <ginja/DebugFont.h>

#include "pso/effect/TAttackTrace.h"
#include "types.h"

#include "pso/player/TObjPlayer.h"

#include <ginja/MatrixReflect.h>
#include "pso/system/SoundEffect.h"
#include "pso/object/base/TObjCharaHelpers.h"
#include <ginja/MatrixTransforms.h>
#include <ginja/MatrixStack.h>
#include "pso/camera/TCameraCtrl.h"
#include <ginja/TextureState.h>

#include "pso/render/RenderFadeState.h"
#include "pso/system/task/TObject.h"

#include "pso/system/vector.h"
#include "pso/effect/particle/TParticleCtrl.h"

#include "pso/enemy/berura/TObjEneRe7Berura.h"
#include "pso/network/TLobby.h"
#include "pso/system/BmlResourceDescriptor.h"

#include <stddef.h>
#include <ginja/ChunkModelDraw.h>
#include "pso/object/ambient/TObjLight_SceneLights.h"
#include "pso/boss/volopt/TBoss3Volopt.h"
#include "pso/enemy/dd/TObjEneDD.h"
#include "pso/enemy/lappy/TObjEneLappy.h"
#include "pso/enemy/panarms/TObjEnePanarms.h"
#include "pso/effect/TAttackTrace.h"
#include <ginja/MatrixVector.h>
#include <ginja/MatrixOps.h>
#include <ginja/MatrixStack.h>
#include "pso/system/SoundEffect.h"
#include "pso/render/model_render_state.h"
#include "pso/object/base/ActorCollision.h"
#include "pso/boss/volopt/EnemyEffectHelpers.h"
#include "pso/object/base/TObjBase.h"
#include "pso/audio/SoundRequests.h"
#include "AngleUnits.h"
#include "ArrayCount.h"
#include "pso/enemy/EnemyRtIndex.h"

extern SampledMotionPoints *beast_claw_trail_instance;
extern SampledMotionPoints *boss4_type3_instance;

void TObjEneBeast::run_demo_task() {}

void TObjEneBeast::play_group_chase_sound() {
    play_sound_effect(0x4003E431, &position, 0, 0);
}

void TObjEneBeast::play_death_sound() {
    play_sound_effect(0x4003AB2D, &position, 0, 0);
    play_effect_if_v2(-0x200);
}

void TObjEneBeast::play_hurt_sound() {
    play_sound_effect(0x4003A32E, &position, 0, 0);
    play_effect_if_v2(-0x100);
}

void TObjEneBeast::play_attack_sound() {
    play_sound_effect(0x4003A62F, &position, 0, 0);
    play_effect_if_v2(-0x100);
}

void TObjEneBeast::play_alert_sound() {
    play_sound_effect(0x4003A82C, &position, 0, 0);
    play_effect_if_v2(-0x200);
}

void TObjEneBeast::spawn_death_effect() {
    Vec stack;
    stack.x = 0.0f;
    stack.y = 10.0f;
    stack.z = 0.5f * this->stat_block->proportions;
    push_matrix_from(&identity_matrix);
    rotate_matrix_y(0, this->rotation.y);
    rotate_vector_by_matrix(0, &stack, &stack);
    pop_matrix();
    vec3_add_to(&stack, &this->position);
    spawn_effect_at_ground(&stack, 35);
    spawn_dead_spot_kind2_scale7_5(&stack, 15);
}

void TObjEneBeast::update_attack_trail() {
    Vec trail[2];
    Vec *entry;
    s32 idx;
    TAttackTraceStrip *eff;
    if (this->frame < 12.0f) {
        switch (this->requested_action) {
        case 3:
            entry = beast_claw_trail_instance->lookup(this->frame);
            idx = 0;
            break;
        case 4:
            entry = boss4_type3_instance->lookup(this->frame);
            idx = 1;
            break;
        default:
            entry = 0;
            break;
        }
        if (entry != 0) {
            push_matrix();
            set_matrix_identity(0);
            post_translate_matrix(&position.x);
            rotate_matrix_y(0, this->rotation.y);
            matrix_mult_vec_array(NULL, entry, trail, 2);
            pop_matrix();
            eff = attack_trails[idx];
            if (eff != NULL) {
                eff->add_segment(&trail[0], &trail[1]);
            }
        }
    }
}

void TObjEneBeast::select_subtype() {
    s32 kind = subtype;
    if (kind < 0) {
        subtype = BOOMA_SUBTYPE_BOOMA;
    } else if (kind > BOOMA_SUBTYPE_GIGOBOOMA) {
        subtype = BOOMA_SUBTYPE_GIGOBOOMA;
    }
    switch (subtype) {
    case BOOMA_SUBTYPE_GIGOBOOMA:
        variant = 1;
        set_param(RT_INDEX_GIGOBOOMA);
        return;
    case BOOMA_SUBTYPE_GOBOOMA:
        variant = 2;
        set_param(RT_INDEX_GOBOOMA);
        return;
    default:
        variant = 0;
        set_param(RT_INDEX_BOOMA);
        return;
    }
}

void TObjEneBeast::beast_update_appear() {
    switch (phase) {
    case BOOMA_APPEAR_PHASE_START:
    default:
        if (appearing != 1) {
            phase = BOOMA_APPEAR_PHASE_DONE;
        } else {
            phase = BOOMA_APPEAR_PHASE_MOTION;
            requested_action = 11;
            set_indexed_flags(0, COLLISION_BODY_INVULNERABLE | COLLISION_BODY_NO_LOCK_ON);
            set_actor_flags(ACTOR_FLAG_INVULNERABLE);
            play_sound_effect(0x4003AB32, &position, 0, 0);
        }
        break;
    case BOOMA_APPEAR_PHASE_MOTION:
        if (action_flags != 0x20U) {
            phase = BOOMA_APPEAR_PHASE_DONE;
            appearing = 0;
            requested_action = 0;
            clear_player_status_flag(0, COLLISION_BODY_INVULNERABLE | COLLISION_BODY_NO_LOCK_ON);
            clear_actor_flags(ACTOR_FLAG_INVULNERABLE);
        }
        break;
    case BOOMA_APPEAR_PHASE_DONE:
        mode = BEAST_MODE_IDLE;
        break;
    }
    advance_animation();
}

void TObjEneBeast::render() {
    s32 drawMode;
    s32 fade;
    s32 cam;
    s32 doDraw;

    cam = 0;
    if (is_split_screen()) {
        cam = TCameraCtrl::get_camera_mode();
    }
    drawMode = classify_actor_view_detail(200.0f, 400.0f, 30.0f);
    if (drawMode == 0) {
        return;
    }
    fade = 0;
    if (TObjEneDD::check_v2_mode()) {
        camera_fades[cam].update();
        fade = camera_fades[cam].updateFromCamera(&body_center);
    }
    saved_model_render_flags = model_render_flags;
    select_actor_lighting(this);
    set_texture_list(texlist);
    push_matrix();
    translate_matrix(0, 0.0f, corpse_offset_y, 0.0f);
    post_translate_matrix(&position.x);
    rotate_matrix_y(0, rotation.y);
    if (check_demo_mode() == 1) {
        draw_chunk_object(model);
    } else {
        toggle_particle_effect();
        doDraw = 1;
        if (fade != 0) {
            camera_fades[cam].set_flags_and_apply_damage_color();
            if (defer_render() != 0) {
                doDraw = 0;
            }
        }
        if (doDraw != 0) {
            if (drawMode == 1) {
                draw();
            } else {
                draw_motion_model();
            }
        }
        end_effect_render();
        if (fade != 0) {
            camera_fades[cam].clear_flag_and_notify();
        }
    }
    pop_matrix();
    restore_scene_lighting();
    if (mode >= 10 || mode < 8) {
        Vec v;
        v.x = 1.5f;
        v.y = 1.0f;
        v.z = 2.0f;
        draw_ground_shadow(&v, 0);
    }
}

#include "pso/enemy/saver/TObjEneSaver.h"
#include "pso/system/task/TMainTask.h"
#include "pso/enemy/BattleParamTables.h"

const char *beast_model_name_table[4] = {
    "re8_b_beast_wola_body.nj",
    "re8_b_rdbeast_wola_body.nj",
    "re8_b_srdbeast_wola_body.nj",
    NULL,
};
const char *beast_motion_name_table[13] = {
    "appear_bm1_s_wala_body.njm",
    "atackl_bm1_s_wala_body.njm",
    "atackr_bm1_s_wala_body.njm",
    "damage_bm1_s_wala_body.njm",
    "deadb_bm1_s_wala_body.njm",
    "dead_bm1_s_wala_body.njm",
    "leader_bm1_s_wala_body.njm",
    "mihari_bm1_s_wala_body.njm",
    "run_bm1_s_wala_body.njm",
    "stund_bm1_s_wala_body.njm",
    "wakeup_bm1_s_wala_body.njm",
    "walk_bm1_s_wala_body.njm",
    NULL,
};
BmlResourceDescriptor beast_resource_descriptor = {
    "bm_ene_re8_b_beast.bml", beast_model_name_table, beast_motion_name_table, 3, 12,
};
// inferred: stored to the object's name field by the constructor
const char *beast_class_name = "TObjEneBeast";
extern const char beast_a_bml_filename[25];
TObjMotionAction beast_action_table[12] = {
    { MOTION_MODE_LOOP, 0, 9, 0.6f, 0x1 },   { MOTION_MODE_CHAIN, 0, 7, 0.6f, 0x20 },
    { MOTION_MODE_LOOP, 2, 11, 0.5f, 0x1 },  { MOTION_MODE_CHAIN, 0, 1, 0.65f, 0x4 },
    { MOTION_MODE_CHAIN, 0, 2, 0.85f, 0x4 }, { MOTION_MODE_LOOP, 0, 8, 1.0f, 0x1 },
    { MOTION_MODE_CHAIN, 0, 3, 1.5f, 0x8 },  { MOTION_MODE_CHAIN, 0, 10, 0.8f, 0x20 },
    { MOTION_MODE_ONCE, 0, 5, 0.6f, 0x10 },  { MOTION_MODE_ONCE, 0, 4, 0.6f, 0x10 },
    { MOTION_MODE_CHAIN, 0, 6, 0.6f, 0x20 }, { MOTION_MODE_CHAIN, 0, 0, 0.5f, 0x20 },
};
EnemyMoveParams beast_movement_params[3] = {
    { 225.0f, 0.4f, 0x400, { 0, 0x1E0000, 1, 0 } },
    { 250.0f, 0.55f, 0x400, { 0, 0x1E0000, 1, 0 } },
    { 300.0f, 0.7f, 0x400, { 0, 0x1E0000, 1, 0 } },
};
// clang-format off
CollisionBody beast_collision_body_table[3] = {
    { { 0.0f, 12.5f, 0.0f }, 7.0f, 0.0f, COLLISION_SHAPE_SPHERE, COLLISION_BODY_ENABLED | COLLISION_BODY_LOW | COLLISION_BODY_ENEMY, { 0.0f, 0.0f, 0.0f }, 0.0f },
    { { 0.0f, 12.5f, 0.0f }, 7.0f, 0.0f, COLLISION_SHAPE_SPHERE, COLLISION_BODY_ENABLED | COLLISION_BODY_LOW | COLLISION_BODY_ENEMY, { 0.0f, 0.0f, 0.0f }, 0.0f },
    { { 0.0f, 15.0f, 0.0f }, 8.0f, 0.0f, COLLISION_SHAPE_SPHERE, COLLISION_BODY_ENABLED | COLLISION_BODY_LOW | COLLISION_BODY_ENEMY, { 0.0f, 0.0f, 0.0f }, 0.0f },
};
// clang-format on

void *TObjEneBeast::create(EnemyPlacement *set_data) {
    TObjControl *control = new TObjControl(tl_04);
    return new TObjEneBeast(control, set_data);
}

player_stats **ene_beast_boss_id_buffer;
AttackParams **beast_boss4_rock_handler_ids;
ActorParamBlock **boss4_rock_pool;
f32 **boss4_rock_shared_handler_ids;
BmlResource *ene_beast_bml_resource;
SampledMotionPoints *beast_claw_trail_instance;
SampledMotionPoints *boss4_type3_instance;

void free_boss4_rock_pool(void) {
    if (ene_beast_boss_id_buffer != NULL) {
        delete[] ene_beast_boss_id_buffer;
        ene_beast_boss_id_buffer = NULL;
    }
    if (beast_boss4_rock_handler_ids != NULL) {
        delete[] beast_boss4_rock_handler_ids;
        beast_boss4_rock_handler_ids = NULL;
    }
    if (boss4_rock_pool != NULL) {
        delete[] boss4_rock_pool;
        boss4_rock_pool = NULL;
    }
    if (boss4_rock_shared_handler_ids != NULL) {
        delete[] boss4_rock_shared_handler_ids;
        boss4_rock_shared_handler_ids = NULL;
    }
    if (boss4_type3_instance != NULL) {
        delete boss4_type3_instance;
        boss4_type3_instance = NULL;
    }
    if (beast_claw_trail_instance != NULL) {
        delete beast_claw_trail_instance;
        beast_claw_trail_instance = NULL;
    }
    if (ene_beast_bml_resource != NULL) {
        delete ene_beast_bml_resource;
        ene_beast_bml_resource = NULL;
    }
}

#pragma push
#pragma opt_propagation off

void TObjEneBeast::load_resources() {
    BmlResource *p;
    s32 i;

    if (TObjEneDD::check_v2_mode()) {
        ene_beast_bml_resource =
            load_enemy_bml_resource_named(&beast_resource_descriptor, (const char *)beast_a_bml_filename);
        beast_collision_body_table[0].radius = 10.0f;
        beast_collision_body_table[1].radius = 10.0f;
        beast_collision_body_table[2].radius = 9.0f;
    } else {
        p = new BmlResource(1, &beast_resource_descriptor, 0, 0, NULL);
        ene_beast_bml_resource = p;
        beast_collision_body_table[0].radius = 7.0f;
        beast_collision_body_table[1].radius = 7.0f;
        beast_collision_body_table[2].radius = 8.0f;
    }
    beast_claw_trail_instance = new SampledMotionPoints(2, 7.0f, 12.0f, 1.0f);
    boss4_type3_instance = new SampledMotionPoints(2, 7.0f, 12.0f, 1.0f);
    beast_claw_trail_instance->sample_two_nodes(
        ene_beast_bml_resource->models->model,
        (NJS_MOTION *)ene_beast_bml_resource->motions[beast_action_table[3].motion].motion, 5, 8);
    boss4_type3_instance->sample_two_nodes(
        ene_beast_bml_resource->models->model,
        (NJS_MOTION *)ene_beast_bml_resource->motions[beast_action_table[4].motion].motion, 10, 13);
    ene_beast_boss_id_buffer = new player_stats *[3];
    beast_boss4_rock_handler_ids = new AttackParams *[3];
    boss4_rock_pool = new ActorParamBlock *[3];
    boss4_rock_shared_handler_ids = new f32 *[3];
    ene_beast_boss_id_buffer[0] = register_boss(75);
    ene_beast_boss_id_buffer[1] = register_boss(76);
    ene_beast_boss_id_buffer[2] = register_boss(77);
    beast_boss4_rock_handler_ids[0] = dispatch_shared_handler_b(78);
    beast_boss4_rock_handler_ids[1] = dispatch_shared_handler_b(79);
    beast_boss4_rock_handler_ids[2] = dispatch_shared_handler_b(80);
    boss4_rock_pool[0] = register_object(74);
    boss4_rock_pool[1] = register_object(75);
    boss4_rock_pool[2] = register_object(76);
    boss4_rock_shared_handler_ids[0] = (f32 *)dispatch_shared_handler_a(74);
    boss4_rock_shared_handler_ids[1] = (f32 *)dispatch_shared_handler_a(75);
    boss4_rock_shared_handler_ids[2] = (f32 *)dispatch_shared_handler_a(76);
    {
        s16 ids[3] = { 2, 3, 4 };
        NpcAnimationBinding q = { NULL, beast_action_table, 0, 2, 12 };
        q.motions = ene_beast_bml_resource->motions;
        for (i = 0; i < ARRAY_COUNT(beast_collision_body_table); i++) {
            TObjNpcEnemy::register_animated_chunk(ids[i], ene_beast_bml_resource->models[i].model,
                                                  ene_beast_bml_resource->models[i].texlist, &q,
                                                  beast_collision_body_table[i].radius, 0.0f);
        }
    }
}

#pragma pop
// Archive loaded instead of beast_resource_descriptor's when TObjEneDD::check_v2_mode() is set. Defined after
// load_resources (it follows that function's initialisers and is not pooled there); the declaration above it would
// otherwise send it to .data.
// inferred: from the string
__declspec(section ".rodata") const char beast_a_bml_filename[25] = "bm_ene_re8_b_beast_a.bml";

#pragma defer_codegen on

void TObjEneBeast::select_model_record(s32 i) {
    model = ene_beast_bml_resource->models[i].model;
    texlist = ene_beast_bml_resource->models[i].texlist;
}

void TObjChara::init_position_vectors() {
    VecCopy(&prev_position, VecCopy(&move_origin, VecCopy(&move_destination, &position)));
}

void TObjEneBeastBase::request_stand_action() {
    this->requested_action = 0;
}

int TObjEneBeastBase::test_flag_256() {
    return 0;
}

void TObjEneBeastBase::select_post_attack_mode() {}

TObjEneBeast::TObjEneBeast(TObject *parent, EnemyPlacement *set_data) : TObjEneBeastBase(parent) {
    s32 i;

    m_name = beast_class_name;
    apply_set_data(set_data);
    init_position_vectors();
    subtype = variant;
    select_subtype();
    select_model_record(variant);
    action_table = beast_action_table;
    set_action_table(action_table);
    motion_list = ene_beast_bml_resource->motions;
    requested_action = 0;
    set_animation(requested_action);
    set_requested_action(requested_action);
    init_collision_body_parts(this, &beast_collision_body_table[subtype], 1);
    bind_enemy_combat_stats(ene_beast_boss_id_buffer[subtype], beast_boss4_rock_handler_ids[subtype],
                            boss4_rock_pool[subtype]);
    movementParameters = &beast_movement_params[subtype];
    referenceHp = hp;
    update_prev_position();
    copy_position();
    register_object_by_id();
    // Random start phase in 0..65535, written as a random angle.
    move_timer = (s32)(DEGREES_TO_ANGLE * (360.0f * random_ratio()));
    resetTimer = 15;
    timer = resetTimer;
    phase = BOOMA_APPEAR_PHASE_START;
    retreat_timer = 0;
    pad_376 = 0;
    in_group = 0;
    child_count = 0;
    add_target_attributes(TARGET_ATTRIBUTE_NATIVE);
    set_actor_flags(ACTOR_FLAG_UNTARGETABLE);
    corpse_offset_y = 0.0f;
    attack_trails[0] = TAttackTraceStrip::create(0xA0303030, 0xFF303030);
    attack_trails[1] = TAttackTraceStrip::create(0xA0303030, 0xFF303030);
    far_move_speed = boss4_rock_shared_handler_ids[subtype][0];
    far_anim_speed = boss4_rock_shared_handler_ids[subtype][1];
    near_move_speed = boss4_rock_shared_handler_ids[subtype][2];
    near_anim_speed = boss4_rock_shared_handler_ids[subtype][3];
    appearing = 1;
    for (i = 0; i < ARRAY_COUNT(camera_fades); i++) {
        camera_fades[i].activate_and_dispatch();
    }
    clear_lobby_object_state();
}

TObjEneBeast::~TObjEneBeast() {
    s32 i;
    for (i = 0; i < 2; i++) {
        if (attack_trails[i] != NULL) {
            attack_trails[i]->queue_destruction();
            attack_trails[i] = NULL;
        }
    }
    unlink_enemy_group_relations();
    free_collision_body_parts(this);
}
