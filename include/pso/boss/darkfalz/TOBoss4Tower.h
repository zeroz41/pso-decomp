#ifndef PSO_BOSS_DARKFALZ_TOBOSS4TOWER_H
#define PSO_BOSS_DARKFALZ_TOBOSS4TOWER_H

#include "types.h"
#include "pso/boss/darkfalz/TOBoss4.h"

struct TOBoss4Tower : public TOBoss4 {
    TOBoss4Tower(ObjectSetData *set_data);
    virtual ~TOBoss4Tower();
    virtual void render();
    static TObjBase *create(ObjectSetData *set_data);
    static const char *class_name;
};

LAYOUT_ASSERT(TOBoss4Tower_size, sizeof(TOBoss4Tower) == 0x98);
#endif
