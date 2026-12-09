#ifndef PSO_OBJECT_BASE_ATTACKKIND_H
#define PSO_OBJECT_BASE_ATTACKKIND_H

// What a hit does to its target (DirectAttackPayload::kind, as TObjAction::receive_direct_attack
// handles it). The status-effect values are also the StatusEffect::type of the effect they add.
enum attack_kind_id {
    ATTACK_KIND_PHYSICAL = 0, // plain damage, no element
    ATTACK_KIND_FIRE = 1,     // Foie, Gifoie, Rafoie
    ATTACK_KIND_ICE = 2,      // Gibarta, Rabarta: may freeze; the freeze status
    ATTACK_KIND_THUNDER = 3,  // Zonde, Gizonde, Razonde: may shock; the shock status
    ATTACK_KIND_LIGHT = 4,    // Grants
    ATTACK_KIND_DARK = 5,     // Megid: instant death against dark resistance
    ATTACK_KIND_HEAL = 6,     // Resta
    ATTACK_KIND_ANTI = 7,     // Anti: clears ailments
    ATTACK_KIND_REVIVE = 8,   // Reverser
    ATTACK_KIND_SHIFTA = 9,
    ATTACK_KIND_DEBAND = 10,
    ATTACK_KIND_JELLEN = 11,
    ATTACK_KIND_ZALURE = 12,
    ATTACK_KIND_RYUKER = 14,
    ATTACK_KIND_POISON = 15,
    ATTACK_KIND_PARALYSIS = 16,
    ATTACK_KIND_SLOW = 17,
    ATTACK_KIND_CONFUSE = 18,
    ATTACK_KIND_ICE_NO_FREEZE = 19, // Barta: ice damage without the freeze chance
    ATTACK_KIND_ACTION_HOLD = 20,
    ATTACK_KIND_FIXED_DAMAGE = 21, // the power is the damage, no stats or resistance
};

#endif
