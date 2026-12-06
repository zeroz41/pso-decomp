#include "types.h"
#include "pso/ui/window/TWindowDD.h"
#include "ArrayCount.h"
#include "pso/ui/Language.h"

#pragma pool_data off

// Indexed [category][column] by get_word_select_type_state.
static const s32 word_select_type_state_table[WORD_SELECT_FORM_CATEGORY_COUNT][WORD_SELECT_FORM_COLUMN_COUNT] = {
    { WORD_SELECT_MESSAGE_QUESTION, WORD_SELECT_STATE_QUESTION_WORD },
    { WORD_SELECT_MESSAGE_JAPANESE_CONVERSATION, WORD_SELECT_STATE_JAPANESE_TOPIC },
    { WORD_SELECT_MESSAGE_SENTENCE, WORD_SELECT_STATE_TOPIC },
    { WORD_SELECT_MESSAGE_LIST_ALL_PHRASE, WORD_SELECT_STATE_LIST_ALL_PHRASE },
    { WORD_SELECT_MESSAGE_PHRASE, WORD_SELECT_STATE_ANSWER },
    { WORD_SELECT_MESSAGE_PHRASE, WORD_SELECT_STATE_FIXED_PHRASE },
};
static const s32 question_form_ids[] = { WORD_SELECT_WORD_CREATE_A_QUESTION };
static const s32 conversation_form_ids[] = { WORD_SELECT_WORD_CREATE_A_CONVERSATION };
static const s32 list_all_form_ids[] = { WORD_SELECT_WORD_LIST_ALL };
// "FIXED:ANSWERS", "Fixed:Reply/Confirmation" (twice), "Fixed:Recommended answer".
static const s32 answer_form_ids[] = { 2, 15, 24, 47 };

word_select_form_category lookup_word_form_category(s32 word) {
    static WordFormIds categories[4] = {
        { question_form_ids, question_form_id_count, WORD_SELECT_FORM_QUESTION },
        { conversation_form_ids, conversation_form_id_count, WORD_SELECT_FORM_CONVERSATION },
        { list_all_form_ids, list_all_form_id_count, WORD_SELECT_FORM_LIST_ALL },
        { answer_form_ids, answer_form_id_count, WORD_SELECT_FORM_ANSWER },
    };
    word_select_form_category r = WORD_SELECT_FORM_FIXED_PHRASE;
    s32 i;
    s32 j;
    WordFormIds *e;
    const s32 *list;
    for (i = 0; i < ARRAY_COUNT(categories); i++) {
        e = &categories[i];
        list = e->ids;
        for (j = 0; j < e->count; j++) {
            if (word == list[j]) {
                r = e->category;
                break;
            }
        }
        if (r != WORD_SELECT_FORM_FIXED_PHRASE) {
            break;
        }
    }
    if (r == WORD_SELECT_FORM_CONVERSATION && TWindowDD::data_language == LANGUAGE_JAPANESE) {
        r = WORD_SELECT_FORM_JAPANESE_CONVERSATION;
    }
    return r;
}

s32 get_word_select_type_state(word_select_form_column column, s32 word) {
    return word_select_type_state_table[lookup_word_form_category(word)][column];
}

void init_ws_data_tables() {
    TWindowDDValueList *a = TWindowDD::ws_data_base;
    TWindowDDValueList *b;
    s32 i;
    s32 x;
    s32 y;
    if (a == NULL || (b = TWindowDD::ws_data_table) == NULL) {
        return;
    }
    for (i = 0; i < ARRAY_COUNT(ws_recent_state.ids); i++) {
        ws_recent_state.ids[i] = -1;
    }
    ws_recent_state.data_base = a;
    ws_recent_state.data_table = b;
    ws_recent_state.data_base_values = a->values;
    ws_recent_state.data_table_values = b->values;
    if (ws_recent_state.data_base_values == 0 || ws_recent_state.data_table_values == 0) {
        return;
    }
    x = a->count;
    y = b->count;
    if (x < 1 || y < 1 || x != y) {
        return;
    }
    ws_recent_state.entry_count = x;
}

void clear_window_dd_nodes(void) {
    if (ws_recent_state.data_base == NULL || ws_recent_state.data_table == NULL) {
        return;
    }
    ws_recent_state.data_base->count = ws_recent_state.entry_count;
    ws_recent_state.data_table->count = ws_recent_state.entry_count;
    ws_recent_state.data_base = NULL;
    ws_recent_state.data_table = NULL;
    ws_recent_state.data_base_values = 0;
    ws_recent_state.data_table_values = 0;
}

void push_recent_id(s16 id) {
    s32 i;
    if (id != ws_recent_state.ids[0]) {
        for (i = ARRAY_COUNT(ws_recent_state.ids) - 1; i > 0; i--) {
            ws_recent_state.ids[i] = ws_recent_state.ids[i - 1];
        }
        ws_recent_state.ids[0] = id;
    }
}

// Defined after lookup_word_form_category: its local static table comes first in .data.
WsRecentState ws_recent_state = { 0 };

__declspec(section ".sdata2") extern const s32 question_form_id_count = 1;
__declspec(section ".sdata2") extern const s32 conversation_form_id_count = 1;
__declspec(section ".sdata2") extern const s32 list_all_form_id_count = 1;
__declspec(section ".sdata2") extern const s32 answer_form_id_count = 4;
