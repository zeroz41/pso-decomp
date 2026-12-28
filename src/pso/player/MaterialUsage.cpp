#include "types.h"
#include "pso/player/MaterialUsage.h"
#include "ArrayCount.h"
#include "pso/player/PlayerClassFlags.h"
#include "pso/player/MaterialUsageInline.h"

u8 MaterialUsage::get_count(s32 index) {
    return counts[index];
}

void MaterialUsage::set_count(s32 index, u8 count) {
    counts[index] = count;
}

MaterialUsage::MaterialUsage() {
    s32 i;
    for (i = 0; i < ARRAY_COUNT(counts); i++) {
        counts[i] = 0;
    }
}

u8 get_material_limit_for_class(s8 class_index) {
    switch (class_index) {
    case CHAR_CLASS_HUMAR:
    case CHAR_CLASS_RAMAR:
    case CHAR_CLASS_FOMARL:
    case CHAR_CLASS_FOMAR:
    case CHAR_CLASS_RAMARL:
        return 250;
    case CHAR_CLASS_HUNEWEARL:
    case CHAR_CLASS_FONEWM:
    case CHAR_CLASS_FONEWEARL:
        return 150;
    case CHAR_CLASS_HUCAST:
    case CHAR_CLASS_RACAST:
    case CHAR_CLASS_RACASEAL:
    case CHAR_CLASS_HUCASEAL:
        return 150;
    }
    return 250;
}

u8 MaterialUsage::get_total_materials_used() {
    u8 sum = get_power_used();
    sum += get_mind_used();
    sum += get_evade_used();
    sum += get_def_used();
    sum += get_luck_used();
    return sum;
}

s32 MaterialUsage::can_use_more_materials(s8 class_index) {
    u8 t = get_total_materials_used();
    if (t >= get_material_limit_for_class(class_index)) {
        return 1;
    }
    return 0;
}

s32 MaterialUsage::try_add_item_count(s8 class_index, s32 index, u8 amount) {
    u8 total_materials_used;

    total_materials_used = get_total_materials_used();
    if ((u8)(total_materials_used + amount) > get_material_limit_for_class(class_index)) {
        return 0;
    }
    set_count(index, (u8)(amount + get_count(index)));
    return 1;
}
