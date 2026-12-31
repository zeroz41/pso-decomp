#ifndef PSO_UI_WINDOW_TWINDOWSNAPSHOT_H
#define PSO_UI_WINDOW_TWINDOWSNAPSHOT_H

#include "types.h"
struct NJS_POINT2;
#include "pso/ui/window/TWindowBase.h"
#include "pso/system/TRelChunk.h"
#include "pso/ui/window/WindowLayoutRecord.h"

struct TWindowSnapShot : public TWindowBase {
    TWindowSnapShot(const NJS_POINT2 *position);
    virtual ~TWindowSnapShot();
    static const char *class_name;
    virtual void render();
    u8 result_flags; // bit 0 closed by the player (is_done), bit 1 no valid snapshot
    void play_open_sound();
    int is_done();
    virtual void run_task();
    u8 pad_61[0x3];
};

LAYOUT_ASSERT(TWindowSnapShot_size, sizeof(TWindowSnapShot) == 0x64);

#include "pso/player/PlayerMotionArchive.h"

// window_snapshot_layout_entries, the layout table window_snapshot_layout points at
// (a sprite part and a text line).
struct SnapShotWindowLayout {
    u32 cols;
    u32 rows;
    SpritePartLayoutRecord rec_0;
    TextLayoutRecord rec_1;
};

inline int TWindowSnapShot::is_done() {
    return result_flags & 0x1;
}

#endif
