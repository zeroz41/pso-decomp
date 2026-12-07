#include "types.h"
#include "pso/object/collision/TObjTradeCollision.h"
#include "pso/network/TradeSession.h"
#include "pso/object/base/TObjMotion.h"

#include "pso/player/TObjPlayer.h"
#include "pso/system/task/TObject.h"
#include "pso/system/task/TMainTask.h"

const char *trade_collision_name = "TObjTradeCollision";

TObjBase *TObjTradeCollision::create(ObjectSetData *set_data) {
    TObjBase *o = new TObjTradeCollision(tl_05, set_data);
    return o;
}

TObjTradeCollision::TObjTradeCollision(TObject *parent, ObjectSetData *set_data) : TObjCollidable(parent) {
    m_name = trade_collision_name;
    apply_object_set_data(set_data);
    trade_radius = this->scale.x;
    disallow_rendering();
}

TObjTradeCollision::~TObjTradeCollision() {}

void TObjTradeCollision::run_task() {
    s32 i;
    i = 0;
    do {
        if (is_player_outside_trade_radius(i)) {
            set_trade_range_bit(i);
        } else {
            clear_trade_range_bit(i);
        }
        i += 1;
    } while (i < 4);
}

void TObjTradeCollision::render() {}
