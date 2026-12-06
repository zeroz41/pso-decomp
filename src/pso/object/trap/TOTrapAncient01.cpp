#include "pso/system/BmlAccessors.h"
#include "pso/quest/QuestFloorDesignation.h"
#include "pso/effect/particle/ParticleFactory.h"
#include "pso/object/base/AttackKind.h"
#include "types.h"
#include "pso/ui/keyboard/SystemBootInit.h"
#include "pso/object/base/TObjMotion.h"
#include "pso/object/base/TObjChara.h"
#include "pso/object/trap/TOTrap.h"
#include "pso/object/trap/TOTrapAncient01.h"
#include "pso/effect/particle/TParticleCtrl.h"
#include "pso/render/RenderFadeState.h"
#include "pso/npc/TObjNpcEnemy.h"
#include "pso/ui/hud/TRaderMapCore.h"
#include <ginja/TextureState.h>
#include "pso/player/TObjPlayer.h"
#include "pso/ui/frontend/TAdSinglePlyChrSelectGC.h"
#include "pso/map/FloorArea.h"
#include "pso/player/PlayerCommands.h"
#include <ginja/MatrixTransforms.h>
#include <stdlib.h>
#include <ginja/MatrixStack.h>
#include <ginja/GinjaMaterial.h>
#include "pso/render/render_util.h"
#include "pso/render/model_render_state.h"
#include "pso/math/ScratchVectors.h"
#include <ginja/MatrixStack.h>
#include "pso/system/BmlResource.h"
#include "pso/system/BmlResourceDescriptor.h"
#include "pso/system/task/TMainTask.h"
#include "pso/object/base/TObjCharaHelpers.h"
#include "pso/object/base/ActorCollision.h"
#include "pso/boss/volopt/TObjVoloptCage.h"
#include "pso/camera/TCameraCtrl.h"
#include "pso/network/client_id.h"
#include "pso/network/TLobby.h"
#include <ginja/MatrixReflect.h>
#include "pso/object/TObjChip.h"
#include "pso/system/SoundEffect.h"

#include "pso/system/NinjaTypes.h"
#include "pso/system/task/TObject.h"
#include "pso/object/base/TObjBase.h"
#include "pso/player/PlayerSlots.h"
#include "pso/ui/hud/SplitScreenQuery.h"
#include "pso/object/base/EntityId.h"
#include "ArrayCount.h"
#include "fused.h"

BmlResource *trap_ancient01_bml_resource;

const char *bm_o_trap_ancient01_model_names[] = {
    "fe_obj_o_turigane_hahen01.gj",
    "fe_obj_o_turigane_hahen02.gj",
    "fe_obj_o_turigane_hahen03.gj",
    "fs_obj_o_turigane.gj",
    NULL,
};
const char *bm_o_trap_ancient01_motion_names[] = { NULL };
BmlResourceDescriptor bm_o_trap_ancient01_resource_descriptor = {
    "bm_o_trap_ancient01.bml", bm_o_trap_ancient01_model_names, bm_o_trap_ancient01_motion_names, 4, 0,
};
// name inferred: the one body the ctor hands to init_collision_body_parts
// clang-format off
static CollisionBody trap_ancient01_collision_body[1] = {
    { { 0.0f, 20.0f, 0.0f }, 14.0f, 0.0f, COLLISION_SHAPE_SPHERE, COLLISION_BODY_HIGH | COLLISION_BODY_NO_RESPONSE_PLAYER | COLLISION_BODY_NO_RESPONSE_NPC | COLLISION_BODY_NO_RESPONSE_ENEMY | COLLISION_BODY_NO_RESPONSE_OBJECT | COLLISION_BODY_NO_RESPONSE_ATTACK | COLLISION_BODY_OBJECT | COLLISION_BODY_NO_LOCK_ON, { 0.0f, 0.0f, 0.0f }, 0.0f },
};
// clang-format on
const char *trap_ancient01_class_name = "TOTrapAncient01";

f32 TObjCollidable::get_body_radius(s32 body) {
    return bodies[body].radius;
}

#pragma fp_contract on

TOTrapAncient01::TOTrapAncient01(TObject *parent, ObjectSetData *set_data) : TOTrap(parent) {
    s32 i;
    m_name = trap_ancient01_class_name;
    apply_object_set_data(set_data);
    init_position_vectors();
    calc_attach_pos();
    model = get_bml_model(trap_ancient01_bml_resource, 3);
    texlist = get_bml_texlist(trap_ancient01_bml_resource, 3);
    mode = TRAP_MODE_FIND_TARGET;
    range = FUSED_MUL_ADD(0.5f, scale.x, 30.0f);
    if (scale.y < 0.0f) {
        scale.y = 0.0f;
    }
    if (scale.z < 1.0f) {
        scale.z = 1.0f;
    }
    scale_step = -scale.y / scale.z;
    damage_delay = 30.0f + (f32)set_params[2];
    if (get_main_phase() == MAIN_PHASE_OFFLINE_GAME) {
        damage_delay *= 0.33f;
    }
    if (damage_delay < 0.0f) {
        damage_delay = 0.0f;
    }
    damage_timer = damage_delay;
    if (set_params[0] < 0) {
        set_params[0] = 0;
    }
    payload.power = scale_by_table_value((f32)set_params[0]);
    if (set_params[1] < 0) {
        set_params[1] = 0;
    } else if (set_params[1] > 5) {
        set_params[1] = 5;
    }
    payload.kind = set_params[1];
    dist = 15.0f;
    player = NO_ENTITY_ID;
    init_collision_body_parts(this, trap_ancient01_collision_body, 1);
    refresh_collision_body_centers();
    actorFlags |= ACTOR_FLAG_UNTARGETABLE | ACTOR_FLAG_ENEMY | ACTOR_FLAG_OBJECT;
    get_or_assign_entity_id(0);
    this->register_object_by_id();
    for (i = 0; i < ARRAY_COUNT(fades); i++) {
        fades[i].activate_and_dispatch();
    }
}

#pragma fp_contract reset

TOTrapAncient01::~TOTrapAncient01() {
    unregister_object_by_id();
    free_collision_body_parts(this);
}

void TOTrapAncient01::load_resources() {
    BmlResource *resource = new BmlResource(1, &bm_o_trap_ancient01_resource_descriptor, 0, 0, NULL);
    trap_ancient01_bml_resource = resource;
    TObjNpcEnemy::register_ginja(0x39, get_bml_model(trap_ancient01_bml_resource, 3), get_bml_texlist(resource, 3),
                                 20.0f, 0.0f);
}

void TOTrapAncient01::release_static_resource() {
    if (trap_ancient01_bml_resource != NULL) {
        delete trap_ancient01_bml_resource;
        trap_ancient01_bml_resource = NULL;
    }
}

void *TOTrapAncient01::create(ObjectSetData *set_data) {
    return new TOTrapAncient01(tl_05, set_data);
}

#pragma push
#pragma opt_lifetimes off

void TOTrapAncient01::render() {
    RenderFadeState *fade;
    NJS_OBJECT *n;
    s32 i;
    Vec v;
    i = 0;
    if (is_split_screen()) {
        i = TCameraCtrl::get_camera_mode();
    }
    fade = &fades[i];
    fade->update();
    visible = update_object_view_visibility(400.0f, 20.0f);
    if (visible == 1) {
        if (fade->updateFromCamera(&position) == 1) {
            saved_model_render_flags = model_render_flags;
            saved_chunk_polygon_flags_and_mask = chunk_polygon_flags_and_mask;
            saved_chunk_polygon_flags_or_mask = chunk_polygon_flags_or_mask;
            fade->set_flags_and_apply_damage_color();
        }
        push_matrix();
        post_translate_matrix(&position.x);
        rotate_matrix_y(NULL, rotation.y);
        if (check_demo_mode() != 1 && scale.y <= 0.0f) {
            v.x = __fmsubs(0.1f, (1.0f / 32768.0f) * (f32)rand(), 0.05f);
            v.y = 0.0f;
            v.z = __fmsubs(0.1f, (1.0f / 32768.0f) * (f32)rand(), 0.05f);
            post_translate_matrix(&v.x);
        }
        set_texture_list(texlist);
        n = model;
        push_matrix();
        translate_matrix(0, 0.0f, scale.y, 0.0f);
        post_translate_matrix(n->pos);
        draw_ginja_model(model->model);
        n = n->child;
        push_matrix();
        post_translate_matrix(n->pos);
        begin_effect_render();
        draw_ginja_model(n->model);
        end_effect_render();
        pop_matrix();
        pop_matrix();
        pop_matrix();
        if (fade->updateFromCamera(&position) == 1) {
            fade->clear_flag_and_notify();
            chunk_polygon_flags_and_mask = saved_chunk_polygon_flags_and_mask;
            chunk_polygon_flags_or_mask = saved_chunk_polygon_flags_or_mask;
            model_render_flags = saved_model_render_flags;
        }
    }
}

#pragma pop

void TOTrapAncient01::update_springing() {
    TObjPlayer *player;
    f32 dist;
    scale.y += scale_step;
    if (0.0f < scale.y) {
        switch (get_current_floor_area()) {
        case AREA_PIONEER2_EP1:
            break;
        case AREA_CAVE1:
        case AREA_CAVE2:
        case AREA_CAVE3:
            play_persistent_sound(0x4321A, this, &position, 0, 0);
            break;
        case AREA_MINE1:
        case AREA_MINE2:
            play_persistent_sound(0x4004B211, this, &position, 0, 0);
            break;
        case AREA_RUINS1:
        case AREA_RUINS2:
        case AREA_RUINS3:
            play_persistent_sound(0x4004B217, this, &position, 0, 0);
            break;
        case AREA_VR_SPACESHIP_ALPHA:
        case AREA_VR_SPACESHIP_BETA:
            play_persistent_sound(0x4004B212, this, &position, 0, 0);
            break;
        }
    } else {
        mode = TRAP_MODE_HOLDING;
        scale.y = 0.0f;
        calc_attach_pos();
        clear_player_status_flag(0, COLLISION_BODY_HIGH | COLLISION_BODY_NO_RESPONSE_PLAYER |
                                        COLLISION_BODY_NO_RESPONSE_NPC | COLLISION_BODY_NO_RESPONSE_ENEMY |
                                        COLLISION_BODY_NO_RESPONSE_OBJECT | COLLISION_BODY_NO_RESPONSE_ATTACK |
                                        COLLISION_BODY_NO_LOCK_ON);
        set_indexed_flags(0, COLLISION_BODY_ENABLED | COLLISION_BODY_LOW | COLLISION_BODY_ENEMY);
        clear_actor_flags(ACTOR_FLAG_UNTARGETABLE);
        spawn_particle_effect(&position, 143);
        spawn_particle_effect(&position, 143);
        this->player = find_nearest_visible_player(this, NULL, range);
        if (this->player != NO_ENTITY_ID) {
            player = get_player_by_client_id(this->player);
            target = player;
            if (target != NULL) {
                dist = horizontal_distance_squared(&((TObjBase *)target)->position, &position);
                this->dist -= player->get_body_radius(0);
                if (dist < this->dist * this->dist) {
                    if (target->is_locally_controlled()) {
                        send_6x2C_impose_hold(player, &position, -1, 0, this->dist);
                        obj_set_flag_20000(player);
                    }
                } else {
                    this->player = NO_ENTITY_ID;
                    target = NULL;
                }
            }
        } else {
            target = NULL;
        }
    }
}

void TOTrapAncient01::update_holding() {
    s32 i;
    TObjChara *p;
    calc_attach_pos();
    damage_timer -= 1.0f;
    if (damage_timer < 0.0f) {
        bodies->radius = 15.0f;
        set_indexed_flags(0, COLLISION_BODY_NO_RESPONSE_PLAYER);
        clear_battle_param_slots();
        check_object_collisions();
        for (i = 0; i < 16; i++) {
            p = TObjPlayer::get_battle_param(i);
            if (p == NULL) {
                break;
            }
            if (!obj_is_hit_receivable(p)) {
                break;
            }
            if (!p->check_value_equals(TObjPlayer_name)) {
                break;
            }
            p->receive_direct_attack(this, payload, NULL, -1, -1);
            if (payload.kind < ATTACK_KIND_DARK) {
                p->apply_knockback_from_attacker(this, 0.0f);
            }
        }
        receive_physical_attack(target, 1.0f);
    }
    submit_cursor_candidate(this, -1);
    switch (get_current_floor_area()) {
    case AREA_RUINS1:
    case AREA_RUINS2:
    case AREA_RUINS3:
        play_persistent_sound(0x4004C618, this, &position, 0, 0);
        break;
    case AREA_VR_SPACESHIP_ALPHA:
    case AREA_VR_SPACESHIP_BETA:
        play_persistent_sound(0x4004C610, this, &position, 0, 0);
        break;
    case AREA_PIONEER2_EP1:
        return;
    case AREA_FOREST1:
        break;
    case AREA_FOREST2:
        return;
    case AREA_CAVE1:
        break;
    case AREA_CAVE2:
        return;
    case AREA_CAVE3:
        break;
    case AREA_MINE1:
        return;
    case AREA_MINE2:
        break;
    case AREA_DRAGON:
        break;
    case AREA_DE_ROL_LE:
        return;
    case AREA_VOL_OPT:
        break;
    case AREA_DARK_FALZ:
        return;
    case AREA_LOBBY:
        break;
    case AREA_BATTLE1:
        return;
    case AREA_BATTLE2:
        break;
    case AREA_PIONEER2_EP2:
        return;
    case AREA_VR_TEMPLE_ALPHA:
        break;
    case AREA_VR_TEMPLE_BETA:
        return;
    }
}

void TOTrapAncient01::update_effects() {}

f32 TOTrapAncient01::receive_physical_attack(TObjChara *attacker, f32 scale) {
    release_trapped_player();
    return TOTrap::receive_physical_attack(attacker, scale);
}

void TOTrapAncient01::play_sounds() {
    const TObjChipParams chip0 = {
        0.5f,
        0.03f,
        0.15f,
        { position.x, position.y, position.z },
        { 3.0f, 5.0f, 3.0f },
        { 0x800, 0x100, 0x800 },
        4,
        30,
        position.y,
        1.0f,
        get_bml_model(trap_ancient01_bml_resource, 0),
        get_bml_texlist(trap_ancient01_bml_resource, 0),
        0x16,
    };
    const TObjChipParams chip1 = {
        0.5f,
        0.03f,
        0.15f,
        { position.x, position.y, position.z },
        { 3.0f, 5.0f, 3.0f },
        { 0x800, 0x100, 0x800 },
        4,
        30,
        position.y,
        1.0f,
        get_bml_model(trap_ancient01_bml_resource, 1),
        get_bml_texlist(trap_ancient01_bml_resource, 1),
        0x16,
    };
    const TObjChipParams chip2 = {
        0.5f,
        0.03f,
        0.15f,
        { position.x, position.y, position.z },
        { 3.0f, 5.0f, 3.0f },
        { 0x800, 0x100, 0x800 },
        4,
        30,
        position.y,
        1.0f,
        get_bml_model(trap_ancient01_bml_resource, 2),
        get_bml_texlist(trap_ancient01_bml_resource, 2),
        0x16,
    };
    new TObjChip(tl_06, &chip0);
    new TObjChip(tl_06, &chip1);
    new TObjChip(tl_06, &chip2);
    TParticleCtrl *particle = spawn_particle_effect(&position, 139);
    if (particle != NULL) {
        particle->set_scale(1.25f, 1.25f);
    }
    switch (get_current_floor_area()) {
    case AREA_SEABED_UPPER:
    case AREA_SEABED_LOWER:
        play_sound_effect(0x4004C118, &position, 0, 0);
        break;
    case AREA_VR_TEMPLE_ALPHA:
    case AREA_VR_TEMPLE_BETA:
        play_sound_effect(0x4BC07, &position, 0, 0);
        break;
    case AREA_VR_SPACESHIP_ALPHA:
    case AREA_VR_SPACESHIP_BETA:
        play_sound_effect(0x4004BC07, &position, 0, 0);
        break;
    case AREA_SEASIDE_NIGHT:
        play_sound_effect(0x4004BC19, &position, 0, 0);
        break;
    case AREA_TOWER:
        play_sound_effect(0x4004BC19, &position, 0, 0);
        break;
    default:
        play_sound_effect(0x4004BC12, &position, 0, 0);
        break;
    }
}

void TOTrapAncient01::release_trapped_player() {
    TObjPlayer *player;
    if (is_split_screen_active() == 1) {
        if (target != NULL) {
            player = get_player_by_client_id(target->get_entity_id());
            if (player != NULL) {
                if (player->check_player_flag1()) {
                    send_release_hold(player);
                }
                obj_clear_flag30_20000(player);
            }
        }
    } else if (target != NULL && local_client_id == target->get_entity_id()) {
        player = get_player_by_client_id(local_client_id);
        if (player != NULL) {
            if (player->check_player_flag1()) {
                send_release_hold(player);
            }
            obj_clear_flag30_20000(player);
        }
    }
}

void TOTrapAncient01::apply_saved_state(QuestObjectEntry *state, s32 live) {
    if (state->flags == TRAP_MODE_DESTROYED) {
        if (live == 1) {
            this->play_sounds();
        }
        this->release_trapped_player();
        set_flag8();
        queue_destruction();
    }
}

void TOTrapAncient01::run_demo() {}

void TOTrapAncient01::draw_debug_home_marker() {}
