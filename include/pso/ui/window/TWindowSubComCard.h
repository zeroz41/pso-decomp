#ifndef PSO_UI_WINDOW_TWINDOWSUBCOMCARD_H
#define PSO_UI_WINDOW_TWINDOWSUBCOMCARD_H

#include "types.h"
#include "pso/system/task/TObject.h"
#include "pso/system/ChoiceSearchSelection.h"

struct GuildCardEntry;
struct GuildCardSlot;
struct TRecvChoiceSearchOptions;
struct ChoiceSearchResultList;
struct NJS_POINT2;
struct TWindowComCard;
struct TWindowMainMenu;
struct TWindowMenu;
struct TWindowMessage;
struct TWindowSubComCardList;
struct TWindowChoiceSetting;
struct TWindowUserSort;
struct TWindowMessageYesNo;
struct TKeyBoardControl;

// The states of run_task. The menus' entry values are the states they start.
enum TWindowSubComCard_state {
    SUB_COM_CARD_STATE_INIT = 0,
    SUB_COM_CARD_STATE_OPEN_MENU = 1,
    SUB_COM_CARD_STATE_MENU = 2,
    SUB_COM_CARD_STATE_OPEN_MY_CARD_MENU = 3,
    SUB_COM_CARD_STATE_MY_CARD_MENU = 4,
    SUB_COM_CARD_STATE_OPEN_SEND_PLAYER_LIST = 5,
    SUB_COM_CARD_STATE_SEND_PLAYER_LIST = 6,
    SUB_COM_CARD_STATE_OPEN_CARD_SENT_MESSAGE = 7,
    SUB_COM_CARD_STATE_CARD_SENT_MESSAGE = 8,
    SUB_COM_CARD_STATE_OPEN_WRITE_MY_COMMENT = 9,
    SUB_COM_CARD_STATE_WRITE_MY_COMMENT = 10,
    SUB_COM_CARD_STATE_OPEN_CARD_LIST = 11,
    SUB_COM_CARD_STATE_CARD_LIST = 12,
    SUB_COM_CARD_STATE_OPEN_CARD_MENU = 13,
    SUB_COM_CARD_STATE_CARD_MENU = 14,
    SUB_COM_CARD_STATE_SEARCH = 15,
    SUB_COM_CARD_STATE_SEARCH_SENT = 16,
    SUB_COM_CARD_STATE_OPEN_VIEW_COMMENT = 17,
    SUB_COM_CARD_STATE_VIEW_COMMENT = 18,
    SUB_COM_CARD_STATE_OPEN_WRITE_COMMENT = 19,
    SUB_COM_CARD_STATE_WRITE_COMMENT = 20,
    SUB_COM_CARD_STATE_OPEN_DELETE_PROMPT = 21,
    SUB_COM_CARD_STATE_DELETE_PROMPT = 22,
    SUB_COM_CARD_STATE_SORT_NEXT_CARD = 25,
    SUB_COM_CARD_STATE_SORT_CARD_LIST = 26,
    SUB_COM_CARD_STATE_SORT_MARK_CARD = 27,
    SUB_COM_CARD_STATE_SORT_SWAP_TARGET_LIST = 28,
    SUB_COM_CARD_STATE_OPEN_SEARCH_RESULT_LIST = 29,
    SUB_COM_CARD_STATE_SEARCH_RESULT_LIST = 30,
    SUB_COM_CARD_STATE_OPEN_SEARCH_RESULT_MENU = 31,
    SUB_COM_CARD_STATE_SEARCH_RESULT_MENU = 32,
    SUB_COM_CARD_STATE_OPEN_MAIL_KEYBOARD = 33,
    SUB_COM_CARD_STATE_MAIL_KEYBOARD = 34,
    SUB_COM_CARD_STATE_OPEN_SEND_MAIL_PROMPT = 35,
    SUB_COM_CARD_STATE_SEND_MAIL_PROMPT = 36,
    SUB_COM_CARD_STATE_MEET_USER = 37,
    SUB_COM_CARD_STATE_WAIT_FOR_MEET_USER = 38,
    SUB_COM_CARD_STATE_REQUEST_CHOICE_SEARCH_OPTIONS = 39,
    SUB_COM_CARD_STATE_WAIT_CHOICE_SEARCH_OPTIONS = 40,
    SUB_COM_CARD_STATE_OPEN_CHOICE_SEARCH_LIST = 41,
    SUB_COM_CARD_STATE_CHOICE_SEARCH_LIST = 42,
    SUB_COM_CARD_STATE_OPEN_CHOICE_SEARCH_OPTION_LIST = 43,
    SUB_COM_CARD_STATE_CHOICE_SEARCH_OPTION_LIST = 44,
    SUB_COM_CARD_STATE_SEND_CHOICE_SEARCH = 45,
    SUB_COM_CARD_STATE_WAIT_CHOICE_SEARCH_RESULTS = 46,
    SUB_COM_CARD_STATE_OPEN_CHOICE_SEARCH_RESULT_LIST = 47,
    SUB_COM_CARD_STATE_CHOICE_SEARCH_RESULT_LIST = 48,
    SUB_COM_CARD_STATE_OPEN_CHOICE_SEARCH_RESULT_MENU = 49,
    SUB_COM_CARD_STATE_CHOICE_SEARCH_RESULT_MENU = 50,
    SUB_COM_CARD_STATE_REQUEST_CHOICE_SETTING_OPTIONS = 51,
    SUB_COM_CARD_STATE_WAIT_CHOICE_SETTING_OPTIONS = 52,
    SUB_COM_CARD_STATE_OPEN_CHOICE_SETTING_LIST = 53,
    SUB_COM_CARD_STATE_CHOICE_SETTING_LIST = 54,
    SUB_COM_CARD_STATE_OPEN_CHOICE_SETTING_OPTION_LIST = 55,
    SUB_COM_CARD_STATE_CHOICE_SETTING_OPTION_LIST = 56,
    SUB_COM_CARD_STATE_OPEN_BLOCK_SENDER_MENU = 57,
    SUB_COM_CARD_STATE_BLOCK_SENDER_MENU = 58,
    SUB_COM_CARD_STATE_OPEN_BLOCKED_SENDERS_LIST = 59,
    SUB_COM_CARD_STATE_BLOCKED_SENDERS_LIST = 60,
    SUB_COM_CARD_STATE_OPEN_DELETE_ENTRY_PROMPT = 61,
    SUB_COM_CARD_STATE_DELETE_ENTRY_PROMPT = 62,
    SUB_COM_CARD_STATE_OPEN_ADD_TO_LIST_MENU = 63,
    SUB_COM_CARD_STATE_ADD_TO_LIST_MENU = 64,
    SUB_COM_CARD_STATE_OPEN_ADD_BY_GUILD_CARD_LIST = 65,
    SUB_COM_CARD_STATE_ADD_BY_GUILD_CARD_LIST = 66,
    SUB_COM_CARD_STATE_OPEN_ADD_BY_GUILD_CARD_PROMPT = 67,
    SUB_COM_CARD_STATE_ADD_BY_GUILD_CARD_PROMPT = 68,
    SUB_COM_CARD_STATE_ADD_ONLINE_PLAYER = 69,
    SUB_COM_CARD_STATE_OPEN_ADD_ONLINE_PLAYER_LIST = 70,
    SUB_COM_CARD_STATE_ADD_ONLINE_PLAYER_LIST = 71,
    SUB_COM_CARD_STATE_OPEN_ADD_ONLINE_PLAYER_PROMPT = 72,
    SUB_COM_CARD_STATE_ADD_ONLINE_PLAYER_PROMPT = 73,
    SUB_COM_CARD_STATE_ADD_FROM_MAIL = 74,
    SUB_COM_CARD_STATE_OPEN_ADD_FROM_MAIL_LIST = 75,
    SUB_COM_CARD_STATE_ADD_FROM_MAIL_LIST = 76,
    SUB_COM_CARD_STATE_OPEN_ADD_FROM_MAIL_PROMPT = 77,
    SUB_COM_CARD_STATE_ADD_FROM_MAIL_PROMPT = 78,
    SUB_COM_CARD_STATE_CLOSED = 79,
};

struct TWindowSubComCard : public TObject {
    static void update_display_value(TWindowMenu *list_window, TWindowComCard *card_window, s32 *last_selected);
    static void update_selection(TWindowMenu *list_window, TWindowComCard *card_window, s32 *last_selected,
                                 GuildCardEntry *cards);
    static void update_selection(TWindowMenu *list_window, TWindowComCard *card_window, s32 *last_selected);
    static GuildCardSlot *get_card_entry(s32 index);
    static char *get_card_note_text(s32 index);
    TWindowSubComCard(TObject *parent, s32 client);
    virtual ~TWindowSubComCard();
    void rebuild_com_card_list(TWindowMenu *list_window);
    static const char *class_name;
    TWindowChoiceSetting *create_choice_search_window();
    // Stores the option `val` picked for the category `key` (0 is the com param) and updates the menus.
    void set_choice_search_option(ChoiceSearchSelection *selections, s32 key, s32 val);
    s32 reinit(int);
    s32 init_guild_card_tag(int);
    TWindowMessageYesNo *create_delete_entry_prompt();
    TWindowMenu *create_option_list_window(ChoiceSearchSelection *selections, s32 key);
    void send_short_mail();
    // Text of the option `selections[index]` picks, or NULL.
    char *find_option_text(ChoiceSearchSelection *selections, s32 index);
    void send_state_if_dirty();
    void send_choice_search(ChoiceSearchSelection *selections);
    void handle_close_flag();
    virtual void render();
    virtual void run_task();
    u8 state;
    u8 dirty_flags;
    u8 _pad1E[0x2];
    s32 client_id;
    s32 selected_card;
    s32 shown_message; // help or card index last written to message_window, -1 for none
    s32 wait_ticks;    // frames waited in SUB_COM_CARD_STATE_WAIT_FOR_MEET_USER before giving up
    ChoiceSearchSelections choice_selections;
    // The options the server offered, taken from get_choice_search_options once they arrive.
    TRecvChoiceSearchOptions *search_options;
    TWindowMainMenu *parent_menu;
    TWindowMenu *menu_window;
    // Menu the current state waits on (option lists, menus, player select).
    TWindowMenu *com_card_menu;
    // Card list or card action menu.
    TWindowMenu *sub_menu;
    TWindowMessage *message_window;
    TWindowMessageYesNo *confirm_window;
    TWindowComCard *com_card_window;
    TWindowUserSort *user_sort_window;
    TWindowChoiceSetting *entry_list_window;
    TKeyBoardControl *keyboard;
    TWindowSubComCardList *card_list;
    static GuildCardEntry *get_card_slot(s32 slot);
    static TWindowComCard *send_command(s32 index);
    static TWindowComCard *apply_selection(s32 index);
    static ChoiceSearchResultList *get_choice_search_results();
    static void release();
    static TRecvChoiceSearchOptions *get_choice_search_options();
    s32 get_card_id();
    int is_active();
    // The local player's own guild card (set by TObjPlayer::set_com_card_window).
    static GuildCardEntry *get_own_guild_card();
    TKeyBoardControl *create_keyboard();
    TKeyBoardControl *create_keyboard(s32 card_index);
    static s32 init_card();
    static void remove_entry(s32 index);
    static s32 scroll_list(GuildCardEntry *card);
    static void init_and_press_a(s32 id);
    static void init_and_press_b(s32 client_id);
    static void update_press(s32 index);
    static void select_card_entry(GuildCardEntry *card);
    static TWindowSubComCardList *create_card_list(const NJS_POINT2 *position, GuildCardEntry *cards, s32 count,
                                                   s32 empty_message);
    // Opens the list over every stored guild card (create_card_list's all-cards form).
    static TWindowSubComCardList *create_all_cards_list(const NJS_POINT2 *position);
    static void set_card_text(s32 index, const char *text);
    static GuildCardSlot *find_card_by_id(u32 id);
    static void swap_cards(s32 first_index, s32 second_index);
    static s32 init_com_card();
    static void remove_card_at(s32 i);
    static void start_player_data_load(GuildCardEntry *card);
    static s32 count_active_cards();
    static s32 count_leading_active(GuildCardEntry *cards, s32 count);
    static void handle_press_a(GuildCardEntry *card, s32 id);
    static void handle_press_b(GuildCardEntry *card, s32 client_id);

    void set_card_index(s32 card_index);
    void set_selected_card(s32 card_index);
    void set_help_message(s32 help_index);
    static TWindowMenu *create_card_action_window();
    TWindowMenu *create_short_mail_list_menu();
    TWindowMenu *create_block_sender_menu();
    TWindowMenu *create_choice_search_result_menu();
    TWindowMenu *create_result_list_menu();
    static TWindowMenu *create_player_list_menu();
    TWindowMenu *create_contact_menu();
    TWindowMenu *create_send_action_menu();
    TWindowChoiceSetting *create_entry_list_window();
    TWindowMessageYesNo *open_yesno_dialog();
    TWindowMessageYesNo *confirm_and_free();
    static void set_com_param(s32 client_id, s32 com_param);
    static TWindowComCard *create_com_card_window(const NJS_POINT2 *position);
    TWindowMenu *create_menu();
    TWindowMenu *create_single_entry_window();
    TWindowMenu *open_menu();
    TWindowMessage *open_layout_window();
    TWindowMessage *open_mode4_window();
    TWindowMenu *create_menu_window();
    TWindowMenu *create_player_select_window();
    TWindowMessage *create();
    // Asks the server where the selected card's owner is.
    void send_find_user_for_selected_card();
    static TWindowSubComCardList *open_all_cards_list();
    static TWindowSubComCardList *init_layout();
    const char *get_message_10(s32 index);
};

LAYOUT_ASSERT(TWindowSubComCard_size, sizeof(TWindowSubComCard) == 0x88);
struct TWindowMenu;
struct TChallenge;
extern "C" void add_gray_text_entry(TWindowMenu *list, const char *text, s32 flags, s32 id);

void format_challenge_stage_times(TChallenge *challenge, s32 challenge_id);

void open_challenge_window(TChallenge *challenge, s32 challenge_id);

s32 contains_profanity(char *text);

void mask_profanity_words(char *src, char *dst);

#endif
