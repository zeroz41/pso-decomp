#ifndef PSO_ENEMY_TOBJENEDF2BRINGERRING_H
#define PSO_ENEMY_TOBJENEDF2BRINGERRING_H
#include "types.h"
#include "pso/system/task/TObject.h"
#include <ginja/TrailStrip.h>
#include <dolphin/mtx/GeoTypes.h>

// The ring's states (state).
enum TObjEneDf2BringerRing_state {
    BRINGER_RING_STATE_GROW = 0,     // the radius grows to max_radius
    BRINGER_RING_STATE_FADE_OUT = 1, // the alpha falls to 0, then the ring is destroyed
};

// The Bringer's expanding ring: radius grows from 10 to max_radius, then the ring fades out.
// Drawn as two 6-vertex strips of (outer, inner) pairs.
class TObjEneDf2BringerRing : public TObject {
public:
    TObjEneDf2BringerRing(TObject *parent, const Vec *pos, f32 max_radius);
    virtual ~TObjEneDf2BringerRing();
    virtual void run_task();
    virtual void render();
    void update_vertex_colors();    // the color table rotated by frame, alpha in the top byte
    void update_vertex_positions(); // (outer, inner) pairs at radius +-3 along the direction table
    TObjEneDf2BringerRing_state state;
    Vec position;
    f32 alpha;
    s32 frame; // 0..11, rotates the color table
    s32 angle;
    f32 radius;
    f32 max_radius;
    TrailStripVertex vertices[12];
};

LAYOUT_ASSERT(TObjEneDf2BringerRing_size, sizeof(TObjEneDf2BringerRing) == 0x100);

#endif
