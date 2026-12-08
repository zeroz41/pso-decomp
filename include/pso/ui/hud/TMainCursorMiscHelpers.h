#ifndef PSO_UI_HUD_TMAINCURSORMISCHELPERS_H
#define PSO_UI_HUD_TMAINCURSORMISCHELPERS_H

#ifndef TMAINCURSOR_CPP
#error "TMainCursorMiscHelpers.h holds definitions of TMainCursor.cpp; include it only there"
#endif

// TCameraCtrl::get_mode, PhotonBlastGauge::get_blast_level, get_empty_action_entry and clear_marker_color;
// TMainCursor.cpp includes this before TMainCursor's constructor.

int TCameraCtrl::get_mode() {
    return fixed_npc_camera_active;
}

u8 PhotonBlastGauge::get_blast_level(s16 blast) {
    return blast_levels[blast];
}

int get_empty_action_entry(void) {
    return -1;
}

void clear_marker_color(MarkerColor *marker) {
    marker->color.b = cursor_float_zero;
    marker->color.g = cursor_float_zero;
    marker->color.r = cursor_float_zero;
    marker->color.a = cursor_float_zero;
}

#endif
