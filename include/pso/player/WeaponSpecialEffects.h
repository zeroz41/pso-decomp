#ifndef PSO_PLAYER_WEAPONSPECIALEFFECTS_H
#define PSO_PLAYER_WEAPONSPECIALEFFECTS_H

#include "types.h"
#include <dolphin/mtx/GeoTypes.h>

class TObjAction;
class TObjBase;

// One lightning strike of a weapon special: where it starts, its direction and length.
struct WeaponSpecialStrike {
    Vec pos;
    Vec dir;
    f32 len;
};

// Runs the special of the weapon `attacker` holds: phase 0 on the attacker, phase 1 at the hit position.
// Only the player characters (entity ids below 0xC) hold weapons; for anyone else it does nothing.
void dispatch_weapon_special_effect(TObjAction *attacker, TObjBase *target, Vec *pos, s32 phase);

#endif
