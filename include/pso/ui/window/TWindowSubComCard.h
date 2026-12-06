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

struct TWindowSubComCard : public TObject {
    // The states of run_task. The menus' entry values are the states they start.
    enum state_id {
        STATE_INIT = 0,
        STATE_OPEN_MENU = 1,
        STATE_MENU = 2,
        STATE_OPEN_MY_CARD_MENU = 3,
        STATE_MY_CARD_MENU = 4,
        STATE_OPEN_SEND_PLAYER_LIST = 5,
        STATE_SEND_PLAYER_LIST = 6,
        STATE_OPEN_CARD_SENT_MESSAGE = 7,
        STATE_CARD_SENT_MESSAGE = 8,
        STATE_OPEN_WRITE_MY_COMMENT = 9,
        STATE_WRITE_MY_COMMENT = 10,
        STATE_OPEN_CARD_LIST = 11,
        STATE_CARD_LIST = 12,
        STATE_OPEN_CARD_MENU = 13,
        STATE_CARD_MENU = 14,
        STATE_SEARCH = 15,
        STATE_SEARCH_SENT = 16,
        STATE_OPEN_VIEW_COMMENT = 17,
        STATE_VIEW_COMMENT = 18,
        STATE_OPEN_WRITE_COMMENT = 19,
        STATE_WRITE_COMMENT = 20,
        STATE_OPEN_DELETE_PROMPT = 21,
        STATE_DELETE_PROMPT = 22,
        STATE_SORT_NEXT_CARD = 25,
        STATE_SORT_CARD_LIST = 26,
        STATE_SORT_MARK_CARD = 27,
        STATE_SORT_SWAP_TARGET_LIST = 28,
        STATE_OPEN_SEARCH_RESULT_LIST = 29,
        STATE_SEARCH_RESULT_LIST = 30,
        STATE_OPEN_SEARCH_RESULT_MENU = 31,
        STATE_SEARCH_RESULT_MENU = 32,
        STATE_OPEN_MAIL_KEYBOARD = 33,
        STATE_MAIL_KEYBOARD = 34,
        STATE_OPEN_SEND_MAIL_PROMPT = 35,
        STATE_SEND_MAIL_PROMPT = 36,
        STATE_MEET_USER = 37,
        STATE_WAIT_FOR_MEET_USER = 38,
        STATE_REQUEST_CHOICE_SEARCH_OPTIONS = 39,
        STATE_WAIT_CHOICE_SEARCH_OPTIONS = 40,
        STATE_OPEN_CHOICE_SEARCH_LIST = 41,
        STATE_CHOICE_SEARCH_LIST = 42,
        STATE_OPEN_CHOICE_SEARCH_OPTION_LIST = 43,
        STATE_CHOICE_SEARCH_OPTION_LIST = 44,
        STATE_SEND_CHOICE_SEARCH = 45,
        STATE_WAIT_CHOICE_SEARCH_RESULTS = 46,
        STATE_OPEN_CHOICE_SEARCH_RESULT_LIST = 47,
        STATE_CHOICE_SEARCH_RESULT_LIST = 48,
        STATE_OPEN_CHOICE_SEARCH_RESULT_MENU = 49,
        STATE_CHOICE_SEARCH_RESULT_MENU = 50,
        STATE_REQUEST_CHOICE_SETTING_OPTIONS = 51,
        STATE_WAIT_CHOICE_SETTING_OPTIONS = 52,
        STATE_OPEN_CHOICE_SETTING_LIST = 53,
        STATE_CHOICE_SETTING_LIST = 54,
        STATE_OPEN_CHOICE_SETTING_OPTION_LIST = 55,
        STATE_CHOICE_SETTING_OPTION_LIST = 56,
        STATE_OPEN_BLOCK_SENDER_MENU = 57,
        STATE_BLOCK_SENDER_MENU = 58,
        STATE_OPEN_BLOCKED_SENDERS_LIST = 59,
        STATE_BLOCKED_SENDERS_LIST = 60,
        STATE_OPEN_DELETE_ENTRY_PROMPT = 61,
        STATE_DELETE_ENTRY_PROMPT = 62,
        STATE_OPEN_ADD_TO_LIST_MENU = 63,
        STATE_ADD_TO_LIST_MENU = 64,
        STATE_OPEN_ADD_BY_GUILD_CARD_LIST = 65,
        STATE_ADD_BY_GUILD_CARD_LIST = 66,
        STATE_OPEN_ADD_BY_GUILD_CARD_PROMPT = 67,
        STATE_ADD_BY_GUILD_CARD_PROMPT = 68,
        STATE_ADD_ONLINE_PLAYER = 69,
        STATE_OPEN_ADD_ONLINE_PLAYER_LIST = 70,
        STATE_ADD_ONLINE_PLAYER_LIST = 71,
        STATE_OPEN_ADD_ONLINE_PLAYER_PROMPT = 72,
        STATE_ADD_ONLINE_PLAYER_PROMPT = 73,
        STATE_ADD_FROM_MAIL = 74,
        STATE_OPEN_ADD_FROM_MAIL_LIST = 75,
        STATE_ADD_FROM_MAIL_LIST = 76,
        STATE_OPEN_ADD_FROM_MAIL_PROMPT = 77,
        STATE_ADD_FROM_MAIL_PROMPT = 78,
        STATE_CLOSED = 79,
    };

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
    s32 wait_ticks;    // frames waited in STATE_WAIT_FOR_MEET_USER before giving up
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
