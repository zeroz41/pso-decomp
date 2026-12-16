#ifndef PSO_OBJECT_CITY_TOBJCITYSEASONEVENTCTRL_H
#define PSO_OBJECT_CITY_TOBJCITYSEASONEVENTCTRL_H

#include "types.h"

struct BmlResource;
struct NJS_TEXLIST;
struct NJS_OBJECT;
struct StripBufferPair;

// Pioneer 2's seasonal decorations: which seasons the lobby event theme turns on, and the active season's models and
// textures, loaded with the city floor. An empty base of the season objects: the decorations, the board and the
// firework controller.
class TObjCitySeasonEventCtrl {
public:
    static int flags[6];
    static BmlResource *resources[6];
    static NJS_TEXLIST *texlists[6];
    static s32 active_season; // the first enabled season, or -1
    static StripBufferPair *strips;
    static BmlResource *board_resource;
    static NJS_OBJECT *board_model;
    static NJS_OBJECT *board_pillar_model;
    static NJS_TEXLIST *board_texlist;
    static StripBufferPair *board_strips;

    static void load_resources();
    static void free_resources();
    static void clear_flags();
    static void disable_all();
    static void enable_for_event_theme();
    static s32 is_enabled(s32 season);
    static s32 is_active();
    static BmlResource *get_resource(s32 season);
    static NJS_TEXLIST *get_texlist(s32 season);
};

#endif
