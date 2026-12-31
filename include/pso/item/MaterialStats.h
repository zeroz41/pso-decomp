#ifndef PSO_ITEM_MATERIALSTATS_H
#define PSO_ITEM_MATERIALSTATS_H

#include "types.h"

#include "pso/system/TLanguage.h"
#include "pso/system/TextGroup.h"

inline const char *get_item_description_text(s32 name) {
    return text_language_group_table[TEXT_GROUP_ITEM_DESCRIPTIONS][name];
}

inline const char *get_text_collection(s32 index) {
    return text_language_group_table[TEXT_GROUP_ITEM_NAMES][index];
}

#endif
