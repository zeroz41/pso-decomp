#define TOBJENEPANARMS_CPP
#include "pso/enemy/EnemyPlacement.h"
#include "pso/object/base/ActorFlags.h"
#include "pso/system/BmlAccessors.h"
#include "pso/effect/particle/ParticleFactory.h"
#include "pso/enemy/EnemyTargeting.h"
#include "pso/npc/NpcAnimationBinding.h"
#include "pso/npc/TObjNpcEnemy.h"
#include "types.h"
#include <ginja/MatrixStack.h>
#include <ginja/MatrixReflect.h>
#include "pso/system/ModelNodePositionCapture.h"
#include "pso/object/base/TObjChara.h"
#include "pso/enemy/panarms/TObjEnePanarms.h"
#include "pso/effect/particle/TParticleCtrl.h"
#include "pso/system/task/TObject.h"
#include "pso/system/vector.h"
#include "pso/object/base/TObjMotion.h"
#include "pso/enemy/TObjEnemy.h"

#include <dolphin/mtx.h>
#include <stddef.h>
#include "pso/boss/darkfalz/TBoss4Type2.h"

#include "pso/enemy/panarms/TObjEnePanBARA.h"
#include "pso/enemy/panarms/TObjEnePanarmsAtkColli.h"
#include "pso/enemy/berura/TObjEneRe7Berura.h"
#include <ginja/TextureState.h>
#include "pso/boss/darkfalz/TObjDFDemo5.h"
#include "pso/player/TObjPlayer.h"
#include "pso/ui/frontend/TAdSinglePlyChrSelectGC.h"
#include "pso/object/TObjControl.h"
#include "pso/system/task/TMainTask.h"
#include "pso/network/TLobby.h"
#include "pso/object/base/ActorCollision.h"
#include "pso/system/BmlResource.h"
#include "pso/system/BmlResourceDescriptor.h"
#include "pso/system/BmlResourceLoader.h"
#include "pso/system/SoundEffect.h"
#include "pso/player/PlayerCommands.h"
#include <ginja/MatrixStack.h>
#include "pso/camera/TCameraCtrl.h"

#include "pso/render/RenderFadeState.h"
#include <ginja/AngleLookup.h>
#include "pso/render/BlobShadow.h"
#include "pso/object/base/TObjCharaHelpers.h"
#include <ginja/MatrixVector.h>
#include "pso/boss/volopt/EnemyEffectHelpers.h"
#include "pso/render/render_util.h"
#include <ginja/MatrixOps.h>
#include <ginja/MatrixTransforms.h>
#include "pso/map/CsnQuery.h"
#include "pso/render/model_render_state.h"
#include "pso/ui/hud/TRaderMapCore.h"
#include "pso/object/base/TObjBase.h"
#include "pso/object/TDeadSpot.h"
#include "pso/enemy/BattleParamTables.h"
#include "AngleUnits.h"
#include "pso/object/base/EntityId.h"
#include "ArrayCount.h"
#include "pso/enemy/EnemyRtIndex.h"

extern const char bm7_s_paa_body_model_filename[] = "bm7_s_paa_body.nj";
extern const char bm7_s_pal_body_model_filename[] = "bm7_s_pal_body.nj";
extern const char bm7_s_par_body_model_filename[] = "bm7_s_par_body.nj";
extern const char atack_bm7_s_pal_body_motion_filename[] = "atack_bm7_s_pal_body.njm";
extern const char atack_bm7_s_par_body_motion_filename[] = "atack_bm7_s_par_body.njm";
extern const char beamdwn_bm7_s_paa_body_motion_filename[] = "beamdwn_bm7_s_paa_body.njm";
extern const char beamup_bm7_s_paa_body_motion_filename[] = "beamup_bm7_s_paa_body.njm";
extern const char btamed_bm7_s_paa_body_motion_filename[] = "btamed_bm7_s_paa_body.njm";
extern const char btameu_bm7_s_paa_body_motion_filename[] = "btameu_bm7_s_paa_body.njm";
extern const char bunri_bm7_s_pal_body_motion_filename[] = "bunri_bm7_s_pal_body.njm";
extern const char bunri_bm7_s_par_body_motion_filename[] = "bunri_bm7_s_par_body.njm";
extern const char cry_bm7_s_paa_body_motion_filename[] = "cry_bm7_s_paa_body.njm";
extern const char damage_bm7_s_paa_body_motion_filename[] = "damage_bm7_s_paa_body.njm";
extern const char damage_bm7_s_pal_body_motion_filename[] = "damage_bm7_s_pal_body.njm";
extern const char damage_bm7_s_par_body_motion_filename[] = "damage_bm7_s_par_body.njm";
extern const char deada_bm7_s_paa_body_motion_filename[] = "deada_bm7_s_paa_body.njm";
extern const char deada_bm7_s_pal_body_motion_filename[] = "deada_bm7_s_pal_body.njm";
extern const char deada_bm7_s_par_body_motion_filename[] = "deada_bm7_s_par_body.njm";
extern const char deadb_bm7_s_paa_body_motion_filename[] = "deadb_bm7_s_paa_body.njm";
extern const char deadb_bm7_s_pal_body_motion_filename[] = "deadb_bm7_s_pal_body.njm";
extern const char deadb_bm7_s_par_body_motion_filename[] = "deadb_bm7_s_par_body.njm";
extern const char gattai_bm7_s_pal_body_motion_filename[] = "gattai_bm7_s_pal_body.njm";
extern const char gattai_bm7_s_par_body_motion_filename[] = "gattai_bm7_s_par_body.njm";
extern const char heal_bm7_s_pal_body_motion_filename[] = "heal_bm7_s_pal_body.njm";
extern const char run_bm7_s_pal_body_motion_filename[] = "run_bm7_s_pal_body.njm";
extern const char run_bm7_s_par_body_motion_filename[] = "run_bm7_s_par_body.njm";
extern const char wait_bm7_s_paa_body_motion_filename[] = "wait_bm7_s_paa_body.njm";
extern const char wait_bm7_s_pal_body_motion_filename[] = "wait_bm7_s_pal_body.njm";
extern const char wait_bm7_s_par_body_motion_filename[] = "wait_bm7_s_par_body.njm";
extern const char walk_bm7_s_paa_body_motion_filename[] = "walk_bm7_s_paa_body.njm";
extern const char walk_bm7_s_pal_body_motion_filename[] = "walk_bm7_s_pal_body.njm";
extern const char walk_bm7_s_par_body_motion_filename[] = "walk_bm7_s_par_body.njm";
extern const char walkl_bm7_s_paa_body_motion_filename[] = "walkl_bm7_s_paa_body.njm";
extern const char walkr_bm7_s_paa_body_motion_filename[] = "walkr_bm7_s_paa_body.njm";
extern const char bm7_s_paa_body_bml_filename[] = "bm7_s_paa_body.bml";
extern const char panarms_class_name[] = "TObjEnePanarms";
const char *panarms_name = panarms_class_name;
BmlResource *panarms_entry_params_resource;

const char *bm7_s_paa_body_model_names[4] = {
    bm7_s_paa_body_model_filename,
    bm7_s_pal_body_model_filename,
    bm7_s_par_body_model_filename,
    NULL,
};
const char *bm7_s_paa_body_motion_names[32] = {
    atack_bm7_s_pal_body_motion_filename,   atack_bm7_s_par_body_motion_filename,
    beamdwn_bm7_s_paa_body_motion_filename, beamup_bm7_s_paa_body_motion_filename,
    btamed_bm7_s_paa_body_motion_filename,  btameu_bm7_s_paa_body_motion_filename,
    bunri_bm7_s_pal_body_motion_filename,   bunri_bm7_s_par_body_motion_filename,
    cry_bm7_s_paa_body_motion_filename,     damage_bm7_s_paa_body_motion_filename,
    damage_bm7_s_pal_body_motion_filename,  damage_bm7_s_par_body_motion_filename,
    deada_bm7_s_paa_body_motion_filename,   deada_bm7_s_pal_body_motion_filename,
    deada_bm7_s_par_body_motion_filename,   deadb_bm7_s_paa_body_motion_filename,
    deadb_bm7_s_pal_body_motion_filename,   deadb_bm7_s_par_body_motion_filename,
    gattai_bm7_s_pal_body_motion_filename,  gattai_bm7_s_par_body_motion_filename,
    heal_bm7_s_pal_body_motion_filename,    run_bm7_s_pal_body_motion_filename,
    run_bm7_s_par_body_motion_filename,     wait_bm7_s_paa_body_motion_filename,
    wait_bm7_s_pal_body_motion_filename,    wait_bm7_s_par_body_motion_filename,
    walk_bm7_s_paa_body_motion_filename,    walk_bm7_s_pal_body_motion_filename,
    walk_bm7_s_par_body_motion_filename,    walkl_bm7_s_paa_body_motion_filename,
    walkr_bm7_s_paa_body_motion_filename,   NULL,
};
BmlResourceDescriptor bm7_s_paa_body_resource_descriptor = {
    bm7_s_paa_body_bml_filename, bm7_s_paa_body_model_names, bm7_s_paa_body_motion_names, 3, 31,
};
/* The body's one collision sphere (init_collision_body_parts in the constructor). */
// clang-format off
CollisionBody panarms_collision_body[1] = {
    { { 0.0f, 15.000001f, 0.0f }, 12.5f, 0.0f, COLLISION_SHAPE_SPHERE, COLLISION_BODY_ENABLED | COLLISION_BODY_LOW | COLLISION_BODY_ENEMY, { 0.0f, 0.0f, 0.0f }, 0.0f },
};
// clang-format on
// clang-format off
TObjMotionAction panarms_motion_param_table[12] = {
    { MOTION_MODE_LOOP, 0, 23, 0.7f, 0 }, { MOTION_MODE_LOOP, 0, 29, 0.6f, 0 }, { MOTION_MODE_LOOP, 0, 30, 0.6f, 0 }, { MOTION_MODE_ONCE, 0, 9, 0.6f, 0 },
    { MOTION_MODE_ONCE, 0, 12, 0.7f, 0 }, { MOTION_MODE_ONCE, 0, 15, 0.7f, 0 }, { MOTION_MODE_ONCE, 0, 5, 0.7f, 0 }, { MOTION_MODE_CHAIN, 0, 3, 0.9f, 0 },
    { MOTION_MODE_ONCE, 0, 4, 0.6f, 0 }, { MOTION_MODE_CHAIN, 0, 2, 0.8f, 0 }, { MOTION_MODE_ONCE, 0, 8, 0.6f, 0 }, { MOTION_MODE_LOOP, 0, 26, 1.0f, 0 },
};
// clang-format on

extern const NpcAnimationBinding panarms_npc_spawn_descriptor = {
    NULL, panarms_motion_param_table, 0, 11, 12,
};
/* The charge effects of the two beam attacks (btameu and btamed, the CHARGE_BEAM_UP and CHARGE_BEAM_DOWN
   states): particle ids and the draw_positions (arm nodes) they start at. */
extern const s32 panarms_beam_up_charge_effects[2] = { 267, 268 };
extern const s32 panarms_beam_up_charge_points[2] = { 1, 2 };
extern const s32 panarms_beam_down_charge_effects[2] = { 266, 263 };
extern const s32 panarms_beam_down_charge_points[3] = { 3, 4, 0 };

/* State table of TObjEnePanarms: {enter, update} per state, indexed by state. */
PanarmsState panarms_state_table[PANARMS_STATE_COUNT] = {
    { &TObjEnePanarms::enter_idle, &TObjEnePanarms::try_activate },
    { &TObjEnePanarms::enter_wait_hidden, &TObjEnePanarms::update_wait_hidden },
    { &TObjEnePanarms::enter_rise, &TObjEnePanarms::update_rise },
    { &TObjEnePanarms::enter_move, &TObjEnePanarms::update_move },
    { &TObjEnePanarms::enter_dead, &TObjEnePanarms::update_dead },
    { &TObjEnePanarms::enter_charge_beam_up, &TObjEnePanarms::update_charge_beam_up },
    { &TObjEnePanarms::enter_beam_up, &TObjEnePanarms::update_beam_up },
    { &TObjEnePanarms::enter_charge_beam_down, &TObjEnePanarms::update_charge_beam_down },
    { &TObjEnePanarms::enter_beam_down, &TObjEnePanarms::update_beam_down },
    { &TObjEnePanarms::enter_split, &TObjEnePanarms::update_split },
    { &TObjEnePanarms::enter_separated, &TObjEnePanarms::update_separated },
    { &TObjEnePanarms::enter_merge, &TObjEnePanarms::update_merge },
    { &TObjEnePanarms::enter_rejoin, &TObjEnePanarms::update_rejoin },
    { &TObjEnePanarms::enter_spin, &TObjEnePanarms::update_spin },
};
/* Model nodes the constructor hands to ModelNodePositionCapture::create. */
ModelNodePositionEntry panarms_model_node_desc[6] = {
    { 53 }, { 34 }, { 56 }, { 70 }, { 59 }, { -1 },
};

void *TObjEnePanarms::create(EnemyPlacement *setData) {
    return new TObjEnePanarms(new TObjControl(tl_04), setData);
}

#include "pso/enemy/panarms/TObjEnePanarmsHelpers.h"
#include "fused.h"

void TObjEnePanarms::load_and_spawn_npc() {
    BmlResource *resource = new BmlResource(1, &bm7_s_paa_body_resource_descriptor, 0, 0, NULL);
    panarms_entry_params_resource = resource;
    if (resource != NULL) {
        NpcAnimationBinding binding = panarms_npc_spawn_descriptor;
        binding.motions = resource->motions;
        TObjNpcEnemy::register_animated_chunk(0x23, resource->models[0].model, resource->models[0].texlist, &binding,
                                              12.5f, 0.0f);
        TObjEnePanarms::spawn_npc_pair();
    }
}

void TObjEnePanarms::free_data() {
    if (panarms_entry_params_resource != NULL) {
        delete panarms_entry_params_resource;
        panarms_entry_params_resource = NULL;
    }
}

TObjEnePanarms::TObjEnePanarms(TObject *parent, EnemyPlacement *setData) : TObjEnemy(parent) {
    s32 i;

    m_name = panarms_name;
    add_target_attributes(TARGET_ATTRIBUTE_A_BEAST);
    apply_set_data(setData);
    clear_lobby_object_state();
    texlist = get_bml_texlist(panarms_entry_params_resource, 0);
    model = get_bml_model(panarms_entry_params_resource, 0);
    VecCopy(&prev_position, VecCopy(&home_position, VecCopy(&center, &position)));
    collision_body_parts = init_collision_body_parts(this, panarms_collision_body, 1);
    set_action_table(panarms_motion_param_table);
    set_motion_list(panarms_entry_params_resource->motions);
    set_animation(0);
    set_requested_action(0);
    VecCopy(&body_center, &position);
    velocity.x = velocity.y = velocity.z = 0.0f;
    move_velocity.x = move_velocity.y = move_velocity.z = 0.0f;
    target = NULL;
    bind_enemy_combat_stats(register_boss(49), dispatch_shared_handler_b(49), register_object(49));
    referenceHp = hp;
    register_entity_by_id(this);
    set_param(RT_INDEX_PAN_ARMS);
    for (i = 0; i < 2; i++) {
        particle_handles[i] = 0;
    }
    motion_flags &= ~MOTION_NO_BLEND;
    node_capture = ModelNodePositionCapture::create(panarms_model_node_desc, draw_positions);
    step_right = 1;
    attack_count = 0;
    max_hp = hp;
    has_split = 0;
    move_count = 0;
    pad_470 = ((PanarmsParams *)dispatch_shared_handler_a(49))->pad_0;
    search_range = ((PanarmsParams *)dispatch_shared_handler_a(49))->search_range;
    if (search_range < 5) {
        search_range = 5;
    }
    wait_frames = ((PanarmsParams *)dispatch_shared_handler_a(49))->wait_frames;
    if (wait_frames < 0) {
        wait_frames = 0;
    }
    for (i = 0; i < ARRAY_COUNT(fades); i++) {
        fades[i].activate_and_dispatch();
    }
    set_state(PANARMS_STATE_WAIT_HIDDEN);
    EnemyPlacement entry = *setData;
    entry.enemy_index = set_index + 1;
    entry.id = entity_id + 1;
    halves[0] = create_bara(&entry, 0);
    entry.enemy_index = set_index + 2;
    entry.id = entity_id + 2;
    halves[1] = create_bara(&entry, 1);
    if (halves[0] == NULL || halves[1] == NULL) {
        return;
    }
    halves[0]->set_links(this, halves[1]);
    halves[1]->set_links(this, halves[0]);
}

TObjEnePanarms::~TObjEnePanarms() {
    ModelNodePositionCapture::destroy(node_capture);
    halves[0]->queue_destruction();
    halves[1]->queue_destruction();
    free_collision_body_parts(this);
    this->collision_body_parts = 0;
    this->destroy_handles();
}

void TObjEnePanarms::destroy_handles() {
    s32 i;
    for (i = 0; i < 2; i++) {
        if (particle_handles[i] != NULL) {
            TParticleCtrl::release(particle_handles[i]);
            particle_handles[i] = NULL;
        }
    }
}

void TObjEnePanarms::run_task() {
    PanarmsStateFn update;
    if (this->state != PANARMS_STATE_IDLE && check_demo_mode()) {
        set_state(PANARMS_STATE_IDLE);
    }
    check_half_dying();
    update = panarms_state_table[this->state].update;
    if (update) {
        (this->*update)();
        if (this->visible != 0) {
            this->actorFlags &= ~ACTOR_FLAG_HIDDEN;
        } else {
            this->actorFlags |= ACTOR_FLAG_HIDDEN;
        }
        update_prev_position();
        if (this->state != PANARMS_STATE_IDLE) {
            if (this->visible != 0) {
                submit_cursor_candidate(this, -1);
                advance_animation();
            }
            if ((this->visible != 0 && this->state != PANARMS_STATE_DEAD) || this->state == PANARMS_STATE_WAIT_HIDDEN) {
                minimap_render_dot(&this->body_center, RADAR_ENEMY_COLOR, 1, 0);
            }
        }
    }
}

void TObjEnePanarms::render() {
    s32 cam;
    RenderFadeState *fade;
    s32 draw_now;
    if (this->update_object_view_visibility(500.0f, 20.0f) == 0) {
        return;
    }
    cam = 0;
    if (is_split_screen()) {
        cam = TCameraCtrl::get_camera_mode();
    }
    if (this->visible == 0) {
        return;
    }
    toggle_particle_effect();
    saved_model_render_flags = model_render_flags;
    fade = &this->fades[cam];
    fade->update();
    if (fade->updateFromCamera(&this->body_center) != 0) {
        fade->set_flags_and_apply_damage_color();
        draw_now = 1;
        if (defer_render() != 0) {
            draw_now = 0;
        }
        if (draw_now != 0) {
            draw();
        }
        fade->clear_flag_and_notify();
    } else {
        model_render_flags |= 0x01000000;
        draw();
    }
    model_render_flags = saved_model_render_flags;
    end_effect_render();
    if (this->shadow_visible != 0) {
        draw_shadow();
    }
}

void TObjEnePanarms::draw() {
    push_matrix();
    post_translate_matrix(&position.x);
    rotate_matrix_y(NULL, rotation.y);
    set_texture_list(texlist);
    node_capture->install();
    TObjMotion::draw();
    node_capture->clear();
    pop_matrix();
}

#pragma push
#pragma opt_common_subs off
#pragma fp_contract on

void TObjEnePanarms::draw_shadow() {
    Vec v;
    s32 angle_x;
    s32 angle_z;
    f32 d;
    f32 k;
    f32 t;

    if (!(this->ground_y > 19.800001f + this->position.y)) {
        push_matrix();
        translate_matrix(0, __fmadds(0.25f, this->position.x, 0.75f * draw_positions[0].x), 0.2f + this->ground_y,
                         __fmadds(0.25f, this->position.z, 0.75f * draw_positions[0].z));
        direction_to_rotation_xz((u8 *)&ground_normal, &angle_x, &angle_z);
        rotate_matrix_z(0, angle_z);
        rotate_matrix_y(NULL, rotation.y);
        rotate_matrix_x(0, angle_x + ANGLE_DEGREES(90));
        d = this->position.y - this->ground_y;
        if (d > 40.0f) {
            d = 40.0f;
        } else if (d < 0.0f) {
            d = 0.0f;
        }
        t = 1.0f - d / 40.0f;
        k = FUSED_MUL_ADD(0.65f, t, 0.1f);
        v.z = 1.0f;
        v.x = 5.0f * k;
        v.y = 2.0f * k;
        scale_current_matrix(&v.x);
        draw_blob_shadow(0);
        pop_matrix();
    }
}

#pragma fp_contract reset

#pragma pop

void TObjEnePanarms::set_state(s32 next) {
    this->state = next;
    if (this->state < 0 || this->state >= ARRAY_COUNT(panarms_state_table)) {
        return;
    }
    destroy_handles();
    PanarmsStateFn enter = panarms_state_table[this->state].enter;
    if (enter) {
        (this->*enter)();
    }
}

void TObjEnePanarms::snap_to_ground() {
    Vec v = position;
    v.y += 10.0f;
    if (project_actor_to_ground(this, &v, &ground_normal) != 0) {
        ground_y = v.y;
    }
}

s32 TObjEnePanarms::try_warp_to_position(Vec *pos) {
    s32 ok;
    s32 i;
    s32 ang;
    f32 c;
    f32 s;
    f32 x;
    Vec d;
    Vec p;
    Vec hit;
    ok = 0;
    if (!(horizontal_distance_squared(&position, &home_position) > 250000.0f)) {
        VecCopy(&d, pos);
        subtract_vector(&d, &position);
        if (0.0f != vector_length(&d)) {
            i = 1;
            do {
                VecCopy(&p, &position);
                vec3_add_to(&p, &d);
                p.y += 10.0f;
                if (project_actor_to_ground(this, &p, &hit) != 0 && csnLookAt(&position, &p) == 0) {
                    VecCopy(&prev_position, &position);
                    VecCopy(&position, &p);
                    ground_y = p.y;
                    VecCopy(&ground_normal, &hit);
                    ok = 1;
                    break;
                }
                ang = i << 12;
                if (i & 1) {
                    ang *= -1;
                }
                c = sin_table_lookup(ang);
                s = cos_table_lookup(ang);
                i++;
                x = __fmsubs(s, d.x, c * d.z);
                d.x = x;
                d.z = __fmadds(c, x, s * d.z);
            } while (i < 16);
        }
    }
    update_collisions();
    return ok;
}

u16 TObjEnePanarms::turn_to_nearest_player(s32 max_step, s32 mode) {
    Vec sp;
    s32 t;
    s32 var;
    if ((t = find_nearest_visible_player(this, &sp, 200.0f)) != NO_ENTITY_ID) {
        if (mode == 0 || vector_length(&sp) < 30.0f) {
            var = 0;
        } else {
            var = -0x1800;
            if (step_right == 1) {
                var *= -1;
            }
        }
        rotation.y =
            approach_angle_limited(rotation.y, var + (s32)(RADIANS_TO_ANGLE * atan2_float(sp.x, sp.z)), max_step);
    }
    return t;
}

void TObjEnePanarms::turn_toward_target(s32 max_step) {
    Vec sp;
    if (this->find_nearest_enemy_with_flag(&sp, 500.0f) == NO_ENTITY_ID) {
        if (entity_id & 1) {
            max_step *= -1;
        }
        rotation.y = rotation.y + max_step;
        return;
    }
    rotation.y = approach_angle_limited(rotation.y, (s32)(RADIANS_TO_ANGLE * atan2_float(sp.x, sp.z)), max_step);
}

#pragma push
#pragma opt_common_subs off

s32 TObjEnePanarms::find_combine_position() {
    Vec probe;
    Vec step;
    f32 dist;
    f32 t;
    VecCopy(&probe, &halves[0]->position);
    vec3_add_to(&probe, &halves[1]->position);
    probe.x *= 0.5f;
    probe.y *= 0.5f;
    probe.z *= 0.5f;
    VecCopy(&step, &position);
    subtract_vector(&step, &probe);
    dist = vector_length(&step);
    if (dist >= 10.0f) {
        normalize_vector(&step);
        step.x *= 10.0f;
        step.y *= 10.0f;
        step.z *= 10.0f;
    }
    t = 0.0f;
    while (t < dist) {
        probe.y += 10.0f;
        if (project_actor_to_ground(this, &probe, 0) != 0 && has_ground_around(&probe) != 0 &&
            check_ground_along_path(&halves[0]->position, &probe, 10.0f, 10.0f) != 0 &&
            check_ground_along_path(&halves[1]->position, &probe, 10.0f, 10.0f) != 0) {
            TObjEnePanBARA *left;
            TObjEnePanBARA *right;
            VecCopy(&position, &probe);
            left = halves[0];
            right = halves[1];
            rotation.y = (s32)(RADIANS_TO_ANGLE * atan2_float(right->position.x - left->position.x,
                                                              right->position.z - left->position.z)) +
                         ANGLE_DEGREES(90);
            return 1;
        }
        t += 10.0f;
        vec3_add_to(&probe, &step);
    }
    return 0;
}

#pragma pop

s32 TObjEnePanarms::check_ground_along_path(Vec *from, Vec *to, f32 step, f32 rise) {
    Vec p = *from;
    Vec d = *to;
    f32 len;
    f32 t;
    subtract_vector(&d, &p);
    len = vector_length(&d);
    if (len < step) {
        return 1;
    }
    normalize_vector(&d);
    d.x *= step;
    d.y *= step;
    d.z *= step;
    for (t = 0.0f; t < len;) {
        p.y += rise;
        if (project_actor_to_ground(this, &p, 0) == 0) {
            return 0;
        }
        t += step;
        vec3_add_to(&p, &d);
    }
    return 1;
}

s32 TObjEnePanarms::has_ground_around(Vec *pos) {
    Vec v;
    f32 r;
    s32 step;
    s32 a;
    VecCopy(&v, pos);
    v.y += 10.0f;
    if (project_actor_to_ground(this, &v, 0) == 0) {
        return 0;
    }
    for (r = 10.0f; r <= 20.0f; r += 10.0f) {
        step = (s32)(655360.0f / (6.28f * r));
        for (a = 0; a < ANGLE_DEGREES(360); a += step) {
            VecCopy(&v, pos);
            v.x = __fmadds(r, sin_table_lookup(a), v.x);
            v.y += 10.0f;
            v.z = __fmadds(r, cos_table_lookup(a), v.z);
            if (project_actor_to_ground(this, &v, 0) == 0) {
                return 0;
            }
        }
    }
    return 1;
}

#pragma push
#pragma opt_loop_invariants off

s32 TObjEnePanarms::is_far_from_players() {
    s32 i;
    f32 best = 250000.0f;
    for (i = 0; i < registered_player_count; i++) {
        TObjPlayer *player = TObjPlayer::get_player_data(i);
        if (player != NULL) {
            f32 d = horizontal_distance_squared(&position, &player->body_center);
            if (d < best) {
                best = d;
            }
        }
    }
    if (best < 250000.0f) {
        return 0;
    }
    return 1;
}

#pragma pop

void TObjEnePanarms::spawn_split_effect(s32 a, s32 b) {
    Vec origin;
    VecCopy(&origin, &body_center);
    origin.y += 10.0f;
    create_particle_controller_with_rotation(&origin, &rotation, 262, a, b);
}

s32 TObjEnePanarms::check_half_dying() {
    switch (this->state) {
    case PANARMS_STATE_IDLE:
    case PANARMS_STATE_WAIT_HIDDEN:
    case PANARMS_STATE_RISE:
    case PANARMS_STATE_DEAD:
    case PANARMS_STATE_SEPARATED:
    case PANARMS_STATE_MERGE:
        return 0;
    default:
        if (this->halves[0]->is_dying() || this->halves[1]->is_dying()) {
            set_state(PANARMS_STATE_SEPARATED);
            return 1;
        }
        return 0;
    }
}

void TObjEnePanarms::run_death_reaction() {
    if (this->state != PANARMS_STATE_DEAD) {
        set_state(PANARMS_STATE_DEAD);
    }
}

void TObjEnePanarms::run_hit_reaction() {
    switch (state) {
    case PANARMS_STATE_WAIT_HIDDEN:
    case PANARMS_STATE_RISE:
        return;
    default:
        actorFlags &= ~ACTOR_FLAG_HIT;
        play_sound_effect(remap_sound_for_area(0x4003BC34), &draw_positions[1], 0, 0);
        play_sound_effect(remap_sound_for_area(0x4003BC33), &draw_positions[3], 0, 0);
        break;
    }
}

void TObjEnePanarms::run_miss_reaction() {
    this->actorFlags &= ~ACTOR_FLAG_ATTACK_MISSED;
}

void TObjEnePanarms::enter_idle() {
    this->shadow_visible = 1;
    this->visible = 1;
}

void TObjEnePanarms::try_activate() {
    if (!check_demo_mode()) {
        set_state(PANARMS_STATE_WAIT_HIDDEN);
    }
}

void TObjEnePanarms::enter_wait_hidden() {
    VecCopy(&this->position, &this->home_position);
    this->snap_to_ground();
    this->position.y = (f32)(-39.600002f + this->ground_y);
    set_actor_flags(ACTOR_FLAG_UNTARGETABLE | ACTOR_FLAG_INVULNERABLE);
    this->collision_body_parts->flags &= ~COLLISION_BODY_ENABLED;
    this->collision_body_parts->flags |= COLLISION_BODY_NO_LOCK_ON;
    this->shadow_visible = 0;
    this->visible = 0;
    this->state_timer = this->wait_frames;
}

void TObjEnePanarms::update_wait_hidden() {
    Vec sp;
    s32 r = 0;
    s32 t;
    if (--this->state_timer < 0) {
        r = 1;
    } else if ((t = find_nearest_visible_player(this, &sp, (f32)this->search_range)) != NO_ENTITY_ID) {
        this->rotation.y = (s32)(RADIANS_TO_ANGLE * atan2_float(sp.x, sp.z));
        r = 1;
    }
    if (r != 0) {
        set_state(PANARMS_STATE_RISE);
    }
}

void TObjEnePanarms::enter_rise() {
    this->move_velocity.x = 0.0f;
    this->move_velocity.y = 7.5f;
    this->move_velocity.z = 0.0f;
    this->shadow_visible = 1;
    this->visible = 1;
    this->collision_body_parts->flags &= ~COLLISION_BODY_ENABLED;
    clear_actor_flags((u32)ACTOR_FLAG_UNTARGETABLE);
    set_actor_flags((int)(0x04000000U));
}

void TObjEnePanarms::update_rise() {
    Vec v;
    this->move_velocity.y += -0.5f;
    vec3_add_to(&this->position, &this->move_velocity);
    if (this->move_velocity.y <= 0.0f) {
        if (this->position.y <= this->ground_y) {
            this->position.y = this->ground_y;
            spawn_particle_effect(&this->position, 240);
            set_state(PANARMS_STATE_MOVE);
            return;
        }
    }
    this->state_timer++;
    if ((!(this->state_timer & 7)) && (this->move_velocity.y > 0.0f)) {
        VecCopy(&v, &this->body_center);
        v.y = 5.0f + this->ground_y;
        spawn_particle_effect(&v, 240);
    }
}

void TObjEnePanarms::enter_move() {
    s16 action;
    switch (this->step_right) {
    case 0:
        this->step_right = 1;
        action = 2;
        break;
    case 1:
        this->step_right = 0;
        action = 1;
        break;
    default:
        return;
    }
    this->move_count += 1;
    this->collision_body_parts->flags &= ~COLLISION_BODY_NO_LOCK_ON;
    this->collision_body_parts->flags |= COLLISION_BODY_ENABLED;
    this->clear_actor_flags(ACTOR_FLAG_UNTARGETABLE | ACTOR_FLAG_INVULNERABLE);
    this->state_timer = (s32)(49.999996f * (f32)((s32)(1.99f * random_ratio()) + 1));
    set_requested_action((s16)action);
}

void TObjEnePanarms::update_move() {
    f32 s;
    if (this->frame >= 0.0f && this->frame <= 12.0f) {
        s32 mode = 1;
        if ((f32)this->state_timer < 49.999996f) {
            mode = 0;
        }
        if (get_state_flag() != 0) {
            turn_toward_target(0x100);
        } else {
            turn_to_nearest_player(0x100, mode);
        }
    }
    if (this->frame >= 14.0f && this->frame <= 20.0f) {
        s = sin_table_lookup((s32)(32768.0f * (this->frame - 14.0f) / 6.0f));
    } else {
        s = 0.0f;
    }
    if (s > 0.0f) {
        Vec pos = this->position;
        f32 r = 1.5f * s;
        if (this->step_right == 1) {
            r *= -1.0f;
        }
        pos.x = __fmadds(r, cos_table_lookup(this->rotation.y), pos.x);
        pos.z = __fmadds(-r, sin_table_lookup(this->rotation.y), pos.z);
        try_warp_to_position(&pos);
    }
    if (get_state_flag() == 0) {
        if (is_far_from_players()) {
            set_state(PANARMS_STATE_WAIT_HIDDEN);
            return;
        }
        if (this->has_split == 0 && this->hp <= this->max_hp / 3 && has_ground_around(&this->position) != 0) {
            set_state(PANARMS_STATE_SPLIT);
            return;
        }
    }
    if (--this->state_timer > 0) {
        return;
    }
    if (get_state_flag() == 0 && this->move_count >= 3 && has_ground_around(&this->position) != 0) {
        this->move_count = 0;
        set_state(PANARMS_STATE_SPLIT);
        return;
    }
    switch (this->step_right) {
    case 0:
        this->attack_count++;
        this->spin_count = 0;
        set_state(PANARMS_STATE_CHARGE_BEAM_DOWN);
        break;
    case 1:
        set_state(PANARMS_STATE_CHARGE_BEAM_UP);
        break;
    }
}

void TObjEnePanarms::enter_dead() {
    s16 st;
    Vec v;
    this->state_timer = 164;
    refresh_lobby_state();
    this->send_entity_set_flags();
    st = 5;
    if (find_nearest_visible_player(this, &v, 200.0f) != NO_ENTITY_ID) {
        if (__fmadds(v.x, sin_table_lookup(this->rotation.y), v.z * cos_table_lookup(this->rotation.y)) < 0.0f) {
            st = 4;
        }
    }
    set_requested_action((s16)st);
    play_sound_effect(this->remap_sound_for_area(0x4003B836), &this->draw_positions[1], 0, 0);
    play_sound_effect(this->remap_sound_for_area(0x4003BB35), &this->draw_positions[3], 0, 0);
    if (this->visible != 0) {
        if (!this->halves[0]->is_dying()) {
            this->halves[0]->reset_split();
        }
        if (!this->halves[1]->is_dying()) {
            this->halves[1]->reset_split();
        }
    } else {
        if (!this->halves[0]->is_dying()) {
            this->halves[0]->die_with_body();
        }
        if (!this->halves[1]->is_dying()) {
            this->halves[1]->die_with_body();
        }
    }
}

#pragma push
#pragma opt_common_subs off
#pragma opt_propagation off

void TObjEnePanarms::update_dead() {
    Vec dust;
    Vec spot;
    f32 motion_frame;
    s32 timer;
    this->state_timer = (this->state_timer - 1);
    // inferred name: twin of panarms_particle_frame_window in TObjEnePanBARA::update_dead
    static f32 panarms_dead_particle_frame_window = panarms_motion_param_table[4].speed;
    motion_frame = this->frame;
    if ((motion_frame >= 21.0f) && (motion_frame < (21.0f + panarms_dead_particle_frame_window))) {
        VecCopy(&dust, &this->body_center);
        dust.y += 5.0f;
        spawn_particle_effect(&dust, 240);
    }
    timer = this->state_timer;
    if (timer <= 120) {
        if (timer == 120) {
            spot.x = __fmadds(0.5f, this->position.x, 0.5f * draw_positions[0].x);
            spot.y = this->position.y;
            spot.z = __fmadds(0.5f, this->position.z, 0.5f * draw_positions[0].z);
            spawn_ground_effect(&spot, 120);
            spawn_dead_spot_kind1_scale15(&spot, 6);
        }
        if (this->state_timer == 90) {
            this->shadow_visible = 0;
        }
        this->position.y = (f32)(this->position.y - 0.104166664f);
        if (this->state_timer <= 0) {
            queue_destruction();
        }
    }
}

#pragma pop

void TObjEnePanarms::enter_charge_beam_up() {
    this->collision_body_parts->flags |= COLLISION_BODY_ENABLED;
    clear_actor_flags((u32)(ACTOR_FLAG_UNTARGETABLE | ACTOR_FLAG_INVULNERABLE));
    set_requested_action(6);
}

void TObjEnePanarms::update_charge_beam_up() {
    s32 i;
    if (frame >= 10.0f) {
        for (i = 0; i < 2; i++) {
            TParticleCtrl **handle = &particle_handles[i];
            if (*handle == NULL) {
                *handle = create_particle_emitter(&draw_positions[panarms_beam_up_charge_points[i]],
                                                  panarms_beam_up_charge_effects[i]);
            }
        }
    }
    if (motion_flags & MOTION_HELD) {
        set_state(PANARMS_STATE_BEAM_UP);
    }
}

void TObjEnePanarms::enter_beam_up() {
    Angle3 angles;
    Vec direction;
    s32 angle;
    this->collision_body_parts->flags |= COLLISION_BODY_ENABLED;
    this->clear_actor_flags((u32)(ACTOR_FLAG_UNTARGETABLE | ACTOR_FLAG_INVULNERABLE));
    angle = this->rotation.y + ANGLE_DEGREES(90);
    angles.y = 0;
    angles.x = angle;
    angles.z = ANGLE_DEGREES(90);
    particle_handles[0] = (TParticleCtrl *)spawn_continuous_particle_with_direction(&draw_positions[2], &angles, 261);
    direction.y = 0.0f;
    direction.x = sin_table_lookup(this->rotation.y);
    direction.z = cos_table_lookup(this->rotation.y);
    TObjEnePanarmsAtkColli::create(this, &draw_positions[2], &direction, 0);
    set_requested_action(7);
    this->state_timer = 90;
}

void TObjEnePanarms::update_beam_up() {
    TParticleCtrl *handle;
    if (this->frame >= 5.0f) {
        handle = this->particle_handles[0];
        if (handle != NULL) {
            TParticleCtrl::release(handle);
            this->particle_handles[0] = NULL;
        }
    }
    if (--this->state_timer <= 0) {
        set_state(PANARMS_STATE_MOVE);
    }
}

void TObjEnePanarms::enter_charge_beam_down() {
    this->collision_body_parts->flags |= COLLISION_BODY_ENABLED;
    clear_actor_flags((u32)(ACTOR_FLAG_UNTARGETABLE | ACTOR_FLAG_INVULNERABLE));
    set_requested_action(8);
}

void TObjEnePanarms::update_charge_beam_down() {
    s32 i;
    if (frame >= 10.0f) {
        for (i = 0; i < 2; i++) {
            TParticleCtrl **handle = &particle_handles[i];
            if (*handle == NULL) {
                *handle = create_particle_emitter(&draw_positions[panarms_beam_down_charge_points[i]],
                                                  panarms_beam_down_charge_effects[i]);
            }
        }
    }
    if (motion_flags & MOTION_HELD) {
        set_state(PANARMS_STATE_BEAM_DOWN);
    }
}

void TObjEnePanarms::enter_beam_down() {
    Angle3 angles;
    Vec direction;
    s32 angle;
    this->collision_body_parts->flags |= COLLISION_BODY_ENABLED;
    this->clear_actor_flags((u32)(ACTOR_FLAG_UNTARGETABLE | ACTOR_FLAG_INVULNERABLE));
    spawn_directional_particle(&draw_positions[4], &rotation, 265);
    angle = this->rotation.y - ANGLE_DEGREES(90);
    angles.y = 0;
    angles.x = angle;
    angles.z = ANGLE_DEGREES(90);
    particle_handles[0] = (TParticleCtrl *)spawn_continuous_particle_with_direction(&draw_positions[4], &angles, 264);
    direction.y = 0.0f;
    direction.x = sin_table_lookup(this->rotation.y);
    direction.z = cos_table_lookup(this->rotation.y);
    TObjEnePanarmsAtkColli::create(this, &draw_positions[4], &direction, 1);
    set_requested_action(9);
    this->state_timer = 90;
}

void TObjEnePanarms::update_beam_down() {
    TParticleCtrl *handle;
    if (this->frame >= 5.0f) {
        handle = this->particle_handles[0];
        if (handle != NULL) {
            TParticleCtrl::release(handle);
            this->particle_handles[0] = NULL;
        }
    }
    if (--this->state_timer <= 0) {
        if (!(this->attack_count & 1) && (this->spin_count < 4)) {
            set_state(PANARMS_STATE_SPIN);
            return;
        }
        set_state(PANARMS_STATE_MOVE);
    }
}

void TObjEnePanarms::enter_split() {
    this->collision_body_parts->flags &= ~COLLISION_BODY_ENABLED;
    this->clear_actor_flags((u32)(ACTOR_FLAG_UNTARGETABLE));
    set_actor_flags(ACTOR_FLAG_INVULNERABLE);
    spawn_split_effect(34, 60);
    play_sound_effect(this->remap_sound_for_area(0x4003BC2D), &this->draw_positions[1], 0, 0);
    play_sound_effect(this->remap_sound_for_area(0x4003BC2C), &this->draw_positions[3], 0, 0);
    set_requested_action(10);
}

void TObjEnePanarms::update_split() {
    f32 motion_frame;
    motion_frame = this->frame;
    if ((motion_frame >= 20.0f) && (motion_frame < 20.6f)) {
        spawn_particle_effect(&this->position, 240);
    }
    if (this->motion_flags & MOTION_HELD) {
        set_state(PANARMS_STATE_SEPARATED);
    }
}

void TObjEnePanarms::enter_separated() {
    this->collision_body_parts->flags &= ~COLLISION_BODY_ENABLED;
    this->clear_actor_flags((u32)(ACTOR_FLAG_UNTARGETABLE));
    set_actor_flags(ACTOR_FLAG_INVULNERABLE);
    this->visible = 0;
    this->state_timer = 900;
    this->has_split = 1;
    play_sound_effect(this->remap_sound_for_area(0x4003BC2E), &this->position, 0, 0);
    if (!this->halves[0]->is_dying()) {
        this->halves[0]->start_split();
    }
    if (!this->halves[1]->is_dying()) {
        this->halves[1]->start_split();
    }
}

void TObjEnePanarms::update_separated() {
    s32 timer;
    this->hp = (s16)(this->halves[0]->hp + this->halves[1]->hp);
    if (this->halves[0]->is_dead() && this->halves[1]->is_dead()) {
        this->send_entity_set_flags();
        queue_destruction();
        return;
    }
    if (!this->halves[0]->is_dying()) {
        switch (this->halves[1]->is_dying()) {
        case 0:
            this->state_timer = (this->state_timer - 1);
            timer = this->state_timer;
            if (timer == 0) {
                if (this->halves[0]->is_attacking() || this->halves[1]->is_attacking()) {
                    this->state_timer += 15.0f;
                    return;
                }
                find_combine_position();
                this->halves[0]->init_state();
                this->halves[1]->init_state();
                return;
            }
            if (timer < 0) {
                if (this->halves[0]->is_slide_in_done() && this->halves[1]->is_slide_in_done()) {
                    if ((this->halves[0]->get_state_flag() != 0) || (this->halves[1]->get_state_flag() != 0)) {
                        this->state_timer = -1;
                        return;
                    }
                    set_state(PANARMS_STATE_MERGE);
                    return;
                }
                if (this->state_timer < -300) {
                    this->halves[0]->do_action_2();
                    this->halves[1]->do_action_2();
                    this->state_timer = 900;
                }
            }
            break;
        }
    }
}

void TObjEnePanarms::enter_merge() {
    this->visible = 0;
    this->collision_body_parts->flags &= ~COLLISION_BODY_ENABLED;
    clear_actor_flags((u32)ACTOR_FLAG_UNTARGETABLE);
    set_actor_flags((int)(0x04000000U));
    spawn_split_effect(45, 37);
    this->hp = (s16)(this->halves[0]->hp + this->halves[1]->hp);
    this->halves[0]->start_merge();
    this->halves[1]->start_merge();
    this->state_timer = 64;
}

void TObjEnePanarms::update_merge() {
    if (this->halves[0]->is_dying() || this->halves[1]->is_dying()) {
        set_state(PANARMS_STATE_SEPARATED);
        return;
    }
    if (--this->state_timer <= 0) {
        set_state(PANARMS_STATE_REJOIN);
        return;
    }
    if (this->state_timer == 19) {
        play_sound_effect(this->remap_sound_for_area(0x4003BC32), &this->position, 0, 0);
    }
}

void TObjEnePanarms::enter_rejoin() {
    this->visible = 1;
    this->collision_body_parts->flags &= ~COLLISION_BODY_ENABLED;
    this->clear_actor_flags((u32)(ACTOR_FLAG_UNTARGETABLE));
    set_actor_flags(ACTOR_FLAG_INVULNERABLE);
    play_sound_effect(this->remap_sound_for_area(0x4003BC31), &this->draw_positions[1], 0, 0);
    play_sound_effect(this->remap_sound_for_area(0x4003BC30), &this->draw_positions[3], 0, 0);
    this->init(10);
}

void TObjEnePanarms::update_rejoin() {
    f32 motion_frame;
    motion_frame = this->frame;
    if ((motion_frame >= 20.0f) && (motion_frame < 20.6f)) {
        spawn_particle_effect(&this->position, 240);
    }
    if (this->motion_flags & MOTION_HELD) {
        set_state(PANARMS_STATE_MOVE);
    }
}

void TObjEnePanarms::enter_spin() {
    this->collision_body_parts->flags |= COLLISION_BODY_ENABLED;
    clear_actor_flags((u32)(ACTOR_FLAG_UNTARGETABLE | ACTOR_FLAG_INVULNERABLE));
    this->state_timer = 30;
    this->spin_count = this->spin_count + 1;
    set_requested_action(11);
}

void TObjEnePanarms::update_spin() {
    if (this->attack_count & 2) {
        this->rotation.y = (this->rotation.y + 0x111);
    } else {
        this->rotation.y = (this->rotation.y - 0x111);
    }
    if (--this->state_timer < 0) {
        set_state(PANARMS_STATE_CHARGE_BEAM_DOWN);
    }
}
