#include "types.h"
#include "pso/system/GameModeQueries.h"
#include "pso/ui/CounterTextLookup.h"
#include "pso/system/MallocLoadFilePrc.h"
#include "pso/network/TLobby.h"
#include "pso/ui/Language.h"
#include "pso/object/base/TObjAction.h"
#include "pso/ui/city/TShopGetItemWindow.h"
#include "pso/player/SectionId.h"
#include "pso/system/scene/OfflineGameScene.h"

const char *text_shop_rel_name_table[6] = { "TextShopJapanese.rel", "TextShopEnglish.rel", "TextShopGerman.rel",
                                            "TextShopFrench.rel",   "TextShopSpanish.rel", NULL };
const char *quest_and_shop_error_text = "Error";
// Text groups of the loaded TextShop*.rel: (*shop_text_groups)[group][index] is a string.
const char ****shop_text_groups;
// Text group per section ID (shop_section_id indexes it), then per game play mode.
static const s32 appraisal_text_group_table[SECTION_ID_COUNT] = {
    SHOP_TEXT_GROUP_TEKKER,     SHOP_TEXT_GROUP_TEKKER + 1, SHOP_TEXT_GROUP_TEKKER + 2, SHOP_TEXT_GROUP_TEKKER + 3,
    SHOP_TEXT_GROUP_TEKKER + 4, SHOP_TEXT_GROUP_TEKKER + 5, SHOP_TEXT_GROUP_TEKKER + 6, SHOP_TEXT_GROUP_TEKKER + 7,
    SHOP_TEXT_GROUP_TEKKER + 8, SHOP_TEXT_GROUP_TEKKER + 9,
};
static const s32 guild_text_play_mode_table[4] = {
    SHOP_TEXT_GROUP_HUNTERS_GUILD, SHOP_TEXT_GROUP_CHALLENGE_COUNTER, SHOP_TEXT_GROUP_DUEL_COUNTER,
    0, // unused: get_game_play_mode returns at most GAME_PLAY_MODE_BATTLE
};

u16 get_client_split_screen_slot(u16 client) {
    if (is_split_screen() == 1) {
        return client;
    }
    return 0;
}

void create_named_lobby_object() {
    if ((shop_section_id < 0) || (shop_section_id > SECTION_ID_COUNT - 1)) {
        shop_section_id = 0;
    }
    shop_text_groups = static_cast<const char ****>(create_named_object(text_shop_rel_name_table[current_language]));
}

void free_singleton() {
    if (shop_text_groups != NULL) {
        free_resource_files_with_root(shop_text_groups);
        shop_text_groups = NULL;
    }
}

const char *get_shop_text(s32 index) {
    if (shop_text_groups != NULL) {
        return (*shop_text_groups)[SHOP_TEXT_GROUP_SHOPS][index];
    }
    return quest_and_shop_error_text;
}

const char *get_appraisal_text(s32 index) {
    if (shop_text_groups != NULL) {
        return (*shop_text_groups)[appraisal_text_group_table[shop_section_id]][index];
    }
    return quest_and_shop_error_text;
}

const char *get_guild_text(s32 index) {
    s32 group;
    if (shop_text_groups != NULL) {
        group = guild_text_play_mode_table[get_game_play_mode()];
        return (*shop_text_groups)[group][index];
    }
    return quest_and_shop_error_text;
}

const char *get_quest_list_text(s32 group, s32 index) {
    if (shop_text_groups != NULL) {
        return (*shop_text_groups)[group][index];
    }
    return quest_and_shop_error_text;
}
