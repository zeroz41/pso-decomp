#ifndef PSO_PLAYER_PLAYERATTACKKIND_H
#define PSO_PLAYER_PLAYERATTACKKIND_H

// The kind of a player's weapon attack (PlayerAttackController::attack_kind and queued_kind; the attack palette
// entry's tag slot and the attack packets' action_type carry it).
enum player_attack_kind {
    PLAYER_ATTACK_KIND_NORMAL = 0,
    PLAYER_ATTACK_KIND_HEAVY = 1,   // knocks the target back
    PLAYER_ATTACK_KIND_SPECIAL = 2, // the weapon's special attack
    PLAYER_ATTACK_KIND_COUNT = 3,
};

#endif
