#ifndef PSO_OBJECT_CAVE_TOCAKESHOPCAVE01_H
#define PSO_OBJECT_CAVE_TOCAKESHOPCAVE01_H

#include "types.h"
#include "pso/object/base/TObjMapObject.h"

// TOCakeshopCave01::blink_state: what each light is doing.
enum TOCakeshopCave01_blink_state {
    CAKESHOP_BLINK_LIT = 0,
    CAKESHOP_BLINK_FADE_OUT = 1,
    CAKESHOP_BLINK_FADE_IN = 2,
};

struct TOCakeshopCave01 : public TObjMapObject {
    TOCakeshopCave01(ObjectSetData *set_data);
    virtual ~TOCakeshopCave01();
    void update_blink_state(s32 index);
    virtual void run_task();
    virtual void render();
    static void *create(ObjectSetData *set_data);
    static void release_static_resource();
    static void load_shared_resource();
    u8 pad_c8[4];
    f32 blink_fade[8]; // counts up while a light is lit, 0 to -1 while it is off
    u8 blink_state[8]; // TOCakeshopCave01_blink_state
};

LAYOUT_ASSERT(TOCakeshopCave01_size, sizeof(TOCakeshopCave01) == 0xF4);

#endif
