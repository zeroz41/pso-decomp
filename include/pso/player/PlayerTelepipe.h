#ifndef PSO_PLAYER_PLAYERTELEPIPE_H
#define PSO_PLAYER_PLAYERTELEPIPE_H

#include <stddef.h>
#include "types.h"
#include "pso/macros.h"
#include "pso/network/protocol/protocol_types.h"
#include "pso/system/data/FlagWord.h"

// The player's own telepipe: where it stands, as the 6x70 record carries it, and the client
// whose telepipe the player is travelling through.
struct PlayerTelepipe {
    TelepipeState state;
    FlagWord travel_owner;  // set on entering a pipe, NO_ENTITY_ID once consume_telepipe_arrival used it

    PlayerTelepipe &operator=(PlayerTelepipe &src);
    // No telepipe: owner NO_ENTITY_ID, floor 0, at the origin.
    PlayerTelepipe();
    s32 is_placed();  // a telepipe is open (floor set)
    void bswap();
};

LAYOUT_ASSERT(PlayerTelepipeTravelOwnerOffset, offsetof(PlayerTelepipe, travel_owner) == 0x18);
LAYOUT_ASSERT(PlayerTelepipeSize, sizeof(PlayerTelepipe) == 0x1C);

#endif
