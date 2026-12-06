#include "pso/effect/particle/ParticleFactory.h"
#include "types.h"
#include "pso/object/base/TObjChara.h"
#include "pso/object/base/TObjMotion.h"
#include "pso/object/TOHealGeneral.h"
#include "pso/system/task/TMainTask.h"
#include "pso/system/task/TObject.h"
#include "pso/effect/particle/TParticleCtrl.h"
#include "pso/map/FloorArea.h"
#include <ginja/MatrixTransforms.h>
#include "pso/ui/hud/TRaderMapCore.h"
#include "pso/network/client_id.h"
#include <ginja/TextureState.h>
#include "pso/render/render_util.h"
#include "pso/player/TObjPlayer.h"
#include "pso/object/base/ActorCollision.h"
#include "pso/player/PlayerCommands.h"
#include "pso/system/BmlResource.h"
#include "pso/system/BmlResourceDescriptor.h"
#include <ginja/GinjaMaterial.h>
#include <ginja/MatrixStack.h>
#include "pso/system/NinjaTypes.h"
#include "pso/system/SoundEffect.h"
#include "pso/system/vector.h"
#include <ginja/MatrixReflect.h>
#include "pso/object/base/TObjBase.h"
#include "pso/player/PlayerSlots.h"
#include "pso/ui/hud/SplitScreenQuery.h"
#include "pso/object/base/EntityId.h"

const char *bm_fe_obj_kaifuku_moto_model_names[2] = { "fe_obj_kaifuku_moto.nj", NULL };
const char *bm_fe_obj_kaifuku_moto_motion_names[1] = { NULL };
BmlResourceDescriptor bm_fe_obj_kaifuku_moto_resource_descriptor = { "bm_fe_obj_kaifuku_moto.bml",
                                                                     bm_fe_obj_kaifuku_moto_model_names,
                                                                     bm_fe_obj_kaifuku_moto_motion_names, 1, 0 };
// The Episode II ring.
const char *fe_obj_kaifuku_moto_2_model_names[2] = { "fe_obj_kaifuku_moto.gj", NULL };
const char *fe_obj_kaifuku_moto_2_motion_names[1] = { NULL };
BmlResourceDescriptor fe_obj_kaifuku_moto_2_resource_descriptor = { "fe_obj_kaifuku_moto_2.bml",
                                                                    fe_obj_kaifuku_moto_2_model_names,
                                                                    fe_obj_kaifuku_moto_2_motion_names, 1, 0 };
CollisionBody heal_general_collision_body_part = { { 0.0f, 20.0f, 0.0f },
                                                   10.0f,
                                                   0.0f,
                                                   COLLISION_SHAPE_SPHERE,
                                                   COLLISION_BODY_ENABLED | COLLISION_BODY_LOW | COLLISION_BODY_OBJECT,
                                                   { 0.0f, 0.0f, 0.0f },
                                                   0.0f };
const char *TOHealGeneral::class_name = "TOHealGeneral";
BmlResource *TOHealGeneral::model_resource;

Vec *TOHealGeneral::get_center() {
    return &effect_pos[1];
}

TOHealGeneral::TOHealGeneral(ObjectSetData *set_data) : TObjMapObject(tl_05) {
    s32 i;
    m_name = class_name;
    apply_object_set_data(set_data);
    model = model_resource->models->model;
    texlist = model_resource->models->texlist;
    model_radius = 40.0f;
    init_collision_body_parts(this, &heal_general_collision_body_part, 1);
    refresh_collision_body_centers();
    register_object_by_id();
    clear_player_status_flag(0, COLLISION_BODY_ENABLED);
    rotor_angle = 0;
    ring_drop = 0.0f;
    for (i = 0; i < 2; i++) {
        VecCopy(&effect_pos[i], &position);
    }
    effect_pos[0].y += 26.100002f;
    effect_pos[1].y += 22.3f;
    effects[0] = create_particle_emitter(&effect_pos[0], 99);
    if (effects[0] != NULL && !effects[0]->all_parents_unqueued_for_destruction()) {
        effects[0] = NULL;
    }
    effects[1] = spawn_continuous_particle_effect_with_flags(&effect_pos[1], 99, 0x10);
    if (effects[1] != NULL && effects[1]->all_parents_unqueued_for_destruction()) {
        effects[1]->set_owner_id(entity_id);
    } else {
        effects[1] = NULL;
    }
    heal_target = NO_ENTITY_ID;
}

TOHealGeneral::~TOHealGeneral() {
    s32 i;
    for (i = 0; i < 2; i++) {
        if (effects[i] != NULL) {
            TParticleCtrl::release(effects[i]);
        }
    }
    unregister_object_by_id();
    free_collision_body_parts(this);
}

void TOHealGeneral::load_resources() {
    BmlResource *resource;
    switch (get_current_floor_area()) {
    case AREA_CENTRAL_CONTROL_AREA:
    case AREA_JUNGLE_NORTH:
    case AREA_JUNGLE_EAST:
    case AREA_MOUNTAIN:
    case AREA_SEASIDE:
    case AREA_SEABED_UPPER:
    case AREA_SEABED_LOWER:
    case AREA_SEASIDE_NIGHT:
    case AREA_TOWER:
        resource = new BmlResource(1, &fe_obj_kaifuku_moto_2_resource_descriptor, 0, 0, NULL);
        model_resource = resource;
        return;
    }
    resource = new BmlResource(1, &bm_fe_obj_kaifuku_moto_resource_descriptor, 0, 0, NULL);
    model_resource = resource;
}

void TOHealGeneral::unload_resources() {
    if (model_resource != NULL) {
        delete (BmlResource *)model_resource;
        model_resource = NULL;
    }
}

void *TOHealGeneral::create(ObjectSetData *set_data) {
    return new TOHealGeneral(set_data);
}

// The base, the rotor turning under it and the ring turning the other way as
// it drops.
void TOHealGeneral::render() {
    NJS_OBJECT *base;
    NJS_OBJECT *rotor;
    NJS_OBJECT *ring;

    if (update_object_view_visibility(view_range, model_radius) != 0) {
        push_matrix();
        post_translate_matrix(&position.x);
        rotate_matrix_y(NULL, rotation.y);
        set_texture_list(texlist);
        base = model;
        post_translate_matrix(base->pos);
        draw_ginja_model(base->model);
        push_matrix();
        rotor = base->child;
        post_translate_matrix(rotor->pos);
        rotate_matrix_y(NULL, rotor_angle);
        draw_ginja_model(rotor->model);
        pop_matrix();
        push_matrix();
        ring = rotor->sibling;
        translate_matrix(0, ring->pos[0], ring->pos[1] - ring_drop, ring->pos[2]);
        rotate_matrix_y(NULL, -rotor_angle);
        draw_ginja_model(ring->model);
        pop_matrix();
        pop_matrix();
    }
}

void TOHealGeneral::run_task() {
    if (check_demo_mode() == 1) {
        update_demo();
        return;
    }
    switch (object_state) {
    case HEAL_GENERAL_STATE_FIND_HEAL_TARGET:
        find_heal_target();
        return;
    case HEAL_GENERAL_STATE_OPENING:
        update_opening();
        return;
    case HEAL_GENERAL_STATE_CLOSING:
        update_closing();
        return;
    }
}

#pragma push
#pragma opt_common_subs off

void TOHealGeneral::find_heal_target() {
    TObjPlayer *player;
    s32 i;
    u16 id;
    f32 r;
    rotor_angle += 0x147;
    heal_target = NO_ENTITY_ID;
    for (i = 0; i < registered_player_count; i++) {
        player = TObjPlayer::get_player_data(i);
        id = player->get_entity_id();
        if (player == NULL) {
            continue;
        }
        if (id >= FIRST_ENEMY_ID) {
            continue;
        }
        r = 10.0f - ((TObjCollidable *)player)->get_collision_body_radius(0);
        if (!(horizontal_distance_squared(&player->position, &position) < r * r)) {
            continue;
        }
        heal_target = id;
        if (player->get_actor_hp() < player->get_hpmax() || player->get_actor_tp() < player->get_tpmax() ||
            (u32)player->get_recovery_need_flags() != 0 ||
            (player->is_alive_and_ready() && !player->are_traps_full())) {
            TParticleCtrl *effect;
            object_state = HEAL_GENERAL_STATE_OPENING;
            if (is_local_player(heal_target)) {
                send_6x2C_impose_hold(player, &position, 60, 0, r);
                player->clear_harmful_statuses();
            }
            if (player->is_alive_and_ready()) {
                player->refill_traps();
            }
            effect = spawn_particle_effect_with_flags(&player->body_center, 502, 0x10);
            if (effect != NULL) {
                effect->set_owner_id(heal_target);
            }
            effect = spawn_particle_effect_with_flags(&player->body_center, 503, 0x10);
            if (effect != NULL) {
                effect->set_owner_id(heal_target);
            }
            play_sound_effect(0x4002AB0E, &position, 0, 0);
            break;
        }
    }
}

#pragma pop

void TOHealGeneral::apply_heal_to_target() {
    TObjPlayer *player;
    u32 id = heal_target;
    if (id != NO_ENTITY_ID && id < FIRST_ENEMY_ID) {
        player = get_player_by_client_id(id);
        if (player != NULL && !player->test_actor_flags(ACTOR_FLAG_DEAD) &&
            horizontal_distance_squared(&player->position, &position) < 225.0f) {
            add_actor_hp(player, 9);
            add_actor_tp(player, 9);
        }
    }
}

void TOHealGeneral::update_opening() {
    apply_heal_to_target();
    rotor_angle = rotor_angle + 0x147;
    ring_drop += 0.37166664f;
    effect_pos[1].y = (22.3f + position.y) - ring_drop;
    if (22.3f <= ring_drop) {
        ring_drop = 22.3f;
        object_state = HEAL_GENERAL_STATE_CLOSING;
    }
}

#pragma push
#pragma opt_common_subs off
#pragma opt_propagation off

void TOHealGeneral::update_closing() {
    s16 hp;
    TObjPlayer *player;
    apply_heal_to_target();
    rotor_angle = rotor_angle + 0x147;
    ring_drop = ring_drop - 0.37166664f;
    effect_pos[1].y = (22.3f + position.y) - ring_drop;
    if (ring_drop <= 0.0f) {
        ring_drop = 0.0f;
        object_state = HEAL_GENERAL_STATE_FIND_HEAL_TARGET;
        if (is_local_player(heal_target)) {
            player = get_player_by_client_id(heal_target);
            if (player != NULL) {
                hp = ((TObjChara *)player)->get_actor_hp();
                if (hp > 0) {
                    send_6x2F_change_player_hp(NO_ENTITY_ID, heal_target, hp);
                }
            }
        }
    }
}

#pragma pop

void TOHealGeneral::update_demo() {}

// In split screen every player counts as local; otherwise only local_client_id does.
s32 TOHealGeneral::is_local_player(u16 client) {
    if (is_split_screen_active() == 1) {
        return 1;
    }
    return (u32)__cntlzw((u32)(local_client_id - client)) >> 5;
}
