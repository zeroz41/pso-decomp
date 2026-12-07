#ifndef PSO_UI_FRONTEND_TADCHRSELPLAYERLAYOUTMODE_H
#define PSO_UI_FRONTEND_TADCHRSELPLAYERLAYOUTMODE_H

// Where the model stands and which character it shows (place_model_for_mode, TAdChrSelPlayerGC::STATE_LOAD). The first
// three are also the TAdPlyStatusGC window offset index.
enum TAdChrSelPlayerGC_layout_mode {
    CHR_SEL_PLAYER_LAYOUT_LOADED_SIDE = 0,   // the loaded character, right of the centre
    CHR_SEL_PLAYER_LAYOUT_ENTRY_CENTER = 1,  // the slot entry status_index, centred
    CHR_SEL_PLAYER_LAYOUT_LOADED_CENTER = 2, // the loaded character, centred
    // The confirm scene's line-up of the chosen characters; formation_index is the place in it.
    CHR_SEL_PLAYER_LAYOUT_FORMATION_OF_2 = 3, // two players
    CHR_SEL_PLAYER_LAYOUT_FORMATION_OF_3 = 4, // three players
    CHR_SEL_PLAYER_LAYOUT_FORMATION_OF_4 = 5, // four players, front and back alternating
};

#endif
