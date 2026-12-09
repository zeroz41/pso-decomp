#ifndef PSO_OBJECT_CITY_TOBJCITY_SEASON_SONICADV2_H
#define PSO_OBJECT_CITY_TOBJCITY_SEASON_SONICADV2_H

#include "types.h"
#include "pso/object/city/TObjCity_Season_Base.h"

struct TObjCity_Season_SonicAdv2 : public TObjCity_Season_Base {
    static const char *class_name;
    TObjCity_Season_SonicAdv2(TObject *parent, ObjectSetData *set_data);
    virtual ~TObjCity_Season_SonicAdv2();
    virtual void debug_draw_model_index();
    // set_params[0] clamped to 0..3: the model and motion drawn (debug label
    // "<- MDL IDX").
    s32 get_model_variant();
    virtual void render();
    virtual void run_task();
    static TObjBase *create(ObjectSetData *set_data);
};

LAYOUT_ASSERT(TObjCity_Season_SonicAdv2_size, sizeof(TObjCity_Season_SonicAdv2) == 0xB4);
#endif
