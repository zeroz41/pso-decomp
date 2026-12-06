#ifndef PSO_OBJECT_TRAP_TOMINEDISP_H
#define PSO_OBJECT_TRAP_TOMINEDISP_H

#include "types.h"
#include "pso/object/base/TObjMotion.h"
#include "pso/system/NinjaTypes.h"

// TOMineDisp::state values: HIDDEN until its player can see traps near the mine, then VISIBLE (drawn and offered to
// the lock-on cursor).
enum TOMineDisp_state {
    MINE_DISP_STATE_HIDDEN = 0,
    MINE_DISP_STATE_VISIBLE = 2,
};

// One mine's view for one player (spawn_disp_objects makes one per view);
// its parent is the mine it draws.
struct TOMineDisp : public TObjBase {
    TOMineDisp(TObject *parent, u16 client);
    virtual ~TOMineDisp();
    virtual void render();
    virtual void run_task();
    // Whether this is player `id`'s view of the mine and the mine is not visible to that player yet.
    s32 matches_id(u16 id);
    u32 pad_90;
    NJS_ARGB color; // the constant material colour render draws it with
    s32 state;      // a TOMineDisp_state
    u16 client_id;
    u8 pad_AA[0x2];
};

extern const char *mine_disp_name;

LAYOUT_ASSERT(TOMineDisp_size, sizeof(TOMineDisp) == 0xAC);
#endif
