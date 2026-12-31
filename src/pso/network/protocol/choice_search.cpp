#include "types.h"
#include "pso/network/protocol/choice_search.h"
#include "pso/network/protocol/packet_classes.h"
#include "pso/network/TPlyMeetUserExtension.h"
#include "pso/player/TPlyGuildCardTag.h"
#include "pso/system/CharacterSaveRecordLookup.h"
#include "pso/system/ChoiceSearchSelection.h"
#include "pso/system/memory.h"
#include "pso/ui/chat/TWindowSubSymbolChat.h"
#include "pso/ui/window/TWindowSubComCard.h"

TRecvChoiceSearchOptions *choice_search_options;
ChoiceSearchResultList *choice_search_results;

void reset_choice_search_data() {
    choice_search_options = NULL;
    choice_search_results = NULL;
}

void free_choice_search_data() {
    if (choice_search_results != NULL) {
        delete choice_search_results;
        choice_search_results = NULL;
    }
    if (choice_search_options != NULL) {
        delete choice_search_options;
        choice_search_options = NULL;
    }
}

void store_choice_search_options(TRecvChoiceSearchOptions *options) {
    if (choice_search_options == NULL) {
        choice_search_options = new TRecvChoiceSearchOptions;
    }
    *choice_search_options = *options;
}

TPlyMeetUserExtension::TPlyMeetUserExtension() {}

ChoiceSearchResult::ChoiceSearchResult() {}

ChoiceSearchResultList::ChoiceSearchResultList() {}

void store_choice_search_results(ChoiceSearchResultList *results) {
    if (choice_search_results == NULL) {
        choice_search_results = new ChoiceSearchResultList;
    }
    *choice_search_results = *results;
}

void clear_choice_search_selections(ChoiceSearchSelection *arr) {
    s32 i;
    for (i = 0; i < 5; i++) {
        arr->parent_choice_id = 0;
        arr->choice_id = 0;
        arr++;
    }
}

void rebuild_choice_search_selections(ChoiceSearchSelections *selections, TRecvChoiceSearchOptions *chr_select) {
    s32 i;
    s32 n;
    u16 id;
    u32 k;
    ChoiceSearchSelection *dst;
    ChoiceSearchOption *e;
    ChoiceSearchSelections tmp;
    tmp = *selections;
    clear_choice_search_selections(selections->entries);
    n = chr_select->header.flags;
    dst = selections->entries;
    e = chr_select->entries;
    i = 0;
    while (i < n) {
        if (e->choice.parent_choice_id == 0) {
            id = dst->parent_choice_id = e->choice.choice_id;
            k = find_choice_search_value(tmp.entries, id);
            dst->choice_id = (u16)find_table_entry_id(chr_select, id, k);
            dst++;
        }
        i++;
        e++;
    }
}

TRecvChoiceSearchOptions *TWindowSubComCard::get_choice_search_options() {
    return choice_search_options;
}

void TWindowSubComCard::release() {
    if (choice_search_results != NULL) {
        delete choice_search_results;
        choice_search_results = NULL;
    }
}

ChoiceSearchResultList *TWindowSubComCard::get_choice_search_results() {
    return choice_search_results;
}

s32 find_choice_search_value(ChoiceSearchSelection *selections, u16 parent_choice_id) {
    s32 i;
    for (i = 0; i < 5; i++) {
        if (selections->parent_choice_id == parent_choice_id) {
            return selections->choice_id;
        }
        selections++;
    }
    return 0;
}

void set_value_by_key(ChoiceSearchSelection *arr, u16 key, s32 val) {
    s32 i;
    for (i = 0; i < 5; i++) {
        if (arr->parent_choice_id == key) {
            arr->choice_id = val;
            return;
        }
        arr++;
    }
}

u32 find_table_entry_id(TRecvChoiceSearchOptions *options, u16 parent_choice_id, u32 choice_id) {
    s32 i;
    ChoiceSearchOption *e;
    if (choice_id == 0) {
        return 0;
    }
    e = options->entries;
    for (i = 0; i < options->header.flags; i++) {
        if (e->choice.parent_choice_id == parent_choice_id && e->choice.choice_id == choice_id) {
            return e->choice.choice_id;
        }
        e++;
    }
    return 0;
}

void copy_choice_search_selections(ChoiceSearchSelection *selections, TPlyChoiceSearchConfig *config) {
    s32 i;
    TPlyChoiceSearchConfig::Entry *entry = config->entries;
    for (i = 0; i < 5; i++) {
        entry->parent_choice_id = selections->parent_choice_id;
        entry->choice_id = selections->choice_id;
        selections++;
        entry++;
    }
}

int quest_hack_check_a_stub(void) {
    return 0;
}

int quest_hack_check_b_stub(void) {
    return 0;
}
