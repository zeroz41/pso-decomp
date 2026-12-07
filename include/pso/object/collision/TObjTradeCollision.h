#ifndef PSO_OBJECT_COLLISION_TOBJTRADECOLLISION_H
#define PSO_OBJECT_COLLISION_TOBJTRADECOLLISION_H

#include "types.h"
#include "pso/object/base/TObjMotion.h"

struct TObjTradeCollision : public TObjCollidable {
    TObjTradeCollision(TObject *parent, ObjectSetData *set_data);
    virtual ~TObjTradeCollision();
    s32 is_player_outside_trade_radius(u32 client);
    virtual void run_task();
    virtual void render();
    f32 trade_radius; // the scale along x: how close a player has to be
    static TObjBase *create(ObjectSetData *set_data);
};

LAYOUT_ASSERT(TObjTradeCollision_size, sizeof(TObjTradeCollision) == 0xB0);

#endif
