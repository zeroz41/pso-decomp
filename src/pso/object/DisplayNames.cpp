#include "pso/system/TLanguage.h"
#include "types.h"
#include "pso/ui/keyboard/KeyBoardMenu.h"
#include "pso/object/DisplayNames.h"
#include "pso/object/TObjLuker.h"
#include "pso/ui/TLevelSelect.h"
#include "pso/map/FloorArea.h"
#include "pso/system/Difficulty.h"
#include "pso/system/TextGroup.h"
#include "pso/enemy/EnemyRtIndex.h"
#include "pso/player/ClassTypeName.h"
#include "pso/network/TLobby.h"
#include "pso/player/PlayerClassFlags.h"
#include "pso/ui/window/TObjBagWarnWin.h"

// Section ID names, indexed by a character's section id (TObjCMName, TAdPlyStatusGC).
const char *luker_stat_entry_ptr_table[] = {
    "VIRIDIA", "GREENILL", "SKYLY",      "BLUEFULL", "PURPLENUM", "PINKAL",
    "REDRIA",  "ORAN",     "YELLOWBOZE", "WHITILL",  "???????",   0,
};

// Text ids (TEXT_GROUP_FLOOR_NAMES) of the floor destination names, by floor area.
const s32 floor_destination_text_id_table[AREA_COUNT] = {
    0x23, 0x00, 0x01, 0x02, 0x03, 0x04, 0x05, 0x06, 0x07, 0x08, 0x09, 0x0A, 0x0B, 0x0C, 0x0D, 0x24, 0x0E, 0x0F,
    0x10, 0x11, 0x12, 0x13, 0x14, 0x15, 0x16, 0x17, 0x18, 0x19, 0x1A, 0x1B, 0x1C, 0x1D, 0x1E, 0x1F, 0x20, 0x21,
};

const char *enemy_name_for_rt_index(s32 rt_index) {
    s32 index = rt_index;
    if (index < 0) {
        index = RT_INDEX_UNKNOWN;
    }
    if (index >= RT_INDEX_COUNT) {
        index = RT_INDEX_UNKNOWN;
    }
    if (game_difficulty_selection >= DIFFICULTY_ULTIMATE) {
        return text_language_group_table[TEXT_GROUP_ULTIMATE_ENEMY_NAMES][index];
    }
    return text_language_group_table[TEXT_GROUP_ENEMY_NAMES][index];
}

const char *get_section_id_name(int section_id) {
    return luker_stat_entry_ptr_table[section_id];
}

const char *get_floor_destination_name(u32 area) {
    // On Ultimate the Dragon's floor is named like Dark Falz's: "????".
    if ((area == AREA_DRAGON) && (game_difficulty_selection >= DIFFICULTY_ULTIMATE)) {
        area = AREA_DARK_FALZ;
    }
    return get_localized_text_entry(TEXT_GROUP_FLOOR_NAMES, floor_destination_text_id_table[area]);
}

const char *select_main_menu_item_10(s32 id) {
    return get_localized_text_entry(TEXT_GROUP_MENU, id);
}

const char *get_class_type_name(s32 class_flags) {
    if (class_flags & CLASS_FLAG_HUNTER) {
        return get_message_text(TEXT_GAME_MESSAGES_HUNTER);
    }
    if (class_flags & CLASS_FLAG_RANGER) {
        return get_message_text(TEXT_GAME_MESSAGES_RANGER);
    }
    if (class_flags & CLASS_FLAG_FORCE) {
        return get_message_text(TEXT_GAME_MESSAGES_FORCE);
    }
    return 0;
}
