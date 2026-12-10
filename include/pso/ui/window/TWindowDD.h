#ifndef PSO_UI_WINDOW_TWINDOWDD_H
#define PSO_UI_WINDOW_TWINDOWDD_H

#include "types.h"
#include "pso/system/task/TObject.h"
#include "pso/ui/window/WordSelectMessage.h"
#include "pso/system/NinjaTypes.h"

s32 is_verb_word(s16 value);

struct game_subcommand;
class TWindowItemString;
class TWindowDD_WS_Word;
class TWindowDD_WS_String;
class TWindowDD_WS_ScrollBar;
class TWindowWordSelectMode;
struct TWindowInputNumber;
struct NJS_TEXLIST;

enum word_select_dialog_state {
    WORD_SELECT_CHOOSING = 0,   // picking words
    WORD_SELECT_CONFIRMING = 1, // the confirm rows (mode_window) are active
    WORD_SELECT_FINISHED = 2,   // finish_word_select: message accepted
    WORD_SELECT_CLOSED = 3,     // set_state: windows closed without accepting
};

// What TWindowDD::get_mode_code reports of dialog_state to the chat window.
enum word_select_result {
    WORD_SELECT_RESULT_NONE = 0,     // still open
    WORD_SELECT_RESULT_FINISHED = 1, // WORD_SELECT_FINISHED: the message was accepted
    WORD_SELECT_RESULT_CLOSED = 2,   // WORD_SELECT_CLOSED: closed without a message
};

// TWindowDD::pending_transition: a level change waiting for the word windows' tween to end.
enum word_select_transition {
    WORD_SELECT_TRANSITION_NONE = 0,
    WORD_SELECT_TRANSITION_OPEN_LEVEL = 1,  // advance_word_select_level
    WORD_SELECT_TRANSITION_CLOSE_LEVEL = 2, // pop_menu_level
};

// TWindowDD::get_word_select_context: where the player is, which picks the first word list.
enum word_select_context {
    WORD_SELECT_CONTEXT_LOBBY = 0,
    WORD_SELECT_CONTEXT_PIONEER2 = 1,
    WORD_SELECT_CONTEXT_FIELD = 2,
    WORD_SELECT_CONTEXT_FIELD_ENEMIES = 3, // enemies active in the player's room (enemies_active)
    WORD_SELECT_CONTEXT_BATTLE = 4,        // battle mode (lobby_player_count)
    WORD_SELECT_CONTEXT_CHALLENGE = 5,
};

// TWindowDD::state: what the current word page asks for. The quoted prompts are the words of
// word_select_state_table (ws_data_us.bin); the list each state shows comes from get_entry_value_*.
enum word_select_state {
    WORD_SELECT_STATE_FORM = 0,            // "Select Form.": the fixed phrase groups and the two CREATE entries
    WORD_SELECT_STATE_FIXED_PHRASE = 1,    // a phrase of a FIXED group; a target follows
    WORD_SELECT_STATE_LIST_ALL_PHRASE = 2, // a phrase after LIST ALL: accepted without a target
    WORD_SELECT_STATE_ANSWER = 3,          // an answer (ANSWERS, Reply/Confirmation, Recommended answer)
    WORD_SELECT_STATE_QUESTION_WORD = 5,   // "Select doubt pronoun": What, Where, Which, ...
    WORD_SELECT_STATE_QUESTION_PHRASE = 6, // the rest of the question ("do you want"); a target follows
    // CREATE A CONVERSATION in Japanese: topic, noun, predicate, end mark.
    WORD_SELECT_STATE_JAPANESE_TOPIC = 7, // "Select Topic."
    WORD_SELECT_STATE_JAPANESE_NOUN = 8,
    WORD_SELECT_STATE_JAPANESE_PREDICATE = 9,
    WORD_SELECT_STATE_JAPANESE_VERB_END_MARK = 10, // after a verb: "?" asks for a target
    WORD_SELECT_STATE_JAPANESE_END_MARK = 11,
    // CREATE A CONVERSATION in the other languages: topic, subject, verb, object, end mark ...
    WORD_SELECT_STATE_TOPIC = 12,   // "Select Topic."
    WORD_SELECT_STATE_SUBJECT = 13, // "Select Subject.": I, a player, Everybody, OTHER SUBJECTS
    WORD_SELECT_STATE_VERB = 14,
    WORD_SELECT_STATE_OBJECT = 15,
    WORD_SELECT_STATE_SENTENCE_END_MARK = 16,
    // ... or, for USER INFORMATION and OTHER SUBJECTS, what is described, its description, end mark.
    WORD_SELECT_STATE_DESCRIPTION_SUBJECT = 17, // "Select Target."
    WORD_SELECT_STATE_DESCRIPTION = 18,
    WORD_SELECT_STATE_DESCRIPTION_END_MARK = 19,
    WORD_SELECT_STATE_TARGET = 20, // "Select Target.": Everybody or a player; accepting it ends the message
    WORD_SELECT_STATE_COUNT = 21,
};

// What an entry of the "Select Form." list starts (lookup_word_form_category): a row of
// word_select_type_state_table.
enum word_select_form_category {
    WORD_SELECT_FORM_QUESTION = 0,              // CREATE A QUESTION
    WORD_SELECT_FORM_JAPANESE_CONVERSATION = 1, // CREATE A CONVERSATION in Japanese
    WORD_SELECT_FORM_CONVERSATION = 2,          // CREATE A CONVERSATION
    WORD_SELECT_FORM_LIST_ALL = 3,              // LIST ALL
    WORD_SELECT_FORM_ANSWER = 4,                // the answer groups
    WORD_SELECT_FORM_FIXED_PHRASE = 5,          // every other entry: a group of fixed phrases
    WORD_SELECT_FORM_CATEGORY_COUNT = 6,
};

// The columns of word_select_type_state_table.
enum word_select_form_column {
    WORD_SELECT_FORM_MESSAGE_TYPE = 0, // word_select_message_type
    WORD_SELECT_FORM_NEXT_STATE = 1,   // word_select_state
    WORD_SELECT_FORM_COLUMN_COUNT = 2,
};

// Element list ids below zero (get_element_ptr): the lists the window builds itself and the placeholders it
// resolves. Ids from 0 up are lists of the word select data file.
enum word_select_list_id {
    WORD_SELECT_LIST_CONTEXT_PHRASES = -30,     // in the form list: stands for the phrase list of word_select_context
    WORD_SELECT_LIST_ANSWERS = -40,             // the remembered phrase's recommended answers, then the general ones
    WORD_SELECT_LIST_RECOMMENDED_ANSWERS = -45, // the remembered phrase's recommended answers
    WORD_SELECT_LIST_END_MARKS = -50,           // the end mark list of the language's data file
    WORD_SELECT_LIST_TARGETS = -60,             // Everybody, the other players
    WORD_SELECT_LIST_PEOPLE = -70,              // I, the other players, He, She, Everybody
    WORD_SELECT_LIST_SUBJECTS = -80,            // I, the other players, Everybody, OTHER SUBJECTS
    WORD_SELECT_LIST_SPEAKER_AND_PLAYERS = -90, // I, the other players, Everybody
};

// The subject of a description message, set from its first word: the English, French, German and Spanish
// formatters pick the verb form that follows by it.
enum word_select_subject {
    WORD_SELECT_SUBJECT_I = 0,         // WORD_SELECT_WORD_I
    WORD_SELECT_SUBJECT_PLAYER = 1,    // another player by name
    WORD_SELECT_SUBJECT_EVERYBODY = 2, // WORD_SELECT_WORD_EVERYBODY
    WORD_SELECT_SUBJECT_OTHER = 3,     // he, she or any other word
};

// The words that carry the message's number (TWindowDD::classify_id); the values index
// word_select_numeric_limits.
enum word_select_number_kind {
    WORD_SELECT_NUMBER_MESETA = 0,
    WORD_SELECT_NUMBER_WEAPON = 1,
    WORD_SELECT_NUMBER_TECHNIQUE = 2, // its level
    WORD_SELECT_NUMBER_VISUAL_LOBBY = 3,
    WORD_SELECT_NUMBER_LEVEL = 4,
    WORD_SELECT_NUMBER_YEARS_OLD = 5,
    WORD_SELECT_NUMBER_KIND_COUNT = 6,
    WORD_SELECT_NUMBER_NONE = 7, // any other word: no number
};

struct TWindowDDValueList {
    s16 *values;
    s32 count;
};

// One row of the word select state table, indexed by TWindowDD::state.
struct TWindowDDStateEntry {
    u32 flags;     // 2: leaving the state drops the last word; 4: it adds a string to strings[4..]
    s16 prompt_id; // word shown in strings[2] while the state is open, -1 for none
    u8 pad_6[0x2];
};

extern TWindowDDStateEntry word_select_state_table[WORD_SELECT_STATE_COUNT];

// work_buffer and window_dd_buffer_a each hold 128 characters.
enum WindowDDBufferSize { WINDOW_DD_BUFFER_SIZE = 128 };

// Each player's name in window_dd_buffer_b takes 0x18 bytes.
enum PlayerNameBufferSize { PLAYER_NAME_BUFFER_SIZE = 0x18 };

struct TWindowDD : public TObject {
    static const char *class_name;
    static void *ws_data_fr;
    static TWindowDDValueList *ws_data_table;
    static TWindowDDValueList *ws_data_base;
    static char *work_buffer;
    static s32 data_language; // language of the loaded word select data
    // Twelve name strings of 0x18 bytes in window_dd_buffer_b, one per client id.
    static char **player_name_buffers;
    // Six word lists allocated as one block; their ids live in word_select_word_storage.
    static TWindowDDValueList *word_select_lists;
    TWindowDD(TObject *parent, WordSelectMessage *output);
    virtual ~TWindowDD();
    virtual void run_task();
    s16 menu_index; // Its address is the input context of the button tests.
    u8 pad_1e[0x2];
    s32 depth; // levels opened so far; each has a word window
    TWindowDD_WS_Word *word_windows[8];
    word_select_state level_states[8];  // the state a level was in when the next level was opened
    TWindowDD_WS_String *labels[6];     // SELECT, NEXT, the entry text, the message text and two cursor labels
    TWindowDD_WS_ScrollBar *scroll_bar; // shows where the visible rows sit in the word list
    TWindowWordSelectMode *mode_window; // the three-row mode indicator
    TWindowInputNumber *number_window;  // the TWindowInputNumber of a numeric entry
    s32 list_ids[3];                    // element lists of pages depth .. depth + 2
    s32 result_flags;
    s32 token_pushed; // 1 once a word of the message has been taken from the list
    s32 last_selected_id;
    s32 enemies_active;
    s32 selection_confirmed;
    word_select_dialog_state dialog_state;
    s32 pending_transition;  // word_select_transition
    word_select_state state; // run_state's switch
    word_select_state next_state;
    s32 dialog_locked;
    s32 extra_window_count;
    WordSelectMessage *output;       // the caller's message, written when the player accepts
    WordSelectMessage message;       // the message being composed
    WordSelectMessage final_message; // copied to output when the player accepts
    s16 selected_word;
    u8 pad_fe[0x2];
    s32 pad_100;
    s32 pad_104;
    static s32 apply_both_choices(void *unused, s32 buttons);
    static s32 check_all_ready(s32 floor);
    void handle_description_state();
    void handle_description_subject_state();
    void handle_japanese_noun_state();
    void handle_japanese_topic_state();
    void handle_question_phrase_state();
    void handle_question_word_state();
    void handle_fixed_phrase_state();
    static TWindowDDValueList *get_element_ptr(s32 list_id);
    virtual void render();
    void reset_selection(WordSelectMessage *message);
    static void copy_chat_entry(WordSelectMessage *dst, WordSelectMessage *src);
    static void build_player_word_lists();
    static void free_buffers();
    static void open(WordSelectMessage *message, u16 speaker);
    static s32 is_levelled_technique_word(s16 id);
    static s32 is_rememberable_word(s16 id);
    static s32 is_weapon_word(s16 id);
    static s32 is_topic_word(s16 id);
    s32 get_initial_word_select_list();
    s32 has_menu_selection();
    static s16 read_indexed_value(s32 entry_index, s32 value_index);
    static s16 read_resolved_value(s32 entry_id, s32 value_index);
    static void append_word_select_entry_words(WordSelectMessage *entry, char *buf, s32 *pos);
    static void append_word_select_word(WordSelectMessage *entry, s16 id, char *buf, s32 *pos);
    static void append_word_select_word_with_number(WordSelectMessage *entry, s16 id, const char *word, char *buf,
                                                    s32 *pos);
    static void append_word_select_token(s16 id, char *buf, s32 *pos);
    static void convert_japanese_conversation(WordSelectMessage *src, WordSelectMessage *dst);
    static void append_word_inside_phrase(WordSelectMessage *src, s16 id, const char *verb, const char *phrase,
                                          char *buf, s32 *pos);
    static word_select_number_kind classify_id(s16 id);
    static s32 get_player_battle_flag_state(u16 client);
    static s32 is_non_topic_word(s16 id);
    void destroy_menu_entry(s32 offset);
    void set_item_pos(s32 i);
    TWindowDD_WS_Word *init_last_child();
    s32 setup_entry(s16 id);
    s16 get_current_child_index();
    TWindowDDStateEntry *get_state_entry(word_select_state state);
    void move_label_to_start(s32 index);
    void refresh_sub(TWindowDD_WS_Word *page);
    void apply_input(TWindowDD_WS_Word *page);
    void dim_next_page(TWindowDD_WS_Word *page);
    void update(TWindowDD_WS_Word *child);
    void set_default_coords(TWindowDD_WS_Word *child);
    void init_layout(TWindowDD_WS_Word *child);
    void set_default_positions(TWindowDD_WS_Word *child);
    static void spawn_window();
    static void play_se();
    static void play_sound();
    int test_input_flag_4();
    s32 get_word_select_context();
    void build_item_list();
    // Word-select entry value lookups per language; get_entry_value_by_language picks one by data_language.
    s32 get_entry_value_french(u32 select_state, s32 entry_id, s32 value_index);
    s32 get_entry_value_german(u32 select_state, s32 entry_id, s32 value_index);
    s32 get_entry_value_spanish(u32 select_state, s32 entry_id, s32 value_index);
    s32 get_entry_value_english(u32 select_state, s32 entry_id, s32 value_index);
    s32 get_entry_value_japanese(u32 select_state, s32 entry_id, s32 value_index);
    s32 get_mode_code();
    void set_state();
    void close_all_windows();
    static s32 can_append_chars(s32 need, s32 *pos);
    static void format_message(WordSelectMessage *message, char *text, u16 player);
    static s32 format_french_message(WordSelectMessage *words, char *text, u16 player);
    static s32 format_german_message(WordSelectMessage *words, char *text, u16 player);
    static s32 format_spanish_message(WordSelectMessage *words, char *text, u16 player);
    static s32 format_english_message(WordSelectMessage *words, char *text, u16 player);
    static s32 format_entry_text(WordSelectMessage *words, char *text);
    static void append_prompt_newline(char *buf, s32 *pos);
    // The index of word id in the inflected-form lists (ids 0x5FA-0x682, 0 outside them).
    static s32 inflected_word_slot(s16 id);
    // The index of word id in ws_word_form_index (ids 0x2C9-0x552, 0 outside them).
    static s32 word_form_slot(s16 id);
    static void show_message_by_count(char *buf, s32 *pos);
    static void maybe_scroll(char *buf, s32 *pos);
    static s32 count_chars_since_newline(const char *buf, s32 *pos);
    static void append_char(s8 c, char *buf, s32 *pos);
    static void append_string(const char *str, char *buf, s32 *pos);
    static TWindowDDValueList *get_entry(s32 index);
    void handle_form_state();
    void update_selection_state();
    void handle_object_state();
    void apply_entry_layout();
    void handle_verb_state();
    s32 update_close_flag();
    void handle_target_state();
    void run_state();
    void handle_answer_state();
    void handle_japanese_predicate_state();
    void handle_topic_state();
    void handle_subject_state();
    void handle_end_mark_state();
    void store_selected_word();
    void store_selected_word_plain();
    void begin_word_select_state();
    void advance_word_select_level();
    void pop_menu_level();
    void open_numeric_parameter_input(s32 minimum, s32 maximum, s32 initial);
    TWindowDD_WS_Word *commit_word_select_level();
    void take_word_select_word(TWindowDD_WS_Word *word_window);
    TWindowDD_WS_Word *get_or_create_word_select_child(s32 offset, s32 id);
    void refresh_word_select_child_list();
    void refresh_word_select_message(WordSelectMessage *message);
    void create_word_select_cursor_label(s32 slot);
    void move_next_label_after_wide_page();
    void update_word_select_child_position(s32 index);
    s32 is_word_select_cancel_input();
    s32 update_numeric_parameter_input();
    void finish_word_select();
};

#include <stddef.h>
LAYOUT_ASSERT(WindowListSize, sizeof(TWindowDDValueList) == 8);
LAYOUT_ASSERT(WindowListCountOffset, offsetof(TWindowDDValueList, count) == 4);

s32 TWindowDD_check_input_mask(void *input_context, s32 mask);
void measure_message_text_width_default(TWindowItemString *entry);
s32 get_entry_value_by_language(TWindowDD *window, u32 state, s32 entry_id, s32 value_index);
void load_word_select_data(void);
void clear_window_dd_nodes(void);
void ws_data_load(void);

extern char *window_dd_buffer_a;
extern char *window_dd_buffer_b;

// Header of a word select data file (ws_data_<language>.bin, loaded by ws_data_load).
// The Japanese file has only the first four tables; the US file stores the
// form index before the form lists, the European files after them. The
// German and French files end with the form index; the Spanish one goes on.
struct WordSelectDataUS {
    char **word_strings;
    TWindowDDValueList *base;
    TWindowDDValueList *table;
    s16 *word_string_index;
    TWindowDDValueList *word_variant_lists;
    u8 *word_form_index;
    TWindowDDValueList *word_form_lists;
};

struct WordSelectDataDEFR {
    char **word_strings;
    TWindowDDValueList *base;
    TWindowDDValueList *table;
    s16 *word_string_index;
    TWindowDDValueList *word_variant_lists;
    TWindowDDValueList *word_form_lists;
    u8 *word_form_index;
};

struct WordSelectDataEU : WordSelectDataDEFR {
    u8 pad_1C[4];
    u8 *spanish_prefix_categories;
};

extern s16 *word_select_word_storage;
// Word strings of the loaded ws_data archive and the string index of each word id.
extern char **ws_word_strings;
extern s16 *ws_word_string_index;
extern s32 window_dd_element_count;
extern s32 twindowdd_entry_count;
// Archive words 4-6 (not in Japanese): two variant lists for the verbs (WORD_SELECT_WORD_FIRST_VERB..LAST_VERB),
// three inflected-form lists for word ids 0x5FA-0x682 plus a list of words used without a lead-in, and the form
// (0-3) each word id 0x2C9-0x552 selects. Names inferred from the formatters.
extern TWindowDDValueList *ws_word_variant_lists;
extern TWindowDDValueList *ws_word_form_lists;
extern u8 *ws_word_form_index;
// Spanish prefix categories, loaded from the word-select archive header.
extern u8 *ws_spanish_prefix_categories;
// The loaded ws_data_<lang>.bin archives (French goes to TWindowDD::ws_data_fr).
extern void *ws_data_jp;
extern void *ws_data_us;
extern void *ws_data_es;
extern void *ws_data_de;
extern char *word_page_select_label;
extern s8 word_page_select_label_set;
extern char *word_page_next_label;
extern s8 word_page_next_label_set;
// Word id the last word-select message used; -1 when none (reset_selection).
extern s16 remembered_word_select_id;

struct WindowDrawContext;
struct NJS_TEXTURE_VTX;

// Texture coordinates of the word-select quad sets, filled from window_dd_quad_positions.
extern NJS_POINT2 word_select_quad_points[7][8];
extern const NJS_POINT2 window_dd_quad_positions[7];
extern const f32 window_dd_quad_scales[8];
void set_frame_row_vertices_y(WindowDrawContext *context, NJS_TEXTURE_VTX *vertices, s32 row);
void set_frame_column_vertices_x(WindowDrawContext *context, NJS_TEXTURE_VTX *vertices);
f32 word_select_inverse_depth(f32 depth, f32 offset);
const char *get_word_select_token_text(s16 id);
void handle_6x74_word_select(game_subcommand *subcommand);

// Recent word-select ids (push_recent_id) and the two ws data tables init_ws_data_tables checked.
struct WsRecentState {
    s16 ids[16];
    TWindowDDValueList *data_base;  // TWindowDD::ws_data_base
    TWindowDDValueList *data_table; // TWindowDD::ws_data_table
    s16 *data_base_values;
    s16 *data_table_values;
    s32 entry_count; // both lists' count, restored by clear_window_dd_nodes
};

extern WsRecentState ws_recent_state;

// Entry counts of lookup_word_form_category's id lists (.sdata2, after the lists).
extern const s32 question_form_id_count;
extern const s32 conversation_form_id_count;
extern const s32 list_all_form_id_count;
extern const s32 answer_form_id_count;

s32 get_word_select_type_state(word_select_form_column column, s32 word);
// The confirm handler's lookups for the chosen word id: its next state and its message type.
word_select_state get_word_next_state(TWindowDD *window, s32 id);
word_select_message_type get_word_message_type(TWindowDD *window, s16 id);
// Moves id to the front of the recent word-select ids.
void push_recent_id(s16 id);
// Upper bounds of the numeric word-select entries, indexed by TWindowDD::classify_id.
extern const s32 word_select_numeric_limits[WORD_SELECT_NUMBER_KIND_COUNT];
extern const f32 window_dd_row_height;
extern const s32 window_dd_tween_ticks;
extern const f32 window_dd_visible_rows;
extern const f32 window_dd_frame_margin;
extern const f32 word_page_x;
extern const f32 word_page_y;
extern const f32 word_page_width;
extern const f32 word_page_height;
extern const f32 word_page_depth;
extern const f32 window_dd_texel_scale;
extern const f32 window_dd_cap_width;
extern const f32 scroll_bar_tile_width;
extern const f32 scroll_bar_tile_height;
extern const f32 scroll_arrow_up_u;
extern const f32 scroll_arrow_down_u;
extern const f32 scroll_arrow_v;
extern const f32 scroll_arrow_size;
extern const f32 scroll_arrow_texture_height;
extern const f32 word_row_strip_v;
extern const f32 word_row_strip2_v;
extern const f32 mode_texel_scale;
extern const f32 mode_row_texture_height;
extern const f32 window_dd_frame_margin_y;
extern const f32 word_label_hidden_x;
extern const f32 word_label_hidden_right_x;
extern const f32 word_prompt_hidden_y;
extern const f32 wide_word_page_width;
extern const f32 next_word_page_x;
extern const f32 next_word_page_y;
extern const f32 next_word_page_width;
extern const f32 next_word_page_height;
extern const f32 word_page_exit_x;
extern const f32 last_word_page_x;
extern const f32 last_word_page_y;
extern const f32 last_word_page_width;
extern const f32 last_word_page_height;
extern const f32 word_page_label_x;
extern const f32 word_page_label_y;
extern const f32 word_page_label_width;
extern const f32 next_word_page_label_x;
extern const f32 next_word_page_label_y;
extern const f32 next_word_page_label_width;
extern const f32 scroll_bar_width;
extern const f32 scroll_bar_height;
extern const f32 scroll_bar_x;
extern const f32 scroll_bar_y;
extern const f32 scroll_arrow_margin;
extern const f32 word_prompt_x;
extern const f32 word_prompt_y;
extern const f32 word_prompt_width;
extern const f32 cursor_label_x;
extern const f32 cursor_label_y;
extern const f32 cursor_label_width;
extern const f32 cursor_label2_x;
extern const f32 cursor_label2_y;
extern const f32 message_label_x;
extern const f32 message_label_y;
extern const f32 message_label_width;
extern const f32 mode_window_x;
extern const f32 mode_window_y;
extern const f32 mode_window_placement_x;
extern const f32 mode_window_placement_y;
extern const f32 wide_mode_window_x;
extern const f32 wide_next_word_page_x;
extern const u32 window_dd_color_white;
extern const u32 window_dd_color_black;
extern const f32 word_label_depth;
extern const f32 scroll_bar_depth;
extern const f32 word_cursor_depth;
extern const f32 mode_window_depth;

void init_ws_data_tables();

// lookup_word_form_category's id lists: an id found in a list gives that entry's category.
struct WordFormIds {
    const s32 *ids;
    s32 count;
    word_select_form_category category;
};

word_select_form_category lookup_word_form_category(s32 word);

#endif
