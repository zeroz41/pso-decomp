#include "pso/effect/particle/ParticleFactory.h"
#include "types.h"
#include "pso/weapon/TItemWpnRocketPunch.h"
#include "pso/weapon/shoot/TItemShootRocketPunch.h"
#include <ginja/GinjaMaterial.h>
#include <ginja/MatrixStack.h>
#include "pso/player/PrsTextureLoad.h"
#include "pso/player/TObjPlayer.h"
#include "pso/weapon/shoot/TItemShootModel.h"
#include "pso/weapon/shoot/TItemShootParticle.h"
#include "pso/system/task/TObject.h"
#include "pso/system/data/FlagWord.h"

#include "pso/weapon/SpecialProjectileWeapons.h"
#include "pso/ui/frontend/TAdRicoRing.h"
#include "pso/weapon/TItemAttacker.h"
#include "pso/weapon/TItemWeapon.h"
#include "pso/item/TItem.h"
#include <ginja/MatrixReflect.h>
#include "pso/system/SoundEffect.h"
#include <ginja/MatrixOps.h>
#include "pso/system/task/TMainTask.h"
#include <ginja/MatrixStack.h>
#include "pso/object/base/CollisionActorLookup.h"
#include "pso/object/base/TObjColli.h"
#include "AngleUnits.h"
#include "pso/system/data/FlagWordInline.h"

NJS_OBJECT *TItemWpnRocketPunch::get_shot_model() {
    if (punch_flags.test_flags_any(4)) {
        return second_model;
    }
    return model_data[1];
}

void rocket_punch_return_timer(TObject *weapon) {
    if (weapon != NULL) {
        static_cast<TItemWpnRocketPunch *>(weapon)->punch_flags.clear(2);
    }
}

TItemShootRocketPunch::~TItemShootRocketPunch() {}

TItem *TItemWpnRocketPunch::create(TItemData *item) {
    if (item != NULL) {
        return new TItemWpnRocketPunch(tl_05, item);
    }
    return NULL;
}

TItemShoot *rocket_punch_create_shot(TItemWeapon *owner, const Vec *pos, const Vec *dir, f32 life);

void rocket_punch_target_impact(TObject *layer, TItemEquipBase *weapon, u16 target, s32 extra);

void rocket_punch_wall_impact(TObject *layer, TItemEquipBase *weapon, const Vec *start, Vec *end);

TItemWpnRocketPunch::TItemWpnRocketPunch(TObject *parent, TItemData *item) : TItemWeapon(parent, item) {
    effect_flags.set(EQUIP_EFFECT_ATTACK_ITEM_EFFECT);
    set_weapon_flags(WEAPON_FLAG_BOTH_HANDS | WEAPON_FLAG_NO_DEFAULT_ATTACK | WEAPON_FLAG_NO_DEFAULT_MODEL_DRAW);
    impact_callback = rocket_punch_wall_impact;
    hit_callback = rocket_punch_target_impact;
    shot_callback = rocket_punch_create_shot;
    shot_speed = 8.0f;
    punch_flags.reset();
}

TItemWpnRocketPunch::~TItemWpnRocketPunch() {}

void TItemWpnRocketPunch::draw_held_model() {
    NJS_OBJECT *saved_model = item_model;
    punch_flags.set(1);
    draw_weapon_model();
    get_joint_position(1, &shot_origins[0]);
    item_model = model_data[0];
    punch_flags.clear(1);
    draw_weapon_at_joint(35);
    get_joint_position(1, &shot_origins[1]);
    item_model = saved_model;
}

void TItemWpnRocketPunch::transform_model_node() {
    NJS_OBJECT *model;
    switch (get_model_node_counter()) {
    case 1:
        if (!punch_flags.test_flags_any(2)) {
            if (punch_flags.test_flags_any(1)) {
                model = second_model;
            } else {
                model = model_data[1];
            }
            if (model) {
                draw_ginja_object(model);
            }
        }
        break;
    }
}

void TItemWpnRocketPunch::emit_marker_effects() {
    PlayerAttackController *attack_state;
    s32 burst_count;
    TObjPlayer *player = owner;
    if (player == NULL)
        return;
    attack_state = &player->attack_state;
    if (attack_state->get_burst_count() == 0) {
        burst_count = 0;
        do {
            attack_state->increment_burst_count();
            burst_count += 1;
        } while (burst_count != 2);
        punch_flags.set(2);
        TItemAttacker::spawn_item_timer(this, rocket_punch_return_timer, 60);
        punch_flags.set(4);
        if (launch_shot(&shot_origins[0], 0, 0, 1) == 1) {
            punch_flags.clear(4);
            launch_shot(&shot_origins[1], 0, 0, 0);
            return;
        }
        punch_flags.clear(4);
        launch_shot(&shot_origins[1], 0, 0, 1);
    }
}

TItemShoot *rocket_punch_create_shot(TItemWeapon *owner, const Vec *pos, const Vec *dir, f32 life) {
    TItemShootRocketPunch *shot = NULL;
    TItemShootParticle *particle;

    if (owner != NULL) {
        shot = new TItemShootRocketPunch((TItemWpnRocketPunch *)owner, pos, dir, life);
        particle = TItemShootParticle::spawn_shoot_particle(owner, pos, dir, life);
        if ((shot != NULL) && (particle != NULL)) {
            particle->spawn_slot_emitter(443, 0);
            particle->set_parent(shot);
        }
    }
    return shot;
}

TItemShootRocketPunch::TItemShootRocketPunch(TItemWpnRocketPunch *owner, const Vec *pos, const Vec *dir, f32 life)
    : TItemShootModel(owner, pos, dir, life) {
    set_render_model(owner->get_shot_model(), owner->get_texlist());
}

void TItemShootRocketPunch::hook() {}

void TItemShootRocketPunch::render() {
    if (!is_owner_alive()) {
        return;
    }
    if (this->model == NULL) {
        return;
    }
    if (this->texture_list == NULL) {
        return;
    }
    push_matrix();
    set_texlist(this->texture_list);
    post_translate_matrix(&this->m_pos.x);
    rotate_matrix_y(0, this->rot.y);
    rotate_matrix_x(0, this->rot.x - ANGLE_DEGREES(90));
    draw_ginja_object(this->model);
    pop_matrix();
}

void rocket_punch_wall_impact(TObject *layer, TItemEquipBase *weapon, const Vec *start, Vec *end) {
    if (weapon != NULL && end != NULL) {
        rocket_punch_return_timer(weapon);
        spawn_particle_effect(end, 69);
        play_sound_effect(0x4001C112, 0, 0, 0);
    }
}

void rocket_punch_target_impact(TObject *layer, TItemEquipBase *weapon, u16 target, s32 extra) {
    TObjColli *o;
    rocket_punch_return_timer(weapon);
    o = find_entity_by_id(target);
    if (!o) {
        return;
    }
    if (!o->bodies) {
        return;
    }
    if (extra >= o->body_count) {
        return;
    }
    spawn_particle_effect(&o->bodies[extra].center, 69);
}
