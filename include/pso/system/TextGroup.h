#ifndef PSO_SYSTEM_TEXTGROUP_H
#define PSO_SYSTEM_TEXTGROUP_H

#include "pso/system/TextMenuId.h"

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

// Message ids with one clear meaning, per group (TEXT_GROUP_MENU: TextMenuId.h).
enum text_help_id {
    TEXT_HELP_ATTACK = 19,   // the first of the three attack descriptions
    TEXT_HELP_MONOMATE = 22, // the first of the tool and trap descriptions
    TEXT_HELP_FARLLA = 39,   // the first of the photon blast descriptions
    TEXT_HELP_LV = 45,
    TEXT_HELP_REQUIRED_TP = 46,
};

enum text_floor_names_id {
    TEXT_FLOOR_NAMES_PIONEER_2 = 35,
    TEXT_FLOOR_NAMES_LOBBY = 36,
    TEXT_FLOOR_NAMES_WARP = 37,
    TEXT_FLOOR_NAMES_EPILOGUE = 38,
};

enum text_game_message_id {
    TEXT_GAME_MESSAGES_MESETA = 0,
    TEXT_GAME_MESSAGES_ITEM_QUANTITY = 1,
    TEXT_GAME_MESSAGES_DEPOSIT = 2,
    TEXT_GAME_MESSAGES_HUNTER = 3,
    TEXT_GAME_MESSAGES_RANGER = 4,
    TEXT_GAME_MESSAGES_FORCE = 5,
    // "Phantasy Star Online requires: 1 file and 10 blocks to create Guild Card File."
    TEXT_GAME_MESSAGES_SAVE_NO_SPACE = 8,
    // "Unable to save. Cannot find the Save file created during start of this game. ...", with the warning that
    // items and Meseta are lost
    TEXT_GAME_MESSAGES_SAVE_FILE_MISSING_ONLINE = 10,
    TEXT_GAME_MESSAGES_SAVE_FAILED = 11, // "Attempt to save was unsuccessful."
    TEXT_GAME_MESSAGES_SAVING = 12,      // "Saving. Do not remove the Memory Card or turn the power off."
    TEXT_GAME_MESSAGES_SAVE = 13,
    TEXT_GAME_MESSAGES_EXIT_WITHOUT_SAVING = 14,   // "Exit without Saving."
    TEXT_GAME_MESSAGES_SLOT_A = 15,                // "(SLOT A)"; id 16 has the same text
    TEXT_GAME_MESSAGES_SELECT_CHARACTER_NAME = 59, // "Select CHARACTER NAME"; "and input a name." follows
    TEXT_GAME_MESSAGES_PLEASE_WAIT = 62,
    TEXT_GAME_MESSAGES_ACCESSING_MEMORY_CARD = 63, // "Accessing the Memory Card... Please wait."
    TEXT_GAME_MESSAGES_MEMORY_CARD_OK_PROMPT = 64, // "Is this Memory Card OK?"
    TEXT_GAME_MESSAGES_DOWNLOAD_COMPLETE = 65,     // "Download complete. B Button : Return to server selection. A ..."
    TEXT_GAME_MESSAGES_HOW_TO_PLAY_DOWNLOADED_QUEST = 66, // "To play a downloaded quest, quit the game, Select ..."
    TEXT_GAME_MESSAGES_DOWNLOAD_FAILED = 67,              // "It failed in downloading. Please try again later."
    TEXT_GAME_MESSAGES_NO_DOWNLOAD_QUEST_FILE = 68,       // "No Download Quest file found."
    TEXT_GAME_MESSAGES_DOWNLOAD_NO_FREE_SPACE = 69, // "There is not enough free space or the number of files will ..."
    TEXT_GAME_MESSAGES_CHOOSE_REWARD_TYPE = 70,     // "Choose the type of reward."
    TEXT_GAME_MESSAGES_REWARD_NAME_NOTICE = 71,     // "You can put your name on this reward."
    TEXT_GAME_MESSAGES_REWARD_CONFIRM_PROMPT = 72,  // "Are you sure you want this reward?"
    TEXT_GAME_MESSAGES_CHOICE_SEARCH = 73,
    TEXT_GAME_MESSAGES_SEARCH = 74,
    TEXT_GAME_MESSAGES_TEAM_NAME = 76,
    TEXT_GAME_MESSAGES_TIMES_FAILED = 77, // "Number of times failed :"
    TEXT_GAME_MESSAGES_DEFEATED_BY = 78,  // "Defeated by %s."
    TEXT_GAME_MESSAGES_RECORDS = 79,
    TEXT_GAME_MESSAGES_CURRENT_STAGE = 80,
    TEXT_GAME_MESSAGES_NO_DATA = 81,
    TEXT_GAME_MESSAGES_ALL_STAGES_CLEARED = 82,
    TEXT_GAME_MESSAGES_STAGE = 83,
    TEXT_GAME_MESSAGES_CLEAR_TIME = 84,
    TEXT_GAME_MESSAGES_TOTAL_TIME = 85,
    TEXT_GAME_MESSAGES_NEW_RECORD = 86,
    TEXT_GAME_MESSAGES_TITLE = 87,
    TEXT_GAME_MESSAGES_RANK = 88,
    TEXT_GAME_MESSAGES_TOO_MANY_ITEMS_FOR_CHALLENGE = 89, // "You have too many items. Start Challenge mode after ..."
    TEXT_GAME_MESSAGES_TRY_AGAIN = 91,
    TEXT_GAME_MESSAGES_QUIT = 92,
    TEXT_GAME_MESSAGES_JOIN_A_CHAT = 93,
    TEXT_GAME_MESSAGES_LEADER_SELECTING_RETRY = 94, // "Your leader is selecting \"Try again / Quit.\" Please wait."
    TEXT_GAME_MESSAGES_CHALLENGE_NEEDS_OTHER_USERS = 95, // "In Challenge Mode, some stage areas require other ..."
    // the same text as TEXT_GAME_MESSAGES_DOWNLOAD_NO_FREE_SPACE in English
    TEXT_GAME_MESSAGES_DOWNLOAD_NO_FREE_SPACE_2 = 96,
    TEXT_GAME_MESSAGES_WAIT_FOR_OTHER_DOWNLOADS = 97, // "Please keep waiting till other players complete Download."
    TEXT_GAME_MESSAGES_SAVE_FILE_MISSING = 98,        // "Unable to save. Cannot find the Save file created ..."
    TEXT_GAME_MESSAGES_MEMBERS_NOT_READY = 99,        // "All of the members are not ready."
    TEXT_GAME_MESSAGES_LEADER_SELECTING_CHALLENGE_STAGE = 100, // "Leader is now selecting a Challenge Stage. ..."
    TEXT_GAME_MESSAGES_CARD_NEEDS_FORMAT = 101, // "The Memory Card is corrupt or fomatted for another market and ..."
    TEXT_GAME_MESSAGES_DOWNLOAD_QUEST_FILE_CORRUPT = 102, // "Download Quest File is corrupt and cannot be used. ..."
    TEXT_GAME_MESSAGES_AREA = 103,
    TEXT_GAME_MESSAGES_SYSTEM_MENU_OPEN = 104,                        // "Another player has the System Menu open."
    TEXT_GAME_MESSAGES_TOO_MANY_CHECK_ROOM_ITEMS_FOR_CHALLENGE = 105, // "You have too many items in Check Room. ..."
    TEXT_GAME_MESSAGES_LEADER_SELECTING_BATTLE_RULE = 106, // "Leader is now selecting a Battle rule. Please wait."
    TEXT_GAME_MESSAGES_CARD_FORMATTED = 107,               // "The Memory Card was formatted."
    TEXT_GAME_MESSAGES_FORMAT_FAILED = 108,                // "Formatting failed."
    // "One or more of the System File, Character File, and Guild Card Files in Slot A are corrupt ..."
    TEXT_GAME_MESSAGES_SAVE_FILES_CORRUPT = 109,
    // TEXT_GAME_MESSAGES_SAVE_FILE_MISSING + "Press START to exit without saving."
    TEXT_GAME_MESSAGES_SAVE_FILE_MISSING_PRESS_START = 110,
};

enum text_connection_message_id {
    TEXT_CONNECTION_MESSAGES_CONNECTING_TO_PROVIDER = 0, // "Now connecting to the provider AP."
    TEXT_CONNECTION_MESSAGES_DIALLING = 1,               // "Dialling %s"
    TEXT_CONNECTION_MESSAGES_SENDING_USER_NAME = 2,      // "Now sending user name and password."
    TEXT_CONNECTION_MESSAGES_ATTEMPT_FAILED = 3,         // "(No.001) Connection attempt failed."
    TEXT_CONNECTION_MESSAGES_CANCEL = 4,                 // "Cancel"
    TEXT_CONNECTION_MESSAGES_DISCONNECT = 5,             // "(No.002) Disconnect."
    TEXT_CONNECTION_MESSAGES_LINE_BUSY = 6,              // "(No.003) The line is busy. ..."
    TEXT_CONNECTION_MESSAGES_CONNECTING_TO_DNS = 7,      // "Connecting to the DNS server."
    TEXT_CONNECTION_MESSAGES_CHECK_WEB_MODE_SETTING = 8, // "(No.004) ... Confirm that Web Mode setting is complete."
    TEXT_CONNECTION_MESSAGES_PPP_OPEN_ERROR = 9,         // "(No.005) ... PPP open error."
    TEXT_CONNECTION_MESSAGES_NO_CARRIER = 10, // "(No.006) ... No Carrier. Please check your dial-up phone number."
    // "(No.007) Failed to connect to the server. ... check your phone line ..."
    TEXT_CONNECTION_MESSAGES_CHECK_PHONE_LINE = 11,
    TEXT_CONNECTION_MESSAGES_SERVER_CONNECT_FAILED = 12, // "(No.008) Attempt to connect to the server has failed. ..."
    TEXT_CONNECTION_MESSAGES_CHECK_MODEM_ADAPTER = 13,   // "(No.009) ... If you have a modem adapter, ..."
    TEXT_CONNECTION_MESSAGES_CHECK_BROADBAND_ADAPTER = 14, // "(No.010) ... If you have a broadband adapter, ..."
    TEXT_CONNECTION_MESSAGES_WRONG_ISP_LOGIN = 15, // "(No.012) ... The ISP User Name and/or Password ... is incorrect."
    TEXT_CONNECTION_MESSAGES_CHECK_CONNECTIONS = 16, // "(No.013) ... make sure everything is properly connected."
    TEXT_CONNECTION_MESSAGES_DNS_FAILED = 17,        // "(No.014) ... Failed to connect to DNS."
    TEXT_CONNECTION_MESSAGES_DHCP_FAILED = 18,       // "(No.015) ... Failed to retrieve IP address from DHCP."
    TEXT_CONNECTION_MESSAGES_BAD_IP_ADDRESS = 19,    // "(No.016) ... IP address is incorrect."
    TEXT_CONNECTION_MESSAGES_WELCOME = 20,           // "Connecting to the world of \"PSO\". ..."
    // "(No.017) ... check that your modem settings are setup properly."
    TEXT_CONNECTION_MESSAGES_CHECK_MODEM_SETTINGS = 21,
    // "(No.018) ... make sure that your network cable is properly connected ..."
    TEXT_CONNECTION_MESSAGES_CHECK_NETWORK_CABLE = 22,
    TEXT_CONNECTION_MESSAGES_DISCONNECTING_PHONE = 23, // "(No. 019) Disconnecting phone connection."
};

enum text_difficulty_select_id {
    TEXT_DIFFICULTY_SELECT_PROMPT = 0, // "Select a game difficulty"
    TEXT_DIFFICULTY_SELECT_NORMAL = 1, // "Normal", the guide line of the first difficulty; the others follow
};

enum text_online_messages_id {
    TEXT_ONLINE_MESSAGES_SELECT_SHIP = 0,        // "Select the SHIP you would like to join. Press the X Button to ..."
    TEXT_ONLINE_MESSAGES_SELECT_BLOCK = 1,       // "Select the BLOCK you would like to join. Press the X Button to ..."
    TEXT_ONLINE_MESSAGES_INFORMATION_WINDOW = 2, // "Information Window. You can see the updated information. ..."
    TEXT_ONLINE_MESSAGES_INFORMATION_COUNTER = 3, // "This is the Information Counter."
    TEXT_ONLINE_MESSAGES_SELECT_TEAM = 4, // "Please select a TEAM you would like to join. Press the X Button to ..."
    TEXT_ONLINE_MESSAGES_SELECT_TRANSPORT_SHIP = 6, // "Select a SHIP you'd like to get transported to"
    TEXT_ONLINE_MESSAGES_LINE_DISCONNECTED = 7,     // "(No.100) The line was disconnected. Game over. PRESS START. %s"
    TEXT_ONLINE_MESSAGES_SERVER_CONNECT_FAILED = 8, // "(No.101) Attempt to connect to the server has failed. It ..."
    TEXT_ONLINE_MESSAGES_CHECK_PROVIDER_SETTINGS = 9, // "(No.102) You could not be connected to the server. ..."
    TEXT_ONLINE_MESSAGES_LINE_BUSY = 10,              // "(No.103) Line is busy. Please try later. PRESS START."
    TEXT_ONLINE_MESSAGES_ALREADY_LOGGED_IN = 11, // "(No.104) You have already logged in. You cannot use identical ..."
    TEXT_ONLINE_MESSAGES_WRONG_PASSWORD = 13,    // "(No.106) Wrong password. Please enter password that was used ..."
    TEXT_ONLINE_MESSAGES_SERIAL_NUMBER_SUSPENDED = 14, // "(No.107) This serial number is suspended. Your login is ..."
    TEXT_ONLINE_MESSAGES_SERVER_MAINTENANCE = 15, // "(No.108) The server is currently down for maintenance. PRESS ..."
    TEXT_ONLINE_MESSAGES_PLAYER_JOINING = 16,     // "%s is joining the game. Please wait for a while."
    TEXT_ONLINE_MESSAGES_CREATE_EPISODE_1_TEAM = 17, // "Create a new EPISODE 1 TEAM."
    TEXT_ONLINE_MESSAGES_CREATE_EPISODE_2_TEAM = 18, // "Create a new EPISODE 2 TEAM."
    TEXT_ONLINE_MESSAGES_BEHAVIOR_CAUTION = 19, // "(No.109) Caution ! We have received complaints regarding your ..."
    TEXT_ONLINE_MESSAGES_BEHAVIOR_WARNING = 20, // "(No.110) Warning ! We have received complaints regarding your ..."
    TEXT_ONLINE_MESSAGES_CONNECTION_SUSPENDED = 21, // "(No.111) Your connection to the server has been suspended. ..."
    TEXT_ONLINE_MESSAGES_LICENSE_NOT_REGISTERED_112 = 22, // "(No. 112) Hunter's license is not registered under ..."
    TEXT_ONLINE_MESSAGES_LICENSE_NOT_REGISTERED_113 = 23, // "(No. 113) Hunter's license is not registered under ..."
    TEXT_ONLINE_MESSAGES_LICENSE_NOT_REGISTERED_114 = 24, // "(No. 114) Hunter's license is not registered under ..."
    TEXT_ONLINE_MESSAGES_CONNECTION_ERROR = 25,           // "(No.115) Connection Error. PRESS START."
    TEXT_ONLINE_MESSAGES_LICENSE_EXPIRED = 26,  // "(No.116) The expiration date of the HUNTERS LICENSE cuts. ..."
    TEXT_ONLINE_MESSAGES_LICENSE_REQUIRED = 27, // "(No.117) A valid HUNTERS LICENSE is required. Please purchase ..."
    TEXT_ONLINE_MESSAGES_ALL_FACILITIES_MAINTENANCE = 28, // "(No.118) All facility are under maintenance at this ..."
    TEXT_ONLINE_MESSAGES_NETWORK_ERROR = 29, // "(No.119) The line was disconnected due to network error(s). ..."
    TEXT_ONLINE_MESSAGES_LINE_BUSY_120 = 30, // "(No.120) Line is busy. Please try later. PRESS START."
    TEXT_ONLINE_MESSAGES_IDLE_DISCONNECT_COUNTDOWN = 31, // "(No.121) Your controller was inactivefor a set amount ..."
    TEXT_ONLINE_MESSAGES_SAVE_FILE_ERROR = 32, // "(No.122) There is an error in the save file. It was either ..."
    TEXT_ONLINE_MESSAGES_DHCP_LEASE_LOST = 33, // "(No.123) The line was disconnected because of the fall out of ..."
    TEXT_ONLINE_MESSAGES_ORGANIZE_TEAM = 53,
    TEXT_ONLINE_MESSAGES_TRANSPORT = 54,
    TEXT_ONLINE_MESSAGES_JOIN_A_TEAM = 57,
    TEXT_ONLINE_MESSAGES_CREATE_A_TEAM = 58,
    TEXT_ONLINE_MESSAGES_CHANGE_SHIP = 62,
    TEXT_ONLINE_MESSAGES_CHANGE_BLOCK = 63,
    TEXT_ONLINE_MESSAGES_INPUT_PASSWORD = 68, // "Please input the password."
    TEXT_ONLINE_MESSAGES_EPISODE_1 = 69,
    TEXT_ONLINE_MESSAGES_EPISODE_2 = 70,
    TEXT_ONLINE_MESSAGES_CHANGE_MARKER = 71,
    TEXT_ONLINE_MESSAGES_MARKER_RED = 72,            // "Red"
    TEXT_ONLINE_MESSAGES_MARKER_BLUE = 73,           // "Blue"
    TEXT_ONLINE_MESSAGES_MARKER_GREEN = 74,          // "Green"
    TEXT_ONLINE_MESSAGES_MARKER_YELLOW = 75,         // "Yellow"
    TEXT_ONLINE_MESSAGES_MARKER_NONE = 76,           // "None"
    TEXT_ONLINE_MESSAGES_INVALID_ACCESS_KEY = 78,    // "(No.125) Your PSO Access Key is invalid. Please check your ..."
    TEXT_ONLINE_MESSAGES_INVALID_SERIAL_NUMBER = 79, // "(No.126) Your PSO Serial Number is invalid. Check your ..."
    TEXT_ONLINE_MESSAGES_WRONG_PASSWORD_127 = 80, // "(No.127) Wrong password. Please enter password that was used ..."
};

enum text_options_id {
    TEXT_OPTIONS_LANGUAGE = 0,
    TEXT_OPTIONS_SOUND = 1,
    TEXT_OPTIONS_BGM_TEST = 2,
    TEXT_OPTIONS_SOUND_BALANCE = 3,
    TEXT_OPTIONS_SNAPSHOT = 4,
    TEXT_OPTIONS_NETWORK_OPTION = 5,
    TEXT_OPTIONS_SERIAL_NUMBER_ACCESS_KEY_PASSWORD = 6,
    TEXT_OPTIONS_END = 7,
    TEXT_OPTIONS_JAPANESE = 8,
    TEXT_OPTIONS_ENGLISH = 9,
    TEXT_OPTIONS_GERMAN = 10,
    TEXT_OPTIONS_FRENCH = 11,
    TEXT_OPTIONS_SPANISH = 12,
    TEXT_OPTIONS_MONAURAL = 13,
    TEXT_OPTIONS_STEREO = 14,
    TEXT_OPTIONS_DOLBY_SURROUND = 15, // "Dolby Surround PRO LOGIC II"
    TEXT_OPTIONS_UDP_AUTO = 16,       // "Auto"
    TEXT_OPTIONS_UDP_ON = 17,
    TEXT_OPTIONS_UDP_OFF = 18,
    TEXT_OPTIONS_CANCEL = 19,
    TEXT_OPTIONS_SERIAL_NUMBER = 22,
    TEXT_OPTIONS_ACCESS_KEY = 23,
    TEXT_OPTIONS_PASSWORD = 24,
    TEXT_OPTIONS_NO_INFO = 25,
    TEXT_OPTIONS_UDP_OPTION = 26,
    TEXT_OPTIONS_PROVIDER_OPTION = 27,
    TEXT_OPTIONS_BUY_HUNTERS_LICENSE = 28,     // "Buy a HUNTERS LICENSE"
    TEXT_OPTIONS_NETWORK_SETUP_PROMPT = 34,    // "Go to Network Setup Screen (Web Mode). Is this OK?"
    TEXT_OPTIONS_LICENSE_PURCHASE_PROMPT = 36, // "Go to Hunters License Purchase Screen (Web Mode). Is this OK?"
};

enum text_battle_mode_id {
    TEXT_BATTLE_MODE_BATTLE_RESULT = 0,
    TEXT_BATTLE_MODE_GIVE_DAMAGE_POINT = 1, // "Give damage point", the first of the four damage point labels
    TEXT_BATTLE_MODE_CANCEL = 5,
    TEXT_BATTLE_MODE_1ST = 6,
    TEXT_BATTLE_MODE_2ND = 7,
    TEXT_BATTLE_MODE_3RD = 8,
    TEXT_BATTLE_MODE_4TH = 9,
    TEXT_BATTLE_MODE_DRAW = 10,
    TEXT_BATTLE_MODE_WIN = 11,
    TEXT_BATTLE_MODE_LOSE = 12,
    TEXT_BATTLE_MODE_POINTS_SUFFIX = 13, // "p"
    TEXT_BATTLE_MODE_DISCONNECTED = 14,
    TEXT_BATTLE_MODE_SET = 15,
    TEXT_BATTLE_MODE_TRAP = 16,
    TEXT_BATTLE_MODE_DAMAGE_TRAP = 19, // "Damage trap", the first of the trap count labels
    // "Fire trap. Explodes and causes damage to an opponent."; the other trap descriptions follow
    TEXT_BATTLE_MODE_FIRE_TRAP_DESCRIPTION = 24,
};

enum text_story_select_id {
    TEXT_STORY_SELECT_TITLE = 0,       // "Episode Select"
    TEXT_STORY_SELECT_FIRST_GUIDE = 1, // the guide line of the first choice; the others follow
};

enum text_game_mode_select_id {
    TEXT_GAME_MODE_SELECT_TITLE = 0,       // "Select GameMode"
    TEXT_GAME_MODE_SELECT_FIRST_GUIDE = 1, // the guide line of the first choice; the others follow
};

enum text_character_card_errors_id {
    TEXT_CHARACTER_CARD_ERRORS_NO_CARD_SLOT_A = 0, // "No Memory Card detected. Please insert a Memory Card with ..."
    TEXT_CHARACTER_CARD_ERRORS_NO_CARD_SLOT_B = 1, // "No Memory Card detected. Please insert a Memory Card with ..."
    TEXT_CHARACTER_CARD_ERRORS_DEVICE_NOT_SUPPORTED_SLOT_A = 2, // "The device in Slot A is not supported. Replace ..."
    TEXT_CHARACTER_CARD_ERRORS_DEVICE_NOT_SUPPORTED_SLOT_B = 3, // "The device in Slot B is not supported. Replace ..."
    TEXT_CHARACTER_CARD_ERRORS_CARD_NOT_COMPATIBLE_SLOT_A = 4,  // "The Memory Card in Slot A is not compatible."
    TEXT_CHARACTER_CARD_ERRORS_CARD_NOT_COMPATIBLE_SLOT_B = 5,  // "The Memory Card in Slot B is not compatible."
    TEXT_CHARACTER_CARD_ERRORS_CARD_DAMAGED_SLOT_A = 6, // "The Memory Card in Slot A is damaged and cannot be used."
    TEXT_CHARACTER_CARD_ERRORS_CARD_DAMAGED_SLOT_B = 7, // "The Memory Card in Slot B is damaged and cannot be used."
    TEXT_CHARACTER_CARD_ERRORS_CARD_CORRUPT_SLOT_A = 8, // "The Memory Card in Slot A is corrupt or formatted for ..."
    TEXT_CHARACTER_CARD_ERRORS_CHARACTER_FILE_CORRUPT_SLOT_A = 10, // "The Character Data file in Slot A is ..."
    TEXT_CHARACTER_CARD_ERRORS_CHARACTER_FILE_CORRUPT_SLOT_B = 11, // "The Character Data file in Slot B is ..."
    TEXT_CHARACTER_CARD_ERRORS_NO_CHARACTER_DATA_SLOT_A = 12,   // "The Memory Card in Slot A does not contain PSO ..."
    TEXT_CHARACTER_CARD_ERRORS_NO_CHARACTER_DATA_SLOT_B = 13,   // "The Memory Card in Slot B does not contain PSO ..."
    TEXT_CHARACTER_CARD_ERRORS_SYSTEM_FILE_CORRUPT_SLOT_A = 14, // "The system file in Slot A is corrupt and must ..."
    TEXT_CHARACTER_CARD_ERRORS_SYSTEM_FILE_CORRUPT_SLOT_B = 15, // "The system file in Slot B is corrupt and must ..."
    TEXT_CHARACTER_CARD_ERRORS_NO_SYSTEM_FILE_SLOT_A = 16, // "The Memory Card in Slot A contains no PSO System file."
    TEXT_CHARACTER_CARD_ERRORS_NO_SYSTEM_FILE_SLOT_B = 17, // "The Memory Card in Slot B contains no PSO System file."
    TEXT_CHARACTER_CARD_ERRORS_CHARACTER_FILE_INCOMPATIBLE_SLOT_A = 18, // "The Character File is incompatible ..."
    // the same text as TEXT_CHARACTER_CARD_ERRORS_CHARACTER_FILE_INCOMPATIBLE_SLOT_A
    TEXT_CHARACTER_CARD_ERRORS_CHARACTER_FILE_INCOMPATIBLE_SLOT_B = 19,
    // the same text as TEXT_CHARACTER_CARD_ERRORS_CHARACTER_FILE_CORRUPT_SLOT_A
    TEXT_CHARACTER_CARD_ERRORS_CHARACTER_FILE_CORRUPT_2_SLOT_A = 20,
    // the same text as TEXT_CHARACTER_CARD_ERRORS_CHARACTER_FILE_CORRUPT_SLOT_B
    TEXT_CHARACTER_CARD_ERRORS_CHARACTER_FILE_CORRUPT_2_SLOT_B = 21,
    TEXT_CHARACTER_CARD_ERRORS_GUILD_CARD_FILE_CORRUPT_SLOT_A = 22, // "The Guild Card file in Slot A is corrupt ..."
    TEXT_CHARACTER_CARD_ERRORS_NO_GUILD_CARD_FILE_SLOT_A = 24, // "The Memory Card in Slot A contains no PSO Guild ..."
    TEXT_CHARACTER_CARD_ERRORS_CREATE_NEW_CHARACTER_PROMPT = 26,   // "Want to create a new Character?"
    TEXT_CHARACTER_CARD_ERRORS_TRANSFERRED_CHARACTER_WARNING = 27, // "Warning! This character is marked as ..."
    TEXT_CHARACTER_CARD_ERRORS_NO_DATA = 28,
    TEXT_CHARACTER_CARD_ERRORS_DELETE_AND_CREATE_PROMPT = 29, // "This character will be deleted, and a new ..."
    TEXT_CHARACTER_CARD_ERRORS_MESETA_NEEDED_PROMPT = 30,     // "%d Meseta is needed to make this change. Is this OK?"
    // "The Memory Card in Slot A is corrupt ... Do you want to format?"; the Slot B text follows
    TEXT_CHARACTER_CARD_ERRORS_FORMAT_PROMPT_SLOT_A = 35,
    // "All saved data in Slot A will be lost if you format the Memory Card. OK ?"; Slot B follows
    TEXT_CHARACTER_CARD_ERRORS_FORMAT_WARNING_SLOT_A = 37,
    // "The Memory Card in Slot A was formatted."; the Slot B text follows
    TEXT_CHARACTER_CARD_ERRORS_FORMATTED_SLOT_A = 39,
    // "The Memory Card in Slot A is not formatted."; the Slot B text follows
    TEXT_CHARACTER_CARD_ERRORS_NOT_FORMATTED_SLOT_A = 41,
    // "Possible failure in initializing."; the Slot B text follows
    TEXT_CHARACTER_CARD_ERRORS_INITIALIZE_FAILED_SLOT_A = 43,
};

enum text_serial_entry_id {
    TEXT_SERIAL_ENTRY_ENTER_SERIAL_NUMBER = 0, // "To play PSO, you must enter your Serial Number. WARNING! If you ..."
    TEXT_SERIAL_ENTRY_ENTER_ACCESS_KEY = 1,    // "To play PSO, you must enter your Access Key. WARNING! If you are ..."
    TEXT_SERIAL_ENTRY_ENTER_PASSWORD = 2,      // "To play PSO, a Password needs to be entered. Once a password is ..."
    TEXT_SERIAL_ENTRY_ENTER_PROVIDER_PASSWORD = 3, // "Missing Password to connect to provider. Please enter ..."
    TEXT_SERIAL_ENTRY_REGISTER = 4,
};

enum text_system_card_check_id {
    TEXT_SYSTEM_CARD_CHECK_INSERT_CARD = 0,  // "A Memory Card is required to play Phantasy Star Online. Please ..."
    TEXT_SYSTEM_CARD_CHECK_CARD_DAMAGED = 1, // "The Memory Card in Slot A is damaged and cannot be used."
    TEXT_SYSTEM_CARD_CHECK_FORMATTING = 2,   // "Now Formatting. Do not remove the Memory Card or turn the power off."
    TEXT_SYSTEM_CARD_CHECK_CREATING_SYSTEM_FILE = 3,    // "Creating new System file. Do not remove the Memory Card ..."
    TEXT_SYSTEM_CARD_CHECK_CREATING_CHARACTER_FILE = 4, // "Creating Character file. Do not remove the Memory Card ..."
    TEXT_SYSTEM_CARD_CHECK_CREATING_GUILD_CARD_FILE = 5, // "Creating Guild card file. Do not remove the Memory ..."
    TEXT_SYSTEM_CARD_CHECK_FORMAT_PROMPT = 8, // "The Memory Card in Slot A is corrupt or formatted for another ..."
    TEXT_SYSTEM_CARD_CHECK_NEW_SYSTEM_FILE_DELETES_CHARACTER_FILE = 9,   // "A new System file will be created. The ..."
    TEXT_SYSTEM_CARD_CHECK_NEW_SYSTEM_FILE_DELETES_GUILD_CARD_FILE = 10, // "A new System file will be created. ..."
    TEXT_SYSTEM_CARD_CHECK_SET_DATE_AND_TIME = 11, // "Please set the date and time correctly. If the month, day ..."
    TEXT_SYSTEM_CARD_CHECK_CALENDAR = 12,
    TEXT_SYSTEM_CARD_CHECK_MANAGE_OR_RETRY = 20, // "Please manage the current Memory Card by going to the Memory ..."
    TEXT_SYSTEM_CARD_CHECK_MANAGE_MEMORY_CARD = 21,
    TEXT_SYSTEM_CARD_CHECK_RETRY = 22,
    TEXT_SYSTEM_CARD_CHECK_NO_FREE_SPACE = 23, // "There is either not enough free space available, or the number ..."
    TEXT_SYSTEM_CARD_CHECK_REQUIRES_ALL_FILES = 24, // "Phantasy Star Online requires: 1 file and 3 blocks to ..."
    TEXT_SYSTEM_CARD_CHECK_REQUIRES_CHARACTER_AND_GUILD_CARD_FILES = 25, // "Phantasy Star Online requires: 1 file ..."
    TEXT_SYSTEM_CARD_CHECK_REQUIRES_CHARACTER_FILE = 26,  // "Phantasy Star Online requires: 1 file and 11 blocks ..."
    TEXT_SYSTEM_CARD_CHECK_REQUIRES_GUILD_CARD_FILE = 27, // "Phantasy Star Online requires: 1 file and 10 blocks ..."
    TEXT_SYSTEM_CARD_CHECK_FORMAT_FAILED = 28,            // "Formatting failed."
    TEXT_SYSTEM_CARD_CHECK_SYSTEM_FILE_CORRUPT = 29,      // "The System file in Slot A is corrupt and must be deleted."
    TEXT_SYSTEM_CARD_CHECK_CHARACTER_FILE_CORRUPT = 30,   // "The Character file in Slot A is corrupt and must be ..."
    TEXT_SYSTEM_CARD_CHECK_GUILD_CARD_FILE_CORRUPT = 31,  // "The Guild Card file in Slot A is corrupt and must be ..."
    TEXT_SYSTEM_CARD_CHECK_DEVICE_NOT_SUPPORTED = 37,     // "The device in Slot A is not supported. Replace with a ..."
    TEXT_SYSTEM_CARD_CHECK_CARD_INCOMPATIBLE = 38, // "The Memory Card in Slot A is incompatible and cannot be ..."
    TEXT_SYSTEM_CARD_CHECK_CARD_DAMAGED_2 = 39,    // the same text as TEXT_SYSTEM_CARD_CHECK_CARD_DAMAGED in English
    TEXT_SYSTEM_CARD_CHECK_FORMAT = 41,
    TEXT_SYSTEM_CARD_CHECK_YES = 42,
    TEXT_SYSTEM_CARD_CHECK_NO = 43,
};

enum text_video_mode_id {
    TEXT_VIDEO_MODE_PROGRESSIVE_MODE_PROMPT = 0, // "Display Progressive Mode?"
};

enum text_single_character_select_id {
    TEXT_SINGLE_CHARACTER_SELECT_SELECT_CHARACTER = 0, // "Please select character."
    TEXT_SINGLE_CHARACTER_SELECT_CONFIRM = 1,
    TEXT_SINGLE_CHARACTER_SELECT_DRESSING_ROOM = 2,
    TEXT_SINGLE_CHARACTER_SELECT_CANCEL = 3,
    TEXT_SINGLE_CHARACTER_SELECT_RECREATE = 4,
    TEXT_SINGLE_CHARACTER_SELECT_NOT_CLOSED_NORMALLY = 5,  // "This character omits game closing normally."
    TEXT_SINGLE_CHARACTER_SELECT_ITEM_DATA_ELIMINATED = 6, // "Item data etc. is eliminated."
};

enum text_multi_character_select_id {
    TEXT_MULTI_CHARACTER_SELECT_SELECT_PLAYER_CHARACTER = 0,       // "Please select Player %d's character."
    TEXT_MULTI_CHARACTER_SELECT_RETURNING_CHARACTER_TO_SLOT_A = 1, // "Returning the character to the Memory Card ..."
    TEXT_MULTI_CHARACTER_SELECT_PLAY_WITH_THIS = 2,
    TEXT_MULTI_CHARACTER_SELECT_RETURN_TO_SLOT_B = 3,
    TEXT_MULTI_CHARACTER_SELECT_DELETE = 4,
    TEXT_MULTI_CHARACTER_SELECT_CANCEL = 5,
    TEXT_MULTI_CHARACTER_SELECT_TRANSFERRING_DATA = 6, // "Transferring data. Do not touch the Memory Card or the ..."
    TEXT_MULTI_CHARACTER_SELECT_ORIGINAL_NOT_IN_SLOT_B = 7, // "Original character data is not in Slot B. Please ..."
    TEXT_MULTI_CHARACTER_SELECT_MOVE_CHARACTER_PROMPT = 8,  // "Would you like to move this character?"
    TEXT_MULTI_CHARACTER_SELECT_MOVE_TO_ORIGINAL_CARD_PROMPT = 9, // "This character will be moved to the original ..."
    TEXT_MULTI_CHARACTER_SELECT_TEMPORARY_DELETE_PROMPT = 10,     // "Is it OK to temporary delete character?"
    TEXT_MULTI_CHARACTER_SELECT_NO_CONTROLLER_IN_SOCKET_1 = 11,   // "There is no Controller in Controller Socket 1."
    TEXT_MULTI_CHARACTER_SELECT_REQUIRES_2_CONTROLLERS = 12,      // "Requires at least 2 Controllers."
    TEXT_MULTI_CHARACTER_SELECT_NOT_CLOSED_NORMALLY = 13,         // "This character omits game closing normally."
    TEXT_MULTI_CHARACTER_SELECT_ITEM_DATA_ELIMINATED = 14,        // "Item data etc. is eliminated."
};

enum text_multi_save_id {
    TEXT_MULTI_SAVE_NO_CARD_IN_SLOT_A = 0,   // "No Memory Card detected in Slot A. Please insert a Memory Card in ..."
    TEXT_MULTI_SAVE_SAVING = 2,              // "Saving. Do not remove the Memory Card or turn off the power."
    TEXT_MULTI_SAVE_SAVE_FILE_MISSING = 3,   // "Unable to save. Cannot find the Save file created during start of ..."
    TEXT_MULTI_SAVE_SAVE_FILE_MISSING_2 = 4, // the same text as TEXT_MULTI_SAVE_SAVE_FILE_MISSING in English
    TEXT_MULTI_SAVE_CARD_REMOVED_DURING_SAVE = 5, // "The Memory Card was extracted during save. It returns to ..."
};

enum text_network_adapter_check_id {
    TEXT_NETWORK_ADAPTER_CHECK_ADAPTER_REQUIRED = 0, // "In order to connect to the network, the Nintendo GameCube ..."
    TEXT_NETWORK_ADAPTER_CHECK_DEVICE_NOT_RECOGNIZED = 1, // "Device connected to Serial Port 1 cannot be ..."
};

enum text_no_data_id {
    TEXT_NO_DATA_NO_DATA = 0,
};

enum text_snapshot_id {
    TEXT_SNAPSHOT_CREATE_FILE_PROMPT = 0, // "In order to use the Snapshot function, a Snapshot file must be ..."
    TEXT_SNAPSHOT_INSERT_CARD = 1,        // "No Memory Card detected in Slot B. Please insert a Memory Card in Slot B."
    TEXT_SNAPSHOT_FORMAT_PROMPT = 2, // "The Memory Card in Slot B is corrupt or formatted for another market and ..."
    TEXT_SNAPSHOT_CARD_DAMAGED = 3,  // "The Memory Card in Slot B is damaged and cannot be used."
    TEXT_SNAPSHOT_NO_SPACE = 4, // "There is insufficient space to save a Snapshot file on the Memory Card in Slot ..."
    TEXT_SNAPSHOT_NO_SPACE_2 = 5,             // the same text as TEXT_SNAPSHOT_NO_SPACE in English
    TEXT_SNAPSHOT_CREATING_FILE = 6,          // "Creating new Snapshot file. Do not remove the Memory Card in Slot B."
    TEXT_SNAPSHOT_SNAPSHOT_FILE_CORRUPT = 7,  // "The Snapshot file in Slot B is corrupt and must be deleted."
    TEXT_SNAPSHOT_FORMATTING = 8,             // "Now Formatting. Do not remove the Memory Card or turn the power off."
    TEXT_SNAPSHOT_FORMAT_FAILED = 9,          // "Formatting failed."
    TEXT_SNAPSHOT_DEVICE_NOT_SUPPORTED = 10,  // "The device in Slot B is not supported. Replace with a Memory Card."
    TEXT_SNAPSHOT_OVERWRITE_PROMPT = 11,      // "Overwrite Snapshot file. OK? A Button : OK B Button : Cancel"
    TEXT_SNAPSHOT_NO_SPACE_TO_OVERWRITE = 12, // "There is insufficient space to overwrite the Snapshot file on ..."
    TEXT_SNAPSHOT_NO_CARD_IN_SLOT_B = 13,     // "No Memory Card inserted in Slot B."
};

enum text_multi_confirm_id {
    TEXT_MULTI_CONFIRM_ARE_YOU_READY = 0,
};

enum text_player_status_id {
    TEXT_PLAYER_STATUS_HIDDEN = 0, // "???": in place of a class or section ID the card's v2_flags hide
    TEXT_PLAYER_STATUS_TYPE = 1,
    TEXT_PLAYER_STATUS_ID = 2,
    TEXT_PLAYER_STATUS_TIME = 3,
    TEXT_PLAYER_STATUS_DATA_OFF = 4,
    TEXT_PLAYER_STATUS_DATA_ON = 5,
};

enum text_serial_confirm_id {
    TEXT_SERIAL_CONFIRM_CHECK_ENTRIES_PROMPT = 0, // "Please check that the Serial Number, Access Key, and ..."
};

enum text_cancel_confirm_id {
    TEXT_CANCEL_CONFIRM_CANCEL = 0,
    TEXT_CANCEL_CONFIRM_CONFIRM = 1,
};

enum text_quest_download_card_id {
    TEXT_QUEST_DOWNLOAD_CARD_CARD_NOT_INSERTED = 0, // "Memory Card is not inserted."
    TEXT_QUEST_DOWNLOAD_CARD_SELECT_MEMORY_CARD = 1,
    TEXT_QUEST_DOWNLOAD_CARD_CARD_DAMAGED = 2,        // "The Memory Card in Slot B is damaged and cannot be used."
    TEXT_QUEST_DOWNLOAD_CARD_CARD_NOT_COMPATIBLE = 3, // "The Memory Card in Slot B is not compatible."
    TEXT_QUEST_DOWNLOAD_CARD_FORMAT_PROMPT = 4,       // "The Memory Card in Slot B is corrupt and needs to be ..."
};

enum text_password_save_id {
    TEXT_PASSWORD_SAVE_SAVE_PASSWORD_PROMPT = 0, // "Save your password to the Memory Card? The password must be ..."
};

enum text_challenge_prize_id {
    TEXT_CHALLENGE_PRIZE_RANK_S_CLEARED = 0, // "You have cleared Challenge Mode, Rank S. Congratulations! You ..."
    TEXT_CHALLENGE_PRIZE_RANK_B_CLEARED = 1, // "You have cleared Challenge Mode, Rank B. You will be given a prize."
    TEXT_CHALLENGE_PRIZE_RANK_A_CLEARED = 2, // "You have cleared Challenge Mode, Rank A. You will be given a prize."
    TEXT_CHALLENGE_PRIZE_PRIZE_ALREADY_RECEIVED = 3, // "You have already received a prize."
    TEXT_CHALLENGE_PRIZE_INVENTORY_FULL = 4,         // "Your inventory is full-- you cannot hold your prize."
    TEXT_CHALLENGE_PRIZE_ERROR = 5,
    TEXT_CHALLENGE_PRIZE_STAGE_CLEARED = 6, // "You have cleared the Challenge Stage. Congratulations!"
    TEXT_CHALLENGE_PRIZE_SELECT_ITEM = 7,   // "Please select an item."
};

enum text_plus_save_notice_id {
    TEXT_PLUS_SAVE_NOTICE_SAME_SERIAL_NUMBER_NOTICE = 9, // "You can play PSO 1&2, PSO 1&2 [Upgrade for Online ..."
    TEXT_PLUS_SAVE_NOTICE_NEXT = 10,
};

#endif
