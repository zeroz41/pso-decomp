#ifndef PSO_UI_COUNTERTEXTLOOKUP_H
#define PSO_UI_COUNTERTEXTLOOKUP_H

#include "types.h"

// The string groups of the counter text file (TextShopEnglish.rel and its translations):
// get_quest_list_text(group, index) reads one of them.
enum shop_text_group_id {
    SHOP_TEXT_GROUP_SHOPS = 0,
    SHOP_TEXT_GROUP_HUNTERS_GUILD = 1,
    SHOP_TEXT_GROUP_CHALLENGE_COUNTER = 2,
    SHOP_TEXT_GROUP_DUEL_COUNTER = 3,
    // Groups 4 to 13: the tekker's texts, one group per section ID.
    SHOP_TEXT_GROUP_TEKKER = 4,
    SHOP_TEXT_GROUP_OFFLINE_QUESTS = 14,
    SHOP_TEXT_GROUP_CHALLENGE_STAGES = 15,
    SHOP_TEXT_GROUP_BATTLE_STAGES = 16,
};

// Strings of SHOP_TEXT_GROUP_SHOPS: get_shop_text(id).
enum shop_text_id {
    SHOP_TEXT_YES = 0,
    SHOP_TEXT_NO = 1,
    SHOP_TEXT_MESETA = 2,
    SHOP_TEXT_ITEM = 3,
    SHOP_TEXT_BUY = 4,
    SHOP_TEXT_BUY_CANCEL = 5,
    SHOP_TEXT_SELL = 6,
    SHOP_TEXT_SELL_CANCEL = 7,
    SHOP_TEXT_DEPOSIT = 8,
    SHOP_TEXT_TAKE = 9,
    SHOP_TEXT_DELETE = 10,
    SHOP_TEXT_MEDICAL_CENTER = 30,
    SHOP_TEXT_ARMS_SHOP = 38,
    SHOP_TEXT_GUARDS_SHOP = 42,
    SHOP_TEXT_TOOLS_SHOP = 45,
    SHOP_TEXT_CHECK_ROOM = 48,
};

// Strings of each tekker group (SHOP_TEXT_GROUP_TEKKER + section ID): get_appraisal_text(id).
enum tekker_text_id {
    TEKKER_TEXT_TITLE = 0,
    TEKKER_TEXT_WELCOME = 1,
    TEKKER_TEXT_NO_UNKNOWN_ITEMS = 2,
    TEKKER_TEXT_FEE_CONFIRM = 3,
    TEKKER_TEXT_CHANGE_ITEM = 4,
    TEKKER_TEXT_NOT_ENOUGH_MESETA = 5,
    TEKKER_TEXT_EXAMINING = 6,
    TEKKER_TEXT_RESULT = 7,
    TEKKER_TEXT_ACCEPT_RESULT = 8,
    TEKKER_TEXT_PAY_ANYWAY = 9,
    TEKKER_TEXT_PAID_ANYWAY = 10,
    TEKKER_TEXT_ANYTHING_ELSE = 11,
    TEKKER_TEXT_EQUIP_NOW = 12,
    TEKKER_TEXT_GOODBYE = 13,
};

const char *get_appraisal_text(s32 index);
const char *get_guild_text(s32 index);
const char *get_quest_list_text(s32 group, s32 index);
const char *get_shop_text(s32 index);

// The client's own slot when the screen is split, else slot 0.
u16 get_client_split_screen_slot(u16 client);
void free_singleton();
void create_named_lobby_object();

#endif
