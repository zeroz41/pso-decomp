#ifndef PSO_NPC_TARGETPLAYERLOOKUP_H
#define PSO_NPC_TARGETPLAYERLOOKUP_H

#include "types.h"

class TObjColli;

// The actor in hit actor slot `id` (TObjPlayer::get_hit_actor), or 0 when that
// slot holds no valid, active actor.
TObjColli *get_valid_target_player(int id);

// The entity with id `id` (find_entity_by_id), or NULL when there is none or it
// is not valid and active.
TObjColli *find_active_entity_by_id(u16 id);

#endif
