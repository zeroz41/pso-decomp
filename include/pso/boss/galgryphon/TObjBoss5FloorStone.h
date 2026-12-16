#ifndef PSO_BOSS_GALGRYPHON_TOBJBOSS5FLOORSTONE_H
#define PSO_BOSS_GALGRYPHON_TOBJBOSS5FLOORSTONE_H
#include "pso/system/task/TObject.h"
#include "types.h"
#include "pso/boss/galgryphon/TObjBoss5Common.h"

struct NJS_TEXLIST;
struct NJS_OBJECT;
struct Vec;
struct DragonAttackParams;

class TObjBoss5FloorStone : public TObject, public TObjBoss5Common {
public:
    TObjBoss5FloorStone(TObject *parent);
    virtual ~TObjBoss5FloorStone();
    virtual void run_task();
    virtual void render();

public:
    static TObjBoss5FloorStone *create();
    void trigger_switches_in_range(const Vec *pos, const DragonAttackParams *params);
    static const char *name;
};

#endif
