#include "types.h"
#include "pso/ui/window/TWindowMainMenu.h"

// Data-only unit (.data): TWindowMainMenu1P/4P and TWindowUserSort open these tables.
// Main-menu tables (rows: item id, submenu table; MAIN_MENU_ITEM_NONE ends a table). Names inferred from their users:
// TWindowMainMenu1P::open_main_menu and TWindowMainMenu4P::open_main_menu open the *_android tables when
// TObjPlayer::is_android() holds; those lack MAIN_MENU_ITEM_TECHNIQUE.
TWindowMainMenuEntry main_menu_1p_item2_submenu[] = {
    { MAIN_MENU_ITEM_EQUIP },    { MAIN_MENU_ITEM_ITEM },  { MAIN_MENU_ITEM_MAG },  { MAIN_MENU_ITEM_TRADE },
    { MAIN_MENU_ITEM_AREA_MAP }, { MAIN_MENU_ITEM_QUEST }, { MAIN_MENU_ITEM_NONE },
};

TWindowMainMenuEntry main_menu_1p_item5_submenu[] = {
    { MAIN_MENU_ITEM_SHORTCUT },    { MAIN_MENU_ITEM_SYMBOL_CHAT },       { MAIN_MENU_ITEM_GUILD_CARD },
    { MAIN_MENU_ITEM_SIMPLE_MAIL }, { MAIN_MENU_ITEM_INFORMATION_BOARD }, { MAIN_MENU_ITEM_LOG },
    { MAIN_MENU_ITEM_NONE },
};

TWindowMainMenuEntry main_menu_1p_entries[] = {
    { MAIN_MENU_ITEM_EQUIP_AND_ITEMS, 0, main_menu_1p_item2_submenu },
    { MAIN_MENU_ITEM_ACTION_PALETTE },
    { MAIN_MENU_ITEM_TECHNIQUE },
    { MAIN_MENU_ITEM_SHORTCUTS_AND_CHAT, 0, main_menu_1p_item5_submenu },
    { MAIN_MENU_ITEM_STATUS },
    { MAIN_MENU_ITEM_OPTION },
    { MAIN_MENU_ITEM_QUIT },
    { MAIN_MENU_ITEM_NONE },
};

TWindowMainMenuEntry main_menu_1p_android_entries[] = {
    { MAIN_MENU_ITEM_EQUIP_AND_ITEMS, 0, main_menu_1p_item2_submenu },
    { MAIN_MENU_ITEM_ACTION_PALETTE },
    { MAIN_MENU_ITEM_SHORTCUTS_AND_CHAT, 0, main_menu_1p_item5_submenu },
    { MAIN_MENU_ITEM_STATUS },
    { MAIN_MENU_ITEM_OPTION },
    { MAIN_MENU_ITEM_QUIT },
    { MAIN_MENU_ITEM_NONE },
};

TWindowMainMenuEntry main_menu_4p_item2_submenu[] = {
    { MAIN_MENU_ITEM_EQUIP },
    { MAIN_MENU_ITEM_ITEM },
    { MAIN_MENU_ITEM_MAG },
    { MAIN_MENU_ITEM_NONE },
};

TWindowMainMenuEntry main_menu_4p_entries[] = {
    { MAIN_MENU_ITEM_EQUIP_AND_ITEMS, 0, main_menu_4p_item2_submenu },
    { MAIN_MENU_ITEM_ACTION_PALETTE },
    { MAIN_MENU_ITEM_TECHNIQUE },
    { MAIN_MENU_ITEM_STATUS },
    { MAIN_MENU_ITEM_OPTION },
    { MAIN_MENU_ITEM_QUIT },
    { MAIN_MENU_ITEM_NONE },
};

TWindowMainMenuEntry main_menu_4p_android_entries[] = {
    { MAIN_MENU_ITEM_EQUIP_AND_ITEMS, 0, main_menu_4p_item2_submenu },
    { MAIN_MENU_ITEM_ACTION_PALETTE },
    { MAIN_MENU_ITEM_STATUS },
    { MAIN_MENU_ITEM_OPTION },
    { MAIN_MENU_ITEM_QUIT },
    { MAIN_MENU_ITEM_NONE },
};
