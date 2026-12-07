#ifndef PSO_UI_WINDOW_WORDSELECTMESSAGE_H
#define PSO_UI_WINDOW_WORDSELECTMESSAGE_H

#include "types.h"
#include "pso/network/protocol/protocol_types.h"

// Word ids (WordSelectMessage::ids, the values of the element lists): the words the code treats specially, named
// after their text in ws_data_us.bin. An id indexes the data file's word string index; the ids are the same in
// every language.
enum word_select_word_id {
    WORD_SELECT_WORD_CREATE_A_QUESTION = 0x0B,
    WORD_SELECT_WORD_CREATE_A_CONVERSATION = 0x0C,
    WORD_SELECT_WORD_LIST_ALL = 0x0D,
    WORD_SELECT_WORD_FIRST_TOPIC = 0x37, // "TOPIC: ITEM"
    WORD_SELECT_WORD_TOPIC_USER_INFORMATION = 0x43,
    WORD_SELECT_WORD_TOPIC_HOBBY = 0x44,
    WORD_SELECT_WORD_LAST_TOPIC = 0x45, // "TOPIC: COUNTRY"
    // The fixed phrases that have a list of recommended answers ("Are you free?" .. "Where shall we meet?").
    WORD_SELECT_WORD_FIRST_ANSWERABLE_PHRASE = 0x7F,
    WORD_SELECT_WORD_LAST_ANSWERABLE_PHRASE = 0x138,
    WORD_SELECT_WORD_I = 0x2C4,
    WORD_SELECT_WORD_HE = 0x2C5,
    WORD_SELECT_WORD_SHE = 0x2C6,
    WORD_SELECT_WORD_EVERYBODY = 0x2C7,
    WORD_SELECT_WORD_OTHER_SUBJECTS = 0x2C8,
    WORD_SELECT_WORD_MESETA = 0x2E4,
    WORD_SELECT_WORD_FIRST_WEAPON = 0x300,    // SABER
    WORD_SELECT_WORD_LAST_WEAPON = 0x395,     // RABBIT WAND
    WORD_SELECT_WORD_FIRST_TECHNIQUE = 0x45D, // FOIE
    WORD_SELECT_WORD_RYUKER = 0x46D,
    WORD_SELECT_WORD_REVERSER = 0x46E,
    WORD_SELECT_WORD_LAST_TECHNIQUE = 0x46F, // RESTA
    WORD_SELECT_WORD_VISUAL_LOBBY = 0x4F3,
    WORD_SELECT_WORD_FIRST_VERB = 0x5AC, // "want"
    WORD_SELECT_WORD_LAST_VERB = 0x5F9,  // "have plans to go to"
    WORD_SELECT_WORD_LEVEL = 0x635,
    WORD_SELECT_WORD_YEARS_OLD = 0x650,
    WORD_SELECT_WORD_QUESTION_MARK = 0x685,
    WORD_SELECT_WORD_EXCLAMATION_MARK = 0x686,
    WORD_SELECT_WORD_PROMPT_SELECT_FORM = 0x687,
    WORD_SELECT_WORD_PROMPT_SELECT_TARGET = 0x688,
    WORD_SELECT_WORD_PROMPT_SELECT_QUESTION_WORD = 0x689, // "Select doubt pronoun"
    WORD_SELECT_WORD_PROMPT_SELECT_TOPIC = 0x68A,
    WORD_SELECT_WORD_PROMPT_SELECT_SUBJECT = 0x68B,
    // The players' names by client id (TWindowDD::player_name_buffers), not in the data file.
    WORD_SELECT_WORD_FIRST_PLAYER = 0x68C,
    WORD_SELECT_WORD_LAST_PLAYER = 0x697,
    // The subject of a question that names none: it has no text of its own, the formatters write "you".
    WORD_SELECT_WORD_YOU = 0x698,
};

// WordSelectMessage::type: which words the ids are, so the formatters of each language can order them.
enum word_select_message_type {
    WORD_SELECT_MESSAGE_PHRASE = 1,   // a fixed phrase or an answer (with its number), then the target
    WORD_SELECT_MESSAGE_QUESTION = 2, // question word, question phrase, target
    // Topic word, noun, predicate, end mark, as CREATE A CONVERSATION builds it in Japanese: the other
    // languages' formatters read it as a sentence or a description (convert_japanese_conversation).
    WORD_SELECT_MESSAGE_JAPANESE_CONVERSATION = 3,
    WORD_SELECT_MESSAGE_SENTENCE = 4,        // subject, verb, object, end mark
    WORD_SELECT_MESSAGE_DESCRIPTION = 5,     // subject, description, end mark
    WORD_SELECT_MESSAGE_LIST_ALL_PHRASE = 6, // a phrase chosen through LIST ALL
};

// A word-select message as it is sent (the 6x74 payload): the chosen word ids, what they are about, and a
// number some words carry (levels, amounts). The chat packet carries all 0x1C bytes.
struct WordSelectMessage {
    s16 count;
    s16 type; // word_select_message_type
    s16 ids[8];
    s32 numeric_parameter;
    s32 reserved; // zeroed by init, copied and byte-swapped, never read

    void init();
    void reset_numeric_parameter();
    void set_numeric_parameter(s32 value);
    s32 get_numeric_parameter();
    void set_last_token(s16 id);
    void pop_token();
    void push_token(s16 id);
    void bswap();
    void remember_selected_id();
    void format_list_all_phrase(char *buf, s32 *pos);
};

LAYOUT_ASSERT(WordSelectMessage_size, sizeof(WordSelectMessage) == 0x1C);

// 6x74: A word-select chat message. Sent by G_WordSelect_6x74::send_message; received by
// handle_6x74_word_select, which opens it in the word-select window. Size checked: init_header
// sets the header size to 8 words.
struct G_WordSelect_6x74 : game_subcommand {
    u8 subcommand;
    u8 size;
    u16 client_id; // bswap_message swaps only the message, so this travels big-endian
    WordSelectMessage message;

    void init_header();
    void bswap_message();
    void send();
    static void send_message(WordSelectMessage *message);
};

LAYOUT_ASSERT(G_WordSelect_6x74_size, sizeof(G_WordSelect_6x74) == 0x20);

#endif
