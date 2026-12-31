#ifndef PSO_BOSS_GALGRYPHON_TOBJBOSS5FLOORGRASS_H
#define PSO_BOSS_GALGRYPHON_TOBJBOSS5FLOORGRASS_H
#include "pso/system/task/TObject.h"
#include "types.h"
#include "pso/boss/galgryphon/TObjBoss5Common.h"
#include <dolphin/mtx/GeoTypes.h>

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

struct DragonAttackParams;
struct NJS_OBJECT;

void break_floor_grass_in_range(TObject *floor_grass, const Vec *pos, const DragonAttackParams *params);
void clear_child_target_refs(NJS_OBJECT *root, NJS_OBJECT *target);
void clear_chain_flags(NJS_OBJECT *root, NJS_OBJECT *target);

#endif
