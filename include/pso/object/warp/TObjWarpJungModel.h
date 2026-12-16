#ifndef PSO_OBJECT_WARP_TOBJWARPJUNGMODEL_H
#define PSO_OBJECT_WARP_TOBJWARPJUNGMODEL_H

#include "types.h"

struct BmlResource;
struct NJS_MOTION;
struct NJS_TEXLIST;
struct GinjaModel;

// The jungle warp's beam archive (bm_obj_warp_jung.bml), loaded per floor, and the beam models and texture entries
// load_resources picks out of it. An empty base of the two jungle warps.
class TObjWarpJungModel {
public:
    static BmlResource *model_archive;
    static NJS_MOTION *beam_motion;
    static NJS_TEXLIST *texture_list;
    static s32 last_scroll_tick; // actor_frame_tick of the last UV scroll
    static GinjaModel *beam_uv_model;
    static s32 beam_red_tex_entry;  // texture entry "ts064_beam_aka"
    static s32 beam_blue_tex_entry; // texture entry "ts064_beam_ao"
    static s32 nakalight_tex_entry; // texture entry "ts032_warp_nakalight"
    static GinjaModel *beam_models[6];
    static void free_resources();
    static void load_resources();
};

#endif
