#include "types.h"
#include <ginja/MatrixStack.h>
#include "pso/system/task/TMainTask.h"
#include "pso/player/TObjPlayer.h"
#include "pso/weapon/TItemWeapon.h"
#include "pso/weapon/TItemWeaponSRankCard.h"
#include <ginja/MatrixOps.h>
#include <ginja/MatrixStack.h>
#include <stddef.h>
#include "pso/item/TItem.h"
#include "pso/system/NinjaTypes.h"
#include "pso/effect/item/TItemWpnCardEffect.h"
#include "pso/effect/item/TItemEffCane.h"
#include "AngleUnits.h"

TItemWeaponSRankCard::~TItemWeaponSRankCard() {}

TItem *TItemWeaponSRankCard::create(u8 *item) {
    if (item != NULL) {
        return new TItemWeaponSRankCard(tl_05, item);
    }
    return NULL;
}

TItemWeaponSRankCard::TItemWeaponSRankCard(TObject *parent, u8 *item) : TItemWeaponSRank(parent, item) {
    set_weapon_flags(WEAPON_FLAG_NO_DEFAULT_ATTACK | WEAPON_FLAG_NO_DEFAULT_MODEL_DRAW);
    fan_flags = 0;
}

void TItemWeaponSRankCard::draw_held_model() {
    if (test_weapon_flags(WEAPON_FLAG_ACTION_DONE) == 0U) {
        draw_weapon_model();
    }
}

void TItemWeaponSRankCard::transform_model_node() {
    if (get_model_node_counter() == 0) {
        Vec offset = { 0.0f, 0.0f, 0.5f };
        post_translate_matrix(&offset.x);
        rotate_matrix_x(0, ANGLE_DEGREES(35));
        if (fan_flags & 1) {
            push_matrix();
            rotate_matrix_x(0, ANGLE_DEGREES(60));
            draw_model();
            pop_matrix();
            push_matrix();
            rotate_matrix_x(0, -ANGLE_DEGREES(60));
            draw_model();
            pop_matrix();
        }
    }
}

void TItemWeaponSRankCard::emit_marker_effects() {
    Vec pos;
    owner->get_anim_node_position(48, &pos);
    if (owner->attack_state.get_validated_attack_stage() == 2) {
        fire_shot_at_target(&pos, item_model, 0);
        fire_shot_at_target(&pos, item_model, ANGLE_DEGREES(30));
        fire_shot_at_target(&pos, item_model, -ANGLE_DEGREES(30));
    } else {
        fire_shot_at_target(&pos, item_model, 0);
    }
    create_cane_if_ready(&pos);
}

void TItemWeaponSRankCard::create_cane_if_ready(Vec *pos) {
    if (get_attack_stage() == 0) {
        TItemEffCane::create(tl_05, this, -1, 445);
    }
}

void TItemWeaponSRankCard::update_weapon() {
    if (get_attack_stage() == 2) {
        fan_flags |= 1;
        return;
    }
    fan_flags &= ~1;
}

void TItemWeaponSRankCard::init_weapon_effect_descriptor(WeaponEffectDescriptor *desc) {
    NJS_ARGB color;
    desc->scale = 5.0f;
    desc->spin[2] = ANGLE_DEGREES(270);
    desc->flags |= ATTACK_COL_FLAG_WEAPON_HIT | ATTACK_COL_FLAG_NO_DIRECT_HIT | ATTACK_COL_FLAG_STAR_LIGHT;
    // CodeWarrior: the original passes get_weapon_color's temporary straight to copy_argb.
#ifdef __MWERKS__
    get_weapon_color__11TItemWeaponFv(&color, this);
#else
    color = get_weapon_color();
#endif
    copy_argb(&desc->color, &color);
    desc->hit_effect = create_network_object;
    desc->wall_effect = start_wall_card;
}
