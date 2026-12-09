#include "types.h"
#include "pso/item/TItem.h"
#include "pso/item/item_pmt.h"
#include "pso/weapon/TItemWeaponDoubleCannon.h"
#include "pso/player/TObjPlayer.h"
#include "pso/weapon/TItemWeapon.h"
#include "pso/weapon/TItemAttacker.h"
#include "pso/weapon/TItemWeaponDragonsClaw.h"
#include "pso/technique/TTecFoie.h"
#include <ginja/MatrixOps.h>
#include "pso/system/task/TMainTask.h"
#include <ginja/MatrixStack.h>
#include "pso/system/vector.h"
#include <ginja/MatrixReflect.h>
#include "pso/object/base/ActorCollision.h"
#include "pso/effect/item/TItemEffLavis.h"
#include <ginja/GinjaDrawUtil.h>
#include "pso/object/base/TObjBase.h"
#include "pso/player/CapturedTargetList.h"
#include "pso/map/CsnQuery.h"
#include <ginja/MatrixStack.h>
#include "pso/player/PlayerAttackController.h"
#include "AngleUnits.h"

s16 PlayerAttackController::get_hit_count() {
    return hit_count;
}

TItem *TItemWeaponDoubleCannon::create(TItemData *item) {
    if (item != NULL) {
        return new TItemWeaponDoubleCannon(tl_05, item);
    }
    return NULL;
}

TItemWeaponDoubleCannon::TItemWeaponDoubleCannon(TObject *parent, TItemData *item) : TItemWeapon(parent, item) {
    set_weapon_flags(WEAPON_FLAG_SPECIAL_AS_NORMAL | WEAPON_FLAG_SPECIAL_AS_HEAVY | WEAPON_FLAG_NO_DEFAULT_ATTACK);
    shot_speed = 10.0f;
    rotation_z = 0;
}

TItemWeaponDoubleCannon::~TItemWeaponDoubleCannon() {}

void TItemWeaponDoubleCannon::update_weapon() {
    rotation_z += ANGLE_DEGREES(15);
}

void TItemWeaponDoubleCannon::transform_model_node() {
    s32 player_list;

    player_list = get_model_node_counter();
    switch (player_list) {
    case 1:
        begin_effect_render();
        rotate_matrix_z(NULL, rotation_z);
        return;
    case 4:
        begin_effect_render();
        rotate_matrix_z(NULL, -rotation_z);
        return;
    }
}

void TItemWeaponDoubleCannon::emit_marker_effects() {
    if (is_special_attack()) {
        if (owner->attack_state.get_hit_count() == 0) {
            drain_owner_hp_fraction(0.05f);
            fire_special_shots();
        }
    } else {
        update_active_game_effect();
    }
}

void TItemWeaponDoubleCannon::fire_special_shots() {
    CapturedTargetList *lockon_targets;
    Vec *pos;
    CapturedTarget *e;
    TObjAction *t;
    s32 found;
    DelayedWeaponHit atk;
    s32 i;
    CsnHit *hit;
    lockon_targets = owner->get_lockon_targets();
    if (lockon_targets == NULL) {
        return;
    }
    found = 0;
    pos = &owner->body_center;
    Vec dst = *pos;
    if (lockon_targets->get_captured_target_count() != 0) {
        e = lockon_targets->get_captured_target_entry(lockon_targets->get_captured_target_count() - 1);
        t = resolve_hittable_target(e->get_uid(), e->get_captured_target_collider_index());
        if (t != NULL) {
            CollisionBody *pp = &t->bodies[e->get_captured_target_collider_index()];
            VecCopy(&dst, &pp->center);
            found = 1;
        }
    }
    if (found == 0) {
        Vec off;
        push_matrix_from(identity_matrix);
        WeaponRangeRecord *range = get_weapon_range_record(this, PLAYER_ATTACK_KIND_SPECIAL);
        off.x = off.y = 0.0f;
        off.z = range->reach;
        rotate_matrix_y(0, owner->rotation.y);
        transform_point_by_current_matrix(&off.x, &dst);
        pop_matrix();
        vec3_add_to(&dst, pos);
    }
    hit = csnVector(pos, &dst, 0x8100);
    if (hit != NULL) {
        xyz_distance(pos, &hit->contact->point);
    } else {
        xyz_distance(pos, &dst);
    }
    for (i = 0; i != lockon_targets->get_captured_target_count(); i++) {
        e = lockon_targets->get_captured_target_entry(i);
        t = resolve_hittable_target(e->get_uid(), e->get_captured_target_collider_index());
        if (t != NULL) {
            CollisionBody *part = &t->bodies[e->get_captured_target_collider_index()];
            CapturedTarget *e2 = lockon_targets->get_captured_target_entry(i);
            atk.reserved = 0;
            atk.kind = PLAYER_ATTACK_KIND_HEAVY;
            atk.source = owner->get_entity_id();
            atk.target = t->get_entity_id();
            atk.weapon = get_item_id();
            atk.collider = e2->get_captured_target_collider_index();
            atk.damage = owner->get_attack_damage_scale();
            spawn_item_attacker(tl_05, &owner->position, (s32)(xyz_distance(pos, &part->center) / shot_speed), &atk);
        }
    }
    {
        WeaponRangeRecord *range = get_weapon_range_record(this, PLAYER_ATTACK_KIND_SPECIAL);
        s32 ang = owner->rotation.y;
        Vec o;
        Vec v;
        for (i = 0; i != 4; i++, ang += ANGLE_DEGREES(90)) {
            push_matrix_from(identity_matrix);
            v.x = v.y = 0.0f;
            v.z = range->reach;
            rotate_matrix_y(0, ang);
            transform_point_by_current_matrix(&v.x, &o);
            vec3_add_to(&o, pos);
            pop_matrix();
            hit = csnVector(pos, &o, 0x8100);
            if (hit != NULL) {
                VecCopy(&o, &hit->contact->point);
            }
            create_lavis_shot(this, pos, &o, xyz_distance(pos, &o) / shot_speed);
        }
    }
}
