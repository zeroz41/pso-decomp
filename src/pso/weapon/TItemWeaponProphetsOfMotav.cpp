#include "types.h"
#include "pso/weapon/TItemWeapon.h"
#include "pso/weapon/TItemWeaponProphetsOfMotav.h"
#include "pso/player/TObjPlayer.h"
#include "pso/technique/TTecJelin.h"
#include "pso/technique/TTecZarua.h"
#include "pso/system/task/TMainTask.h"
#include "pso/effect/item/TItemEffCane.h"

TItem *TItemWpnMagicBook::create(TItemData *item) {
    if (item != NULL) {
        return new TItemWpnMagicBook(tl_05, item);
    }
    return NULL;
}

TItemWpnMagicBook::TItemWpnMagicBook(TObject *parent, TItemData *item) : TItemWeapon(parent, item) {
    set_weapon_flags(WEAPON_FLAG_SPECIAL_AS_HEAVY | WEAPON_FLAG_NO_DEFAULT_ATTACK);
    set_technique_roll_range(2);
}

TItemWpnMagicBook::~TItemWpnMagicBook() {}

void TItemWpnMagicBook::emit_marker_effects() {
    if (get_attack_stage() == 0) {
        TItemEffCane::spawn_pair(tl_05, this, 2, 1);
    }
    if (is_special_attack()) {
        if (get_tp() == 0) {
            TTecJelin::create(owner, &owner->position, &owner->position, 4);
        } else {
            TTecZarua::create_instance(owner, &owner->position, &owner->position, 4);
        }
        roll_technique();
        return;
    }
    update_active_game_effect();
}

void TItemWpnMagicBook::on_equipped() {
    roll_technique();
    roll_technique();
}
