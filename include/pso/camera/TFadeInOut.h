#ifndef PSO_CAMERA_TFADEINOUT_H
#define PSO_CAMERA_TFADEINOUT_H

#include "types.h"
#include <dolphin/mtx.h>
#include "pso/render/TFadeBase.h"

// Outside split screen, fades an object out while the camera is farther than
// fade_distance from it (color.a runs from 0, opaque, down to -1, gone),
// and draws it with its own constant material colour. The laser fences and
// the containers keep one as a member.
class TFadeInOut : public TFadeBase {
public:
    TFadeInOut();
    virtual ~TFadeInOut();
    virtual void begin_fade_render();
    virtual void end_fade_render();
    // Picks the fade direction from the camera distance; FALSE once the
    // object has faded out completely.
    s32 update_visibility(const Vec *pos);
    // TRUE while partly faded (never in split screen).
    s32 is_translucent();
    s32 is_visible();
    void step_fade();
    void reset();
    void set_fade_distance(f32 distance);

    s32 fade_out; // 0 fades in, 1 fades out
    f32 fade_distance;
};

LAYOUT_ASSERT(TFadeInOutSize, sizeof(TFadeInOut) == 0x20);

inline void TFadeInOut::set_fade_distance(f32 distance) {
    fade_distance = distance;
}

#endif
