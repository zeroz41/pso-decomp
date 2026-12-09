#include "types.h"
#include "pso/npc/TargetPlayerLookup.h"
#include "pso/npc/TNpcPlayer.h"
#include "pso/player/TObjPlayer.h"
#include "pso/object/base/ActorCollision.h"

TObjColli *find_active_entity_by_id(u16 id) {
    TObjColli *entity = find_entity_by_id(id);
    if (TObjColli::is_valid_and_active(entity)) {
        return entity;
    }
    return NULL;
}

TObjColli *get_valid_target_player(int id) {
    TObjColli *player = TObjPlayer::get_hit_actor(id);
    if (TObjColli::is_valid_and_active(player)) {
        return player;
    }
    return NULL;
}
