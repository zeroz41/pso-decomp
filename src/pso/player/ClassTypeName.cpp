#include "types.h"
#include "pso/player/ClassTypeName.h"
#include "pso/ui/keyboard/KeyBoardMenu.h"
#include "pso/network/TLobby.h"
#include "pso/player/PlayerClassFlags.h"
#include "pso/ui/window/TObjBagWarnWin.h"
#include "pso/system/TextGroup.h"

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
