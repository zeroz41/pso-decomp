#include "types.h"
#include "pso/system/task/TMainTask.h"
#include "pso/item/TItemObjStatusUp.h"
#include "pso/player/TObjPlayer.h"
#include "pso/item/item_create.h"
#include "pso/object/base/TObjAction.h"
#include "pso/object/base/TObjBase.h"
#include "pso/item/TItem.h"
#include "pso/item/ItemType.h"
#include "pso/item/TItemInline.h"

TItem *TItemObjStatusUp::create(TItemData *item) {
    if (item != NULL) {
        return new TItemObjStatusUp(tl_05, item);
    }
    return NULL;
}

TItemObjStatusUp::TItemObjStatusUp(TObject *parent, TItemData *item) : TItemObject(parent, item) {}

TItemObjStatusUp::~TItemObjStatusUp() {}

void TItemObjStatusUp::apply_use_effect() {
    switch (get_item_index()) {
    case MATERIAL_POWER:
        this->owner->add_power_material(2);
        break;
    case MATERIAL_MIND:
        if (!check_class_equip_permission(this->owner, EQUIP_CLASS_ANY_ANDROID)) {
            this->owner->add_mind_material(2);
        }
        break;
    case MATERIAL_EVADE:
        this->owner->add_evp_material(2);
        break;
    case MATERIAL_HP:
        if (calc_base_hp_bonus(owner->get_entity_id()) < 0xFA) {
            this->owner->add_hp_material(2);
        }
        break;
    case MATERIAL_TP:
        if ((calc_base_tp_bonus(owner->get_entity_id()) < 0xFA) &&
            !check_class_equip_permission(this->owner, EQUIP_CLASS_ANY_ANDROID)) {
            this->owner->add_tp_material(2);
        }
        break;
    case MATERIAL_DEF:
        this->owner->add_dfp_material(2);
        break;
    case MATERIAL_LUCK:
        this->owner->add_luck_material(2);
        break;
    }
    owner->recalc_stats();
}
