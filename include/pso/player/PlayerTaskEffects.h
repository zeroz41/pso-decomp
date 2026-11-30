#ifndef PSO_PLAYER_PLAYERTASKEFFECTS_H
#define PSO_PLAYER_PLAYERTASKEFFECTS_H

#include "types.h"
#include <dolphin/mtx/GeoTypes.h>
#include "pso/object/base/EntityId.h"

// Where a player appears on the next floor when an override is set (CLIENT_SLOT_COUNT slots,
// one per client id).
struct ArrivalOverride {
    s32 active;
    s32 heading;
    Vec pos;

    // Clears the override: inactive, heading 0, at the origin.
    ArrivalOverride();
    Vec *get_pos();
    s32 get_heading();
    void set_active(s32 v);
    s32 get_active();
};

extern ArrivalOverride player_arrival_overrides[CLIENT_SLOT_COUNT];

// Overrides where player `slot` appears on the next floor: at `pos`, facing `heading`.
void set_arrival_override_pos(u16 slot, s32 heading, const Vec *pos);

// Overrides where player `slot` appears on the next floor: at (x, y, z),
// facing `heading`.
void set_arrival_override_coords(u16 slot, s32 heading, f32 x, f32 y, f32 z);

struct TObjPlayer;

// Puts `pos` over `player`'s head, 1.2 body proportions above its feet: where the
// lobby marker is drawn.
void calc_marker_position(Vec *pos, TObjPlayer *player);

struct PlayerShrinkPacket;
struct PlayerRestoreSizePacket;

// 6x87 / 6x88: shrink a player, and restore a shrunken player's size.
void handle_6x87_shrink_player(const PlayerShrinkPacket *input);
void handle_6x88_restore_shrunken_player(const PlayerRestoreSizePacket *input);

#endif
