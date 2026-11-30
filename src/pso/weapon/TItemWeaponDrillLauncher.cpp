#include "pso/weapon/shoot/TItemShootModel.h"
#include "pso/effect/TEffStarLight2D.h"
#include "pso/weapon/TItemWeaponDrillLauncher.h"
#include "pso/weapon/TItemWeaponEvilCurst.h"
#include "pso/weapon/shoot/TItemShootDrillLauncher.h"
#include "types.h"
#include "pso/system/data/FlagWord.h"
#include "pso/item/TItemFollowStarLight.h"
#include "pso/weapon/shoot/TItemShoot.h"
#include "pso/system/task/TObject.h"


#include "pso/weapon/TItemWeapon.h"
#include "pso/object/base/TObjMotion.h"
#include "pso/player/TObjPlayer.h"
#include "pso/item/TItemEquipBase.h"
#include "pso/item/TItem.h"
#include "pso/player/PrsTextureLoad.h"
#include "pso/math/MatrixReflect.h"
#include "pso/object/base/TObjCharaHelpers.h"
#include "pso/system/MatrixOps.h"
#include "pso/system/MatrixStack.h"
#include "pso/render/GinjaMaterial.h"
#include "pso/math/AngleUnits.h"

struct TItemEquipBase;
#include "pso/weapon/shoot/TItemShootParticle.h"

#include "pso/weapon/TItemAttacker.h"
#include "pso/effect/particle/TParticleCtrl.h"
#include "pso/item/mag/TItemMag.h"
#include "pso/camera/TObjCamera.h"
#include "pso/system/task/TMainTask.h"
#include "pso/system/MatrixStack.h"
#include "pso/weapon/SpecialProjectileWeapons.h"


void TItemShootDrillLauncher::render() {
    NJS_OBJECT *render_node;
    NJS_OBJECT *object;

    if (TItemShootModel::is_owner_alive()) {
        object = (NJS_OBJECT *) (this->model);
        if ((object != NULL) && ((uaddr) this->texture_list != 0U)) {
            render_node = object->child->sibling;
            render_node->evalflags = (u32) (render_node->evalflags & 0xFFFFFFFB);
            render_node->scl[0] = (f32) 10.0f;
            push_matrix();
            set_texlist(this->texture_list);
            post_translate_matrix(&this->m_pos.x);
            rotate_matrix_y(0, this->rot.y);
            rotate_matrix_x(0, this->rot.x - ANGLE_DEGREES(90));
            draw_ginja_object((this->model));
            pop_matrix();
            render_node->scl[0] = (f32) 1.0f;
        }
    }
}

void TItemShootDrillLauncher::hook() {  }

TItemShootDrillLauncher::TItemShootDrillLauncher(TItemWeapon *owner, const Vec *pos, const Vec *dir, f32 life)
    : TItemShootModel(owner, pos, dir, life) {}

TItemShoot *drill_launcher_create_shot(TItemWeapon *owner, const Vec *pos, const Vec *dir, f32 life) {
    TItemShootDrillLauncher *shot = NULL;
    TItemShootParticle *particle;

    if (owner != NULL) {
        shot = new TItemShootDrillLauncher(owner, pos, dir, life);
    }
    particle = TItemShootParticle::spawn_shoot_particle(owner, pos, dir, life);
    if (particle != NULL) {
        particle->spawn_slot_emitter(0x1BB, 0);
    }
    return shot;
}

void TItemWeaponDrillLauncher::emit_marker_effects() {
    Vec gun_point;
    PlayerAttackController *attack_state;
    s32 burst_added;
    if (projectile_visible == 1) {
        TItemAttacker::spawn_item_timer(this, (ItemTimerCallback)drill_launcher_return_timer, 0x1E);
        projectile_visible = 0;
    }
    recoil_phase = 2;
    attack_state = &owner->attack_state;
    if (attack_state->get_burst_count() == 0) {
        burst_added = 0;
        do {
            attack_state->increment_burst_count();
            burst_added += 1;
        } while (burst_added != 2);
    }
    get_gun_point(&gun_point);
    if (is_mode_two_and_ready()) {
        launch_rare_weapon_special(&gun_point, 1, (f32) (1.0f));
        return;
    }
    launch_shot(&gun_point, 0, 0, 1);
}
void TItemWeaponDrillLauncher::transform_model_node() {
    s32 player_list;
    player_list = get_model_node_counter();
    if ((player_list > 0) && (player_list < 4)) {
        rotate_matrix_z(0, recoil_angle);
        return;
    }
    if (player_list == 4) {
        if (second_model != 0U) {
            if ((s32) projectile_visible == 1) {
                draw_ginja_object(second_model);
            }
        }
    }
}

void TItemWeaponDrillLauncher::update_weapon() {
    NJS_OBJECT *second;
    NJS_OBJECT *angled;
    projectile_spin = (projectile_spin + ANGLE_DEGREES(36));
    second = (NJS_OBJECT *)this->second_model;
    if (second != NULL) {
        angled = second->child;
        angled->evalflags = (u32) (angled->evalflags & 0xFFFFFFFD);
        angled->ang[1] = (s32) projectile_spin;
    }
    switch (recoil_phase) {
    case 1:
        recoil_angle = (s32) (recoil_angle + ANGLE_DEGREES(20));
        if ((s32) recoil_angle >= 0) {
            recoil_angle = 0;
            recoil_phase = 0;
        }
        return;
    case 2:
        recoil_angle = (s32) (recoil_angle - ANGLE_DEGREES(20));
        if ((s32) recoil_angle <= -ANGLE_DEGREES(70)) {
            recoil_angle = -ANGLE_DEGREES(70);
            recoil_phase = 3;
            return;
        }
        break;
    case 3:
        recoil_phase = 1;
        return;
    }
}
TItemWeaponDrillLauncher::~TItemWeaponDrillLauncher() {

}
TItemWeaponDrillLauncher::TItemWeaponDrillLauncher(TObject *parent, u8 *item) : TItemWeapon(parent, item) {
    shot_callback = drill_launcher_create_shot;
    shot_speed = 9.0f;
    set_weapon_flags(0x22);
    projectile_visible = 1;
    projectile_spin = 0;
    recoil_angle = 0;
}

TItem *TItemWeaponDrillLauncher::create(u8 *item) {
    if (item != NULL) {
        return new TItemWeaponDrillLauncher(tl_05, item);
    }
    return NULL;
}

TItemShootDrillLauncher::~TItemShootDrillLauncher() {

}
void drill_launcher_return_timer(void *weapon) {
    if (weapon != NULL) {
        ((TItemWeaponDrillLauncher *)weapon)->projectile_visible = 1;
    }
}

void PlayerAttackController::increment_burst_count() {
    burst_count++;
}
s32 PlayerAttackController::get_burst_count() { return burst_count; }
