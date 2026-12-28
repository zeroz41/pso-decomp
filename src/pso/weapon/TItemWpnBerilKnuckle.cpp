#include "types.h"
#include "pso/weapon/TItemWeapon.h"
#include "pso/weapon/TItemWpnBerilKnuckle.h"
#include "pso/item/TItem.h"
#include <ginja/AngleLookup.h>
#include "pso/system/task/TMainTask.h"
#include "pso/system/task/TObject.h"
#include "pso/system/AsyncFileRead.h"
#include "AngleUnits.h"

TItemWpnBerilKnuckle::~TItemWpnBerilKnuckle() {}

TItem *create_s_berills_hands_weapon(TItemData *item) {
    if (item != NULL) {
        return new TItemWpnBerilKnuckle(tl_05, item);
    }
    return NULL;
}

TItemWpnBerilKnuckle::TItemWpnBerilKnuckle(TObject *parent, TItemData *item) : TItemWeapon(parent, item) {
    set_weapon_flags(WEAPON_FLAG_NO_DEFAULT_MODEL_DRAW);
    if (get_item_index() == 1) {
        set_weapon_flags(WEAPON_FLAG_DEFERRED_DRAW);
    }
    charge_ticks = 5;
    sway_offset = 0;
    sway_angle = 0;
}

void TItemWpnBerilKnuckle::transform_model_node() {
    s32 player_list;
    if (charge_ticks == 0) {
        player_list = get_model_node_counter();
        begin_particle_tev();
        load_projection_tex(DEGREES_TO_ANGLE * (f32)(sway_offset + player_list * 3));
    }
}

void TItemWpnBerilKnuckle::update_weapon() {
    if (charge_ticks > 0) {
        if (get_item_index() == 1) {
            charge_ticks--;
            if (charge_ticks == 0) {
                set_weapon_flags(WEAPON_FLAG_DEFERRED_DRAW);
            }
        }
    } else {
        sway_angle += ANGLE_DEGREES(1);
        sway_offset = 182.0f * sin_table_lookup(sway_angle);
    }
}

void TItemWpnBerilKnuckle::draw_held_model() {
    NJS_OBJECT *model = item_model;
    draw_weapon_model();
    item_model = second_model;
    draw_weapon_at_joint(35);
    item_model = model;
}

void TItemWpnBerilKnuckle::emit_marker_effects() {
    charge_ticks = 5;
    clear_weapon_flags(WEAPON_FLAG_DEFERRED_DRAW);
}
