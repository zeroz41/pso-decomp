#ifndef PSO_UI_CHARCREATE_TOBJCMHEXTILE_H
#define PSO_UI_CHARCREATE_TOBJCMHEXTILE_H

#include "types.h"
#include "pso/system/task/TObject.h"
#include "pso/system/NinjaTypes.h"

// TObjCMHexTile::state: each one ends at its state_end_frame, and the tile destroys itself after the last.
enum cm_hex_tile_state_id {
    CM_HEX_TILE_FADE_IN = 0,
    CM_HEX_TILE_HOLD = 1,
    CM_HEX_TILE_FADE_OUT = 2,
    CM_HEX_TILE_STATE_COUNT = 3,
};

class TObjCMHexTile : public TObject {
public:
    TObjCMHexTile(TObject *parent, NJS_POINT2 *pos);
    virtual ~TObjCMHexTile();
    virtual void run_task();
    virtual void render();

    s32 state;
    s32 state_end_frame[CM_HEX_TILE_STATE_COUNT];
    NJS_POINT2 drift_offset;
    NJS_POINT2 offset;
    NJS_POINT2 pos;
    f32 scale_rate;
    f32 scale;
    f32 alpha;
    s32 frame;
};

LAYOUT_ASSERT(TObjCMHexTile_size, sizeof(TObjCMHexTile) == 0x54);

void *create_TObjCMHexTile(NJS_POINT2 *pos);

void create_hex_tile_grid(void);

#endif
