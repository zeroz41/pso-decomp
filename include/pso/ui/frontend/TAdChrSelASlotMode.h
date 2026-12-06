#ifndef PSO_UI_FRONTEND_TADCHRSELASLOTMODE_H
#define PSO_UI_FRONTEND_TADCHRSELASLOTMODE_H

// Which character plates the slot A window (TAdChrSelASlotGC) creates and lays out.
enum TAdChrSelASlotGC_mode {
    CHR_SEL_A_SLOT_MODE_PLATE_A = 0,        // plate_a alone: the single-player character select
    CHR_SEL_A_SLOT_MODE_PLATES_A_AND_B = 1, // plate_a left, plate_b right: the multi-player character select
    CHR_SEL_A_SLOT_MODE_PLATE_B = 2,        // plate_b alone at the left, beside the slot B window
};

#endif
