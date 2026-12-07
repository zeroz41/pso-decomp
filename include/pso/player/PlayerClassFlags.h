#ifndef PSO_PLAYER_PLAYER_CLASS_FLAGS_H
#define PSO_PLAYER_PLAYER_CLASS_FLAGS_H

#include "types.h"

enum player_class_flags {
    CLASS_FLAG_MALE = 0x01,
    CLASS_FLAG_FEMALE = 0x02,
    CLASS_FLAG_HUMAN = 0x04,
    CLASS_FLAG_NEWMAN = 0x08,
    CLASS_FLAG_ANDROID = 0x10,
    CLASS_FLAG_HUNTER = 0x20,
    CLASS_FLAG_RANGER = 0x40,
    CLASS_FLAG_FORCE = 0x80,
    CLASS_FLAG_TYPE_MASK = CLASS_FLAG_HUNTER | CLASS_FLAG_RANGER | CLASS_FLAG_FORCE
};

enum player_class_type { CLASS_TYPE_HUNTER = 0, CLASS_TYPE_RANGER = 1, CLASS_TYPE_FORCE = 2, CLASS_TYPE_NONE = 3 };

enum player_race { RACE_HUMAN = 0, RACE_NEWMAN = 1, RACE_ANDROID = 2, RACE_NONE = 3 };

enum player_gender { GENDER_MALE = 0, GENDER_FEMALE = 1, GENDER_NONE = 2 };

// A character's class: the order of the class name list (creation_class_names) and of player_class_trait_table.
enum player_class_id {
    CHAR_CLASS_HUMAR = 0,
    CHAR_CLASS_HUNEWEARL = 1,
    CHAR_CLASS_HUCAST = 2,
    CHAR_CLASS_RAMAR = 3,
    CHAR_CLASS_RACAST = 4,
    CHAR_CLASS_RACASEAL = 5,
    CHAR_CLASS_FOMARL = 6,
    CHAR_CLASS_FONEWM = 7,
    CHAR_CLASS_FONEWEARL = 8,
    CHAR_CLASS_HUCASEAL = 9,
    CHAR_CLASS_FOMAR = 10,
    CHAR_CLASS_RAMARL = 11,
    CHAR_CLASS_COUNT = 12,
    // Shown as "???" (the last entry of creation_class_names): a hidden class on the creation screen, or a guild
    // card made from a short mail.
    CHAR_CLASS_UNKNOWN = 12,
};

// cls, or 0 when it is not a character class.
s8 clamp_class_index(s8 cls);

#endif
