#include "types.h"
#include "pso/weapon/TItemWeapon.h"
#include "pso/player/TObjPlayer.h"
#include "pso/weapon/TItemWeaponSRank.h"
#include "pso/item/TItem.h"
#include "pso/item/TItemEquipBase.h"
#include "pso/object/base/TObjMotion.h"
#include "pso/item/armor/TItemProShield.h"
#include "pso/item/TItemTimerEventTpRegen.h"
#include "pso/item/TItemTimerEventHpRegen.h"
#include "pso/system/task/TMainTask.h"
#include "pso/player/CapturedTargetList.h"
#include "pso/object/base/AttackKind.h"
#include "pso/weapon/WeaponSpecialId.h"

extern "C" {

TObjChara *resolve_hittable_target(s32, s32);
}

TItem *TItemWeaponSRank::create(u8 *item) {
    if (item != NULL) {
        return new TItemWeaponSRank(tl_05, item);
    }
    return NULL;
}

TItemWeaponSRank::TItemWeaponSRank(TObject *parent, u8 *item) : TItemWeapon(parent, item) {
    set_weapon_flags(WEAPON_FLAG_NO_DEFAULT_ATTACK);
    kind = (TItemWeaponSRank_kind)get_item_index();
    switch (kind) {
    case SRANK_SPECIAL_NONE:
    case SRANK_SPECIAL_HP_REGENERATION:
    case SRANK_SPECIAL_TP_REGENERATION:
        break;
    case SRANK_SPECIAL_JELLEN:
    case SRANK_SPECIAL_ZALURE:
        set_weapon_flags(WEAPON_FLAG_STATUS_SPECIAL_ATTACK);
        set_special_selector(WEAPON_SPECIAL_ID_BURNING);
        break;
    case SRANK_SPECIAL_BURNING:
        set_special_selector(WEAPON_SPECIAL_ID_BURNING);
        break;
    case SRANK_SPECIAL_TEMPEST:
        set_special_selector(WEAPON_SPECIAL_ID_TEMPEST);
        break;
    case SRANK_SPECIAL_BLIZZARD:
        set_special_selector(WEAPON_SPECIAL_ID_BLIZZARD);
        break;
    case SRANK_SPECIAL_ARREST:
        set_special_selector(WEAPON_SPECIAL_ID_ARREST);
        break;
    case SRANK_SPECIAL_CHAOS:
        set_special_selector(WEAPON_SPECIAL_ID_CHAOS);
        break;
    case SRANK_SPECIAL_HELL:
        set_special_selector(WEAPON_SPECIAL_ID_HELL);
        break;
    case SRANK_SPECIAL_SPIRIT:
        set_special_selector(WEAPON_SPECIAL_ID_SPIRIT);
        break;
    case SRANK_SPECIAL_BERSERK:
        set_special_selector(WEAPON_SPECIAL_ID_BERSERK);
        break;
    case SRANK_SPECIAL_DEMONS:
        set_special_selector(WEAPON_SPECIAL_ID_DEMONS);
        break;
    case SRANK_SPECIAL_GUSH:
        set_special_selector(WEAPON_SPECIAL_ID_GUSH);
        break;
    case SRANK_SPECIAL_GEIST:
        set_special_selector(WEAPON_SPECIAL_ID_GEIST);
        break;
    case SRANK_SPECIAL_KINGS:
        set_special_selector(WEAPON_SPECIAL_ID_KINGS);
        break;
    default:
        set_special_selector(WEAPON_SPECIAL_ID_NONE);
        break;
    }
}

TItemWeaponSRank::~TItemWeaponSRank() {}

void TItemWeaponSRank::on_equipped() {
    switch (kind) {
    case SRANK_SPECIAL_HP_REGENERATION:
        new TItemTimerEventHpRegen(effect_objects, get_owner_client(), 90);
        return;
    case SRANK_SPECIAL_TP_REGENERATION:
        new TItemTimerEventTpRegen(effect_objects, get_owner_client(), 90);
        break;
    }
}

void TItemWeaponSRank::emit_marker_effects() {
    Vec gun_point;
    s32 attack_flags;
    start_attack_effect();
    attack_flags = get_attack_flags();
    if (attack_flags & WEAPON_ATTACK_MELEE) {
        switch (kind) {
        case SRANK_SPECIAL_JELLEN:
        case SRANK_SPECIAL_ZALURE:
            if (is_mode_two_and_ready()) {
                send_srank_stat_extra_to_locks();
                return;
            }
            update_active_game_effect();
            return;
        default:
            update_active_game_effect();
            return;
        }
    }
    if (attack_flags & WEAPON_ATTACK_RANGED) {
        get_gun_point(&gun_point);
        launch_shot(&gun_point, 0, 0, 1);
    }
}

void TItemWeaponSRank::deliver_hit(TObjPlayer *attacker, TObjChara *target, player_attack_kind attack_kind, f32 scale,
                                   s32 body) {
    TObjPlayer *player;
    if (get_mode() == ITEM_MODE_EQUIPPED) {
        player = owner;
        if ((player != NULL) && (target != NULL)) {
            switch (kind) {
            case SRANK_SPECIAL_JELLEN:
            case SRANK_SPECIAL_ZALURE:
                if (attack_kind == PLAYER_ATTACK_KIND_SPECIAL) {
                    send_srank_stat_extra(target, body);
                } else {
                    TItemWeapon::deliver_hit(player, target, attack_kind, scale, body);
                }
                break;
            default:
                TItemWeapon::deliver_hit(player, target, attack_kind, scale, body);
                break;
            }
        }
    }
}

void TItemWeaponSRank::send_srank_stat_extra(TObjChara *target, s32 body) {
    TObjChara *obj = target;
    TObjPlayer *sender;
    DirectAttackPayload t1;
    DirectAttackPayload t2;
    if (obj != NULL && (sender = owner) != NULL) {
        switch (kind) {
        case SRANK_SPECIAL_JELLEN: {
            t1.kind = ATTACK_KIND_JELLEN;
            t1.power = 16.0f;
            DirectAttackPayload p = t1;
            obj->receive_direct_attack(sender, p, &obj->bodies[body], -1, -1);
            break;
        }
        case SRANK_SPECIAL_ZALURE: {
            t2.kind = ATTACK_KIND_ZALURE;
            t2.power = 32.0f;
            DirectAttackPayload p = t2;
            obj->receive_direct_attack(sender, p, &obj->bodies[body], -1, -1);
            break;
        }
        }
    }
}

void TItemWeaponSRank::send_srank_stat_extra_to_locks() {
    CapturedTargetList *st;
    s32 i;
    CapturedTarget *e;
    u16 uid;
    TObjChara *r;
    s32 v;
    st = owner->get_extended_state();
    if (st != 0) {
        for (i = 0; i != st->get_captured_target_count(); i++) {
            e = st->get_captured_target_entry(i);
            uid = e->get_uid();
            v = e->get_captured_target_collider_index();
            r = resolve_hittable_target(uid, v);
            if (r != NULL) {
                this->send_srank_stat_extra(r, v);
            }
        }
    }
}
