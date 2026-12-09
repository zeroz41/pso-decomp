#ifndef PSO_WEAPON_TITEMEFFCARTRIDGE_H
#define PSO_WEAPON_TITEMEFFCARTRIDGE_H
#include "types.h"
#include "pso/system/task/TObject.h"
#include <dolphin/mtx.h>

class TItem;

// Weapon casing ejected by the Inferno Bazooka; falls under gravity until the
// weapon is no longer equipped.
class TItemEffCartridge : public TObject {
public:
    TItemEffCartridge(TObject *parent, TItem *item, Vec *position, Vec *velocity, s32 *rotation);
    virtual ~TItemEffCartridge();
    virtual void render();
    virtual void run_task();
    s32 item_id;
    Vec velocity;
    Vec position;
    s32 rotation_x;
    s32 rotation_y;
    s32 rotation_z;
};

LAYOUT_ASSERT(TItemEffCartridge_size, sizeof(TItemEffCartridge) == 0x44);

#endif
