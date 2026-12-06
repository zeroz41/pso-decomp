#ifndef PSO_OBJECT_AMBIENT_TOBJGRASSWEB_H
#define PSO_OBJECT_AMBIENT_TOBJGRASSWEB_H

#include "types.h"
#include "pso/object/base/TObjMotion.h"

// The web's states, named after the handlers run_task calls for them (GRASS_WEB_DONE destroys it).
enum TObjGrassWeb_state {
    GRASS_WEB_APPLY_TO_PLAYER = 0,
    GRASS_WEB_HOLD = 1,
    GRASS_WEB_DONE = 2,
};

// The web a TObjGrass spits at its target (TObjGrass::update_web_attack); it
// applies its effect to the player it hit, then waits out a timer.
struct TObjGrassWeb : public TObjBase {
    TObjGrassWeb(TObject *parent, TObjCollidable *target);
    virtual ~TObjGrassWeb();
    virtual void run_task();
    virtual void render();
    u32 state; // TObjGrassWeb_state
    u8 _pad94[0x10];
    u16 target_id; // entity id of the player it holds
    void queue_destruction();
    void apply_to_player();
    // Plays the area's web sound and counts set_params[0] down to the end of the hold.
    void update_hold();
    u8 pad_A6[0x2];
};

LAYOUT_ASSERT(TObjGrassWeb_size, sizeof(TObjGrassWeb) == 0xA8);
#endif
