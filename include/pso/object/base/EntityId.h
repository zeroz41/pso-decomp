#ifndef PSO_OBJECT_BASE_ENTITY_ID_H
#define PSO_OBJECT_BASE_ENTITY_ID_H

// The entity id pools: ids from FIRST_PLAYER_ID up to FIRST_ENEMY_ID are
// players and the like (a player's entity id is its client id), then enemies up
// to FIRST_OBJECT_ID, objects from there. A floor's set files take the first ids
// of the enemy and object pools (advance_*_id_counter); ids handed out later
// wrap around to just after them. NO_ENTITY_ID stands for no entity or no client.
enum entity_id_pool {
    FIRST_PLAYER_ID = 0,
    FIRST_ENEMY_ID = 0x1000,
    FIRST_OBJECT_ID = 0x4000,
    NO_ENTITY_ID = 0xFFFF,
};

// Client ids (and so player entity ids) run from 0 below CLIENT_SLOT_COUNT.
enum client_slot_count { CLIENT_SLOT_COUNT = 12 };

#endif
