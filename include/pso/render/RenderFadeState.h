#ifndef PSO_RENDER_RENDERFADESTATE_H
#define PSO_RENDER_RENDERFADESTATE_H

#include "pso/render/TFadeBase.h"

class TCloseUpAlpha : public TFadeBase {
public:
    TCloseUpAlpha();
    virtual ~TCloseUpAlpha();
    virtual void set_flags_and_apply_damage_color();
    void activate_and_dispatch();
    // Fades out while position is closer than 28 to the camera, back in otherwise; nonzero while faded.
    s32 updateFromCamera(const Vec *position);
    s32 isFading() const;
    void restore();
    void fadeOut();
    void update();
    void update_fast();
    s32 restoring;
};

#include <stddef.h>
LAYOUT_ASSERT(TCloseUpAlpha_color, offsetof(TCloseUpAlpha, color) == 0);
LAYOUT_ASSERT(TCloseUpAlpha_restoring, offsetof(TCloseUpAlpha, restoring) == 0x18);
LAYOUT_ASSERT(TCloseUpAlpha_size, sizeof(TCloseUpAlpha) == 0x1C);

#endif
