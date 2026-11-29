#ifndef PSO_UI_CHARCREATE_CREATIONMOTION_H
#define PSO_UI_CHARCREATE_CREATIONMOTION_H

#include "types.h"

struct CharacterAppearanceFields;

// The motion group of the character being made. Its callers pass the character; the group is read from
// creation_player_character.
s32 creation_motion_group(CharacterAppearanceFields *character);


#endif
