#include "pso/weapon/shoot/TItemShootModel.h"
#include "types.h"
#include "pso/weapon/TItemWeapon.h"
#include "pso/weapon/TItemWeaponBelraCannon.h"
#include "pso/weapon/shoot/TItemShootParticle.h"
#include "pso/weapon/TItemWeaponHugeBattleFan.h"
#include "pso/weapon/TItemAttacker.h"
#include "pso/player/TObjPlayer.h"
#include "pso/item/TItem.h"
#include "pso/system/task/TObject.h"
#include "pso/system/task/TMainTask.h"
#include "AngleUnits.h"

TItem *TItemWeaponBelraCannon::create(u8 *item) {
    if (item != NULL) {
        return new TItemWeaponBelraCannon(tl_05, item);
    }
    return NULL;
}

TItemWeaponBelraCannon::TItemWeaponBelraCannon(TObject *parent, u8 *item) : TItemWeapon(parent, item) {
    effect_flags.set(EQUIP_EFFECT_ATTACK_ITEM_EFFECT);
    shot_speed = 7.0f;
    set_weapon_flags(WEAPON_FLAG_NO_DEFAULT_ATTACK);
    shot_ready = 1;
}

TItemWeaponBelraCannon::~TItemWeaponBelraCannon() {}

TItemShoot *belra_cannon_create_shot(TItemWeapon *owner, const Vec *pos, const Vec *dir, f32 life) {
    TItemShoot *shot = TItemShootModel::create_shoot_model(owner, pos, dir, life);
    if (shot != NULL) {
        NJS_OBJECT *model = owner->second_model;
        if (model != NULL) {
            u32 flags = model->evalflags;
            if ((flags & (NJD_EVAL_UNIT_POS | NJD_EVAL_UNIT_ANG | NJD_EVAL_UNIT_SCL)) ==
                (NJD_EVAL_UNIT_POS | NJD_EVAL_UNIT_ANG | NJD_EVAL_UNIT_SCL)) {
                model->evalflags = flags & ~NJD_EVAL_UNIT_ANG;
                model->ang[0] = -ANGLE_DEGREES(90);
                model->ang[2] = ANGLE_DEGREES(180);
            }
        }
    }
    return shot;
}

TItemShoot *belra_cannon_create_extra_shot(TItemWeapon *player, const Vec *pos, const Vec *dir, f32 life) {
    TItemShoot *model_shot;
    TItemShootParticle *particle_shot;
    NJS_OBJECT *model;
    u32 flags;

    model_shot = TItemShootModel::create_shoot_model(player, pos, dir, life);
    particle_shot = TItemShootParticle::spawn_shoot_particle(player, pos, dir, life);
    if ((model_shot != NULL) && (particle_shot != NULL)) {
        model = player->second_model;
        if (model != NULL) {
            flags = model->evalflags;
            if ((flags & (NJD_EVAL_UNIT_POS | NJD_EVAL_UNIT_ANG | NJD_EVAL_UNIT_SCL)) ==
                (NJD_EVAL_UNIT_POS | NJD_EVAL_UNIT_ANG | NJD_EVAL_UNIT_SCL)) {
                model->evalflags = flags & ~NJD_EVAL_UNIT_ANG;
                model->ang[0] = -ANGLE_DEGREES(90);
                model->ang[2] = ANGLE_DEGREES(180);
            }
        }
        particle_shot->spawn_slot_emitter(221, 0);
        particle_shot->set_parent(model_shot);
    }
    return model_shot;
}

void TItemWeaponBelraCannon::update_weapon() {
    NJS_OBJECT *model = item_model;
    if (model != NULL) {
        NJS_OBJECT *child = model->child;
        u32 flags = child->evalflags;
        if (shot_ready == 1) {
            if (flags & NJD_EVAL_HIDE) {
                child->evalflags = flags & ~NJD_EVAL_HIDE;
            }
        } else if (!(flags & NJD_EVAL_HIDE)) {
            child->evalflags = flags | NJD_EVAL_HIDE;
        }
    }
}

void TItemWeaponBelraCannon::emit_marker_effects() {
    Vec v;
    if (is_mode_two_and_ready()) {
        shot_callback = belra_cannon_create_extra_shot;
        shot_ready = 0;
        TItemAttacker::spawn_item_timer(this, (ItemTimerCallback)belra_cannon_return_timer, 30);
        launch_rare_weapon_special(0, 1, 1.0f);
    } else {
        shot_callback = belra_cannon_create_shot;
        shot_ready = 0;
        TItemAttacker::spawn_item_timer(this, (ItemTimerCallback)belra_cannon_return_timer, 30);
        get_joint_position(1, &v);
        launch_shot(&v, 0, 0, 1);
    }
}
