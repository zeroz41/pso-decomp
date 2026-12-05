#include "pso/ui/charcreate/CharacterAppearance.h"
#include "pso/ui/charcreate/CreationMotion.h"
#include "pso/ui/charcreate/CharacterCreationModels.h"
#include "pso/player/PlayerClassFlags.h"

s32 creation_motion_group(CharacterAppearanceFields *character) {
    if (creation_player_character->classFlags & CLASS_FLAG_MALE)
        return 0;
    s32 group = 1;
    if ((s32)creation_player_character->classId == CHAR_CLASS_FOMARL)
        group = 2;
    return group;
}
