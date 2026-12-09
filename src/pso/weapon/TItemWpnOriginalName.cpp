#include "types.h"
#include "pso/weapon/TItemWeapon.h"
#include "pso/player/TObjPlayer.h"
#include "pso/weapon/TItemWpnOriginalName.h"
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

TObjAction *resolve_hittable_target(s32, s32);
}

TItem *TItemWpnOriginalName::create(TItemData *item) {
    if (item != NULL) {
        return new TItemWpnOriginalName(tl_05, item);
    }
    return NULL;
}

TItemWpnOriginalName::TItemWpnOriginalName(TObject *parent, TItemData *item) : TItemWeapon(parent, item) {
    set_weapon_flags(WEAPON_FLAG_NO_DEFAULT_ATTACK);
    kind = (kind_id)get_item_index();
    switch (kind) {
    case KIND_NONE:
    case KIND_HP_REGENERATION:
    case KIND_TP_REGENERATION:
        break;
    case KIND_JELLEN:
    case KIND_ZALURE:
        set_weapon_flags(WEAPON_FLAG_STATUS_SPECIAL_ATTACK);
        set_special_selector(WEAPON_SPECIAL_ID_BURNING);
        break;
    case KIND_BURNING:
        set_special_selector(WEAPON_SPECIAL_ID_BURNING);
        break;
    case KIND_TEMPEST:
        set_special_selector(WEAPON_SPECIAL_ID_TEMPEST);
        break;
    case KIND_BLIZZARD:
        set_special_selector(WEAPON_SPECIAL_ID_BLIZZARD);
        break;
    case KIND_ARREST:
        set_special_selector(WEAPON_SPECIAL_ID_ARREST);
        break;
    case KIND_CHAOS:
        set_special_selector(WEAPON_SPECIAL_ID_CHAOS);
        break;
    case KIND_HELL:
        set_special_selector(WEAPON_SPECIAL_ID_HELL);
        break;
    case KIND_SPIRIT:
        set_special_selector(WEAPON_SPECIAL_ID_SPIRIT);
        break;
    case KIND_BERSERK:
        set_special_selector(WEAPON_SPECIAL_ID_BERSERK);
        break;
    case KIND_DEMONS:
        set_special_selector(WEAPON_SPECIAL_ID_DEMONS);
        break;
    case KIND_GUSH:
        set_special_selector(WEAPON_SPECIAL_ID_GUSH);
        break;
    case KIND_GEIST:
        set_special_selector(WEAPON_SPECIAL_ID_GEIST);
        break;
    case KIND_KINGS:
        set_special_selector(WEAPON_SPECIAL_ID_KINGS);
        break;
    default:
        set_special_selector(WEAPON_SPECIAL_ID_NONE);
        break;
    }
}

TItemWpnOriginalName::~TItemWpnOriginalName() {}

void TItemWpnOriginalName::on_equipped() {
    switch (kind) {
    case KIND_HP_REGENERATION:
        new TItemTimerEventHpRegen(effect_objects, get_owner_client(), 90);
        return;
    case KIND_TP_REGENERATION:
        new TItemTimerEventTpRegen(effect_objects, get_owner_client(), 90);
        break;
    }
}

void TItemWpnOriginalName::emit_marker_effects() {
    Vec gun_point;
    s32 attack_flags;
    start_attack_effect();
    attack_flags = get_attack_flags();
    if (attack_flags & WEAPON_ATTACK_MELEE) {
        switch (kind) {
        case KIND_JELLEN:
        case KIND_ZALURE:
            if (is_special_attack()) {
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

void TItemWpnOriginalName::deliver_hit(TObjPlayer *attacker, TObjAction *target, player_attack_kind attack_kind,
                                       f32 scale, s32 body) {
    TObjPlayer *player;
    if (get_mode() == ITEM_MODE_EQUIPPED) {
        player = owner;
        if ((player != NULL) && (target != NULL)) {
            switch (kind) {
            case KIND_JELLEN:
            case KIND_ZALURE:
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

void TItemWpnOriginalName::send_srank_stat_extra(TObjAction *target, s32 body) {
    TObjAction *obj = target;
    TObjPlayer *sender;
    DirectAttackPayload t1;
    DirectAttackPayload t2;
    if (obj != NULL && (sender = owner) != NULL) {
        switch (kind) {
        case KIND_JELLEN: {
            t1.kind = ATTACK_KIND_JELLEN;
            t1.power = 16.0f;
            DirectAttackPayload p = t1;
            obj->receive_direct_attack(sender, p, &obj->bodies[body], -1, -1);
            break;
        }
        case KIND_ZALURE: {
            t2.kind = ATTACK_KIND_ZALURE;
            t2.power = 32.0f;
            DirectAttackPayload p = t2;
            obj->receive_direct_attack(sender, p, &obj->bodies[body], -1, -1);
            break;
        }
        }
    }
}

void TItemWpnOriginalName::send_srank_stat_extra_to_locks() {
    CapturedTargetList *lockon_targets = owner->get_lockon_targets();
    s32 i;
    CapturedTarget *e;
    u16 uid;
    TObjAction *r;
    s32 v;
    if (lockon_targets != 0) {
        for (i = 0; i != lockon_targets->get_captured_target_count(); i++) {
            e = lockon_targets->get_captured_target_entry(i);
            uid = e->get_uid();
            v = e->get_captured_target_collider_index();
            r = resolve_hittable_target(uid, v);
            if (r != NULL) {
                this->send_srank_stat_extra(r, v);
            }
        }
    }
}
