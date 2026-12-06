#include "types.h"
#include "pso/system/data/pso_const_ids4.h"
#include "pso/player/TPlyDispConfig.h"
#include "pso/ui/window/ActionPaletteTag.h"
#include "ArrayCount.h"

void assign_photon_blast_palette_slot(TPlyDispConfig *palettes, s32 slot) {
    s32 ids[3] = { ACTION_PALETTE_SLOT_A, ACTION_PALETTE_SLOT_X, ACTION_PALETTE_SLOT_B };
    s32 id;
    s32 i;
    for (i = 0; i < ARRAY_COUNT(ids); i++) {
        id = ids[i];
        if (palettes->m_secondary_palette.get_tag_mode(1, id) == ACTION_PALETTE_MODE_NONE) {
            palettes->m_secondary_palette.set_tag(1, id, ACTION_PALETTE_MODE_PHOTON_BLAST, slot);
            return;
        }
    }
}

void assign_default_photon_blast_palette_slots(TPlyDispConfig *palettes) {
    s32 tbl[3] = { ACTION_PALETTE_SLOT_A, ACTION_PALETTE_SLOT_B, ACTION_PALETTE_SLOT_X };
    s32 i;
    i = 0;
    do {
        palettes->m_secondary_palette.set_tag_mode(1, tbl[i], ACTION_PALETTE_MODE_NONE);
        i++;
    } while (i < ARRAY_COUNT(tbl));
}

u8 default_setting_01(void *) {
    return 0;
}

u8 default_setting_02(void *) {
    return 0;
}

u8 default_setting_03(void *) {
    return 0;
}

u8 default_setting_04(void *) {
    return 0;
}

u8 default_setting_05(void *) {
    return 0;
}

u8 default_setting_06(void *) {
    return 0;
}

u8 default_setting_07(void *) {
    return 0;
}

u8 default_setting_08(void *) {
    return 0;
}

u8 default_setting_09(void *) {
    return 0;
}

u8 default_setting_0A(void *) {
    return 0;
}

u8 default_setting_0B(void *) {
    return 0;
}

u8 default_setting_0C(void *) {
    return 0;
}

u8 default_setting_0D(void *) {
    return 0;
}

u8 default_setting_0E(void *) {
    return 0;
}

u8 default_setting_16(void *) {
    return 0;
}

u8 default_setting_18(void *) {
    return 0;
}
