#ifndef PSO_BOSS_GALGRYPHON_TOBJBOSS5FLOORGRASS_H
#define PSO_BOSS_GALGRYPHON_TOBJBOSS5FLOORGRASS_H
#include "pso/system/task/TObject.h"
#include "types.h"
#include "pso/boss/galgryphon/TObjBoss5Common.h"

class TObjBoss5FloorGrass : public TObject, public TObjBoss5Common {
public:
    TObjBoss5FloorGrass(TObject *parent);
    virtual ~TObjBoss5FloorGrass();
    virtual void run_task();
    virtual void render();

public:
    static TObjBoss5FloorGrass *create();
    static const char *name;
};

#endif
