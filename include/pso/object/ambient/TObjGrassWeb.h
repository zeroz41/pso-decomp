#ifndef PSO_OBJECT_AMBIENT_TOBJGRASSWEB_H
#define PSO_OBJECT_AMBIENT_TOBJGRASSWEB_H

#include "types.h"
#include "pso/object/base/TObjMotion.h"

// The web a TObjGrass spits at its target (TObjGrass::update_web_attack); it
// applies its effect to the player it hit, then waits out a timer.
struct TObjGrassWeb : public TObjBase {
    // The web's states, named after the handlers run_task calls for them (STATE_DONE destroys it).
    enum state_id {
        STATE_APPLY_TO_PLAYER = 0,
        STATE_HOLD = 1,
        STATE_DONE = 2,
    };

    TObjGrassWeb(TObject *parent, TObjCollidable *target);
    virtual ~TObjGrassWeb();
    virtual void run_task();
    virtual void render();
    u32 state; // state_id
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
