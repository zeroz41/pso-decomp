#include "pso/weapon/shoot/TItemShootModel.h"
#include "types.h"
#include "pso/weapon/shoot/TItemShootParticle.h"
#include "pso/system/task/TObject.h"
#include "pso/weapon/TItemWeaponBaranzLauncher.h"
#include "pso/player/TObjPlayer.h"
#include "pso/item/TItem.h"
#include "pso/weapon/TItemWeapon.h"
#include "pso/system/task/TMainTask.h"
#include <ginja/MatrixReflect.h>
#include "AngleUnits.h"

TItem *TItemWeaponBaranzLauncher::create(TItemData *item) {
    if (item != NULL) {
        return new TItemWeaponBaranzLauncher(tl_05, item);
    }
    return NULL;
}

TItemShoot *baranz_launcher_create_shot(TItemWeapon *player, const Vec *pos, const Vec *dir, f32 life);

TItemWeaponBaranzLauncher::TItemWeaponBaranzLauncher(TObject *parent, TItemData *item) : TItemWeapon(parent, item) {
    set_weapon_flags(WEAPON_FLAG_NO_DEFAULT_ATTACK);
    shot_callback = baranz_launcher_create_shot;
    spin_speed = 0;
    rotation_y = 0;
    shot_speed = 7.0f;
}

TItemWeaponBaranzLauncher::~TItemWeaponBaranzLauncher() {}

void TItemWeaponBaranzLauncher::update_weapon() {
    if (spin_speed > 0) {
        spin_speed -= ANGLE_DEGREES(12);
        rotation_y -= ANGLE_DEGREES(12);
    }
}

void TItemWeaponBaranzLauncher::emit_marker_effects() {
    Vec pos;
    spin_speed += ANGLE_DEGREES(60);
    if (is_model_shown()) {
        get_joint_position(2, &pos);
        launch_shot(&pos, 0, ANGLE_DEGREES(7), 1);
        get_joint_position(3, &pos);
        launch_shot(&pos, 1, ANGLE_DEGREES(20), 1);
        get_joint_position(4, &pos);
        launch_shot(&pos, 2, -ANGLE_DEGREES(7), 1);
        get_joint_position(5, &pos);
        launch_shot(&pos, 3, -ANGLE_DEGREES(20), 1);
    }
}

// Baranz Launcher (inferred)
void TItemWeaponBaranzLauncher::transform_model_node() {
    if (get_model_node_counter() == 1) {
        rotate_matrix_y(NULL, rotation_y);
    }
}

TItemShoot *baranz_launcher_create_shot(TItemWeapon *player, const Vec *pos, const Vec *dir, f32 life) {
    TItemShoot *model_shot;
    TItemShootParticle *particle_shot;
    NJS_OBJECT *model;

    model_shot = TItemShootModel::create_shoot_model(player, pos, dir, life);
    particle_shot = TItemShootParticle::spawn_shoot_particle(player, pos, dir, life);
    if ((model_shot != NULL) && (particle_shot != NULL)) {
        model = player->second_model;
        if (model != NULL) {
            model->evalflags &= ~NJD_EVAL_UNIT_ANG;
            model->ang[0] = ANGLE_DEGREES(90);
        }
        particle_shot->spawn_slot_emitter(443, 0);
        particle_shot->set_parent(model_shot);
    }
    return model_shot;
}
