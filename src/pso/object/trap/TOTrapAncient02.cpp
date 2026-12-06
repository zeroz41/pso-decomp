#include "pso/technique/TTecZondeEff.h"
#include "pso/system/BmlAccessors.h"
#include "pso/effect/particle/ParticleFactory.h"
#include "types.h"
#include "pso/system/task/TMainTask.h"
#include "pso/system/task/TObject.h"
#include "pso/object/base/TObjMotion.h"
#include "pso/object/base/TObjChara.h"
#include "pso/object/trap/TOTrap.h"
#include "pso/object/trap/TOTrapAncient02.h"
#include "pso/object/trap/TOTrapAncient02R.h"
#include "pso/object/switch/TSwitch.h"
#include <ginja/TextureState.h>
#include "pso/enemy/TObjEnemy.h"
#include "pso/player/TObjPlayer.h"
#include "pso/object/base/TObjCharaHelpers.h"
#include "pso/render/CameraCapture.h"
#include "pso/object/base/ActorCollision.h"
#include "pso/player/PlayerCommands.h"
#include "pso/boss/derolle/TObjBoss2Tunnel.h"
#include "pso/technique/TTecZondeEff.h"
#include "pso/technique/TTecFoie.h"
#include "pso/technique/TTecGiBarta.h"
#include "pso/technique/TTecGiFoie.h"
#include "pso/technique/TTecMegid.h"
#include "pso/effect/particle/TParticleCtrl.h"
#include "pso/render/TDeferredRenderQueue.h"
#include "pso/network/TLobby.h"
#include <ginja/MatrixReflect.h>
#include <ginja/MatrixStack.h>
#include "pso/object/TObjRoomId.h"
#include "pso/map/FloorArea.h"
#include <ginja/MatrixTransforms.h>
#include <ginja/MatrixVector.h>
#include "pso/math/ScratchVectors.h"
#include "pso/network/client_id.h"
#include <ginja/GinjaMaterial.h>
#include "pso/render/GinjaUvScroll.h"
#include "pso/render/NinjaUtil.h"
#include "pso/render/render_util.h"
#include "pso/system/BmlResource.h"
#include "pso/system/BmlResourceDescriptor.h"
#include <ginja/MatrixOps.h>
#include <ginja/MatrixStack.h>
#include "pso/system/NinjaTypes.h"
#include "pso/system/SoundEffect.h"
#include "pso/system/vector.h"
#include "pso/object/base/TObjBase.h"
#include "pso/player/PlayerSlots.h"
#include "pso/ui/TLevelSelect.h"
#include "pso/quest/QuestFloorDesignation.h"
#include "AngleUnits.h"
#include "pso/object/base/EntityId.h"
#include "fused.h"
#include "pso/system/Difficulty.h"
#include "pso/object/base/AttackKind.h"

const char *bm_fs_obj_o_torabasami_motion_names[] = { NULL };
const char *bm_obj_ruins_pillar_motion_names[] = { NULL };
const char *bm_obj_seabed_pillar_motion_names[] = { NULL };

// clang-format off
TrapAncient02ResourceRecord trap_ancient02_resources[3] = {
    { {"fs_obj_o_torabasami.gj", NULL},
      {"bm_fs_obj_o_torabasami.bml", trap_ancient02_resources[0].model_filenames, bm_fs_obj_o_torabasami_motion_names, 1, 0} },
    { {"fe_obj_o_torabasami02.gj", NULL},
      {"bm_obj_ruins_pillar.bml", trap_ancient02_resources[1].model_filenames, bm_obj_ruins_pillar_motion_names, 1, 0} },
    { {"obj_o_tarabasami03.gj", NULL},
      {"bm_obj_seabed_pillar.bml", trap_ancient02_resources[2].model_filenames, bm_obj_seabed_pillar_motion_names, 1, 0} },
};
// clang-format on

CollisionBody trap_ancient02_collision_body = {
    { 0.0f, 8.5f, 0.0f },
    2.0f,
    0.0f,
    COLLISION_SHAPE_SPHERE,
    COLLISION_BODY_ENABLED | COLLISION_BODY_LOW | COLLISION_BODY_ENEMY | COLLISION_BODY_OBJECT |
        COLLISION_BODY_INTERACT,
    { 0.0f, 0.0f, 0.0f },
    0.0f,
};
const char *trap_ancient02_name = "TOTrapAncient02";
const char *trap_ancient02_r_name = "TOTrapAncient02R";

BmlResource *trap_ancient02_shared_resource;
s32 uv_scroll_last_tick;     // the actor_frame_tick the uv scroll last ran on
GinjaModel *uv_scroll_model; // the model update_effects scrolls the uvs of
s32 uv_scroll_mesh_index;    // the mesh of it that scrolls

void TOTrapAncient02R::init_trap_object_id() {
    switch_id = set_params[1];
    if (switch_id < 0 || switch_id >= 256) {
        switch_id = -1;
    }
}

void TOTrapAncient02R::clamp_trap_level_param() {
    technique = set_params[2];
    if (technique < 0) {
        technique = TRAP_ANCIENT02R_TECHNIQUE_FOIE;
    } else if (technique >= TRAP_ANCIENT02R_TECHNIQUE_COUNT) {
        technique = TRAP_ANCIENT02R_TECHNIQUE_GIFOIE;
    }
}

void TOTrapAncient02R::init_trap_param_clamped() {
    hits = scale.y;
    if (hits < 1) {
        hits = 1;
    } else if (hits > 256) {
        hits = 256;
    }
}

f32 TOTrapAncient02R::receive_weapon_special_attack(TObjChara *, CollisionBody *) {
    return receive_physical_attack(NULL, 1.0f);
}

f32 TOTrapAncient02R::receive_direct_attack(TObjBase *, DirectAttackPayload, CollisionBody *, s32, s32) {
    return receive_physical_attack(NULL, 1.0f);
}

int TOTrapAncient02R::calc_distance_accuracy_penalty(TObjChara *, CollisionBody *, const Vec *, float) {
    return 1;
}

s32 TOTrapAncient02R::select_melee_contact_body(TObjChara *, f32) {
    return 1;
}

s32 TOTrapAncient02R::roll_physical_accuracy(TObjChara *, s32, f32) {
    return 1;
}

s32 TOTrapAncient02R::try_start_action(TObjChara *, s32, f32) {
    return 1;
}

s32 TOTrapAncient02R::is_any_player_matching_stat() {
    return 0;
}

void TOTrapAncient02R::submit_cursor_and_notify() {
    find_target_player();
}

TOTrapAncient02::TOTrapAncient02(TObject *parent, ObjectSetData *set_data) : TOTrap(parent) {
    m_name = trap_ancient02_name;
    apply_object_set_data(set_data);
    init_position_vectors();
    calc_attach_pos();
    model = trap_ancient02_shared_resource->models->model;
    texlist = trap_ancient02_shared_resource->models->texlist;
    mode = TRAP_MODE_FIND_TARGET;
    phase = TRAP_ANCIENT02_PHASE_RAISE_ROOT;
    range = __fmadds(0.5f, scale.x, 30.0f);
    dist = range;
    reset = 30.0f + (f32)set_params[0];
    if (reset < 0) {
        reset = 0;
    }
    timer = reset;
    player = NO_ENTITY_ID;
    init_collision_body_parts(this, &trap_ancient02_collision_body, 1);
    refresh_collision_body_centers();
    actorFlags |= (ACTOR_FLAG_ENEMY | ACTOR_FLAG_OBJECT);
    this->register_object_by_id();
    h348 = 0.0f;
    h344 = 0.0f;
    spin_angle = 0;
    if (rotation.z > 0) {
        particle_tev = 1;
    } else {
        particle_tev = 0;
    }
}

TOTrapAncient02::~TOTrapAncient02() {
    unregister_object_by_id();
    free_collision_body_parts(this);
}

void TOTrapAncient02::load_resources() {
    TrapAncient02ResourceRecord *records = trap_ancient02_resources;
    BmlResource *resource;
    switch (get_current_floor_area()) {
    case AREA_VR_TEMPLE_ALPHA:
    case AREA_VR_TEMPLE_BETA:
        resource = new BmlResource(1, &records[1].descriptor, 0, 0, NULL);
        trap_ancient02_shared_resource = resource;
        uv_scroll_model = find_object_node(get_bml_model(resource, 0), 2)->ginja_model;
        uv_scroll_mesh_index = 2;
        uv_scroll_last_tick = 0;
        break;
    case AREA_CENTRAL_CONTROL_AREA:
    case AREA_JUNGLE_NORTH:
    case AREA_JUNGLE_EAST:
    case AREA_MOUNTAIN:
    case AREA_SEASIDE:
    case AREA_SEABED_UPPER:
    case AREA_SEABED_LOWER:
    case AREA_SEASIDE_NIGHT:
    case AREA_TOWER:
        resource = new BmlResource(1, &records[2].descriptor, 0, 0, NULL);
        trap_ancient02_shared_resource = resource;
        uv_scroll_model = find_object_node(get_bml_model(resource, 0), 2)->ginja_model;
        uv_scroll_mesh_index = 1;
        uv_scroll_last_tick = 0;
        break;
    default:
        resource = new BmlResource(1, &records[0].descriptor, 0, 0, NULL);
        trap_ancient02_shared_resource = resource;
        uv_scroll_model = resource->models->model->child->child->ginja_model;
        uv_scroll_mesh_index = 1;
        uv_scroll_last_tick = 0;
        break;
    }
}

void TOTrapAncient02::destroy_instance() {
    if (trap_ancient02_shared_resource != NULL) {
        delete trap_ancient02_shared_resource;
        trap_ancient02_shared_resource = NULL;
    }
}

void *TOTrapAncient02::create(ObjectSetData *set_data) {
    return new TOTrapAncient02(tl_05, set_data);
}

void TOTrapAncient02::render() {
    if (TMainTask::get_render_pass() != 1) {
        visible = update_object_view_visibility(400.0f, 20.0f);
        if (visible == 1 &&
            (particle_tev == 0 || is_split_screen() || TDeferredRenderQueue::enqueue_in_instance(this) == 0)) {
            set_draw_list_mask(3);
            if (particle_tev != 0) {
                render_particle_chain();
            } else {
                draw_effect_chain();
            }
            restore_draw_list_mask();
        }
    }
}

void TOTrapAncient02::draw_effect_chain() {
    NJS_OBJECT *n;
    push_matrix();
    set_texture_list(texlist);
    post_translate_matrix(&position.x);
    rotate_matrix_y(0, rotation.y);
    n = model;
    translate_matrix(0, n->pos[0], n->pos[1] + h344, n->pos[2]);
    draw_ginja_model(n->model);
    push_matrix();
    n = n->child;
    translate_matrix(0, n->pos[0], n->pos[1] + h348, n->pos[2]);
    draw_ginja_model(n->model);
    begin_effect_render();
    push_matrix();
    n = n->child;
    post_translate_matrix(n->pos);
    draw_ginja_model(n->model);
    pop_matrix();
    push_matrix();
    n = n->sibling;
    post_translate_matrix(n->pos);
    rotate_matrix_y(0, spin_angle);
    draw_ginja_model(n->model);
    pop_matrix();
    end_effect_render();
    pop_matrix();
    pop_matrix();
}

void TOTrapAncient02::render_particle_chain() {
    NJS_OBJECT *n;
    push_matrix();
    post_translate_matrix(&position.x);
    rotate_matrix_y(0, rotation.y);
    n = model;
    translate_matrix(0, n->pos[0], n->pos[1] + h344, n->pos[2]);
    setup_particle_tev(0);
    set_texture_list(texlist);
    load_projection_tex_matrix(ANGLE_DEGREES(5));
    draw_ginja_model(n->model);
    reset_particle_tev();
    push_matrix();
    n = n->child;
    translate_matrix(0, n->pos[0], n->pos[1] + h348, n->pos[2]);
    setup_particle_tev(0);
    set_texture_list(texlist);
    load_projection_tex_matrix(ANGLE_DEGREES(5));
    draw_ginja_model(n->model);
    reset_particle_tev();
    begin_effect_render();
    push_matrix();
    n = n->child;
    post_translate_matrix(n->pos);
    setup_particle_tev(1);
    set_texture_list(texlist);
    load_projection_tex_matrix(ANGLE_DEGREES(5));
    draw_ginja_model(n->model);
    reset_particle_tev();
    pop_matrix();
    push_matrix();
    n = n->sibling;
    post_translate_matrix(n->pos);
    rotate_matrix_y(0, spin_angle);
    setup_particle_tev(0);
    set_texture_list(texlist);
    load_projection_tex_matrix(ANGLE_DEGREES(5));
    draw_ginja_model(n->model);
    reset_particle_tev();
    pop_matrix();
    end_effect_render();
    pop_matrix();
    pop_matrix();
}

void TOTrapAncient02::update_springing() {
    TObjPlayer *p;
    f32 d;
    submit_cursor_candidate(this, -1);
    switch (phase) {
    case TRAP_ANCIENT02_PHASE_RAISE_ROOT:
        if (h344 < 7.0f) {
            h344 += 1.0f;
        } else {
            phase = TRAP_ANCIENT02_PHASE_RAISE_CHILD;
            h344 = 7.0f;
        }
        break;
    case TRAP_ANCIENT02_PHASE_RAISE_CHILD:
        h348 += 1.0f;
        if (10.15f <= h348) {
            phase = TRAP_ANCIENT02_PHASE_RAISED;
            h348 = 10.15f;
        }
        break;
    case TRAP_ANCIENT02_PHASE_RAISED:
        player = find_nearest_visible_player(this, NULL, range);
        if (player != NO_ENTITY_ID) {
            p = get_player_by_client_id(player);
            target = p;
            if (target != NULL) {
                d = horizontal_distance_squared(&target->position, &position);
                dist = range - p->get_body_radius(0);
                if (d < dist * dist) {
                    if (player == local_client_id) {
                        send_6x2C_impose_hold(p, &position, timer, 0, dist);
                    }
                    mode = TRAP_MODE_HOLDING;
                    phase = TRAP_ANCIENT02_PHASE_RAISED;
                } else {
                    player = NO_ENTITY_ID;
                    target = NULL;
                }
            }
        } else {
            target = NULL;
        }
        if (target == NULL) {
            phase = TRAP_ANCIENT02_PHASE_LOWER_CHILD;
        }
        break;
    case TRAP_ANCIENT02_PHASE_LOWER_CHILD:
        if (0.0f < h348) {
            h348 -= 1.0f;
        } else {
            phase = TRAP_ANCIENT02_PHASE_LOWER_ROOT;
            h348 = 0.0f;
        }
        break;
    case TRAP_ANCIENT02_PHASE_LOWER_ROOT:
        if (0.0f < h344) {
            h344 -= 1.0f;
        } else {
            mode = TRAP_MODE_FIND_TARGET;
            phase = TRAP_ANCIENT02_PHASE_RAISE_ROOT;
            h344 = 0.0f;
            player = NO_ENTITY_ID;
            target = NULL;
        }
        break;
    }
}

void TOTrapAncient02::update_holding() {
    TObjPlayer *p;
    submit_cursor_candidate(this, -1);
    switch (phase) {
    case TRAP_ANCIENT02_PHASE_RAISE_ROOT:
    case TRAP_ANCIENT02_PHASE_RAISE_CHILD:
        phase = TRAP_ANCIENT02_PHASE_RAISED;
    case TRAP_ANCIENT02_PHASE_RAISED:
        if (target != NULL) {
            target->set_actor_flags(ACTOR_FLAG_HIT);
            target->enable_motion_blend();
            target->set_override_speed(1.0f);
            timer--;
            if (timer < 0) {
                phase = TRAP_ANCIENT02_PHASE_LOWER_CHILD;
                timer = reset;
                if (target != NULL && local_client_id == target->get_entity_id()) {
                    p = get_player_by_client_id(local_client_id);
                    if (p != NULL && p->check_player_flag1()) {
                        send_release_hold(p);
                    }
                }
            }
        } else {
            phase = TRAP_ANCIENT02_PHASE_LOWER_CHILD;
            timer = reset;
        }
        break;
    case TRAP_ANCIENT02_PHASE_LOWER_CHILD:
        if (0.0f < h348) {
            h348 -= 1.0f;
        } else {
            phase = TRAP_ANCIENT02_PHASE_LOWER_ROOT;
            h348 = 0.0f;
        }
        break;
    case TRAP_ANCIENT02_PHASE_LOWER_ROOT:
        if (0.0f < h344) {
            h344 -= 1.0f;
        } else {
            mode = TRAP_MODE_FIND_TARGET;
            phase = TRAP_ANCIENT02_PHASE_RAISE_ROOT;
            h344 = 0.0f;
            player = NO_ENTITY_ID;
            target = NULL;
        }
        break;
    }
}

void TOTrapAncient02::update_effects() {
    if (uv_scroll_last_tick != actor_frame_tick && uv_scroll_model != NULL) {
        uv_scroll_last_tick = actor_frame_tick;
        scroll_ginja_mesh_uvs(uv_scroll_model, 0, 14, uv_scroll_mesh_index, 1);
    }
    spin_angle += ANGLE_DEGREES(12);
    switch (mode) {
    case TRAP_MODE_SPOTTED:
    case TRAP_MODE_SPRINGING:
    case TRAP_MODE_HOLDING:
        switch (get_current_floor_area()) {
        case AREA_CAVE1:
        case AREA_CAVE2:
        case AREA_CAVE3:
            play_persistent_sound(0x4461B, this, &position, 0, 0);
            return;
        case AREA_MINE1:
        case AREA_MINE2:
            play_persistent_sound(0x4004C612, this, &position, 0, 0);
            return;
        case AREA_RUINS1:
        case AREA_RUINS2:
        case AREA_RUINS3:
            play_persistent_sound(0x4004C618, this, &position, 0, 0);
            return;
        case AREA_VR_SPACESHIP_ALPHA:
        case AREA_VR_SPACESHIP_BETA:
            play_persistent_sound(0x4004C610, this, &position, 0, 0);
        case AREA_PIONEER2_EP1:
            return;
        case AREA_FOREST1:
            return;
        case AREA_FOREST2:
            return;
        case AREA_DRAGON:
            return;
        case AREA_DE_ROL_LE:
            return;
        case AREA_VOL_OPT:
            return;
        case AREA_DARK_FALZ:
            return;
        case AREA_LOBBY:
            return;
        case AREA_BATTLE1:
            return;
        case AREA_BATTLE2:
            return;
        case AREA_PIONEER2_EP2:
            return;
        case AREA_VR_TEMPLE_ALPHA:
            return;
        case AREA_VR_TEMPLE_BETA:
            return;
        }
        break;
    }
}

void TOTrapAncient02::run_demo() {}

void TOTrapAncient02::draw_debug_home_marker() {}

#pragma fp_contract on

TOTrapAncient02R::TOTrapAncient02R(TObject *parent, ObjectSetData *set_data) : TOTrapAncient02(parent, set_data) {
    m_name = trap_ancient02_r_name;
    apply_object_set_data(set_data);
    init_position_vectors();
    calc_attach_pos();
    model = trap_ancient02_shared_resource->models->model;
    texlist = trap_ancient02_shared_resource->models->texlist;
    mode = TRAP_MODE_FIND_TARGET;
    phase = TRAP_ANCIENT02_PHASE_RAISE_ROOT;
    range = FUSED_MUL_ADD(0.5f, scale.x, 30.0f);
    dist = range;
    reset = 30.0f + (f32)set_params[0];
    if (reset < 0) {
        reset = 0;
    }
    timer = reset;
    init_trap_object_id();
    clamp_trap_level_param();
    calc_trap_count();
    init_trap_param_clamped();
    player = NO_ENTITY_ID;
    target = NULL;
    h348 = 0.0f;
    h344 = 0.0f;
    spin_angle = 0;
    if (rotation.z > 0) {
        particle_tev = 1;
    } else {
        particle_tev = 0;
    }
}

#pragma fp_contract reset

TOTrapAncient02R::~TOTrapAncient02R() {}

void *TOTrapAncient02R::create(ObjectSetData *set_data) {
    return new TOTrapAncient02R(tl_05, set_data);
}

f32 TOTrapAncient02R::receive_physical_attack(TObjChara *, f32) {
    QuestObjectEntry state;
    if (entity_id >= FIRST_OBJECT_ID && set_entry != NULL) {
        Vec v = position;
        v.y += h344 + h348;
        spawn_particle_effect(&v, 464);
        spawn_particle_effect(&v, 1);
        if (--hits <= 0) {
            hits = 0;
            if (access_object_saved_state(&state, 1) != 0) {
                mode = TRAP_MODE_DESTROYED;
                state.flags = mode;
                send_object_state_update(&state);
                access_object_saved_state(&state, 0);
                apply_saved_state(&state, 1);
            }
        }
    }
    return 0.0f;
}

void TOTrapAncient02R::find_target_player() {
    clear_player_status_flag(0, COLLISION_BODY_ENABLED);
    calc_attach_pos();
    if (switch_id == -1 || is_current_floor_switch_set((u16)switch_id) == 1) {
        player = find_nearest_visible_player(this, NULL, range);
        if (player != NO_ENTITY_ID) {
            target = get_player_by_client_id(player);
            if (target != NULL) {
                if (horizontal_distance_squared(&target->position, &position) < range * range) {
                    mode = TRAP_MODE_SPRINGING;
                }
            } else {
                player = NO_ENTITY_ID;
                target = NULL;
            }
        } else {
            target = NULL;
        }
    }
}

#pragma fp_contract on

void TOTrapAncient02R::update_springing() {
    f32 d;
    s32 ang;
    set_indexed_flags(0, COLLISION_BODY_ENABLED);
    submit_cursor_candidate(this, -1);
    switch (phase) {
    case TRAP_ANCIENT02_PHASE_RAISE_ROOT:
        if (h344 < 7.0f) {
            h344 += 1.0f;
        } else {
            phase = TRAP_ANCIENT02_PHASE_RAISE_CHILD;
            h344 = 7.0f;
        }
        break;
    case TRAP_ANCIENT02_PHASE_RAISE_CHILD:
        h348 += 1.0f;
        if (10.15f <= h348) {
            phase = TRAP_ANCIENT02_PHASE_RAISED;
            h348 = 10.15f;
        }
        break;
    case TRAP_ANCIENT02_PHASE_RAISED:
        player = find_nearest_visible_player(this, NULL, range);
        if (player != NO_ENTITY_ID) {
            TObjPlayer *p = get_player_by_client_id(player);
            target = p;
            if (target != NULL && p->get_floor() == get_current_floor() &&
                (target->alt_room == alt_room || target->room == room || target->room == alt_room)) {
                d = horizontal_distance_squared(&target->position, &position);
                dist = range + target->get_collision_body_radius(0);
                if (d < dist * dist) {
                    mode = TRAP_MODE_HOLDING;
                    phase = TRAP_ANCIENT02_PHASE_RAISED;
                    VecCopy(&scratch_vec, &position);
                    scratch_vec.y += h344 + h348;
                    VecCopy(&scratch_vec2, &target->body_center);
                    subtract_vector(&scratch_vec2, &scratch_vec);
                    if (normalize_vector_safe(&scratch_vec2) < 1e-5f) {
                        scratch_vec2.x = scratch_vec2.y = 0.0f;
                        scratch_vec2.z = 1.0f;
                        push_matrix_from(identity_matrix);
                        rotate_matrix_y(0, rotation.y);
                        rotate_vector_by_matrix(0, &scratch_vec2, &scratch_vec2);
                        pop_matrix();
                    }
                    ang = RADIANS_TO_ANGLE * atan2_float(scratch_vec2.x, scratch_vec2.z);
                    switch (technique) {
                    case TRAP_ANCIENT02R_TECHNIQUE_ZONDE: {
                        DirectAttackPayload payload;
                        payload.kind = ATTACK_KIND_THUNDER;
                        payload.power = scale_by_table_value(FUSED_MUL_ADD(20.0f, (f32)tech_level, 240.0f));
                        target->receive_direct_attack(this, payload, NULL, -1, -1);
                        spawn_particle_effect(&scratch_vec, 185);
                        spawn_particle_effect(&scratch_vec, 186);
                        {
                            new TTecZondeEff(tl_07, &scratch_vec, &scratch_vec2, 0x14000000, 20, range, 1.8f);
                        }
                        play_sound_effect(0x4002A408, &scratch_vec, 0, 0);
                        break;
                    }
                    case TRAP_ANCIENT02R_TECHNIQUE_FOIE:
                        TTecFoie::create_ex(this, &scratch_vec, &target->body_center, tech_level);
                        break;
                    case TRAP_ANCIENT02R_TECHNIQUE_GIBARTA:
                        TTecGiBarta::create_ex(this, &scratch_vec, ang, tech_level);
                        break;
                    case TRAP_ANCIENT02R_TECHNIQUE_MEGID:
                        TTecMegid::create(this, &scratch_vec, &((TObjChara *)target)->body_center, tech_level);
                        break;
                    case TRAP_ANCIENT02R_TECHNIQUE_GIFOIE:
                        TTecGiFoie::create(this, &scratch_vec, tech_level);
                        break;
                    }
                } else {
                    player = NO_ENTITY_ID;
                    target = NULL;
                }
            } else {
                player = NO_ENTITY_ID;
                target = NULL;
            }
        } else {
            target = NULL;
        }
        if (target == NULL) {
            phase = TRAP_ANCIENT02_PHASE_LOWER_CHILD;
        }
        break;
    case TRAP_ANCIENT02_PHASE_LOWER_CHILD:
        if (0.0f < h348) {
            h348 -= 1.0f;
        } else {
            phase = TRAP_ANCIENT02_PHASE_LOWER_ROOT;
            h348 = 0.0f;
        }
        break;
    case TRAP_ANCIENT02_PHASE_LOWER_ROOT:
        if (0.0f < h344) {
            h344 -= 1.0f;
        } else {
            mode = TRAP_MODE_FIND_TARGET;
            phase = TRAP_ANCIENT02_PHASE_RAISE_ROOT;
            h344 = 0.0f;
            player = NO_ENTITY_ID;
            target = NULL;
        }
        break;
    }
}

#pragma fp_contract reset

void TOTrapAncient02R::update_holding() {
    set_indexed_flags(0, COLLISION_BODY_ENABLED);
    submit_cursor_candidate(this, -1);
    switch (phase) {
    case TRAP_ANCIENT02_PHASE_RAISE_ROOT:
    case TRAP_ANCIENT02_PHASE_RAISE_CHILD:
        phase = TRAP_ANCIENT02_PHASE_RAISED;
    case TRAP_ANCIENT02_PHASE_RAISED:
        timer = timer - 1;
        if (timer < 0) {
            phase = TRAP_ANCIENT02_PHASE_LOWER_CHILD;
            timer = reset;
        }
        break;
    case TRAP_ANCIENT02_PHASE_LOWER_CHILD:
        if (0.0f < h348) {
            h348 -= 1.0f;
            return;
        }
        phase = TRAP_ANCIENT02_PHASE_LOWER_ROOT;
        h348 = 0.0f;
        return;
    case TRAP_ANCIENT02_PHASE_LOWER_ROOT:
        if (0.0f < h344) {
            h344 -= 1.0f;
            return;
        }
        mode = TRAP_MODE_FIND_TARGET;
        phase = TRAP_ANCIENT02_PHASE_RAISE_ROOT;
        h344 = 0.0f;
        player = NO_ENTITY_ID;
        target = NULL;
        break;
    }
}

#pragma fp_contract on

void TOTrapAncient02R::calc_trap_count() {
    tech_level = scale.z + FUSED_MUL_ADD(2.0f, (f32)game_difficulty_selection, 1.0f);
    if (tech_level < 0) {
        tech_level = 0;
    } else if (game_difficulty_selection == DIFFICULTY_ULTIMATE) {
        if (tech_level > 29) {
            tech_level = 29;
        }
    } else if (tech_level > 14) {
        tech_level = 14;
    }
}

#pragma fp_contract reset

void TOTrapAncient02R::run_demo() {}

void TOTrapAncient02R::draw_debug_home_marker() {
    if (is_current_room(this) == 1) {
        debug_draw_scaled(&home_position, &scratch_vec, &trap_ancient_light_color);
        collision_update_stub();
    }
}
