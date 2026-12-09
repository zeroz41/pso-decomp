#ifndef PSO_ENEMY_DELDEPTH_TOBJENEDELDEPTHBOMB_H
#define PSO_ENEMY_DELDEPTH_TOBJENEDELDEPTHBOMB_H

#include "types.h"
#include "pso/object/base/TObjAction.h"

struct TObjEneDelDepthBomb : public TObjAction {
    TObjEneDelDepthBomb(struct TObjEneDelDepth *parent, TObjAction *source, const Vec *position, s32 level);
    virtual ~TObjEneDelDepthBomb();
    virtual void render();
    virtual void run_task();
    s32 render_check_stub();
    static TObjEneDelDepthBomb *create(struct TObjEneDelDepth *parent, TObjAction *source, const Vec *position,
                                       s32 level);

    Vec velocity;
    f32 groundHeight;
    f32 distance;
    TObjAction *source;
    s32 age;
    s32 techniqueLevel;
    f32 speed;
};

LAYOUT_ASSERT(TObjEneDelDepthBomb_size, sizeof(TObjEneDelDepthBomb) == 0x358);

#endif
