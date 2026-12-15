#ifndef PSO_OBJECT_CITY_TOBJCITY_SEASON_BASE_H
#define PSO_OBJECT_CITY_TOBJCITY_SEASON_BASE_H
#include "types.h"
#include "pso/object/city/TObjCitySeasonEventCtrl.h"
#include "pso/object/base/TObjMotion.h"

struct BmlResource;

// Common base of the seasonal city decorations (EasterEgg, ValentineHeart,
// XmasTree, 21_21, SonicAdv2); its vtable follows theirs in CitySeason's .data.
class TObjCity_Season_Base : public TObjColli, public TObjCitySeasonEventCtrl {
public:
    TObjCity_Season_Base(TObject *parent, ObjectSetData *set_data, s32 kind, f32 radius);
    virtual ~TObjCity_Season_Base();
    // The decoration's model resource (TObjCitySeasonEventCtrl::resources[model_index]).
    BmlResource *get_anim_frame();
    s32 advance_anim_time(s32 motion, f32 step);
    // Index into city_season_easter_egg_model_table: each derived constructor
    // passes its own constant, get_anim_frame reads the entry (name inferred).
    s32 model_index;
    // advance_anim_time steps it and wraps it at the motion's last frame; the
    // renders draw the motion at it.
    f32 anim_time;
};

#endif
