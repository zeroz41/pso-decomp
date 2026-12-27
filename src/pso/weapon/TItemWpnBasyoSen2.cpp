#include "types.h"
#include "pso/weapon/TItemWeapon.h"
#include "pso/weapon/TItemWpnBasyoSen2.h"
#include "pso/weapon/shoot/TItemShootBasyoSen2.h"
#include "pso/player/TObjPlayer.h"
#include "pso/player/PrsTextureLoad.h"
#include <ginja/GinjaMaterial.h>
#include <ginja/MatrixStack.h>
#include "pso/effect/particle/TParticleCtrl.h"
#include "pso/system/task/TMainTask.h"
#include "AngleUnits.h"

TItemShootBasyoSen2::~TItemShootBasyoSen2() {}

TItem *TItemWpnBasyoSen2::create(TItemData *item) {
    if (item != NULL) {
        return new TItemWpnBasyoSen2(tl_05, item);
    }
    return NULL;
}

TItemWpnBasyoSen2::TItemWpnBasyoSen2(TObject *parent, TItemData *item) : TItemWeapon(parent, item) {
    set_weapon_flags(WEAPON_FLAG_SPECIAL_AS_HEAVY | WEAPON_FLAG_NO_DEFAULT_ATTACK);
    shot_callback = create_item_shoot_model;
    shot_speed = 10.0f;
}

TItemWpnBasyoSen2::~TItemWpnBasyoSen2() {}

void TItemWpnBasyoSen2::emit_marker_effects() {
    if (is_special_attack()) {
        launch_rare_weapon_special(NULL, 1, 1.0f);
        return;
    }
    update_active_game_effect();
}

TItemShoot *create_item_shoot_model(TItemWeapon *weapon, const Vec *origin, const Vec *end, f32 frames) {
    TItemShootBasyoSen2 *model = NULL;
    if (weapon != NULL) {
        model = new TItemShootBasyoSen2(weapon, origin, end, frames);
    }
    return model;
}

TItemShootBasyoSen2::TItemShootBasyoSen2(TItemWeapon *owner, const Vec *pos, const Vec *dir, f32 life)
    : TItemShootModel(owner, pos, dir, life) {
    rot.z = 0;
}

void TItemShootBasyoSen2::hook() {
    rot.z += ANGLE_DEGREES(72);
}

void TItemShootBasyoSen2::render() {
    if (!is_owner_alive()) {
        return;
    }
    if (model == NULL) {
        return;
    }
    if (texture_list == NULL) {
        return;
    }
    push_matrix();
    begin_effect_render();
    set_texlist(texture_list);
    post_translate_matrix(&m_pos.x);
    rotate_matrix_by_node_angles(&rot.x, 1);
    draw_ginja_object(model);
    end_effect_render();
    pop_matrix();
}
