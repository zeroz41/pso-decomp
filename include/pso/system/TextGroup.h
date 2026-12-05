#ifndef PSO_SYSTEM_TEXTGROUP_H
#define PSO_SYSTEM_TEXTGROUP_H

// The string groups of the language text file (TextEnglish.pr2 and its translations):
// text_language_group_table[group][id] and get_localized_text_entry(group, id). Most later groups hold the
// texts of one front-end screen.
enum text_group_id {
    TEXT_GROUP_ITEM_NAMES = 0,
    TEXT_GROUP_ITEM_DESCRIPTIONS = 1,
    TEXT_GROUP_ENEMY_NAMES = 2,
    TEXT_GROUP_ULTIMATE_ENEMY_NAMES = 3,
    TEXT_GROUP_TECHNIQUE_NAMES = 4,
    TEXT_GROUP_TECHNIQUE_DESCRIPTIONS = 5,
    TEXT_GROUP_HELP = 6,
    TEXT_GROUP_CLASS_NAMES = 7,
    TEXT_GROUP_PHOTON_BLAST_NAMES = 8,
    TEXT_GROUP_FLOOR_NAMES = 9,
    TEXT_GROUP_MENU = 10,          // in-game menu help, window titles, labels and option values
    TEXT_GROUP_GAME_MESSAGES = 11, // get_message_text: Meseta, class types, save, download and challenge messages
    TEXT_GROUP_CONNECTION_MESSAGES = 12,
    TEXT_GROUP_DIFFICULTY_SELECT = 13,
    TEXT_GROUP_ONLINE_MESSAGES = 14,
    TEXT_GROUP_OPTIONS = 15,
    TEXT_GROUP_BATTLE_MODE = 16,
    TEXT_GROUP_CLASS_TYPE_DESCRIPTIONS = 17,
    TEXT_GROUP_CLASS_DESCRIPTIONS = 18,
    TEXT_GROUP_SCREEN_TITLES = 19,
    TEXT_GROUP_STORY_SELECT = 20,
    TEXT_GROUP_GAME_MODE_SELECT = 21,
    TEXT_GROUP_CHARACTER_CARD_ERRORS = 22,
    TEXT_GROUP_SERIAL_ENTRY = 23,
    TEXT_GROUP_MULTI_GAME_MODE_SELECT = 24,
    TEXT_GROUP_SCROLL_WINDOW = 26,
    TEXT_GROUP_AGREEMENT = 27,
    TEXT_GROUP_SYSTEM_CARD_CHECK = 28,
    TEXT_GROUP_VIDEO_MODE = 29,
    TEXT_GROUP_SINGLE_CHARACTER_SELECT = 30,
    TEXT_GROUP_MULTI_CHARACTER_SELECT = 31,
    TEXT_GROUP_MULTI_SAVE = 32,
    TEXT_GROUP_MULTI_GAME_MODE_CHANGE = 33,
    TEXT_GROUP_NETWORK_ADAPTER_CHECK = 34,
    TEXT_GROUP_NO_DATA = 35, // one string, "no data"
    TEXT_GROUP_SNAPSHOT = 36,
    TEXT_GROUP_MULTI_CONFIRM = 37,
    TEXT_GROUP_PLAYER_STATUS = 38,
    TEXT_GROUP_SERIAL_CONFIRM = 39,
    TEXT_GROUP_CANCEL_CONFIRM = 40, // "Cancel", "Confirm"
    TEXT_GROUP_QUEST_DOWNLOAD_CARD = 41,
    TEXT_GROUP_PASSWORD_SAVE = 42,
    TEXT_GROUP_CHALLENGE_PRIZE = 43,
    TEXT_GROUP_PLUS_SAVE_NOTICE = 44,
};

// Message ids with one clear meaning, per group.
enum text_menu_id {
    TEXT_MENU_SELECT_TITLE = 29,  // "Select", the title of choice menus
    TEXT_MENU_CONFIRM_TITLE = 32, // "Confirm", the title of yes/no prompts
};

enum text_game_message_id {
    TEXT_GAME_MESSAGES_HUNTER = 3,
    TEXT_GAME_MESSAGES_RANGER = 4,
    TEXT_GAME_MESSAGES_FORCE = 5,
    TEXT_GAME_MESSAGES_CARD_FORMATTED = 107, // "The Memory Card was formatted."
    TEXT_GAME_MESSAGES_FORMAT_FAILED = 108,  // "Formatting failed."
};

enum text_battle_mode_id {
    TEXT_BATTLE_MODE_TRAP = 16,
};

enum text_cancel_confirm_id {
    TEXT_CANCEL_CONFIRM_CANCEL = 0,
    TEXT_CANCEL_CONFIRM_CONFIRM = 1,
};

#endif
