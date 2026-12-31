#include "types.h"
#include "pso/object/collision/TObjTradeCollision.h"
#include "pso/network/TradeSession.h"
#include "pso/object/base/TObjMotion.h"

#include "pso/player/TObjPlayer.h"
#include "pso/system/task/TObject.h"
#include "pso/system/task/TMainTask.h"
#include "pso/player/PlayerSlots.h"
#include "pso/object/base/TObjAction.h"
#include "pso/ui/keyboard/SystemBootInit.h"
#include "pso/render/NinjaUtil.h"
#include "pso/system/scene/TScene.h"

const char *trade_collision_name = "TObjTradeCollision";

TObjBase *TObjTradeCollision::create(ObjectSetData *set_data) {
    TObjBase *o = new TObjTradeCollision(tl_05, set_data);
    return o;
}

TObjTradeCollision::TObjTradeCollision(TObject *parent, ObjectSetData *set_data) : TObjColli(parent) {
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

s32 TObjTradeCollision::is_player_outside_trade_radius(u32 client) {
    f32 radius_sq;
    s32 player_floor;
    TObjPlayer *player;
    player = get_player_by_client_id(client);
    if (player == 0) {
        return 0;
    }
    if (get_main_phase() != MAIN_PHASE_ONLINE) {
        return 0;
    }
    player_floor = player->get_floor();
    if (player_floor != get_current_floor()) {
        return 0;
    }
    radius_sq = trade_radius * trade_radius;
    if (xz_distance_squared(&player->position, &position) < radius_sq) {
        return 0;
    }
    return 1;
}
