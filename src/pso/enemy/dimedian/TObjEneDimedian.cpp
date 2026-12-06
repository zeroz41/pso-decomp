#pragma defer_codegen off
#include "pso/system/memory.h"
#include "pso/system/EnemyBmlResource.h"
#include "pso/system/BmlResource.h"
#include "pso/system/BmlResourceDescriptor.h"
#include "pso/animation/SampledMotionPoints.h"
#include "pso/npc/TObjNpcEnemy.h"
#include "pso/npc/NpcAnimationBinding.h"
#include "pso/camera/TCameraCtrl.h"
#include "pso/system/task/TObject.h"
#include "pso/boss/volopt/EnemyEffectHelpers.h"
#include "types.h"
#include "pso/system/AreaSound.h"
#include "pso/system/SoundEffect.h"
#include "pso/object/base/TObjMotion.h"
#include <ginja/MatrixVector.h>
#include "pso/system/vector.h"
#include <ginja/MatrixStack.h>
#include "pso/enemy/TObjEnemy.h"
#include "pso/enemy/dimedian/TObjEneDimedian.h"
#include "pso/object/TObjControl.h"
#include "pso/player/TObjPlayer.h"
#include "pso/effect/particle/TParticleCtrl.h"
#include "pso/boss/volopt/TBoss3Volopt.h"
#include "pso/enemy/dd/TObjEneDD.h"
#include "pso/enemy/lappy/TObjEneLappy.h"
#include "pso/enemy/berura/TObjEneRe7Berura.h"
#include "pso/render/RenderFadeState.h"
#include <ginja/TextureState.h>
#include "pso/enemy/beast/TObjEneBeastBase.h"
#include "pso/object/base/TObjChara.h"
#include "pso/render/MaterialShadeFade.h"
#include "pso/network/TLobby.h"
#include "pso/enemy/beast/TObjEneBeast.h"
#include "pso/enemy/panarms/TObjEnePanarms.h"
#include "pso/map/FloorArea.h"
#include <ginja/MatrixReflect.h>
#include "pso/object/base/TObjCharaHelpers.h"
#include <ginja/ProjectedStripDraw.h>
#include "pso/boss/darkfalz/TOBoss4Rock.h"
#include "pso/effect/TAttackTrace.h"
#include <ginja/MatrixStack.h>
#include "pso/render/model_render_state.h"
#include <ginja/DebugFont.h>
#include "pso/object/ambient/TObjLight_SceneLights.h"
#include "pso/render/GinjaUvScroll.h"
#include "pso/object/base/ActorCollision.h"
#include "pso/system/task/TMainTask.h"
#include "pso/object/TDeadSpot.h"
#include "pso/enemy/BattleParamTables.h"
#include "pso/audio/SoundRequests.h"
#include "AngleUnits.h"
#include "ArrayCount.h"
#include "pso/enemy/EnemyRtIndex.h"

s16 TObjPlayer::get_atp() {
    return this->atp;
}

s16 TObjPlayer::get_atp_range() {
    return this->atp_range;
}

void set_object_position(TObjBase *object, const Vec *position) {
    VecCopy(&object->position, position);
}

void TObjMotion::set_override_speed(f32 speed) {
    this->override_speed = speed;
    set_motion_flags(MOTION_OVERRIDE_SPEED);
}

void TObjMotion::set_motion_flags(u32 flags) {
    motion_flags |= flags;
}

void TObjEneDimedian::run_demo_task() {}

void TObjEneDimedian::play_group_chase_sound() {
    play_sound_effect(remap_sound_for_area(0x4003AD40), &position, 0, 0);
    play_effect_if_v2(-0x100);
}

void TObjEneDimedian::play_death_sound() {
    play_sound_effect(remap_sound_for_area(0x4003AD3D), &position, 0, 0);
    play_effect_if_v2(-0x100);
}

void TObjEneDimedian::play_hurt_sound() {
    play_sound_effect(remap_sound_for_area(0x4003A83E), &position, 0, 0);
    play_effect_if_v2(-0x100);
}

void TObjEneDimedian::play_attack_sound() {
    play_sound_effect(remap_sound_for_area(0x4003A83F), &position, 0, 0);
    play_effect_if_v2(-0x100);
}

void TObjEneDimedian::play_alert_sound() {
    s32 sound;
    if (random_ratio() < 0.5f) {
        sound = remap_sound_for_area(0x4003B23B);
        play_sound_effect(sound, &position, 0, 0);
    } else {
        sound = remap_sound_for_area(0x4003B23C);
        play_sound_effect(sound, &position, 0, 0);
    }
    play_effect_if_v2(-0x100);
}

void TObjEneDimedian::spawn_death_effect() {
    s32 area;
    spawn_dead_spot_kind0_scale7_5(&position, 0);
    create_particle_emitter_pair(&body_center);
    area = get_current_floor_area();
    if ((area == AREA_VR_TEMPLE_ALPHA) || (area == AREA_VR_TEMPLE_BETA)) {
        play_sound_effect(0x3AD3F, &position, 0, 0);
        return;
    }
    play_sound_effect(remap_sound_for_area(0x4003AD25), &position, 0, 0);
}

void TObjEneDimedian::update_attack_trail() {
    Vec trail[2];
    Vec *e;
    s32 idx;
    TAttackTraceStrip *eff;
    if (!(this->frame < 12.0f)) {
        return;
    }
    switch (this->requested_action) {
    case 3:
        e = dimedian_attack_left_trail->lookup(this->frame);
        idx = 0;
        break;
    case 4:
        e = dimedian_attack_right_trail->lookup(this->frame);
        idx = 1;
        break;
    default:
        e = 0;
        break;
    }
    if (e == 0) {
        return;
    }
    push_matrix();
    set_matrix_identity(0);
    post_translate_matrix(&position.x);
    rotate_matrix_y(0, this->rotation.y);
    matrix_mult_vec_array(NULL, e, trail, 2);
    pop_matrix();
    eff = attack_trails[idx];
    if (eff != NULL) {
        eff->add_segment(&trail[0], &trail[1]);
    }
}

void TObjEneDimedian::beast_retire_corpse() {
    this->appearing = 1;
    if (body_fade.decay_value_toward_floor() == 1) {
        queue_destruction();
    }
}

void TObjEneDimedian::apply_subtype() {
    s32 kind = subtype;
    if (kind < 0) {
        subtype = DIMEDIAN_SUBTYPE_DIMENIAN;
    } else if (kind > DIMEDIAN_SUBTYPE_SO_DIMENIAN) {
        subtype = DIMEDIAN_SUBTYPE_SO_DIMENIAN;
    }
    switch (subtype) {
    case DIMEDIAN_SUBTYPE_SO_DIMENIAN:
        variant = 0;
        set_param(RT_INDEX_SO_DIMENIAN);
        return;
    case DIMEDIAN_SUBTYPE_LA_DIMENIAN:
        variant = 1;
        set_param(RT_INDEX_LA_DIMENIAN);
        return;
    default:
        variant = 2;
        set_param(RT_INDEX_DIMENIAN);
        return;
    }
}

void TObjEneDimedian::beast_update_appear() {
    advance_animation();
    switch (this->phase) {
    case DIMEDIAN_APPEAR_PHASE_START:
    default:
        if (this->appearing == 1) {
            this->phase = DIMEDIAN_APPEAR_PHASE_FADE_IN;
            play_area_se_with_particle(&position);
            body_fade.start_fade_in();
        } else {
            this->phase = DIMEDIAN_APPEAR_PHASE_DONE;
        }
        break;
    case DIMEDIAN_APPEAR_PHASE_FADE_IN:
        if (body_fade.advance_toward_max() == 1) {
            this->phase = DIMEDIAN_APPEAR_PHASE_DONE;
            this->appearing = 0;
        }
        break;
    case DIMEDIAN_APPEAR_PHASE_DONE:
        this->mode = BEAST_MODE_IDLE;
        break;
    }
}

void TObjEneDimedian::render() {
    s16 saved;
    s32 vis;
    s32 fading;
    s32 camera;
    s32 d;
    s32 doDraw;
    Vec pos;
    if (actor_frame_tick != dimedian_last_draw_tick[variant]) {
        dimedian_last_draw_tick[variant] = actor_frame_tick;
        scroll_chunk_plist_uvs(dimedian_resource_handles[variant], 14, 0, 0);
    }
    camera = 0;
    if (is_split_screen()) {
        camera = TCameraCtrl::get_camera_mode();
    }
    vis = classify_actor_view_detail(200.0f, 400.0f, 30.0f);
    if (vis == 0) {
        return;
    }
    fading = 0;
    if (TObjEneDD::check_v2_mode()) {
        camera_fades[camera].update();
        fading = camera_fades[camera].updateFromCamera(&body_center);
    }
    select_actor_lighting(this);
    set_texture_list(texlist);
    push_matrix();
    post_translate_matrix(&position.x);
    rotate_matrix_y(0, rotation.y);
    if (check_demo_mode() == 1) {
        draw_chunk_object(model);
    } else {
        switch (mode) {
        case BEAST_MODE_APPEAR:
        case BEAST_MODE_IDLE:
        case BEAST_MODE_DEAD: {
            s16 *strip = model->child->sibling->chunk_model->polygon_list;
            saved = strip[3];
            strip[3] = (u8)strip[3];
            break;
        }
        }
        toggle_particle_effect();
        if (appearing == 1) {
            if (body_fade.has_visible_opacity()) {
                saved_model_render_flags = model_render_flags;
                saved_chunk_polygon_flags_and_mask = chunk_polygon_flags_and_mask;
                saved_chunk_polygon_flags_or_mask = chunk_polygon_flags_or_mask;
                body_fade.set_flags_and_apply_damage_color();
                d = 1;
                if (defer_render() != 0) {
                    d = 0;
                }
                if (d != 0) {
                    draw();
                }
                body_fade.clear_flag_and_notify();
                chunk_polygon_flags_and_mask = saved_chunk_polygon_flags_and_mask;
                chunk_polygon_flags_or_mask = saved_chunk_polygon_flags_or_mask;
                model_render_flags = saved_model_render_flags;
            }
        } else {
            doDraw = 1;
            if (fading != 0) {
                camera_fades[camera].set_flags_and_apply_damage_color();
                if (defer_render() != 0) {
                    doDraw = 0;
                }
            }
            if (doDraw != 0) {
                if (vis == 1) {
                    draw();
                } else {
                    draw_motion_model();
                }
            }
            if (fading != 0) {
                camera_fades[camera].clear_flag_and_notify();
            }
        }
        end_effect_render();
        switch (mode) {
        case BEAST_MODE_APPEAR:
        case BEAST_MODE_IDLE:
        case BEAST_MODE_DEAD:
            model->child->sibling->chunk_model->polygon_list[3] = saved;
            break;
        }
    }
    pop_matrix();
    restore_scene_lighting();
    switch (mode) {
    case BEAST_MODE_APPEAR:
    case BEAST_MODE_IDLE:
    case BEAST_MODE_DEAD:
    case BEAST_MODE_RETIRE_CORPSE:
        break;
    default:
        pos.x = 1.5f;
        pos.y = 1.0f;
        pos.z = 2.0f;
        draw_ground_shadow(&pos, 0);
        break;
    }
}

extern "C" const char dimedian_sl_body_model_filename[20] = "df3_sl_wala_body.nj";
extern "C" const char dimedian_ssl_body_model_filename[24] = "df3_ssl_wala_body.nj";
extern "C" const char dimedian_s_body_model_filename[20] = "df3_s_wala_body.nj";
extern "C" const char dimedian_appear_motion_filename[28] = "appear_bm1_s_wala_body.njm";
extern "C" const char dimedian_attack_left_motion_filename[28] = "atackl_bm1_s_wala_body.njm";
extern "C" const char dimedian_attack_right_motion_filename[28] = "atackr_bm1_s_wala_body.njm";
extern "C" const char dimedian_damage_motion_filename[28] = "damage_bm1_s_wala_body.njm";
extern "C" const char dimedian_deadb_motion_filename[28] = "deadb_bm1_s_wala_body.njm";
extern "C" const char dimedian_dead_motion_filename[28] = "dead_bm1_s_wala_body.njm";
extern "C" const char dimedian_leader_motion_filename[28] = "leader_bm1_s_wala_body.njm";
extern "C" const char dimedian_mihari_motion_filename[28] = "mihari_bm1_s_wala_body.njm";
extern "C" const char dimedian_run_motion_filename[24] = "run_bm1_s_wala_body.njm";
extern "C" const char dimedian_stund_motion_filename[28] = "stund_bm1_s_wala_body.njm";
extern "C" const char dimedian_wakeup_motion_filename[28] = "wakeup_bm1_s_wala_body.njm";
extern "C" const char dimedian_walk_motion_filename[28] = "walk_bm1_s_wala_body.njm";
extern "C" const char dimedian_bml_filename[24] = "bm_ene_df3_dimedian.bml";
extern "C" const char dimedian_class_name[16] = "TObjEneDimedian";

extern "C" {
extern const char dimedian_a_bml_filename[26];
const char *dimedian_model_name_table[4] = {
    dimedian_sl_body_model_filename,
    dimedian_ssl_body_model_filename,
    dimedian_s_body_model_filename,
    NULL,
};
const char *dimedian_motion_name_table[13] = {
    dimedian_appear_motion_filename,
    dimedian_attack_left_motion_filename,
    dimedian_attack_right_motion_filename,
    dimedian_damage_motion_filename,
    dimedian_deadb_motion_filename,
    dimedian_dead_motion_filename,
    dimedian_leader_motion_filename,
    dimedian_mihari_motion_filename,
    dimedian_run_motion_filename,
    dimedian_stund_motion_filename,
    dimedian_wakeup_motion_filename,
    dimedian_walk_motion_filename,
    NULL,
};
BmlResourceDescriptor dimedian_resource_descriptor = {
    dimedian_bml_filename, dimedian_model_name_table, dimedian_motion_name_table, 3, 12,
};
TObjMotionAction dimedian_action_table[11] = {
    { MOTION_MODE_LOOP, 0, 9, 0.6f, 0x1 },   { MOTION_MODE_CHAIN, 0, 7, 0.6f, 0x20 },
    { MOTION_MODE_LOOP, 2, 11, 1.0f, 0x1 },  { MOTION_MODE_CHAIN, 0, 1, 1.0f, 0x4 },
    { MOTION_MODE_CHAIN, 0, 2, 1.0f, 0x4 },  { MOTION_MODE_LOOP, 0, 8, 1.0f, 0x1 },
    { MOTION_MODE_CHAIN, 0, 3, 1.0f, 0x8 },  { MOTION_MODE_CHAIN, 0, 10, 0.8f, 0x20 },
    { MOTION_MODE_ONCE, 0, 5, 0.6f, 0x10 },  { MOTION_MODE_ONCE, 0, 4, 0.6f, 0x10 },
    { MOTION_MODE_CHAIN, 0, 6, 0.6f, 0x20 },
};
EnemyMoveParams dimedian_movement_params[3] = {
    { 225.0f, 0.75f, 0x400, { 0, 0x1E0000, 1, 0 } },
    { 250.0f, 0.9f, 0x400, { 0, 0x1E0000, 1, 0 } },
    { 300.0f, 1.0f, 0x400, { 0, 0x1E0000, 1, 0 } },
};
// clang-format off
CollisionBody dimedian_collision_body_table[3] = {
    { { 0.0f, 12.5f, 0.0f }, 7.0f, 0.0f, COLLISION_SHAPE_SPHERE, COLLISION_BODY_ENABLED | COLLISION_BODY_LOW | COLLISION_BODY_ENEMY, { 0.0f, 0.0f, 0.0f }, 0.0f },
    { { 0.0f, 12.5f, 0.0f }, 7.0f, 0.0f, COLLISION_SHAPE_SPHERE, COLLISION_BODY_ENABLED | COLLISION_BODY_LOW | COLLISION_BODY_ENEMY, { 0.0f, 0.0f, 0.0f }, 0.0f },
    { { 0.0f, 15.0f, 0.0f }, 8.0f, 0.0f, COLLISION_SHAPE_SPHERE, COLLISION_BODY_ENABLED | COLLISION_BODY_LOW | COLLISION_BODY_ENEMY, { 0.0f, 0.0f, 0.0f }, 0.0f },
};
// clang-format on

void *TObjEneDimedian::create(EnemyPlacement *set_data) {
    TObjControl *control = new TObjControl(tl_04);
    return new TObjEneDimedian(control, set_data);
}

player_stats **dimedian_boss_object_buf;
AttackParams **dimedian_attack_stat_table;
ActorParamBlock **dimedian_boss_objects;
f32 **dimedian_buffer_ptr;

void TObjEneDimedian::free_boss_objects() {
    if (dimedian_boss_object_buf != NULL) {
        delete[] dimedian_boss_object_buf;
        dimedian_boss_object_buf = NULL;
    }
    if (dimedian_attack_stat_table != NULL) {
        delete[] dimedian_attack_stat_table;
        dimedian_attack_stat_table = NULL;
    }
    if (dimedian_boss_objects != NULL) {
        delete[] dimedian_boss_objects;
        dimedian_boss_objects = NULL;
    }
    if (dimedian_buffer_ptr != NULL) {
        delete[] dimedian_buffer_ptr;
        dimedian_buffer_ptr = NULL;
    }
    if (dimedian_attack_right_trail != NULL) {
        delete dimedian_attack_right_trail;
        dimedian_attack_right_trail = NULL;
    }
    if (dimedian_attack_left_trail != NULL) {
        delete dimedian_attack_left_trail;
        dimedian_attack_left_trail = NULL;
    }
    if (dimedian_resource_ptr != NULL) {
        delete dimedian_resource_ptr;
        dimedian_resource_ptr = 0U;
    }
}

void TObjEneDimedian::load_resources() {
    BmlModelEntry *models;
    s32 i;
    if (TObjEneDD::check_v2_mode()) {
        dimedian_resource_ptr = load_enemy_bml_resource_named(&dimedian_resource_descriptor, dimedian_a_bml_filename);
    } else {
        dimedian_resource_ptr = new BmlResource(1, &dimedian_resource_descriptor, 0, 0, NULL);
    }
    models = dimedian_resource_ptr->models;
    dimedian_resource_handles[0] = models[0].model->child->sibling->sibling->chunk_model->polygon_list;
    dimedian_resource_handles[1] = models[1].model->child->sibling->sibling->chunk_model->polygon_list;
    dimedian_resource_handles[2] = models[2].model->child->sibling->sibling->chunk_model->polygon_list;
    dimedian_last_draw_tick[0] = 0;
    dimedian_last_draw_tick[1] = 0;
    dimedian_last_draw_tick[2] = 0;
    dimedian_attack_left_trail = new SampledMotionPoints(2, 7.0f, 12.0f, 1.0f);
    dimedian_attack_right_trail = new SampledMotionPoints(2, 7.0f, 12.0f, 1.0f);
    dimedian_attack_left_trail->sample_two_nodes(
        dimedian_resource_ptr->models->model,
        (NJS_MOTION *)dimedian_resource_ptr->motions[dimedian_action_table[3].motion].motion, 5, 8);
    dimedian_attack_right_trail->sample_two_nodes(
        dimedian_resource_ptr->models->model,
        (NJS_MOTION *)dimedian_resource_ptr->motions[dimedian_action_table[4].motion].motion, 10, 13);
    dimedian_boss_object_buf = new player_stats *[3];
    dimedian_attack_stat_table = new AttackParams *[3];
    dimedian_boss_objects = new ActorParamBlock *[3];
    dimedian_buffer_ptr = new f32 *[3];
    dimedian_boss_object_buf[0] = register_boss(83);
    dimedian_boss_object_buf[1] = register_boss(84);
    dimedian_boss_object_buf[2] = register_boss(85);
    dimedian_attack_stat_table[0] = dispatch_shared_handler_b(90);
    dimedian_attack_stat_table[1] = dispatch_shared_handler_b(91);
    dimedian_attack_stat_table[2] = dispatch_shared_handler_b(92);
    dimedian_boss_objects[0] = register_object(82);
    dimedian_boss_objects[1] = register_object(83);
    dimedian_boss_objects[2] = register_object(84);
    dimedian_buffer_ptr[0] = (f32 *)dispatch_shared_handler_a(82);
    dimedian_buffer_ptr[1] = (f32 *)dispatch_shared_handler_a(83);
    dimedian_buffer_ptr[2] = (f32 *)dispatch_shared_handler_a(84);
    {
        s16 ids[3] = { 0x1B, 0x1C, 0x1D };
        NpcAnimationBinding anim = { dimedian_resource_ptr->motions, dimedian_action_table, 0, 2, 12 };
        for (i = 0; i < ARRAY_COUNT(dimedian_collision_body_table); i++) {
            TObjNpcEnemy::register_animated_chunk(ids[i], dimedian_resource_ptr->models[i].model,
                                                  dimedian_resource_ptr->models[i].texlist, &anim,
                                                  dimedian_collision_body_table[i].radius, 0.0f);
        }
    }
}

extern "C" __declspec(section ".rodata") const char dimedian_a_bml_filename[26] = "bm_ene_df3_dimedian_a.bml";
}

s16 *dimedian_resource_handles[3];
s32 dimedian_last_draw_tick[3];

const char *TObjEneDimedian_name_ref = dimedian_class_name;

BmlResource *dimedian_resource_ptr;
SampledMotionPoints *dimedian_attack_left_trail;
SampledMotionPoints *dimedian_attack_right_trail;

#pragma defer_codegen on

void TObjEneDimedian::load_dimedian_param_entry(s32 i) {
    model = dimedian_resource_ptr->models[i].model;
    texlist = dimedian_resource_ptr->models[i].texlist;
}

TObjEneDimedian::TObjEneDimedian(TObject *parent, EnemyPlacement *set_data) : TObjEneBeastBase(parent) {
    s32 color;
    s32 i;
    m_name = TObjEneDimedian_name_ref;
    apply_set_data(set_data);
    init_position_vectors();
    subtype = variant;
    apply_subtype();
    load_dimedian_param_entry(variant);
    action_table = dimedian_action_table;
    set_action_table(action_table);
    motion_list = dimedian_resource_ptr->motions;
    requested_action = 0;
    set_animation(requested_action);
    set_requested_action(requested_action);
    init_collision_body_parts(this, &dimedian_collision_body_table[subtype], 1);
    bind_enemy_combat_stats(dimedian_boss_object_buf[subtype], dimedian_attack_stat_table[subtype],
                            dimedian_boss_objects[subtype]);
    movementParameters = &dimedian_movement_params[subtype];
    referenceHp = hp;
    update_prev_position();
    copy_position();
    initialize_enemy_photon_effect(this);
    // Random start phase in 0..65535, written as a random angle.
    move_timer = (s32)(DEGREES_TO_ANGLE * (360.0f * random_ratio()));
    resetTimer = 15;
    timer = resetTimer;
    phase = DIMEDIAN_APPEAR_PHASE_START;
    retreat_timer = 0;
    pad_376 = 0;
    in_group = 0;
    child_count = 0;
    add_target_attributes(TARGET_ATTRIBUTE_DARK);
    actorFlags |= ACTOR_FLAG_UNTARGETABLE;
    corpse_sink_limit = -4.0f;
    if (TObjEneDD::check_v2_mode()) {
        switch (subtype) {
        case DIMEDIAN_SUBTYPE_DIMENIAN:
        default:
            color = 0xFF20FF20;
            break;
        case DIMEDIAN_SUBTYPE_LA_DIMENIAN:
            color = 0xFFFF0040;
            break;
        case DIMEDIAN_SUBTYPE_SO_DIMENIAN:
            color = 0xFFFFFF00;
            break;
        }
    } else {
        switch (subtype) {
        default:
            color = 0xFF0000FF;
            break;
        case DIMEDIAN_SUBTYPE_LA_DIMENIAN:
            color = 0xFFFF0000;
            break;
        case DIMEDIAN_SUBTYPE_SO_DIMENIAN:
            color = 0xFFFFFF00;
            break;
        }
    }
    attack_trails[0] = TAttackTraceStrip::create(0xA0303030, color);
    attack_trails[1] = TAttackTraceStrip::create(0xA0303030, color);
    appearing = 1;
    far_move_speed = dimedian_buffer_ptr[subtype][0];
    far_anim_speed = dimedian_buffer_ptr[subtype][1];
    near_move_speed = dimedian_buffer_ptr[subtype][2];
    near_anim_speed = dimedian_buffer_ptr[subtype][3];
    for (i = 0; i < ARRAY_COUNT(camera_fades); i++) {
        camera_fades[i].activate_and_dispatch();
    }
    clear_lobby_object_state();
}

TObjEneDimedian::~TObjEneDimedian() {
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
