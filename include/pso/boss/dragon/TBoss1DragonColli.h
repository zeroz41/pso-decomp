#ifndef PSO_BOSS_DRAGON_TBOSS1DRAGONCOLLI_H
#define PSO_BOSS_DRAGON_TBOSS1DRAGONCOLLI_H

#include "types.h"
#include "pso/system/task/TObject.h"
#include "pso/boss/dragon/TBoss1DragonColli_C.h"
#include "ArrayCount.h"

// The Dragon's three blocking sphere chains (head, body, tail).
class TBoss1DragonColli : public TObject {
public:
    TBoss1DragonColli_C *objects[3];

public:
    TBoss1DragonColli(TObject *parent);
    virtual ~TBoss1DragonColli();

public:
    TBoss1DragonColli_C *get_object(s32 index);
    void disable_blocking_bodies();
    void enable_blocking_bodies(Vec *pos, s32 angle);
    static const char *name;
};

inline TBoss1DragonColli_C *TBoss1DragonColli::get_object(s32 index) {
    return this->objects[index];
}

inline void TBoss1DragonColli::disable_blocking_bodies() {
    s32 i;
    for (i = 0; i < ARRAY_COUNT(this->objects); i++) {
        this->objects[i]->disable();
    }
}

inline void TBoss1DragonColli::enable_blocking_bodies(Vec *pos, s32 angle) {
    s32 i;
    for (i = 0; i < ARRAY_COUNT(this->objects); i++) {
        this->objects[i]->enable_at(pos, angle);
    }
}

#endif
