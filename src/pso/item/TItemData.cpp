#include "pso/item/MagStats.h"
#include "types.h"
#include <stdio.h>
#include <string.h>
#include "pso/player/PlayerAttackParams.h"
#include "pso/network/protocol/protocol_types.h"
#include "pso/system/byteswap.h"
#include "pso/object/warp/TObjWarpBossMulti.h"
#include "pso/object/base/ObjectSetData.h"
#include "pso/item/TItemData.h"
#include "pso/network/TLobby.h"
#include "pso/quest/challenge/ChallengeMode.h"
#include "pso/ui/city/TShopEquipmentListWindow.h"
#include "pso/item/TItem.h"
#include "pso/technique/TechniqueId.h"
#include "pso/player/TObjPlayer.h"
#include "pso/ui/Language.h"
#include "pso/map/FloorArea.h"
#include "pso/camera/TCameraCtrl.h"
#include "pso/quest/challenge/TChallenge4P.h"
#include "pso/item/MaterialStats.h"
#include "pso/ui/chat/SymbolChatCommand.h"
#include "pso/object/base/TObjBase.h"
#include "pso/technique/TechniqueParams.h"
#include "pso/ui/frontend/TAdRicoRing.h"
#include "pso/item/TItemMenuCtrl.h"
#include "pso/item/TItemEquipBase.h"
#include "pso/item/mag/TItemMag.h"
#include "pso/item/armor/TItemProShield.h"
#include "pso/item/armor/TItemProArmor.h"
#include "pso/item/armor/TItemProUnit.h"
#include "pso/item/TItemObject.h"
#include "pso/weapon/TItemWeapon.h"
#include "pso/ui/window/TWindowSubStatusDisp.h"
#include "pso/item/item_create.h"
#include "pso/item/item_pmt.h"
#include "pso/network/client_id.h"
#include "pso/item/item_param.h"
#include "pso/player/PlayerSlots.h"
#include "pso/player/TPlyDispData.h"
#include "pso/weapon/TItemAttacker.h"
#include "pso/system/MallocLoadFilePrc.h"
#include "pso/enemy/BattleParamTables.h"
#include "pso/system/TLanguage.h"
#include "pso/ui/window/TObjBagWarnWin.h"
#include "pso/object/base/EntityId.h"
#include "ArrayCount.h"
#include "fused.h"
#include "pso/item/ItemType.h"
#include "pso/system/TextGroup.h"
#include "pso/object/base/AttackKind.h"
#include "pso/weapon/WeaponSpecialId.h"

static const ItemIconIndexTable item_icon_index_by_category_table = { { 1, 1, 1, 1, 1, 1, 3, 3, 3, 3, 2, 2, 2, 1, 1, 1,
                                                                        1, 3, 2 } };
static const f32 mag_stat_bonus_scale[4] = { 2.0f, 0.5f, 1.0f, 2.0f };
extern "C" {
extern const u8 item_wrapped_flag = 0x40;
}

const char *TWindowSubStatusDisp::get_meseta_unit() {
    return get_message_text(TEXT_GAME_MESSAGES_MESETA);
}

const char *get_text_collection(s32 index) {
    return text_language_group_table[TEXT_GROUP_ITEM_NAMES][index];
}

const char *get_item_description_text(s32 name) {
    return text_language_group_table[TEXT_GROUP_ITEM_DESCRIPTIONS][name];
}

s32 TObjPlayer::can_use_more_materials_for_class() {
    return this->materials.can_use_more_materials(get_class_index());
}

s16 MagStats::get_pow_level() const {
    return pow / 100;
}

s16 MagStats::get_dex_level() const {
    return dex / 100;
}

s16 MagStats::get_def_level() const {
    return def / 100;
}

s16 MagStats::get_mind_level() const {
    return mind / 100;
}

void ActorParamBlock::sub_evp(s32 amount) {
    values[0] -= amount;
}

void ActorParamBlock::sub_dfp(s16 amount) {
    value_1c = value_1c - amount;
}

void ActorParamBlock::add_dfp(s16 amount) {
    value_1c = value_1c + amount;
}

void ActorParamBlock::add_evp(s32 amount) {
    values[0] += amount;
}

void ActorParamBlock::add_efr(s32 amount) {
    values[1] = values[1] + amount;
}

void ActorParamBlock::add_eic(s32 amount) {
    values[2] = values[2] + amount;
}

void ActorParamBlock::add_eth(s32 amount) {
    values[3] = values[3] + amount;
}

void ActorParamBlock::add_edk(s32 amount) {
    values[5] = values[5] + amount;
}

void ActorParamBlock::add_elt(s32 amount) {
    values[4] = values[4] + amount;
}

void TItemData::set_stack_count(u8 count) {
    if (lookup_item_def() != 0) {
        data1.data_u8[5] = count;
        return;
    }
    if (data1.data_u8[0] == ITEM_TYPE_TOOL) {
        data1.data_u8[5] = 0;
    }
}

s32 TItemData::get_stack_count() {
    u8 count;

    if (lookup_item_def() != 0) {
        count = data1.data_u8[5];
        if (count != 0) {
            return count;
        }
    }
    return 1;
}

void TItemData::init_meseta(s32 amount) {
    init();
    data1.data_u8[0] = ITEM_TYPE_MESETA;
    data2.data_u32 = amount;
}

s32 TItemData::check_item_flags() {
    if (((u8)this->data1.data_u8[0] == ITEM_TYPE_WEAPON) && (this->data1.data_u8[4] & 0x80)) {
        return is_wrapped() ? 1 : 0;
    }
    return 1;
}

void TItemData::clear_unidentified_flag() {
    if (this->data1.data_u8[0] == ITEM_TYPE_WEAPON) {
        this->data1.data_u8[4] &= 0x7F;
    }
}

s32 TItemData::get_base_rarity() {
    ItemToolPmt *p;
    switch (data1.data_u8[0]) {
    case ITEM_TYPE_WEAPON:
    case ITEM_TYPE_ARMOR:
        p = (ItemToolPmt *)lookup_item_pmt_record(data1.data_u8);
        if (p != NULL) {
            return get_item_star_count(p->id);
        }
        break;
    case ITEM_TYPE_TOOL:
        p = (ItemToolPmt *)lookup_item_pmt_record(data1.data_u8);
        if (p != NULL && (p->flags & 0x80)) {
            return 12;
        }
        break;
    case ITEM_TYPE_MAG:
        if (data1.data_u8[1] >= 0x28) {
            return 12;
        }
        break;
    }
    return 0;
}

int TItemData::calc_display_grade() {
    s16 rarity_modifier;
    u8 temp_b;
    int base_rarity;

    base_rarity = get_base_rarity();
    switch ((s32)(u8)this->data1.data_u8[0]) {
    case ITEM_TYPE_WEAPON:
        if ((u8)base_rarity < 9U) {
            temp_b = this->data1.data_u8[4];
            if (!(temp_b & 0x80)) {
                base_rarity += get_weapon_special_star_count(temp_b);
            }
        } else if (this->data1.data_u8[4] & 0x80) {
            base_rarity = 0;
        }
        break;
    case ITEM_TYPE_ARMOR:
        if ((u8)this->data1.data_u8[1] == ARMOR_GROUP_UNIT) {
            rarity_modifier = get_unit_modifier(data1.data_u8);
            if (rarity_modifier < 0) {
                base_rarity -= 1;
            } else if (rarity_modifier > 0) {
                base_rarity += 1;
            }
        }
        break;
    }
    if ((u8)base_rarity > 12U) {
        base_rarity = 12;
    }
    return base_rarity;
}

void *lookup_item_pmt_record(u8 *item) {
    void *r = 0;
    switch (item[0]) {
    case ITEM_TYPE_WEAPON:
        r = get_item_pmt_record(item[1], item[2]);
        break;
    case ITEM_TYPE_ARMOR:
        switch (item[1]) {
        case ARMOR_GROUP_FRAME:
        case ARMOR_GROUP_SHIELD:
            r = get_armor_pmt_record(item[1], item[2]);
            break;
        case ARMOR_GROUP_UNIT:
            r = get_pmt_record_by_index(item[2]);
            break;
        }
        break;
    case ITEM_TYPE_MAG:
        r = get_pmt_record(item[1]);
        break;
    case ITEM_TYPE_TOOL:
        if (item[1] == TOOL_GROUP_TECHNIQUE_DISK) {
            if (item[2] <= 29) {
                r = get_pmt_record_by_type_id(item[1], item[4]);
            }
        } else {
            r = get_pmt_record_by_type_id(item[1], item[2]);
        }
        break;
    }
    return r;
}

void TItemData::format_item_name(char *buf) {
    const char *slot;
    const char *name;
    s32 *pmt;
    UnitPmtEntry *unit;
    s8 tmp[10];
    s8 sign[3];
    s16 lim;
    s16 v;
    u8 t;
    if (buf == NULL) {
        return;
    }
    if (data1.data_u8[0] == ITEM_TYPE_MESETA) {
        sprintf(buf, "%d%s", data2.meseta, TWindowSubStatusDisp::get_meseta_unit());
        return;
    }
    pmt = (s32 *)lookup_item_pmt_record(data1.data_u8);
    if (pmt != NULL) {
        name = get_text_collection(*pmt);
    } else {
        name = get_text_collection(0x1F4);
    }
    if (is_wrapped()) {
        sprintf(buf, "%s", get_text_collection(0x77));
        return;
    }
    t = data1.data_u8[0];
    if (t == ITEM_TYPE_WEAPON) {
        if (is_custom_name_srank()) {
            memset(tmp, 0, sizeof(tmp));
            decode_packed_name_chars(tmp);
            if (tmp[0] - 'A' == 1) {
                if (data1.data_u8[3] != 0) {
                    sprintf(buf, "%s +%d", &tmp[1], data1.data_u8[3]);
                } else {
                    sprintf(buf, "%s", &tmp[1]);
                }
            } else if (data1.data_u8[3] != 0) {
                sprintf(buf, "%s %s +%d", &tmp[1], name, data1.data_u8[3]);
            } else {
                sprintf(buf, "%s %s", &tmp[1], name);
            }
            return;
        }
        slot = get_item_by_slot_flag(data1.data_u8[4]);
        if (is_rare_item()) {
            if (check_item_flags() == 1) {
                if (data1.data_u8[3] != 0) {
                    sprintf(buf, "%s +%d", name, data1.data_u8[3]);
                } else {
                    sprintf(buf, "%s", name);
                }
            } else {
                sprintf(buf, "%s", get_text_collection(0x17E));
            }
            return;
        }
        if (*slot != 0) {
            if (data1.data_u8[3] != 0) {
                sprintf(buf, "%s %s +%d", slot, name, data1.data_u8[3]);
            } else {
                sprintf(buf, "%s %s", slot, name);
            }
        } else if (data1.data_u8[3] != 0) {
            sprintf(buf, "%s +%d", name, data1.data_u8[3]);
        } else {
            sprintf(buf, "%s", name);
        }
    } else if (t == ITEM_TYPE_TOOL && data1.data_u8[1] == TOOL_GROUP_TECHNIQUE_DISK) {
        u8 f = data1.data_u8[4];
        if (f < TECHNIQUE_COUNT) {
            switch (f) {
            case TECHNIQUE_RYUKER:
            case TECHNIQUE_REVERSER:
                if (current_language == LANGUAGE_JAPANESE) {
                    sprintf(buf, "%s%s", get_technique_name(f), name);
                } else {
                    sprintf(buf, "%s%s", name, get_technique_name(f));
                }
                break;
            default:
                if (current_language == LANGUAGE_JAPANESE) {
                    sprintf(buf, "%sLV%d%s", get_technique_name(f), data1.data_u8[2] + 1, name);
                } else {
                    sprintf(buf, "%s%s Lv.%d", name, get_technique_name(f), data1.data_u8[2] + 1);
                }
                break;
            }
        } else {
            sprintf(buf, name);
        }
    } else if (t == ITEM_TYPE_ARMOR && data1.data_u8[1] == ARMOR_GROUP_UNIT) {
        memset(sign, 0, sizeof(sign));
        unit = static_cast<UnitPmtEntry *>(lookup_item_pmt_record(data1.data_u8));
        if (unit != NULL) {
            lim = unit->modifier_amount;
            v = get_unit_modifier(this);
            if (v < -lim) {
                sign[0] = '-';
                sign[1] = '-';
            } else if (v < 0) {
                sign[0] = '-';
            } else if (v == 0) {
                sign[0] = 0;
            } else if (v <= lim) {
                sign[0] = '+';
            } else if (lim < v) {
                sign[0] = '+';
                sign[1] = '+';
            }
        }
        sprintf(buf, "%s%s", name, sign);
    } else {
        sprintf(buf, name);
    }
}

const char *format_item_description(TItemData *item) {
    const char *format;
    UnitPmtEntry *p;
    char *out;
    s32 name;
    p = (UnitPmtEntry *)lookup_item_pmt_record(item->data1.data_u8);
    out = get_item_chunk_buffer(0);
    if (p != NULL && out != NULL) {
        format = NULL;
        if (item->is_wrapped()) {
            format = get_item_description_text(0x77);
        } else {
            name = p->id;
            if (name == 0x1F4) {
                return empty_string;
            }
            if (item->data1.data_u8[0] == ITEM_TYPE_WEAPON) {
                if (item->is_rare_item() && !item->check_item_flags()) {
                    format = get_item_description_text(0x17E);
                } else {
                    format = get_item_description_text(name);
                }
            } else if (item->data1.data_u8[0] == ITEM_TYPE_ARMOR && item->data1.data_u8[1] == ARMOR_GROUP_UNIT) {
                if (name < 0x2E2) {
                    if (p != NULL && out != NULL && p->stat != 28) {
                        sprintf(out, get_item_description_text(name),
                                p->stat_amount + TItemData::get_unit_modifier(item));
                        return out;
                    }
                } else {
                    format = get_item_description_text(name);
                }
            } else {
                format = get_item_description_text(name);
            }
        }
        if (format != NULL) {
            sprintf(out, format, item->get_packed_value());
        }
        return out;
    }
    return empty_string;
}

extern "C" {

const char *TItemData::calc_buy_price() {
    u8 special;

    if ((u8)this->data1.data_u8[0] == ITEM_TYPE_WEAPON) {
        special = this->data1.data_u8[4];
        if ((special != WEAPON_SPECIAL_ID_NONE) && (special < (u32)WEAPON_SPECIAL_ID_COUNT) && !is_rare_item()) {
            if (check_item_flags() == 1) {
                return get_item_description_text(this->data1.data_u8[4] + 0x1CB);
            }
            return get_item_description_text(0x1F4);
        }
    }
    return empty_string;
}

void TItemData::init() {
    s32 i;
    data1.data_u8[0] = 0;
    data1.data_u8[1] = 0;
    data1.data_u8[2] = 0;
    data1.data_u8[3] = 0;
    data1.data_u8[4] = 0;
    data1.data_u8[5] = 0;
    data2.data_u32 = 0;
    for (i = 0; i < 3; i++) {
        data1.data_u8_pair[3 + i][0] = 0;
        data1.data_u8_pair[3 + i][1] = 0;
    }
    id = -1;
}

// A shop's price for the item, before the shop's own markup.
#pragma push
#pragma fp_contract on

s32 TItemData::calc_price() {
    WeaponParams *weapon;
    ArmorPmtEntry *armor;
    s32 price;
    f32 coef;
    f32 power;
    f32 atp;
    f32 stars;
    s32 bonus;
    s32 i;
    price = 0;
    switch (data1.data_u8[0]) {
    case ITEM_TYPE_WEAPON:
        if (data1.data_u8[4] & 0x80) {
            price = 8;
        } else if (is_rare_item()) {
            price = 80;
        } else {
            weapon = (WeaponParams *)lookup_item_pmt_record(data1.data_u8);
            coef = get_item_price_coefficient(data1.data_u8[0], (unsigned long)data1.data_u8[1]);
            if ((0.0f != coef) && (weapon != 0)) {
                atp = ((f32)weapon->atp_max) + ((f32)data1.data_u8[3]);
                power = (atp * atp) / coef;
                bonus = 0;
                // The three percent attributes: (kind, value) pairs from byte 6.
                for (i = 0; i < 3; i++) {
                    if ((data1.data_u8_pair[i + 3][0] != 0) && (data1.data_u8_pair[i + 3][0] <= 5)) {
                        bonus = (data1.data_s8[i * 2 + 7] + bonus) + 100;
                    } else {
                        bonus += 100;
                    }
                }

                stars = (f32)(u8)get_weapon_special_star_count(data1.data_u8[4]);
                price = (s32)FUSED_ADD_MUL(((power * ((f32)bonus)) / 100.0f), 1000.0f, (stars * stars));
            }
        }
        break;

    case ITEM_TYPE_ARMOR:
        if (is_rare_item()) {
            price = 80;
        } else if (data1.data_u8[1] != ARMOR_GROUP_UNIT) {
            coef = get_item_price_coefficient(data1.data_u8[0], data1.data_u8[1]);
            // A shield's record has the same DFP, EVP and level fields.
            armor = (ArmorPmtEntry *)lookup_item_pmt_record(data1.data_u8);
            if ((0.0f != coef) && (armor != 0)) {
                s32 a = get_dfp_bonus(data1.data_u8);
                atp = (f32)(((armor->dfp + armor->evp) + a) + get_evp_bonus(data1.data_u8));
                {
                    s32 dv = (s32)((atp * atp) / coef);
                    f32 sl = 70.0f * ((f32)(data1.data_u8[5] + 1));
                    f32 lv = (f32)(armor->required_level + 1);
                    price = (s32)__fmadds(sl, lv, (f32)dv);
                }
            }
        } else {
            coef = get_item_price_coefficient(data1.data_u8[0], data1.data_u8[1]);
            stars = (f32)((u8)this->calc_display_grade());
            price = (s32)(stars * coef);
        }
        break;

    case ITEM_TYPE_MESETA:
        price = data2.meseta;
        break;

    case ITEM_TYPE_TOOL: {
        ItemToolPmt *tool = (ItemToolPmt *)lookup_item_pmt_record(data1.data_u8);
        if (tool != 0) {
            if (data1.data_u8[1] != TOOL_GROUP_TECHNIQUE_DISK) {
                price = tool->cost;
            } else {
                price = tool->cost * ((u8)(data1.data_u8[2] + 1));
            }
        }
        break;
    }

    case ITEM_TYPE_MAG:
        price = (s32)(((f32)(data1.data_u8[2] + 1)) * get_item_price_coefficient(data1.data_u8[0], data1.data_u8[1]));
        break;
    }

    if (price < 0) {
        price = 0;
    }
    return price;
}

#pragma pop

s32 TItemData::is_rare_item() {
    return (u8)get_base_rarity() >= 9 ? 1 : 0;
}

void TItemData::apply_equip_effects(TObjPlayer *owner, AttackParams *attack, ActorParamBlock *params,
                                    EquipStatBonus *stats, EquipHpTpBonus *hp_tp) {
    if ((owner != 0) || (owner = get_player_by_client_id(local_client_id), ((owner == 0) == 0))) {
        get_set_bonus_multiplier(owner);
        calc_clock_bonus(owner);
        switch ((s32)(this->data1.data_u8[0])) {
        case ITEM_TYPE_WEAPON:
            add_weapon_stat_bonuses(owner, attack, params, stats, hp_tp);
            break;
        case ITEM_TYPE_ARMOR:
            switch ((s32)(this->data1.data_u8[1])) {
            case ARMOR_GROUP_FRAME:
                add_armor_stat_contribution(owner, attack, params, stats, hp_tp);
                break;
            case ARMOR_GROUP_SHIELD:
                add_shield_stat_contribution(owner, attack, params, stats, hp_tp);
                break;
            case ARMOR_GROUP_UNIT:
                apply_unit_stat_bonus(owner, attack, params, stats, hp_tp);
                break;
            }
            break;
        case ITEM_TYPE_MAG:
            add_mag_stat_bonuses(owner, attack, params, stats, hp_tp);
            break;
        }
        apply_bonuses(owner, attack, params, stats, hp_tp);
        apply_custom_shield_bonus(owner, attack, params, stats, hp_tp);
    }
}

f32 TItemData::get_set_bonus_multiplier(TObjPlayer *player) {
    switch (data1.data_u8[0]) {
    case ITEM_TYPE_WEAPON:
        return get_weapon_set_multiplier(player);
    case ITEM_TYPE_ARMOR:
        switch (data1.data_u8[1]) {
        case ARMOR_GROUP_FRAME:
            return get_armor_set_multiplier(player);
        case ARMOR_GROUP_SHIELD:
            return get_shield_set_multiplier(player);
        }
        break;
    }
    return 1.0f;
}

f32 TItemData::get_weapon_set_multiplier(TObjPlayer *player) {
    f32 multiplier;
    TItem *first;
    TItem *second;
    TItem *first_2;
    TItem *first_3;
    TItem *second_2;
    TItem *second_3;
    u8 weapon_type;
    TItem *item;
    weapon_type = this->data1.data_u8[1];
    multiplier = 1.0f;
    switch ((s32)weapon_type) {
    case WEAPON_GROUP_SABER:
        if (((u8)(this->data1.data_u8[2])) == 5) {
            first = player->get_equipped_shield();
            second = player->get_equipped_armor();
            if (((first != NULL) && (second != NULL)) && (first->get_item_index() == 38) &&
                (second->get_item_index() == 40)) {
                multiplier = 1.5f;
            }
        }
        break;
    case WEAPON_GROUP_SWORD:
        if (((u8)(this->data1.data_u8[2])) == 5) {
            first_2 = player->get_equipped_shield();
            second_2 = player->get_equipped_armor();
            if (((first_2 != NULL) && (second_2 != NULL)) && (first_2->get_item_index() == 36) &&
                (second_2->get_item_index() == 38)) {
                multiplier = 1.5f;
            }
        }
        break;
    case WEAPON_GROUP_HANDGUN:
        if (((u8)(this->data1.data_u8[2])) == 6) {
            first_3 = player->get_equipped_shield();
            second_3 = player->get_equipped_armor();
            if (((first_3 != NULL) && (second_3 != NULL)) && (first_3->get_item_index() == 37) &&
                (second_3->get_item_index() == 39)) {
                multiplier = 1.5f;
            }
        }
        break;
    case WEAPON_GROUP_DELSABERS_BUSTER:
        item = player->get_equipped_shield();
        if ((item != 0) && (item->get_item_index() == 26)) {
            multiplier = 2.0f;
        }
        break;
    }
    return multiplier;
}

f32 TItemData::get_armor_set_multiplier(TObjPlayer *player) {
    f32 v;
    TItem *b1;
    TItem *a1;
    TItem *a2;
    TItem *b2;
    TItem *a3;
    TItem *b3;
    s32 i;
    s32 found;
    s32 hit;
    s32 j;
    s32 hit2;
    s32 k;
    TObjPlayer *other;
    TItem *armor;
    u8 c;
    v = 1.0f;
    switch (data1.data_u8[2]) {
    case 24:
        found = 0;
        for (i = 0; i != CLIENT_SLOT_COUNT && found != 1; i++) {
            other = get_player_by_client_id(i);
            if (other != NULL) {
                armor = other->get_equipped_armor();
                if (armor != NULL) {
                    c = armor->get_item_index();
                    if (c == 25 || c == 26) {
                        v = 1.2f;
                        found = 1;
                    }
                }
            }
        }
        break;
    case 25:
        hit = 0;
        for (j = 0; j != CLIENT_SLOT_COUNT && hit != 1; j++) {
            other = get_player_by_client_id(j);
            if (other != NULL) {
                armor = other->get_equipped_armor();
                if (armor != NULL) {
                    c = armor->get_item_index();
                    if (c == 26 || c == 24) {
                        v = 1.2f;
                        hit = 1;
                    }
                }
            }
        }
        break;
    case 26:
        hit2 = 0;
        for (k = 0; k != CLIENT_SLOT_COUNT && hit2 != 1; k++) {
            other = get_player_by_client_id(k);
            if (other != NULL) {
                armor = other->get_equipped_armor();
                if (armor != NULL) {
                    c = armor->get_item_index();
                    if (c == 25 || c == 24) {
                        v = 1.2f;
                        hit2 = 1;
                    }
                }
            }
        }
        break;
    case 40:
        a1 = player->get_equipped_weapon();
        b1 = player->get_equipped_shield();
        if (a1 != NULL && b1 != NULL && a1->get_item_group() == WEAPON_GROUP_SABER && a1->get_item_index() == 5 &&
            b1->get_item_index() == 38) {
            v = 1.5f;
        }
        break;
    case 38:
        a2 = player->get_equipped_weapon();
        b2 = player->get_equipped_shield();
        if (a2 != NULL && b2 != NULL && a2->get_item_group() == WEAPON_GROUP_SWORD && a2->get_item_index() == 5 &&
            b2->get_item_index() == 36) {
            v = 1.5f;
        }
        break;
    case 39:
        a3 = player->get_equipped_weapon();
        b3 = player->get_equipped_shield();
        if (a3 != NULL && b3 != NULL && a3->get_item_group() == WEAPON_GROUP_HANDGUN && a3->get_item_index() == 6 &&
            b3->get_item_index() == 37) {
            v = 1.5f;
        }
        break;
    case 45:
        if (is_opposite_sex_player_near(player->get_entity_id())) {
            v = 1.5f;
        }
        break;
    }
    return v;
}

f32 TItemData::get_shield_set_multiplier(TObjPlayer *player) {
    TItem *item;
    f32 multiplier;
    TItem *partner;
    TItem *weapon_2;
    TItem *weapon_3;
    TItem *partner_2;
    TItem *partner_3;
    u8 set_id;
    TItem *weapon;
    set_id = this->data1.data_u8[2];
    multiplier = 1.0f;
    switch ((s32)set_id) {
    case 26:
        weapon = player->get_equipped_weapon();
        if ((weapon != 0) && (weapon->get_item_group() == WEAPON_GROUP_DELSABERS_BUSTER)) {
            multiplier = 2.0f;
        }
        break;
    case 38:
        item = player->get_equipped_weapon();
        partner = player->get_equipped_armor();
        if (((((item != NULL) && (partner != NULL)) && (item->get_item_group() == WEAPON_GROUP_SABER)) &&
             (item->get_item_index() == 5)) &&
            (partner->get_item_index() == 40)) {
            multiplier = 1.5f;
        }
        break;
    case 36:
        weapon_2 = player->get_equipped_weapon();
        partner_2 = player->get_equipped_armor();
        if (((((weapon_2 != NULL) && (partner_2 != NULL)) && (weapon_2->get_item_group() == WEAPON_GROUP_SWORD)) &&
             (weapon_2->get_item_index() == 5)) &&
            (partner_2->get_item_index() == 38)) {
            multiplier = 1.5f;
        }
        break;
    case 37:
        weapon_3 = player->get_equipped_weapon();
        partner_3 = player->get_equipped_armor();
        if (((((weapon_3 != NULL) && (partner_3 != NULL)) && (weapon_3->get_item_group() == WEAPON_GROUP_HANDGUN)) &&
             (weapon_3->get_item_index() == 6)) &&
            (partner_3->get_item_index() == 39)) {
            multiplier = 1.5f;
        }
        break;
    }
    return multiplier;
}

void TItemData::deserialize_mag(MagStats *dst) {
    if (dst != 0) {
        TItemData tmp = *this;
        tmp.bswap_fields();
        dst->photon_blasts = tmp.data1.data_u8[3];
        dst->def = tmp.data1.data_u16[2] & 0x7ffe;
        dst->pow = tmp.data1.data_u16[3] & 0x7ffe;
        dst->dex = tmp.data1.data_u16[4] & 0x7ffe;
        dst->mind = tmp.data1.data_u16[5] & 0x7ffe;
        dst->synchro = tmp.data2.data_u8[0];
        dst->iq = tmp.data2.data_u8[1];
        dst->photon_blast_flags = tmp.data2.data_u8[2];
        dst->color = tmp.data2.data_u8[3];
    }
}

void TItemData::bswap_fields() {
    bswap_16(&this->data1.data_u16[2]);
    bswap_16(&this->data1.data_u16[3]);
    bswap_16(&this->data1.data_u16[4]);
    bswap_16(&this->data1.data_u16[5]);
}

void TItemData::serialize_mag(const MagStats *mag) {
    TItemData copy;
    copy.data1.data_u8[0] = data1.data_u8[0];
    copy.data1.data_u8[1] = data1.data_u8[1];
    copy.data1.data_u8[2] = mag->get_level();
    copy.data1.data_u8[3] = mag->photon_blasts;
    copy.data1.data_s16[2] = mag->def & 0x7FFE;
    copy.data1.data_s16[3] = mag->pow & 0x7FFE;
    copy.data1.data_s16[4] = mag->dex & 0x7FFE;
    copy.data1.data_s16[5] = mag->mind & 0x7FFE;
    copy.id = id;
    copy.data2.data_u8[0] = mag->synchro;
    copy.data2.data_u8[1] = mag->iq;
    copy.data2.data_u8[2] = mag->photon_blast_flags;
    copy.data2.data_u8[3] = mag->color;
    copy.bswap_fields();
    copy_from(&copy);
}

s32 TItemData::calc_action_flags(s32 mask, TObjPlayer *player) {
    s32 result;
    u16 id;
    s32 hit;
    ItemToolPmt *tool;
    s32 flags;
    s32 lvl;
    TItemData weapon_data;
    result = 0;
    if (player == 0) {
        player = get_player_by_client_id(local_client_id);
        id = (u16)local_client_id;
    } else {
        id = player->get_entity_id();
    }
    if (player == 0) {
        return 0;
    }
    if (TItemData::is_item_usable(player, this)) {
        result |= 2;
    }
    if (is_wrapped()) {
        return result & mask;
    }
    if (data1.data_u8[0] != ITEM_TYPE_TOOL) {
        result |= 8;
        if (check_equip_requirements(player, this, 0) == 0) {
            result |= 0x10000;
        }
    } else {
        s32 perm;
        tool = (ItemToolPmt *)lookup_item_pmt_record(data1.data_u8);
        perm = check_class_equip_permission(player, EQUIP_CLASS_ANY_ANDROID);
        if (tool != 0) {
            flags = tool->flags;
            if (!(flags & 2)) {
                result |= 0x10;
            }
            if (flags & 4) {
                result |= 4;
            }
            if ((!(flags & 8)) && (perm != 0)) {
                result |= 0x10001;
            }
            if (!(flags & 0x10) && !is_current_area_item_enabled()) {
                result |= 1;
            }
            if (!(flags & 0x20) && is_boss_area()) {
                result |= 1;
            }
            if (!(flags & 0x40) && (is_challenge_mode() || is_challenge_mode_active())) {
                result |= 1;
            }
        }
        switch (data1.data_u8[1]) {
        case TOOL_GROUP_STATUS_CURE:
            switch (data1.data_u8[2]) {
            case 0:
                if (player->get_status_effect_type(STATUS_SLOT_AILMENT_A) != ATTACK_KIND_POISON) {
                    result |= 1;
                }
                break;
            case 1:
                if (player->get_status_effect_type(STATUS_SLOT_AILMENT_A) != ATTACK_KIND_PARALYSIS) {
                    result |= 1;
                }
                break;
            }
            break;
        case TOOL_GROUP_TELEPIPE:
            if (!player->is_warp_enabled()) {
                result |= 1;
            }
            break;
        case TOOL_GROUP_TECHNIQUE_DISK: {
            TechniqueParams *tech;
            u8 cur;
            u8 lim;
            lvl = data1.data_u8[2];
            tech = calc_technique_parameters(data1.data_u8[4], lvl, NO_ENTITY_ID);
            if (tech != 0) {
                if (player->get_stats()->stats.mst < tech->mental) {
                    result |= 0x10001;
                }
                cur = player->technique_state.get_cast_technique_level((s32)data1.data_u8[4]);
                if (!TObjPlayer::is_invalid_slot(cur) && (data1.data_u8[2] <= cur)) {
                    result |= 0x10001;
                }
                // player->char_class (s8) schedules the this[4] load after it; the original reads the byte first.
                lim = get_technique_learn_limit(((u8 *)player)[0x88D], (short)data1.data_u8[4]);
                if ((lim == 0xFF) || (lim < lvl)) {
                    result |= 0x10001;
                }
            }
            break;
        }
        case TOOL_GROUP_GRINDER: {
            TItem *weapon = player->get_equipped_weapon();
            if (weapon != 0) {
                WeaponParams *params;
                weapon->copy_to_item_data(&weapon_data);
                params = (WeaponParams *)lookup_item_pmt_record(weapon_data.data1.data_u8);
                if ((params != 0) && (params->max_grind <= weapon_data.data1.data_u8[3])) {
                    result |= 1;
                }
            } else {
                result |= 1;
            }
            break;
        }
        case TOOL_GROUP_MATERIAL: {
            player_stats *stats = player->get_stats();
            if (stats != 0) {
                hit = 0;
                switch (data1.data_u8[2]) {
                case MATERIAL_POWER:
                    if ((player->get_class_stat_entry()->stats.atp <= stats->stats.atp) ||
                        player->can_use_more_materials_for_class()) {
                        hit = 1;
                    }
                    break;
                case MATERIAL_MIND:
                    if ((player->get_class_stat_entry()->stats.mst <= stats->stats.mst) ||
                        player->can_use_more_materials_for_class()) {
                        hit = 1;
                    }
                    break;
                case MATERIAL_EVADE:
                    if ((player->get_class_stat_entry()->stats.evp <= stats->stats.evp) ||
                        player->can_use_more_materials_for_class()) {
                        hit = 1;
                    }
                    break;
                case MATERIAL_HP:
                    if (calc_base_hp_bonus(id) >= 0xFA) {
                        hit = 1;
                    }
                    break;
                case MATERIAL_TP:
                    if (calc_base_tp_bonus(id) >= 0xFA) {
                        hit = 1;
                    }
                    break;
                case MATERIAL_DEF:
                    if ((player->get_class_stat_entry()->stats.dfp <= stats->stats.dfp) ||
                        player->can_use_more_materials_for_class()) {
                        hit = 1;
                    }
                    break;
                case MATERIAL_LUCK:
                    if ((player->get_class_stat_entry()->stats.lck <= stats->stats.lck) ||
                        player->can_use_more_materials_for_class()) {
                        hit = 1;
                    }
                    break;
                }
                if (hit != 0) {
                    result |= 0x10001;
                }
            }
            break;
        }
        case TOOL_GROUP_MAG_CELL:
            if (!TItemMag::check_evolution_cond(player, (s32)(data1.data_u8[2]))) {
                result |= 1;
            }
            break;
        case TOOL_GROUP_ADD_SLOT: {
            TItem *armor = player->get_equipped_armor();
            if (armor != 0) {
                if (armor->get_slot_count() >= 4) {
                    result |= 1;
                }
            } else {
                result |= 1;
            }
            break;
        }
        }
    }
    if ((is_quest_active() && (data1.data_u8[0] == ITEM_TYPE_TOOL)) && (TItemMenuCtrl::query_flag(6) == 1)) {
        result |= 0x10001;
    }
    return result & mask;
}

s32 TItemData::has_bonus_stats() {
    s32 i;
    switch (data1.data_u8[0]) {
    case ITEM_TYPE_WEAPON:
        for (i = 0; i < 3; i++) {
            if (data1.data_u8_pair[3 + i][0] != 0) {
                return 1;
            }
        }
        break;
    case ITEM_TYPE_ARMOR:
        switch (data1.data_u8[1]) {
        case ARMOR_GROUP_FRAME:
            if (data1.data_u8[5] != 0) {
                return 1;
            }
        case ARMOR_GROUP_SHIELD:
            if (get_dfp_bonus(data1.data_u8) > 0 || get_evp_bonus(data1.data_u8) > 0) {
                return 1;
            }
            break;
        case ARMOR_GROUP_UNIT:
            if (get_unit_modifier(data1.data_u8) > 0) {
                return 1;
            }
            break;
        }
        break;
    case ITEM_TYPE_MAG:
        switch (data1.data_u8[1]) {
        case MAG_ID_PITRI:
        case MAG_ID_SONITI:
        case MAG_ID_PRETA:
        case MAG_ID_CHUREL:
            return 1;
        }
        break;
    }
    return 0;
}

s16 TItemData::get_technique_level() {
    TechniqueParams *tech_params;

    if (((u8)this->data1.data_u8[0] == ITEM_TYPE_TOOL) && ((u8)this->data1.data_u8[1] == TOOL_GROUP_TECHNIQUE_DISK)) {
        tech_params = calc_technique_parameters(this->data1.data_u8[4], this->data1.data_u8[2], NO_ENTITY_ID);
        if (tech_params != NULL) {
            return tech_params->mental;
        }
    }
    return 0;
}

void TItemData::set_dfp_bonus(s16 dfp_bonus) {
    data1.data_u16[3] = dfp_bonus;
    bswap_16(&this->data1.data_u16[3]);
}

s16 TItemData::get_dfp_bonus(void *data) {
    s16 value = *(s16 *)((u8 *)data + 6);
    bswap_16((u16 *)&value);
    return value;
}

void TItemData::set_evp_bonus(s16 evp_bonus) {
    data1.data_u16[4] = evp_bonus;
    bswap_16(&this->data1.data_u16[4]);
}

s16 TItemData::get_evp_bonus(void *data) {
    s16 value = *(s16 *)((u8 *)data + 8);
    bswap_16((u16 *)&value);
    return value;
}

void TItemData::set_unit_modifier(s16 modifier) {
    data1.data_u16[3] = modifier;
    bswap_16(&this->data1.data_u16[3]);
}

s16 TItemData::get_unit_modifier(void *data) {
    s16 value = *(s16 *)((u8 *)data + 6);
    bswap_16((u16 *)&value);
    return value;
}

s32 TItemData::lookup_item_def() {
    return is_item_stackable(data1.data_u8[0], data1.data_u8[1]);
}
}

s32 TItemData::get_max_stack_size() {
    if (lookup_item_def() != 0) {
        if (((u8)this->data1.data_u8[0] == ITEM_TYPE_TOOL) && ((u8)this->data1.data_u8[1] == TOOL_GROUP_PHOTON)) {
            return 99;
        }
        return 10;
    }
    return 1;
}

void TItemData::register_drop() {
    register_item_drop(this);
}

u8 TItemData::get_max_grind() {
    WeaponParams *weapon;

    weapon = (WeaponParams *)lookup_item_pmt_record(data1.data_u8);
    if (weapon != NULL) {
        return weapon->max_grind;
    }
    return 0U;
}

void TItemData::encode_for_network() {}

void TItemData::decode_from_network() {}

s32 TItemData::is_custom_name_srank() {
    u8 kind;
    if (data1.data_u8[0] == ITEM_TYPE_WEAPON) {
        kind = data1.data_u8[1];
        if ((kind >= 0x70U) && (kind <= 0x88U)) {
            return 1;
        }
        if ((kind >= 0xA5U) && (kind <= 0xA9U)) {
            return 1;
        }
    }
    return 0;
}

void TItemData::pack_three_colors(u8 *in) {
    s32 i;
    if (in != 0) {
        for (i = 0; i != 3; i++) {
            s8 a = char_to_letter_index((s8)in[(i * 3) + 0]);
            s8 b = char_to_letter_index((s8)in[(i * 3) + 1]);
            s8 c = char_to_letter_index((s8)in[(i * 3) + 2]);
            u32 v = c | (((a << 1) << 9) | (b << 5));
            u8 *o = &data1.data_u8[i * 2];
            a = ((u8)(v >> 8)) | 0x80;
            o[6] = a;
            o[7] = v;
        }
    }
}

void TItemData::decode_packed_name_chars(s8 *out) {
    u16 h;
    s8 *p;
    s32 i;
    if (out != 0) {
        p = out;
        i = 0;
        do {
            u8 *q = &data1.data_u8[i * 2];
            u8 hi = q[6] & 0xFFFFFFFFFFFFFFFFu;
            u8 lo = q[7];
            h = lo | ((hi << 8) & 0x7F00);
            p[0] = letter_index_to_char((h >> 10) & 0x3F);
            p[1] = letter_index_to_char((h >> 5) & 0x1F);
            p[2] = letter_index_to_char(h & 0x1F);
            i++;
            p += 3;
        } while (i != 3);
    }
}

s8 TItemData::char_to_letter_index(s8 c) {
    s8 r = 0;
    if (c >= 'a' && c <= 'z') {
        r = c - 0x60;
    } else if (c >= 'A' && c <= 'Z') {
        r = c - 0x40;
    }
    return r;
}

s8 TItemData::letter_index_to_char(s8 index) {
    return (index != 0) ? (s8)(index + 64) : (s8)0;
}

void init_srank_weapon_item(TItemData *item_data, const char *name, u8 group) {
    s8 custom_name[10];
    item_data->init();
    if ((name != NULL) && (((group >= 0x70U) && (group <= 0x88U)) || ((group >= 0xA5U) && (group <= 0xA9U)))) {
        item_data->data1.data_u8[0] = ITEM_TYPE_WEAPON;
        item_data->data1.data_u8[1] = group;
        item_data->data1.data_u8[2] = 0;
        memset(custom_name, 0, sizeof(custom_name));
        custom_name[0] = 65;
        strncpy((char *)&custom_name[1], name, 8);
        item_data->pack_three_colors((u8 *)custom_name);
    }
}

int TItemData::isValidGroundDrop() {
    u8 category;
    u8 group;
    if (find_item_by_id(id) == 0U) {
        category = data1.data_u8[0];
        switch ((s32)category) {
        case ITEM_TYPE_TOOL:
        case ITEM_TYPE_WEAPON:
            if (lookup_item_pmt_record(data1.data_u8) == NULL)
                return 0;
            break;
        case ITEM_TYPE_ARMOR:
            group = data1.data_u8[1];
            if ((group == 0) && (group >= 4U))
                return 0;
            break;
        case ITEM_TYPE_MAG:
            return 1;
        case ITEM_TYPE_MESETA:
            if ((s32)data2.data_u32 == 0)
                return 0;
            break;
        default:
            return 0;
        }
        return 1;
    } else
        return 0;
}

s32 get_item_icon_index(const TItemData *item) {
    u8 v;
    if (item->data1.data_u8[0] == ITEM_TYPE_WEAPON) {
        ItemIconIndexTable t = item_icon_index_by_category_table;
        if ((v = item->data1.data_u8[1]) < WEAPON_GROUP_COUNT) {
            v = get_weapon_class_motion_type(v);
        }
        if (v < ARRAY_COUNT(t.w)) {
            return t.w[v];
        }
    }
    return 0;
}

extern "C" {

void TItemData::unpack_from_item(ObjectSetData *set) {
    MagStats mag;
    u8 item_kind;

    if (set != NULL) {
        init();
        this->data1.data_u8[0] = (u8)(((u32)set->set_params[0] >> 24U) & 0xF);
        this->data1.data_u8[1] = (u8)((u32)set->set_params[0] >> 16U);
        item_kind = this->data1.data_u8[0];
        if ((item_kind == ITEM_TYPE_WEAPON) || (item_kind == ITEM_TYPE_ARMOR)) {
            this->data1.data_u8[1] = (u8)(this->data1.data_u8[1] + 1);
        }
        this->data1.data_u8[2] = (u8)((u32)set->set_params[0] >> 8U);
        switch ((s32)(this->data1.data_u8[0])) {
        case ITEM_TYPE_WEAPON:
            this->data1.data_u8[6] = (u8)((u32)set->set_params[1] >> 8U);
            this->data1.data_u8[7] = (u8)set->set_params[1];
            this->data1.data_u8[8] = (u8)((u32)set->set_params[2] >> 24U);
            this->data1.data_u8[9] = (u8)((u32)set->set_params[2] >> 16U);
            this->data1.data_u8[10] = (u8)((u32)set->set_params[2] >> 8U);
            this->data1.data_u8[11] = (u8)set->set_params[2];
            this->data1.data_u8[3] = (u8)((u32)set->set_params[1] >> 24U);
            this->data1.data_u8[4] = (u8)set->set_params[0];
            return;
        case ITEM_TYPE_TOOL:
            if ((u8)this->data1.data_u8[1] == TOOL_GROUP_TECHNIQUE_DISK) {
                this->data1.data_u8[4] = (u8)set->set_params[0];
            }
            set_stack_count(1);
            return;
        case ITEM_TYPE_MESETA:
            this->data2.data_u32 = (s32)(((u32)set->set_params[1] >> 16U) * 10);
            return;
        case ITEM_TYPE_ARMOR:
            this->data1.data_u8[5] = (u8)set->set_params[0];
            this->data1.data_u8[3] = (u8)((u32)set->set_params[1] >> 24U);
            this->data1.data_u8[4] = (u8)((u32)set->set_params[1] >> 16U);
            return;
        case ITEM_TYPE_MAG:
            mag.init();
            serialize_mag(&mag);
            break;
        }
    }
}

void TItemData::convert_from_version(s32) {}

s32 TItemData::get_name_style() {
    return 0;
}

void TItemData::bswap() {
    bswap_32(&data2.data_u32);
    bswap_32(&id);
}

s32 TItemData::is_usable() {
    u8 kind;

    if (!is_custom_name_srank()) {
        kind = data1.data_u8[0];
        if ((kind != ITEM_TYPE_MAG) && (kind != ITEM_TYPE_MESETA) && (data1.data_u8[10] & 0x80)) {
            return 1;
        }
    }
    return 0;
}

u16 TItemData::get_packed_value() {
    if (is_usable()) {
        return (u16)(((this->data1.data_u8[10] << 8) & 0x7F00) | this->data1.data_u8[11]);
    }
    return 0U;
}

void TItemData::set_packed_value(u16 kill_count) {
    this->data1.data_u8[10] = (u8)(kill_count >> 8U);
    this->data1.data_u8[11] = kill_count;
    this->data1.data_u8[10] = (u8)(this->data1.data_u8[10] | 0x80);
}

f32 TItemData::calc_clock_bonus(TObjPlayer *player) {
    f32 bonus = 0.0f;
    switch (data1.data_u8[1]) {
    case WEAPON_GROUP_MORNING_GLORY:
        bonus = (f32)(get_internet_beat() / 4);
        break;
    }
    return bonus;
}

s32 TItemData::is_wrapped() {
    switch (data1.data_u8[0]) {
    case ITEM_TYPE_WEAPON:
    case ITEM_TYPE_ARMOR:
        return ((data1.data_u8[4] & 0x40) - 0x40) == 0;
    case ITEM_TYPE_TOOL:
        if (lookup_item_def() != 0) {
            return 0;
        }
        return ((data1.data_u8[3] & 0x40) - 0x40) == 0;
    case ITEM_TYPE_MAG:
        return ((data2.data_u8[2] & 0x40) - 0x40) == 0;
    default:
        return 0;
    }
}

void TItemData::set_wrapped() {
    switch (data1.data_u8[0]) {
    case ITEM_TYPE_WEAPON:
    case ITEM_TYPE_ARMOR:
        data1.data_u8[4] |= item_wrapped_flag;
        break;
    case ITEM_TYPE_TOOL:
        if (lookup_item_def() == 0) {
            data1.data_u8[3] |= item_wrapped_flag;
        }
        break;
    case ITEM_TYPE_MAG:
        data2.data_u8[2] |= item_wrapped_flag;
        break;
    }
}

#pragma push
#pragma fp_contract on

void TItemData::add_weapon_stat_bonuses(TObjPlayer *player, AttackParams *attack, ActorParamBlock *params,
                                        EquipStatBonus *stats, EquipHpTpBonus *hp_tp) {
    s32 hi;
    s32 i;
    WeaponParams *parm;
    f32 mult = get_set_bonus_multiplier(player);
    f32 add = calc_clock_bonus(player);
    parm = (WeaponParams *)lookup_item_pmt_record(data1.data_u8);
    if (parm != 0) {
        if (attack != 0) {
            s16 grind = ((u8)(hi = data1.data_s8[3])) * 2;
            s32 lo = FUSED_MUL_ADD(mult, ((f32)(parm->atp_min + grind)), add);
            hi = FUSED_MUL_ADD(mult, ((f32)(parm->atp_max + grind)), add);
            attack->add_atp_min(lo);
            attack->add_atp_max(hi);
            attack->add_ata(parm->ata * 10);
            for (i = 0; i != 3; i++) {
                if (data1.data_u8[6 + (i * 2)] == 5) {
                    attack->add_ata(data1.data_s8[7 + (i * 2)] * 10);
                }
            }
        }
        if (stats != 0) {
            stats->mst += parm->mst;
        }
    }
}

#pragma pop

void TItemData::add_armor_stat_contribution(TObjPlayer *player, AttackParams *attack, ActorParamBlock *params,
                                            EquipStatBonus *stats, EquipHpTpBonus *hp_tp) {
    s32 dfpBonus;
    ArmorPmtEntry *parm;
    f32 mult = get_set_bonus_multiplier(player);
    f32 add = calc_clock_bonus(player);
    parm = (ArmorPmtEntry *)lookup_item_pmt_record(data1.data_u8);
    if (parm != 0) {
        dfpBonus = ((s32(*)(void *))TItemData::get_dfp_bonus)(this);
        s16 evpBonus = get_evp_bonus(data1.data_u8);
        s32 dfp = (s32)__fmadds(parm->dfp, mult, add);
        if (params != 0) {
            params->add_evp((s16)(parm->evp + evpBonus));
            params->add_dfp(dfp + dfpBonus);
            params->add_efr(parm->efr);
            params->add_eic(parm->eic);
            params->add_eth(parm->eth);
            params->add_elt(parm->elt);
            params->add_edk(parm->edk);
        }
    }
}

void TItemData::add_shield_stat_contribution(TObjPlayer *player, AttackParams *attack, ActorParamBlock *params,
                                             EquipStatBonus *stats, EquipHpTpBonus *hp_tp) {
    s32 b06;
    ShieldPmtEntry *parm;
    f32 mult = get_set_bonus_multiplier(player);
    f32 add = calc_clock_bonus(player);
    parm = (ShieldPmtEntry *)lookup_item_pmt_record(data1.data_u8);
    if (parm != 0) {
        b06 = ((s32(*)(void *))TItemData::get_dfp_bonus)(this);
        s32 b08 = ((s32(*)(void *))TItemData::get_evp_bonus)(this);
        s32 v = (s32)__fmadds(parm->evp, mult, add);
        if (params != 0) {
            params->add_evp((s16)(v + b08));
            params->add_dfp(parm->dfp + b06);
            params->add_efr(parm->efr);
            params->add_eic(parm->eic);
            params->add_eth(parm->eth);
            params->add_elt(parm->elt);
            params->add_edk(parm->edk);
        }
    }
}

void TItemData::apply_unit_stat_bonus(TObjPlayer *player, AttackParams *attack, ActorParamBlock *params,
                                      EquipStatBonus *stats, EquipHpTpBonus *hp_tp) {
    UnitPmtEntry *parm;
    s32 kind;
    s16 amount;
    parm = (UnitPmtEntry *)lookup_item_pmt_record(data1.data_u8);
    if (parm != NULL && stats != NULL && params != NULL) {
        kind = parm->stat;
        amount = parm->stat_amount + get_unit_modifier(data1.data_u8);
        switch (kind) {
        case UNIT_EFFECT_ATP:
            stats->atp += amount;
            break;
        case UNIT_EFFECT_MST:
            stats->mst += amount;
            break;
        case UNIT_EFFECT_ATA:
            stats->ata += amount * 10;
            break;
        case UNIT_EFFECT_EVP:
            stats->evp += amount;
            break;
        case UNIT_EFFECT_HP:
            if (hp_tp != NULL) {
                hp_tp->hp += amount;
            }
            break;
        case UNIT_EFFECT_TP:
            if (hp_tp != NULL) {
                hp_tp->tp += amount;
            }
            break;
        case UNIT_EFFECT_DFP:
            stats->dfp += amount;
            break;
        case UNIT_EFFECT_LCK:
            stats->lck += amount;
            break;
        case UNIT_EFFECT_ALL_STATS:
            stats->atp += amount;
            stats->mst += amount;
            stats->ata += amount;
            stats->evp += amount;
            stats->dfp += amount;
            stats->lck += amount;
            break;
        case UNIT_EFFECT_EFR:
            params->add_efr(amount);
            break;
        case UNIT_EFFECT_EIC:
            params->add_eic(amount);
            break;
        case UNIT_EFFECT_ETH:
            params->add_eth(amount);
            break;
        case UNIT_EFFECT_ELT:
            params->add_elt(amount);
            break;
        case UNIT_EFFECT_EDK:
            params->add_edk(amount);
            break;
        case UNIT_EFFECT_ALL_RESISTS:
            params->add_efr(amount);
            params->add_eic(amount);
            params->add_eth(amount);
            params->add_elt(amount);
            params->add_edk(amount);
            break;
        }
    }
}

void TItemData::add_mag_stat_bonuses(TObjPlayer *player, AttackParams *attack, ActorParamBlock *params,
                                     EquipStatBonus *stats, EquipHpTpBonus *hp_tp) {
    MagStats mag;

    mag.init();
    deserialize_mag(&mag);
    if (stats != NULL && stats != NULL) {
        stats->atp += (s16)(mag_stat_bonus_scale[0] * (f32)mag.get_pow_level());
        stats->ata += (s16)(mag_stat_bonus_scale[1] * (f32)(mag.get_dex_level() * 10));
        stats->dfp += (s16)(mag_stat_bonus_scale[2] * (f32)mag.get_def_level());
        stats->mst += (s16)(mag_stat_bonus_scale[3] * (f32)mag.get_mind_level());
    }
}

void TItemData::apply_bonuses(TObjPlayer *player, AttackParams *attack, ActorParamBlock *params, EquipStatBonus *stats,
                              EquipHpTpBonus *hp_tp) {
    ItemStatBoost *boost;
    u8 type = data1.data_u8[0];
    switch (type) {
    case ITEM_TYPE_WEAPON:
    case ITEM_TYPE_ARMOR:
        boost = get_item_stat_boost_record(type, data1.data_u8[1], data1.data_u8[2]);
        if (boost != NULL && attack != NULL && params != NULL && stats != NULL)
            switch (boost->stat) {
            case ITEM_STAT_BOOST_ATP:
                attack->add_atp_min(boost->amount);
                attack->add_atp_max(boost->amount);
                break;
            case ITEM_STAT_BOOST_ATA:
                attack->add_ata(boost->amount * 10);
                break;
            case ITEM_STAT_BOOST_EVP:
                params->add_evp(boost->amount);
                break;
            case ITEM_STAT_BOOST_DFP:
                params->add_dfp(boost->amount);
                break;
            case ITEM_STAT_BOOST_MST:
                stats->mst += boost->amount;
                break;
            case ITEM_STAT_BOOST_HP:
                stats->hp += boost->amount;
                break;
            case ITEM_STAT_BOOST_LCK:
                stats->lck += boost->amount;
                break;
            case ITEM_STAT_BOOST_ALL:
                attack->add_atp_min(boost->amount);
                attack->add_atp_max(boost->amount);
                attack->add_ata(boost->amount * 10);
                params->add_evp(boost->amount);
                params->add_dfp(boost->amount);
                stats->mst += boost->amount;
                stats->lck += boost->amount;
                break;
            case ITEM_STAT_LOWER_ATP:
                attack->sub_atp_min(boost->amount);
                attack->sub_atp_max(boost->amount);
                break;
            case ITEM_STAT_LOWER_ATA:
                attack->sub_ata(boost->amount * 10);
                break;
            case ITEM_STAT_LOWER_EVP:
                params->sub_evp(boost->amount);
                break;
            case ITEM_STAT_LOWER_DFP:
                params->sub_dfp(boost->amount);
                break;
            case ITEM_STAT_LOWER_MST:
                stats->mst -= boost->amount;
                break;
            case ITEM_STAT_LOWER_HP:
                stats->hp -= boost->amount;
                break;
            case ITEM_STAT_LOWER_LCK:
                stats->lck -= boost->amount;
                break;
            case ITEM_STAT_LOWER_ALL:
                attack->sub_atp_min(boost->amount);
                attack->sub_atp_max(boost->amount);
                attack->sub_ata(boost->amount * 10);
                params->sub_evp(boost->amount);
                params->sub_dfp(boost->amount);
                stats->mst -= boost->amount;
                stats->lck -= boost->amount;
                break;
            }
        break;
    }
}

#pragma push
#pragma opt_common_subs off

void TItemData::apply_custom_shield_bonus(TObjPlayer *player, AttackParams *attack, ActorParamBlock *params,
                                          EquipStatBonus *stats, EquipHpTpBonus *hp_tp) {
    if (data1.data_u8[0] == ITEM_TYPE_ARMOR && data1.data_u8[1] == ARMOR_GROUP_SHIELD) {
        u8 id = data1.data_u8[2];
        if (id >= 0x53 && id <= 0x82) {
            s32 count = TObjPlayer::count_nearby_players_with_shield(player->get_entity_id(), data1.data_u8);
            u8 kind = (data1.data_u8[2] - 0x53) % RING_SHIELD_BONUS_COUNT;
            s16 bonus_per_player[RING_SHIELD_BONUS_COUNT] = { 0, 50, 25, 25, 100, 50, 50, 10 };
            s16 amount = count * bonus_per_player[kind];
            switch (kind) {
            case RING_SHIELD_BONUS_DFP:
                params->add_dfp(amount);
                break;
            case RING_SHIELD_BONUS_EVP:
                params->add_evp(amount);
                break;
            case RING_SHIELD_BONUS_LCK:
                stats->lck += amount;
                break;
            case RING_SHIELD_BONUS_ATA:
                attack->add_ata(amount);
                break;
            case RING_SHIELD_BONUS_ATP:
                attack->add_atp_min(amount);
                attack->add_atp_max(amount);
                break;
            case RING_SHIELD_BONUS_MST:
                stats->mst += amount;
                break;
            case RING_SHIELD_BONUS_RESISTANCES:
                params->add_efr(amount);
                params->add_eic(amount);
                params->add_eth(amount);
                params->add_edk(amount);
                params->add_elt(amount);
                break;
            }
        }
    }
}

#pragma pop

s32 TItemData::get_type_nibble() {
    switch (data1.data_u8[0]) {
    case ITEM_TYPE_WEAPON:
        return data1.data_u8[5] & 0xF;
    case ITEM_TYPE_ARMOR:
        return data1.data_u8[4] & 0xF;
    case ITEM_TYPE_TOOL:
        return data1.data_u8[3] & 0xF;
    default:
    case ITEM_TYPE_MAG:
        return 0;
    }
}

void TItemData::set_present_color(s8 box_color) {
    switch (data1.data_u8[0]) {
    case ITEM_TYPE_WEAPON:
        data1.data_u8[5] = (u8)(data1.data_u8[5] | (box_color & 0xF));
        return;
    case ITEM_TYPE_ARMOR:
        data1.data_u8[4] = (u8)(data1.data_u8[4] | (box_color & 0xF));
        return;
    case ITEM_TYPE_TOOL:
        data1.data_u8[3] = (u8)(data1.data_u8[3] | (box_color & 0xF));
        return;
    case ITEM_TYPE_MAG:
        return;
    }
}
}
