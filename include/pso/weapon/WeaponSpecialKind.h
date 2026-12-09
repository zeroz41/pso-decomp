#ifndef PSO_WEAPON_WEAPONSPECIALKIND_H
#define PSO_WEAPON_WEAPONSPECIALKIND_H

// The effect of a weapon special (TObjAction::special_kind, from the weapon's special via
// get_weapon_special_type_amount), as TObjAction::receive_weapon_special_attack applies it.
// The comments give each kind's special names, in the order of the item text (TextEnglish 460-499).
enum weapon_special_kind {
    WEAPON_SPECIAL_NONE = 0,
    WEAPON_SPECIAL_HP_DRAIN = 1,       // Draw, Drain, Fill, Gush
    WEAPON_SPECIAL_TP_DRAIN = 2,       // Heart, Mind, Soul, Geist
    WEAPON_SPECIAL_EXP_DRAIN = 3,      // Master's, Lord's, King's
    WEAPON_SPECIAL_CHARGE = 4,         // costs 200 meseta for a stronger hit
    WEAPON_SPECIAL_SPIRIT = 5,         // costs a fifth of the TP for a stronger hit
    WEAPON_SPECIAL_BERSERK = 6,        // costs a quarter of the HP for a stronger hit
    WEAPON_SPECIAL_FREEZE = 7,         // Ice, Frost, Freeze, Blizzard
    WEAPON_SPECIAL_PARALYSIS = 8,      // Bind, Hold, Seize, Arrest
    WEAPON_SPECIAL_FIRE = 9,           // Heat, Fire, Flame, Burning
    WEAPON_SPECIAL_THUNDER = 10,       // Shock, Thunder, Storm, Tempest
    WEAPON_SPECIAL_INSTANT_DEATH = 11, // Dim, Shadow, Dark, Hell
    WEAPON_SPECIAL_CONFUSE = 12,       // Panic, Riot, Havoc, Chaos
    WEAPON_SPECIAL_HP_CUT = 13,        // Devil's, Demon's
};

#endif
