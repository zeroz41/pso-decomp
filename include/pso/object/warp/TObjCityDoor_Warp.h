#ifndef PSO_OBJECT_WARP_TOBJCITYDOOR_WARP_H
#define PSO_OBJECT_WARP_TOBJCITYDOOR_WARP_H

#include "types.h"
#include "pso/object/city/TObjCityDoorBase.h"

struct TObjCityDoor_Warp : public TObjCityDoorBase {
    static const char *class_name;
    TObjCityDoor_Warp(TObject *parent, ObjectSetData *set);
    virtual ~TObjCityDoor_Warp();
    s32 is_rader_map_active();
    virtual void city_door_play_close_sound();
    virtual void city_door_tick_opening();
    virtual void city_door_play_open_sound();
    virtual void render();
    virtual void run_task();
    static TObjBase *create(ObjectSetData *set_data);
};

LAYOUT_ASSERT(TObjCityDoor_Warp_size, sizeof(TObjCityDoor_Warp) == 0xBC);
#endif
