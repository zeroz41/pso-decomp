#ifndef PSO_PLAYER_PLAYERTECHNIQUESTATELEVELS_H
#define PSO_PLAYER_PLAYERTECHNIQUESTATELEVELS_H

#include "types.h"
#include "pso/player/PlayerClassFlags.h"

class PlayerTechniqueState;

f32 get_class_technique_boost(s8 cls, s16 technique);
u8 get_class_technique_cap(s8 cls, s16 technique);
void init_class_technique_caps(PlayerTechniqueState *techs, s8 cls);
s32 is_valid_technique_slot(u8 slot);
// True when the technique level is unset (0xFF) or within the class's cap for that technique.
bool is_slot_within_limit(s8 cls, s16 tech, u8 level);

#endif
