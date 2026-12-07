#ifndef PSO_PLAYER_PLAYERTRAPCOUNTS_H
#define PSO_PLAYER_PLAYERTRAPCOUNTS_H

#include "types.h"

// A player's sonar uses left in a battle (0..99, set from the battle rules,
// used up when the sonar task starts).
class PlayerSonarStock {
public:
    s32 count;

    PlayerSonarStock();

    s32 consume(s32 amount);
    s32 get_count();
    void set_count(s32 count);
};

// The kinds of trap a player places (TOMineTrap picks its attack by it), in the order of the action palette's
// trap entries.
enum trap_kind {
    TRAP_KIND_FIRE = 0,    // "Fire trap": ATTACK_KIND_FIRE damage
    TRAP_KIND_FREEZE = 1,  // "Freeze trap": ATTACK_KIND_ICE
    TRAP_KIND_SLOW = 2,    // "Slo-mo trap": ATTACK_KIND_SLOW
    TRAP_KIND_CONFUSE = 3, // "Confusion trap": ATTACK_KIND_CONFUSE
    TRAP_KIND_COUNT = 4,
};

// A player's trap stock, one count per trap kind (0..20).
class PlayerTrapCounts {
public:
    s8 counts[TRAP_KIND_COUNT];

    // Nonzero when no trap of this kind is left.
    s32 is_empty(s32 kind);
    void clear();
    s32 is_full(s32 level, s8 char_class);
    void refill(s32 level, s8 char_class);
    s32 consume(s32 amount, s32 kind);
    s8 get_count(s32 kind);
    void set_count(s8 count, s32 kind);
    PlayerTrapCounts();
};

// Only the android classes (HUcast, RAcast, RAcaseal, HUcaseal) carry traps;
// their stock grows with level and is capped at 20.
s8 calc_trap_capacity(s32 level, s8 char_class, s32 kind);

#endif
