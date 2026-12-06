#pragma defer_codegen off
#include "pso/ui/window/WordSelectMessage.h"
#include "pso/system/MallocLoadFilePrc.h"
#include "types.h"
#include <string.h>
#include "pso/ui/window/TWindowDD.h"
#include "pso/player/PlayerSlots.h"
#include "pso/network/client_id.h"
#include "pso/ui/window/TWindowCtrl.h"
#include "pso/ui/window/WindowVertexBufferAbi.h"
#include <ginja/GinjaMaterialState.h>
#include "pso/ui/Language.h"
#include "pso/ui/window/WindowDrawContext.h"
#include "pso/ui/window/TWindowDD_WS_ScrollBar.h"
#include "pso/ui/window/WindowTextEntry.h"
#include "pso/ui/window/TWindowBase.h"
#include "pso/ui/window/TWindowDD_WS_String.h"
#include "pso/ui/window/TWindowInputNumber.h"
#include "pso/ui/window/TWindowWordSelectMode.h"
#include "pso/ui/window/TWindowDD_WS_Word.h"
#include "pso/player/TObjPlayer.h"
#include "pso/ui/window/TextBuilder.h"
#include "pso/network/TLobby.h"
#include "pso/quest/challenge/ChallengeMode.h"
#include "pso/ui/chat/TWindowSubSymbolChatPartsSet.h"
#include "pso/system/task/TObject.h"
#include "pso/map/FloorArea.h"
#include "pso/object/base/TObjCharaHelpers.h"
#include "pso/system/NinjaTypes.h"
#include "pso/system/vector.h"
#include "pso/system/SoundEffect.h"
#include "pso/network/TGameProtocol.h"
#include "pso/system/byteswap.h"
#include "pso/system/ToUpperLatin1.h"
#include "pso/ui/window/TWindowDD_WordSelect.h"
#include "pso/object/base/EntityId.h"
#include "ArrayCount.h"
#include "fused.h"

s32 TWindowDD::get_entry_value_french(u32 mode, s32 entry_id, s32 value_index) {
    s32 v;
    switch (mode) {
    case WORD_SELECT_STATE_FORM:
        v = read_indexed_value(get_initial_word_select_list(), value_index);
        if (v == WORD_SELECT_LIST_CONTEXT_PHRASES) {
            switch (this->get_word_select_context()) {
            case WORD_SELECT_CONTEXT_PIONEER2:
                v = 0x10;
                break;
            case WORD_SELECT_CONTEXT_LOBBY:
                v = 0xF;
                break;
            case WORD_SELECT_CONTEXT_FIELD_ENEMIES:
                v = 0x12;
                break;
            case WORD_SELECT_CONTEXT_FIELD:
                v = 0x11;
                break;
            case WORD_SELECT_CONTEXT_BATTLE:
                v = 0x13;
                break;
            case WORD_SELECT_CONTEXT_CHALLENGE:
                v = 0x14;
                break;
            }
        }
        break;
    case WORD_SELECT_STATE_FIXED_PHRASE:
    case WORD_SELECT_STATE_LIST_ALL_PHRASE:
    case WORD_SELECT_STATE_QUESTION_PHRASE:
        v = WORD_SELECT_LIST_TARGETS;
        break;
    case WORD_SELECT_STATE_ANSWER: {
        s16 resolved = read_resolved_value(entry_id, value_index);
        if (is_topic_word(resolved)) {
            if (resolved == WORD_SELECT_WORD_TOPIC_USER_INFORMATION) {
                v = WORD_SELECT_LIST_PEOPLE;
            } else if (resolved == WORD_SELECT_WORD_TOPIC_HOBBY) {
                v = WORD_SELECT_LIST_SPEAKER_AND_PLAYERS;
            } else {
                v = WORD_SELECT_LIST_SUBJECTS;
            }
        } else {
            v = WORD_SELECT_LIST_TARGETS;
        }
        break;
    }
    case WORD_SELECT_STATE_QUESTION_WORD:
        v = read_indexed_value(0xE, value_index);
        break;
    case WORD_SELECT_STATE_TOPIC: {
        s16 t = read_resolved_value(0xF9, value_index);
        if (t == WORD_SELECT_WORD_TOPIC_USER_INFORMATION) {
            v = WORD_SELECT_LIST_PEOPLE;
        } else if (t == WORD_SELECT_WORD_TOPIC_HOBBY) {
            v = WORD_SELECT_LIST_SPEAKER_AND_PLAYERS;
        } else {
            v = WORD_SELECT_LIST_SUBJECTS;
        }
    } break;
    case WORD_SELECT_STATE_SUBJECT:
        if (read_resolved_value(WORD_SELECT_LIST_SUBJECTS, value_index) == WORD_SELECT_WORD_OTHER_SUBJECTS) {
            v = TWindowDD::ws_data_table[15].values[this->selected_word - WORD_SELECT_WORD_FIRST_TOPIC];
        } else {
            v = TWindowDD::ws_data_table[16].values[this->selected_word - WORD_SELECT_WORD_FIRST_TOPIC];
        }
        break;
    case WORD_SELECT_STATE_VERB:
        v = read_indexed_value(0xF, this->selected_word - WORD_SELECT_WORD_FIRST_TOPIC);
        break;
    case WORD_SELECT_STATE_OBJECT:
        v = WORD_SELECT_LIST_END_MARKS;
        break;
    case WORD_SELECT_STATE_DESCRIPTION_SUBJECT:
        v = read_indexed_value(0x11, this->selected_word - WORD_SELECT_WORD_FIRST_TOPIC);
        break;
    case WORD_SELECT_STATE_DESCRIPTION:
        v = WORD_SELECT_LIST_END_MARKS;
        break;
    default:
        v = -1;
        break;
    }
    return v;
}

s32 TWindowDD::get_entry_value_german(u32 mode, s32 entry_id, s32 value_index) {
    s32 v;
    switch (mode) {
    case WORD_SELECT_STATE_FORM:
        v = read_indexed_value(get_initial_word_select_list(), value_index);
        if (v == WORD_SELECT_LIST_CONTEXT_PHRASES) {
            switch (this->get_word_select_context()) {
            case WORD_SELECT_CONTEXT_PIONEER2:
                v = 0x10;
                break;
            case WORD_SELECT_CONTEXT_LOBBY:
                v = 0xF;
                break;
            case WORD_SELECT_CONTEXT_FIELD_ENEMIES:
                v = 0x12;
                break;
            case WORD_SELECT_CONTEXT_FIELD:
                v = 0x11;
                break;
            case WORD_SELECT_CONTEXT_BATTLE:
                v = 0x13;
                break;
            case WORD_SELECT_CONTEXT_CHALLENGE:
                v = 0x14;
                break;
            }
        }
        break;
    case WORD_SELECT_STATE_FIXED_PHRASE:
    case WORD_SELECT_STATE_LIST_ALL_PHRASE:
    case WORD_SELECT_STATE_QUESTION_PHRASE:
        v = WORD_SELECT_LIST_TARGETS;
        break;
    case WORD_SELECT_STATE_ANSWER: {
        s16 resolved = read_resolved_value(entry_id, value_index);
        if (is_topic_word(resolved)) {
            if (resolved == WORD_SELECT_WORD_TOPIC_USER_INFORMATION) {
                v = WORD_SELECT_LIST_PEOPLE;
            } else if (resolved == WORD_SELECT_WORD_TOPIC_HOBBY) {
                v = WORD_SELECT_LIST_SPEAKER_AND_PLAYERS;
            } else {
                v = WORD_SELECT_LIST_SUBJECTS;
            }
        } else {
            v = WORD_SELECT_LIST_TARGETS;
        }
        break;
    }
    case WORD_SELECT_STATE_QUESTION_WORD:
        v = read_indexed_value(0xE, value_index);
        break;
    case WORD_SELECT_STATE_TOPIC: {
        s16 t = read_resolved_value(0xF9, value_index);
        if (t == WORD_SELECT_WORD_TOPIC_USER_INFORMATION) {
            v = WORD_SELECT_LIST_PEOPLE;
        } else if (t == WORD_SELECT_WORD_TOPIC_HOBBY) {
            v = WORD_SELECT_LIST_SPEAKER_AND_PLAYERS;
        } else {
            v = WORD_SELECT_LIST_SUBJECTS;
        }
    } break;
    case WORD_SELECT_STATE_SUBJECT:
        if (read_resolved_value(WORD_SELECT_LIST_SUBJECTS, value_index) == WORD_SELECT_WORD_OTHER_SUBJECTS) {
            v = TWindowDD::ws_data_table[15].values[this->selected_word - WORD_SELECT_WORD_FIRST_TOPIC];
        } else {
            v = TWindowDD::ws_data_table[16].values[this->selected_word - WORD_SELECT_WORD_FIRST_TOPIC];
        }
        break;
    case WORD_SELECT_STATE_VERB:
        v = read_indexed_value(0xF, this->selected_word - WORD_SELECT_WORD_FIRST_TOPIC);
        break;
    case WORD_SELECT_STATE_OBJECT:
        v = WORD_SELECT_LIST_END_MARKS;
        break;
    case WORD_SELECT_STATE_DESCRIPTION_SUBJECT:
        v = read_indexed_value(0x11, this->selected_word - WORD_SELECT_WORD_FIRST_TOPIC);
        break;
    case WORD_SELECT_STATE_DESCRIPTION:
        v = WORD_SELECT_LIST_END_MARKS;
        break;
    default:
        v = -1;
        break;
    }
    return v;
}

s32 TWindowDD::get_entry_value_spanish(u32 mode, s32 entry_id, s32 value_index) {
    s32 v;
    switch (mode) {
    case WORD_SELECT_STATE_FORM:
        v = read_indexed_value(get_initial_word_select_list(), value_index);
        if (v == WORD_SELECT_LIST_CONTEXT_PHRASES) {
            switch (this->get_word_select_context()) {
            case WORD_SELECT_CONTEXT_PIONEER2:
                v = 0x10;
                break;
            case WORD_SELECT_CONTEXT_LOBBY:
                v = 0xF;
                break;
            case WORD_SELECT_CONTEXT_FIELD_ENEMIES:
                v = 0x12;
                break;
            case WORD_SELECT_CONTEXT_FIELD:
                v = 0x11;
                break;
            case WORD_SELECT_CONTEXT_BATTLE:
                v = 0x13;
                break;
            case WORD_SELECT_CONTEXT_CHALLENGE:
                v = 0x14;
                break;
            }
        }
        break;
    case WORD_SELECT_STATE_FIXED_PHRASE:
    case WORD_SELECT_STATE_LIST_ALL_PHRASE:
    case WORD_SELECT_STATE_QUESTION_PHRASE:
        v = WORD_SELECT_LIST_TARGETS;
        break;
    case WORD_SELECT_STATE_ANSWER: {
        s16 resolved = read_resolved_value(entry_id, value_index);
        if (is_topic_word(resolved)) {
            if (resolved == WORD_SELECT_WORD_TOPIC_USER_INFORMATION) {
                v = WORD_SELECT_LIST_PEOPLE;
            } else if (resolved == WORD_SELECT_WORD_TOPIC_HOBBY) {
                v = WORD_SELECT_LIST_SPEAKER_AND_PLAYERS;
            } else {
                v = WORD_SELECT_LIST_SUBJECTS;
            }
        } else {
            v = WORD_SELECT_LIST_TARGETS;
        }
        break;
    }
    case WORD_SELECT_STATE_QUESTION_WORD:
        v = read_indexed_value(0xE, value_index);
        break;
    case WORD_SELECT_STATE_TOPIC: {
        s16 t = read_resolved_value(0xF9, value_index);
        if (t == WORD_SELECT_WORD_TOPIC_USER_INFORMATION) {
            v = WORD_SELECT_LIST_PEOPLE;
        } else if (t == WORD_SELECT_WORD_TOPIC_HOBBY) {
            v = WORD_SELECT_LIST_SPEAKER_AND_PLAYERS;
        } else {
            v = WORD_SELECT_LIST_SUBJECTS;
        }
    } break;
    case WORD_SELECT_STATE_SUBJECT:
        if (read_resolved_value(WORD_SELECT_LIST_SUBJECTS, value_index) == WORD_SELECT_WORD_OTHER_SUBJECTS) {
            v = TWindowDD::ws_data_table[15].values[this->selected_word - WORD_SELECT_WORD_FIRST_TOPIC];
        } else {
            v = TWindowDD::ws_data_table[16].values[this->selected_word - WORD_SELECT_WORD_FIRST_TOPIC];
        }
        break;
    case WORD_SELECT_STATE_VERB:
        v = read_indexed_value(0xF, this->selected_word - WORD_SELECT_WORD_FIRST_TOPIC);
        break;
    case WORD_SELECT_STATE_OBJECT:
        v = WORD_SELECT_LIST_END_MARKS;
        break;
    case WORD_SELECT_STATE_DESCRIPTION_SUBJECT:
        v = read_indexed_value(0x11, this->selected_word - WORD_SELECT_WORD_FIRST_TOPIC);
        break;
    case WORD_SELECT_STATE_DESCRIPTION:
        v = WORD_SELECT_LIST_END_MARKS;
        break;
    default:
        v = -1;
        break;
    }
    return v;
}

s32 TWindowDD::format_french_message(WordSelectMessage *src, char *buf, u16 player) {
    s32 k;
    s32 n;
    s32 m;
    s32 i;
    s32 pos;
    i = 0;
    pos = i;
    n = src->count;
    if (n == 0) {
        buf[0] = i;
        return 1;
    }
    switch (src->type) {
    case WORD_SELECT_MESSAGE_PHRASE:
        append_word_select_entry_words(src, buf, &pos);
        break;
    case WORD_SELECT_MESSAGE_QUESTION:
        if (n > 2) {
            n = 2;
        }
        for (m = 0; m < n; m++) {
            if (m == 1) {
                TWindowDD::append_char(' ', buf, &pos);
            }
            append_word_select_token(src->ids[m], buf, &pos);
        }
        TWindowDD::append_char('?', buf, &pos);
        if (src->count > 2) {
            TWindowDD::append_prompt_newline(buf, &pos);
            append_word_select_token(src->ids[2], buf, &pos);
        }
        break;
    case WORD_SELECT_MESSAGE_JAPANESE_CONVERSATION:
        if (n > 1) {
            WordSelectMessage copy;
            convert_japanese_conversation(src, &copy);
            pos = format_french_message(&copy, buf, player);
        } else {
            append_word_select_token(src->ids[0], buf, &pos);
        }
        break;
    case WORD_SELECT_MESSAGE_SENTENCE: {
        s32 id = src->ids[0];
        k = 0;
        if (id == WORD_SELECT_WORD_I) {
            append_word_select_token(id, buf, &pos);
        } else if (id == WORD_SELECT_WORD_EVERYBODY) {
            append_word_select_token(id, buf, &pos);
            TWindowDD::append_char(',', buf, &pos);
            TWindowDD::append_string(ws_word_strings[0xA58 / 4], buf, &pos);
            k = 2;
        } else if (id >= WORD_SELECT_WORD_FIRST_PLAYER && id <= WORD_SELECT_WORD_LAST_PLAYER) {
            append_word_select_token(id, buf, &pos);
            TWindowDD::append_char(',', buf, &pos);
            TWindowDD::append_string(ws_word_strings[0xA4C / 4], buf, &pos);
            k = 1;
        } else if (id == WORD_SELECT_WORD_YOU) {
            TWindowDD::append_string(ws_word_strings[0xA4C / 4], buf, &pos);
            k = 1;
        }
        if (n > 1) {
            i = src->ids[1];
            TWindowDD::show_message_by_count(buf, &pos);
            if (k == 0) {
                append_word_select_token(i, buf, &pos);
            } else {
                TWindowDDValueList *p;
                if (k == 1) {
                    p = &ws_word_variant_lists[1];
                } else {
                    p = &ws_word_variant_lists[0];
                }
                TWindowDD::append_string(ws_word_strings[p->values[i - WORD_SELECT_WORD_FIRST_VERB]], buf, &pos);
            }
        }
        if (n > 2) {
            TWindowDD::show_message_by_count(buf, &pos);
            append_word_select_word(src, src->ids[2], buf, &pos);
        }
        if (n > 3) {
            append_word_select_token(src->ids[3], buf, &pos);
        }
        buf[0] = to_upper_latin1(buf[0]);
        break;
    }
    case WORD_SELECT_MESSAGE_DESCRIPTION: {
        s32 mode;
        k = src->ids[0];
        append_word_select_word(src, k, buf, &pos);
        if (k == WORD_SELECT_WORD_I) {
            mode = WORD_SELECT_SUBJECT_I;
            i = TWindowDD::get_player_battle_flag_state(player);
        } else if (k == WORD_SELECT_WORD_EVERYBODY) {
            TWindowDD::append_char(',', buf, &pos);
            TWindowDD::append_string(ws_word_strings[0xA58 / 4], buf, &pos);
            mode = WORD_SELECT_SUBJECT_EVERYBODY;
            if (TWindowDD::get_player_battle_flag_state(player) == 2) {
                i = 3;
            } else {
                i = 1;
            }
        } else if (k >= WORD_SELECT_WORD_FIRST_PLAYER && k <= WORD_SELECT_WORD_LAST_PLAYER) {
            TWindowDD::append_char(',', buf, &pos);
            TWindowDD::append_string(ws_word_strings[0xA4C / 4], buf, &pos);
            mode = WORD_SELECT_SUBJECT_PLAYER;
            i = TWindowDD::get_player_battle_flag_state(k - WORD_SELECT_WORD_FIRST_PLAYER);
        } else {
            mode = WORD_SELECT_SUBJECT_OTHER;
            if (k == WORD_SELECT_WORD_HE) {
                i = 0;
            } else if (k == WORD_SELECT_WORD_SHE) {
                i = 2;
            } else {
                switch (ws_word_form_index[TWindowDD::clamp_range_2C9_552(k)]) {
                case 0:
                    i = 0;
                    break;
                case 1:
                    i = 1;
                    break;
                case 2:
                    i = 2;
                    break;
                case 3:
                    i = 3;
                    break;
                }
            }
        }
        if (n > 1) {
            s32 found;
            s32 j;
            TWindowDD::show_message_by_count(buf, &pos);
            found = 1;
            k = src->ids[1];
            for (j = 0; j < ws_word_form_lists[3].count; j++) {
                if (k == ws_word_form_lists[3].values[j]) {
                    found = 0;
                    break;
                }
            }
            if (found != 0) {
                switch (mode) {
                case WORD_SELECT_SUBJECT_I:
                    TWindowDD::append_string(ws_word_strings[0x1A8C / 4], buf, &pos);
                    break;
                case WORD_SELECT_SUBJECT_PLAYER:
                    TWindowDD::append_string(ws_word_strings[0x1A94 / 4], buf, &pos);
                    break;
                case WORD_SELECT_SUBJECT_EVERYBODY:
                    TWindowDD::append_string(ws_word_strings[0x1A90 / 4], buf, &pos);
                    break;
                case WORD_SELECT_SUBJECT_OTHER:
                    TWindowDD::append_string(ws_word_strings[0x1A98 / 4], buf, &pos);
                    break;
                }
                TWindowDD::show_message_by_count(buf, &pos);
            }
            if (i == 0) {
                append_word_select_word(src, k, buf, &pos);
            } else {
                TWindowDDValueList *p;
                if (i == 1) {
                    p = &ws_word_form_lists[0];
                } else if (i == 2) {
                    p = &ws_word_form_lists[1];
                } else {
                    p = &ws_word_form_lists[2];
                }
                append_word_select_word_with_number(
                    src, k, ws_word_strings[p->values[TWindowDD::clamp_range_5FA_682(k)]], buf, &pos);
            }
        }
        if (n > 2) {
            append_word_select_token(src->ids[2], buf, &pos);
        }
        buf[0] = to_upper_latin1(buf[0]);
        break;
    }
    case WORD_SELECT_MESSAGE_LIST_ALL_PHRASE:
        src->format_list_all_phrase(buf, &pos);
        break;
    }
    buf[pos++] = 0;
    return pos;
}

s32 TWindowDD::format_german_message(WordSelectMessage *src, char *buf, u16 player) {
    s32 pos;
    s32 id;
    s32 kind;
    s32 n;
    pos = 0;
    n = src->count;
    if (n == 0) {
        buf[0] = 0;
        return 1;
    }
    switch (src->type) {
    case WORD_SELECT_MESSAGE_PHRASE:
        append_word_select_entry_words(src, buf, &pos);
        break;
    case WORD_SELECT_MESSAGE_QUESTION:
        if (n > 2) {
            n = 2;
        }
        {
            s32 i;
            for (i = 0; i < n; i++) {
                if (i == 1) {
                    TWindowDD::append_char(' ', buf, &pos);
                }
                append_word_select_token(src->ids[i], buf, &pos);
            }
        }
        TWindowDD::append_char('?', buf, &pos);
        if (src->count > 2) {
            TWindowDD::append_prompt_newline(buf, &pos);
            append_word_select_token(src->ids[2], buf, &pos);
        }
        break;
    case WORD_SELECT_MESSAGE_JAPANESE_CONVERSATION:
        if (n > 1) {
            WordSelectMessage copy;
            convert_japanese_conversation(src, &copy);
            pos = format_german_message(&copy, buf, player);
        } else {
            append_word_select_token(src->ids[0], buf, &pos);
        }
        break;
    case WORD_SELECT_MESSAGE_SENTENCE: {
        s32 id1;
        s32 k;
        const char *s1;
        const char *s2;
        s32 id4;
        id4 = src->ids[0];
        s1 = 0;
        k = 0;
        if (id4 == WORD_SELECT_WORD_I) {
            s1 = get_word_select_token_text(WORD_SELECT_WORD_I);
        } else if (id4 == WORD_SELECT_WORD_EVERYBODY) {
            append_word_select_token(id4, buf, &pos);
            TWindowDD::append_char(',', buf, &pos);
            k = 2;
            s1 = ws_word_strings[0x2A6];
        } else if (id4 >= WORD_SELECT_WORD_FIRST_PLAYER && id4 <= WORD_SELECT_WORD_LAST_PLAYER) {
            append_word_select_token(id4, buf, &pos);
            TWindowDD::append_char(',', buf, &pos);
            k = 1;
            s1 = ws_word_strings[0x2A3];
        } else if (id4 == WORD_SELECT_WORD_YOU) {
            k = 1;
            s1 = ws_word_strings[0x2A3];
        }
        if (n > 1) {
            id1 = src->ids[1];
            kind = k;
            if (kind == 0) {
                s2 = get_word_select_token_text(id1);
            } else {
                TWindowDDValueList *pp;
                if (kind == 1) {
                    pp = &ws_word_variant_lists[1];
                } else {
                    pp = &ws_word_variant_lists[0];
                }
                s2 = ws_word_strings[pp->values[id1 - WORD_SELECT_WORD_FIRST_VERB]];
            }
            if (n > 3 && src->ids[3] == WORD_SELECT_WORD_QUESTION_MARK) {
                if (s1 != 0 && s2 != 0) {
                    append_word_inside_phrase(src, id1, s1, s2, buf, &pos);
                }
            } else {
                TWindowDD::append_string(s1, buf, &pos);
                TWindowDD::show_message_by_count(buf, &pos);
                TWindowDD::append_string(s2, buf, &pos);
            }
        } else {
            TWindowDD::append_string(s1, buf, &pos);
        }
        if (n > 2) {
            TWindowDD::show_message_by_count(buf, &pos);
            append_word_select_word(src, src->ids[2], buf, &pos);
        }
        if (n > 3) {
            append_word_select_token(src->ids[3], buf, &pos);
        }
        buf[0] = to_upper_latin1(buf[0]);
        break;
    }
    case WORD_SELECT_MESSAGE_DESCRIPTION: {
        s32 mode;
        char *s3;
        const char *s1;
        id = src->ids[0];
        s3 = 0;
        if (id == WORD_SELECT_WORD_I) {
            mode = WORD_SELECT_SUBJECT_I;
            kind = TWindowDD::get_player_battle_flag_state(player);
            s1 = get_word_select_token_text(id);
        } else if (id == WORD_SELECT_WORD_EVERYBODY) {
            append_word_select_token(id, buf, &pos);
            TWindowDD::append_char(',', buf, &pos);
            mode = WORD_SELECT_SUBJECT_EVERYBODY;
            {
                s32 st = TWindowDD::get_player_battle_flag_state(player);
                kind = 1;
                if (st == 2) {
                    kind = 3;
                }
            }
            s1 = ws_word_strings[0x2A6];
        } else if (id >= WORD_SELECT_WORD_FIRST_PLAYER && id <= WORD_SELECT_WORD_LAST_PLAYER) {
            append_word_select_token(id, buf, &pos);
            TWindowDD::append_char(',', buf, &pos);
            mode = WORD_SELECT_SUBJECT_PLAYER;
            kind = TWindowDD::get_player_battle_flag_state(id - WORD_SELECT_WORD_FIRST_PLAYER);
            s1 = ws_word_strings[0x2A3];
        } else {
            mode = WORD_SELECT_SUBJECT_OTHER;
            if (id == WORD_SELECT_WORD_HE) {
                kind = 0;
            } else if (id == WORD_SELECT_WORD_SHE) {
                kind = 2;
            } else {
                switch (ws_word_form_index[TWindowDD::clamp_range_2C9_552(id)]) {
                case 0:
                default:
                    kind = 0;
                    break;
                case 1:
                    kind = 2;
                    break;
                case 2:
                    kind = 4;
                    break;
                }
            }
            s1 = get_word_select_token_text(id);
        }
        if (n > 1) {
            s32 found;
            s32 cnt;
            found = 1;
            id = src->ids[1];
            cnt = ws_word_form_lists[4].count;
            {
                s32 i;
                for (i = 0; i < cnt; i++) {
                    if (ws_word_form_lists[4].values[i] == id) {
                        found = 0;
                        break;
                    }
                }
            }
            if (found) {
                switch (mode) {
                case WORD_SELECT_SUBJECT_I:
                    s3 = ws_word_strings[0x6A6];
                    break;
                case WORD_SELECT_SUBJECT_PLAYER:
                    s3 = ws_word_strings[0x6A8];
                    break;
                case WORD_SELECT_SUBJECT_EVERYBODY:
                    s3 = ws_word_strings[0x6A7];
                    break;
                case WORD_SELECT_SUBJECT_OTHER:
                    s3 = ws_word_strings[0x6A9];
                    break;
                }
                if (n > 2 && src->ids[2] == WORD_SELECT_WORD_QUESTION_MARK) {
                    if (s1 != 0 && s3 != 0) {
                        append_word_inside_phrase(src, src->ids[0], s1, s3, buf, &pos);
                    }
                } else {
                    append_word_select_word_with_number(src, src->ids[0], s1, buf, &pos);
                    TWindowDD::show_message_by_count(buf, &pos);
                    TWindowDD::append_string(s3, buf, &pos);
                }
                TWindowDD::show_message_by_count(buf, &pos);
            } else {
                append_word_select_word_with_number(src, src->ids[0], s1, buf, &pos);
                TWindowDD::show_message_by_count(buf, &pos);
            }
            if (kind == 0) {
                append_word_select_word(src, id, buf, &pos);
            } else {
                TWindowDDValueList *pp;
                if (kind == 2) {
                    pp = &ws_word_form_lists[0];
                } else if (kind == 4) {
                    pp = &ws_word_form_lists[1];
                } else if (kind == 1) {
                    pp = &ws_word_form_lists[2];
                } else {
                    pp = &ws_word_form_lists[3];
                }
                append_word_select_word_with_number(
                    src, id, ws_word_strings[pp->values[TWindowDD::clamp_range_5FA_682(id)]], buf, &pos);
            }
        } else if (src->ids[0] == WORD_SELECT_WORD_EVERYBODY) {
            TWindowDD::append_string(s1, buf, &pos);
        } else {
            append_word_select_word(src, src->ids[0], buf, &pos);
        }
        if (n > 2) {
            append_word_select_token(src->ids[2], buf, &pos);
        }
        buf[0] = to_upper_latin1(buf[0]);
        break;
    }
    case WORD_SELECT_MESSAGE_LIST_ALL_PHRASE:
        src->format_list_all_phrase(buf, &pos);
        break;
    }
    buf[pos++] = 0;
    return pos;
}

/* Spanish word-select formatter (LANGUAGE_SPANISH): the ? and ! words open with "\xBF"/"\xA1". */
#pragma push
#pragma dont_inline off
#pragma inline_depth(4)

// Appends the term after the count word, chosen by the mode the first term set
static inline void append_second_term(s32 id, s32 mode, char *buf, s32 *pos) {
    TWindowDD::show_message_by_count(buf, pos);
    if (mode == 0) {
        TWindowDD::append_word_select_token(id, buf, pos);
    } else {
        TWindowDDValueList *p;
        if (mode == 1) {
            p = &ws_word_variant_lists[1];
        } else {
            p = &ws_word_variant_lists[0];
        }
        TWindowDD::append_string(ws_word_strings[p->values[id - WORD_SELECT_WORD_FIRST_VERB]], buf, pos);
    }
}

s32 TWindowDD::format_spanish_message(WordSelectMessage *src, char *buf, u16 player) {
    s32 k;
    s32 n;
    s32 i;
    s32 pos;
    s32 s;
    pos = i = 0;
    n = src->count;
    if (n == 0) {
        buf[0] = i;
        return 1;
    }
    switch (src->type) {
    case WORD_SELECT_MESSAGE_PHRASE:
        append_word_select_entry_words(src, buf, &pos);
        break;
    case WORD_SELECT_MESSAGE_QUESTION:
        if (n > 2) {
            n = 2;
        }
        for (k = 0; k < n; k++) {
            if (k == 1) {
                TWindowDD::append_char(' ', buf, &pos);
            }
            append_word_select_token(src->ids[k], buf, &pos);
        }
        TWindowDD::append_char('?', buf, &pos);
        if (src->count > 2) {
            TWindowDD::append_prompt_newline(buf, &pos);
            append_word_select_token(src->ids[2], buf, &pos);
        }
        break;
    case WORD_SELECT_MESSAGE_JAPANESE_CONVERSATION:
        if (n > 1) {
            WordSelectMessage copy;
            convert_japanese_conversation(src, &copy);
            pos = format_spanish_message(&copy, buf, player);
        } else {
            append_word_select_token(src->ids[0], buf, &pos);
        }
        break;
    case WORD_SELECT_MESSAGE_SENTENCE: {
        if (n > 3) {
            if (src->ids[3] == WORD_SELECT_WORD_QUESTION_MARK) {
                TWindowDD::append_string("\xBF", buf, &pos);
            } else if (src->ids[3] == WORD_SELECT_WORD_EXCLAMATION_MARK) {
                TWindowDD::append_string("\xA1", buf, &pos);
            }
        }
        s = src->ids[0];
        if (s != WORD_SELECT_WORD_OTHER_SUBJECTS) {
            append_word_select_token(s, buf, &pos);
        }
        i = 0;
        if (s == WORD_SELECT_WORD_EVERYBODY) {
            TWindowDD::append_char(',', buf, &pos);
            TWindowDD::append_string(ws_word_strings[0xA8C / 4], buf, &pos);
            i = 2;
        } else if (s >= WORD_SELECT_WORD_FIRST_PLAYER && s <= WORD_SELECT_WORD_LAST_PLAYER) {
            TWindowDD::append_char(',', buf, &pos);
            TWindowDD::append_string(ws_word_strings[0xA80 / 4], buf, &pos);
            i = 1;
        } else if (s == WORD_SELECT_WORD_YOU) {
            TWindowDD::append_string(ws_word_strings[0xA80 / 4], buf, &pos);
            i = 1;
        }
        if (n > 1) {
            append_second_term(src->ids[1], i, buf, &pos);
        }
        if (n > 2) {
            TWindowDD::show_message_by_count(buf, &pos);
            append_word_select_word(src, src->ids[2], buf, &pos);
        }
        if (n > 3) {
            append_word_select_token(src->ids[3], buf, &pos);
        }
        buf[0] = to_upper_latin1(buf[0]);
        break;
    }
    case WORD_SELECT_MESSAGE_DESCRIPTION: {
        s32 mode;
        if (n > 2) {
            if (src->ids[2] == WORD_SELECT_WORD_QUESTION_MARK) {
                TWindowDD::append_string("\xBF", buf, &pos);
            } else if (src->ids[2] == WORD_SELECT_WORD_EXCLAMATION_MARK) {
                TWindowDD::append_string("\xA1", buf, &pos);
            }
        }
        k = src->ids[0];
        append_word_select_word(src, k, buf, &pos);
        if (k == WORD_SELECT_WORD_I) {
            mode = WORD_SELECT_SUBJECT_I;
            i = TWindowDD::get_player_battle_flag_state(player);
        } else if (k == WORD_SELECT_WORD_EVERYBODY) {
            mode = WORD_SELECT_SUBJECT_EVERYBODY;
            TWindowDD::append_char(',', buf, &pos);
            TWindowDD::append_string(ws_word_strings[0xA8C / 4], buf, &pos);
            if (TWindowDD::get_player_battle_flag_state(player) == 2) {
                i = 3;
            } else {
                i = 1;
            }
        } else if (k >= WORD_SELECT_WORD_FIRST_PLAYER && k <= WORD_SELECT_WORD_LAST_PLAYER) {
            mode = WORD_SELECT_SUBJECT_PLAYER;
            TWindowDD::append_char(',', buf, &pos);
            TWindowDD::append_string(ws_word_strings[0xA80 / 4], buf, &pos);
            i = TWindowDD::get_player_battle_flag_state(k - WORD_SELECT_WORD_FIRST_PLAYER);
        } else {
            mode = WORD_SELECT_SUBJECT_OTHER;
            if (k == WORD_SELECT_WORD_HE) {
                i = 0;
            } else if (k == WORD_SELECT_WORD_SHE) {
                i = 2;
            } else {
                switch (ws_word_form_index[TWindowDD::clamp_range_2C9_552(k)]) {
                case 0:
                    i = 0;
                    break;
                case 1:
                    i = 1;
                    break;
                case 2:
                    i = 2;
                    break;
                case 3:
                    i = 3;
                    break;
                }
            }
        }
        if (n > 1) {
            s32 found;
            TWindowDD::show_message_by_count(buf, &pos);
            k = src->ids[1];
            switch (ws_spanish_prefix_categories[TWindowDD::clamp_range_5FA_682(k)]) {
            case 0:
                found = 1;
                switch (mode) {
                case WORD_SELECT_SUBJECT_I:
                    s = 0x697;
                    break;
                case WORD_SELECT_SUBJECT_PLAYER:
                    s = 0x699;
                    break;
                case WORD_SELECT_SUBJECT_EVERYBODY:
                    s = 0x698;
                    break;
                case WORD_SELECT_SUBJECT_OTHER:
                    s = 0x69A;
                    break;
                }
                break;
            case 1:
                found = 1;
                switch (mode) {
                case WORD_SELECT_SUBJECT_I:
                    s = 0x69B;
                    break;
                case WORD_SELECT_SUBJECT_PLAYER:
                    s = 0x279;
                    break;
                case WORD_SELECT_SUBJECT_EVERYBODY:
                    s = 0x69C;
                    break;
                case WORD_SELECT_SUBJECT_OTHER:
                    s = 0x69D;
                    break;
                }
                break;
            case 2:
            default:
                found = 0;
                break;
            }
            if (found != 0) {
                TWindowDD::append_string(ws_word_strings[s], buf, &pos);
                TWindowDD::show_message_by_count(buf, &pos);
            }
            if (i == 0) {
                append_word_select_word(src, k, buf, &pos);
            } else {
                TWindowDDValueList *p;
                if (i == 1) {
                    p = &ws_word_form_lists[0];
                } else if (i == 2) {
                    p = &ws_word_form_lists[1];
                } else {
                    p = &ws_word_form_lists[2];
                }
                append_word_select_word_with_number(
                    src, k, ws_word_strings[p->values[TWindowDD::clamp_range_5FA_682(k)]], buf, &pos);
            }
        }
        if (n > 2) {
            append_word_select_token(src->ids[2], buf, &pos);
        }
        buf[0] = to_upper_latin1(buf[0]);
        break;
    }
    case WORD_SELECT_MESSAGE_LIST_ALL_PHRASE:
        src->format_list_all_phrase(buf, &pos);
        break;
    }
    buf[pos++] = 0;
    return pos;
}

s32 TWindowDD::format_english_message(WordSelectMessage *src, char *buf, u16 player) {
    s32 b;
    s32 n;
    s32 i;
    s32 pos;
    pos = 0;
    n = src->count;
    if (n == 0) {
        buf[0] = 0;
        return 1;
    }
    switch (src->type) {
    case WORD_SELECT_MESSAGE_PHRASE:
        append_word_select_entry_words(src, buf, &pos);
        break;
    case WORD_SELECT_MESSAGE_QUESTION:
        if (n > 2) {
            n = 2;
        }
        {
            for (i = 0; i < n; i++) {
                if (i == 1) {
                    TWindowDD::append_char(' ', buf, &pos);
                }
                append_word_select_token(src->ids[i], buf, &pos);
            }
        }
        TWindowDD::append_char('?', buf, &pos);
        if (src->count > 2) {
            TWindowDD::append_prompt_newline(buf, &pos);
            append_word_select_token(src->ids[2], buf, &pos);
        }
        break;
    case WORD_SELECT_MESSAGE_JAPANESE_CONVERSATION:
        if (n > 1) {
            WordSelectMessage copy;
            convert_japanese_conversation(src, &copy);
            pos = format_english_message(&copy, buf, player);
        } else {
            append_word_select_token(src->ids[0], buf, &pos);
        }
        break;
    case WORD_SELECT_MESSAGE_SENTENCE: {
        s32 id;
        s32 k;
        id = src->ids[0];
        if (id != WORD_SELECT_WORD_OTHER_SUBJECTS) {
            append_word_select_token(id, buf, &pos);
        }
        k = 0;
        if (id == WORD_SELECT_WORD_EVERYBODY) {
            TWindowDD::append_char(',', buf, &pos);
            TWindowDD::append_string(ws_word_strings[(0xA60 / 4)], buf, &pos);
            k = 2;
        } else if (id >= WORD_SELECT_WORD_FIRST_PLAYER && id <= WORD_SELECT_WORD_LAST_PLAYER) {
            TWindowDD::append_char(',', buf, &pos);
            TWindowDD::append_string(ws_word_strings[(0xA54 / 4)], buf, &pos);
            k = 2;
        } else if (id == WORD_SELECT_WORD_YOU) {
            TWindowDD::append_string(ws_word_strings[(0xA54 / 4)], buf, &pos);
            k = 2;
        }
        if (n > 1) {
            i = src->ids[1];
            TWindowDD::show_message_by_count(buf, &pos);
            if (k == 0) {
                append_word_select_token(i, buf, &pos);
            } else {
                TWindowDD::append_string(
                    ws_word_strings[(ws_word_variant_lists->values[i - WORD_SELECT_WORD_FIRST_VERB])], buf, &pos);
            }
        }
        if (n > 2) {
            TWindowDD::show_message_by_count(buf, &pos);
            switch (ws_word_form_index[TWindowDD::clamp_range_2C9_552(src->ids[2])]) {
            case 1:
                TWindowDD::append_string(ws_word_strings[(0x19E4 / 4)], buf, &pos);
                TWindowDD::append_char(' ', buf, &pos);
                break;
            case 2:
                TWindowDD::append_string(ws_word_strings[(0x19E8 / 4)], buf, &pos);
                TWindowDD::append_char(' ', buf, &pos);
                break;
            }
            append_word_select_word(src, src->ids[2], buf, &pos);
        }
        if (n > 3) {
            append_word_select_token(src->ids[3], buf, &pos);
        }
        buf[0] = to_upper_latin1(buf[0]);
        break;
    }
    case WORD_SELECT_MESSAGE_DESCRIPTION: {
        s32 kind;
        s32 id;
        id = src->ids[0];
        append_word_select_word(src, id, buf, &pos);
        if (id == WORD_SELECT_WORD_I) {
            kind = WORD_SELECT_SUBJECT_I;
        } else if (id == WORD_SELECT_WORD_EVERYBODY) {
            kind = WORD_SELECT_SUBJECT_EVERYBODY;
            TWindowDD::append_char(',', buf, &pos);
            TWindowDD::append_string(ws_word_strings[(0xA60 / 4)], buf, &pos);
        } else if (id >= WORD_SELECT_WORD_FIRST_PLAYER && id <= WORD_SELECT_WORD_LAST_PLAYER) {
            kind = WORD_SELECT_SUBJECT_PLAYER;
            TWindowDD::append_char(',', buf, &pos);
            TWindowDD::append_string(ws_word_strings[(0xA54 / 4)], buf, &pos);
        } else {
            kind = WORD_SELECT_SUBJECT_OTHER;
            buf[0] = to_upper_latin1(buf[0]);
        }
        if (n > 1) {
            s32 notfound;
            char *str;
            TWindowDD::show_message_by_count(buf, &pos);
            b = src->ids[1];
            notfound = 1;
            for (i = 0; i < ws_word_form_lists[0].count; i++) {
                if (b == ws_word_form_lists[0].values[i]) {
                    notfound = 0;
                    break;
                }
            }
            if (notfound != 0) {
                switch (kind) {
                case WORD_SELECT_SUBJECT_I:
                    TWindowDD::append_string(ws_word_strings[(6012 / 4)], buf, &pos);
                    break;
                case WORD_SELECT_SUBJECT_PLAYER:
                case WORD_SELECT_SUBJECT_EVERYBODY:
                    TWindowDD::append_string(ws_word_strings[(6016 / 4)], buf, &pos);
                    break;
                case WORD_SELECT_SUBJECT_OTHER:
                    TWindowDD::append_string(ws_word_strings[(6020 / 4)], buf, &pos);
                    break;
                }
                TWindowDD::show_message_by_count(buf, &pos);
            }
            str = 0;
            if (kind == WORD_SELECT_SUBJECT_EVERYBODY) {
                for (i = 0; i < ws_word_form_lists[1].count; i++) {
                    if (b == ws_word_form_lists[1].values[i]) {
                        str = ws_word_strings[(ws_word_form_lists[2].values[i])];
                        break;
                    }
                }
            }
            if (str != 0) {
                append_word_select_word_with_number(src, b, str, buf, &pos);
            } else {
                append_word_select_word(src, b, buf, &pos);
            }
        }
        if (n > 2) {
            append_word_select_token(src->ids[2], buf, &pos);
        }
        buf[0] = to_upper_latin1(buf[0]);
        break;
    }
    case WORD_SELECT_MESSAGE_LIST_ALL_PHRASE:
        src->format_list_all_phrase(buf, &pos);
        break;
    }
    buf[pos++] = 0;
    return pos;
}

#pragma pop

s32 TWindowDD::format_entry_text(WordSelectMessage *entry, char *buf) {
    s32 pos;
    s32 n;
    pos = 0;
    n = entry->count;
    if (n == 0) {
        buf[0] = 0;
        return 1;
    }
    switch (entry->type) {
    case WORD_SELECT_MESSAGE_PHRASE:
        append_word_select_entry_words(entry, buf, &pos);
        break;
    case WORD_SELECT_MESSAGE_QUESTION:
        if (n > 2) {
            n = 2;
        }
        {
            s32 i;
            for (i = 0; i < n; i++) {
                append_word_select_token(entry->ids[i], buf, &pos);
            }
        }
        TWindowDD::append_char('?', buf, &pos);
        if (entry->count > 2) {
            TWindowDD::append_prompt_newline(buf, &pos);
            append_word_select_token(entry->ids[2], buf, &pos);
        }
        break;
    case WORD_SELECT_MESSAGE_JAPANESE_CONVERSATION:
        if (n > 3) {
            n = 3;
        }
        {
            s32 i;
            for (i = 0; i < n; i++) {
                if (i != 2) {
                    TWindowDD::maybe_scroll(buf, &pos);
                }
                append_word_select_word(entry, entry->ids[i], buf, &pos);
            }
        }
        if (entry->count > 3) {
            TWindowDD::append_prompt_newline(buf, &pos);
            append_word_select_token(entry->ids[3], buf, &pos);
        }
        break;
    case WORD_SELECT_MESSAGE_SENTENCE:
        if (n > 2) {
            append_word_select_word(entry, entry->ids[2], buf, &pos);
        }
        if (n > 1) {
            TWindowDD::maybe_scroll(buf, &pos);
            append_word_select_token(entry->ids[1], buf, &pos);
        }
        if (n > 3) {
            append_word_select_token(entry->ids[3], buf, &pos);
        }
        TWindowDD::append_prompt_newline(buf, &pos);
        append_word_select_token(entry->ids[0], buf, &pos);
        break;
    case WORD_SELECT_MESSAGE_DESCRIPTION: {
        s32 i;
        for (i = 0; i < n; i++) {
            if (i != 2) {
                TWindowDD::maybe_scroll(buf, &pos);
            }
            append_word_select_word(entry, entry->ids[i], buf, &pos);
        }
    } break;
    case WORD_SELECT_MESSAGE_LIST_ALL_PHRASE:
        entry->format_list_all_phrase(buf, &pos);
        break;
    }
    buf[pos++] = 0;
    return pos;
}

s32 TWindowDD::get_entry_value_english(u32 mode, s32 entry_id, s32 value_index) {
    s32 v;
    switch (mode) {
    case WORD_SELECT_STATE_FORM:
        v = read_indexed_value(get_initial_word_select_list(), value_index);
        if (v == WORD_SELECT_LIST_CONTEXT_PHRASES) {
            switch (this->get_word_select_context()) {
            case WORD_SELECT_CONTEXT_PIONEER2:
                v = 0x10;
                break;
            case WORD_SELECT_CONTEXT_LOBBY:
                v = 0xF;
                break;
            case WORD_SELECT_CONTEXT_FIELD_ENEMIES:
                v = 0x12;
                break;
            case WORD_SELECT_CONTEXT_FIELD:
                v = 0x11;
                break;
            case WORD_SELECT_CONTEXT_BATTLE:
                v = 0x13;
                break;
            case WORD_SELECT_CONTEXT_CHALLENGE:
                v = 0x14;
                break;
            }
        }
        break;
    case WORD_SELECT_STATE_FIXED_PHRASE:
    case WORD_SELECT_STATE_LIST_ALL_PHRASE:
    case WORD_SELECT_STATE_QUESTION_PHRASE:
        v = WORD_SELECT_LIST_TARGETS;
        break;
    case WORD_SELECT_STATE_ANSWER: {
        s16 resolved = read_resolved_value(entry_id, value_index);
        if (is_topic_word(resolved)) {
            if (resolved == WORD_SELECT_WORD_TOPIC_USER_INFORMATION) {
                v = WORD_SELECT_LIST_PEOPLE;
            } else if (resolved == WORD_SELECT_WORD_TOPIC_HOBBY) {
                v = WORD_SELECT_LIST_SPEAKER_AND_PLAYERS;
            } else {
                v = WORD_SELECT_LIST_SUBJECTS;
            }
        } else {
            v = WORD_SELECT_LIST_TARGETS;
        }
        break;
    }
    case WORD_SELECT_STATE_QUESTION_WORD:
        v = read_indexed_value(0xE, value_index);
        break;
    case WORD_SELECT_STATE_TOPIC: {
        s16 t = read_resolved_value(0xF9, value_index);
        if (t == WORD_SELECT_WORD_TOPIC_USER_INFORMATION) {
            v = WORD_SELECT_LIST_PEOPLE;
        } else if (t == WORD_SELECT_WORD_TOPIC_HOBBY) {
            v = WORD_SELECT_LIST_SPEAKER_AND_PLAYERS;
        } else {
            v = WORD_SELECT_LIST_SUBJECTS;
        }
    } break;
    case WORD_SELECT_STATE_SUBJECT:
        if (read_resolved_value(WORD_SELECT_LIST_SUBJECTS, value_index) == WORD_SELECT_WORD_OTHER_SUBJECTS) {
            v = TWindowDD::ws_data_table[15].values[this->selected_word - WORD_SELECT_WORD_FIRST_TOPIC];
        } else {
            v = TWindowDD::ws_data_table[16].values[this->selected_word - WORD_SELECT_WORD_FIRST_TOPIC];
        }
        break;
    case WORD_SELECT_STATE_VERB:
        v = read_indexed_value(0xF, this->selected_word - WORD_SELECT_WORD_FIRST_TOPIC);
        break;
    case WORD_SELECT_STATE_OBJECT:
        v = WORD_SELECT_LIST_END_MARKS;
        break;
    case WORD_SELECT_STATE_DESCRIPTION_SUBJECT:
        v = read_indexed_value(0x11, this->selected_word - WORD_SELECT_WORD_FIRST_TOPIC);
        break;
    case WORD_SELECT_STATE_DESCRIPTION:
        v = WORD_SELECT_LIST_END_MARKS;
        break;
    default:
        v = -1;
        break;
    }
    return v;
}

s32 TWindowDD::get_entry_value_japanese(u32 mode, s32 entry_id, s32 value_index) {
    s32 value;
    s16 resolved_id;

    switch (mode) {
    case WORD_SELECT_STATE_FORM:
        value = read_indexed_value(get_initial_word_select_list(), value_index);
        if (value == WORD_SELECT_LIST_CONTEXT_PHRASES) {
            switch (this->get_word_select_context()) {
            case WORD_SELECT_CONTEXT_PIONEER2:
                value = 0x10;
                break;
            case WORD_SELECT_CONTEXT_LOBBY:
                value = 0xF;
                break;
            case WORD_SELECT_CONTEXT_FIELD_ENEMIES:
                value = 0x12;
                break;
            case WORD_SELECT_CONTEXT_FIELD:
                value = 0x11;
                break;
            case WORD_SELECT_CONTEXT_BATTLE:
                value = 0x13;
                break;
            case WORD_SELECT_CONTEXT_CHALLENGE:
                value = 0x14;
                break;
            }
        }
        break;
    case WORD_SELECT_STATE_FIXED_PHRASE:
    case WORD_SELECT_STATE_LIST_ALL_PHRASE:
    case WORD_SELECT_STATE_QUESTION_PHRASE:
        value = WORD_SELECT_LIST_TARGETS;
        break;
    case WORD_SELECT_STATE_ANSWER:
        resolved_id = read_resolved_value(entry_id, value_index);
        if (is_topic_word(resolved_id)) {
            value = read_indexed_value(0xF, resolved_id - WORD_SELECT_WORD_FIRST_TOPIC);
        } else {
            value = WORD_SELECT_LIST_TARGETS;
        }
        break;
    case WORD_SELECT_STATE_QUESTION_WORD:
        value = read_indexed_value(0xE, value_index);
        break;
    case WORD_SELECT_STATE_JAPANESE_TOPIC:
        value = read_indexed_value(0xF, value_index);
        break;
    case WORD_SELECT_STATE_JAPANESE_NOUN:
        value = read_indexed_value(0x10, this->selected_word - WORD_SELECT_WORD_FIRST_TOPIC);
        break;
    case WORD_SELECT_STATE_JAPANESE_PREDICATE:
        value = WORD_SELECT_LIST_END_MARKS;
        break;
    case WORD_SELECT_STATE_JAPANESE_VERB_END_MARK:
        if (read_resolved_value(0x118, value_index) == WORD_SELECT_WORD_QUESTION_MARK) {
            value = WORD_SELECT_LIST_TARGETS;
        } else {
            value = -1;
        }
        break;
    default:
        value = -1;
        break;
    }
    return value;
}

void TWindowDD::build_item_list() {
    s32 kind;
    s32 id;
    TWindowDDValueList *sel;
    s32 idx;
    TWindowDDValueList *entry;
    TWindowDDValueList *extra;
    s32 n;
    s16 *a;
    s16 *b;
    s32 i;
    s32 j;
    switch (TWindowDD::window_mode) {
    case LANGUAGE_JAPANESE:
        kind = 0x11;
        id = 0xE;
        break;
    default:
        kind = 0x12;
        id = 0xE;
        break;
    case LANGUAGE_SPANISH:
        kind = 0x12;
        id = 0xE;
        break;
    case LANGUAGE_GERMAN:
        kind = 0x12;
        id = 0xE;
        break;
    case LANGUAGE_FRENCH:
        kind = 0x12;
        id = 0xE;
        break;
    }
    sel = NULL;
    idx = this->menu_index - WORD_SELECT_WORD_FIRST_ANSWERABLE_PHRASE;
    entry = TWindowDD::get_entry(kind);
    if (entry != NULL && idx >= 0 && idx < entry->count) {
        sel = TWindowDD::get_element_ptr(entry->values[idx]);
    }
    extra = TWindowDD::get_element_ptr(id);
    n = 0;
    a = word_select_lists[0].values;
    b = word_select_lists[1].values;
    if (sel != NULL) {
        for (i = 0; i < sel->count && n < 32; n++, i++) {
            a[n] = b[n] = sel->values[i];
        }
    }
    word_select_lists[1].count = n;
    for (j = 0; j < extra->count && n < 32; j++, n++) {
        a[n] = extra->values[j];
    }
    word_select_lists[0].count = n;
}

// Appends the phrase's first word (capitalised), the word for id with its number, then the rest of the phrase.
void TWindowDD::append_word_inside_phrase(WordSelectMessage *src, s16 id, const char *verb, const char *phrase,
                                          char *buf, s32 *pos) {
    s32 n;
    s32 len;
    s32 i;

    len = strlen(phrase);
    strlen(verb);
    n = len;
    for (i = 1; i < len; i++) {
        if (phrase[i] == ' ') {
            n = i;
            break;
        }
    }
    if (TWindowDD::can_append_chars(n, pos)) {
        strncpy(buf + *pos, phrase, n);
        buf[*pos] = to_upper_latin1(buf[*pos]);
        *pos += n;
        TWindowDD::show_message_by_count(buf, pos);
        append_word_select_word_with_number(src, id, verb, buf, pos);
        len -= n;
        if (len > 0 && TWindowDD::can_append_chars(len, pos)) {
            strncpy(buf + *pos, phrase + n, len);
            *pos += len;
        }
    }
}

s32 window_dd_element_count;

TWindowDDValueList *TWindowDD::get_element_ptr(s32 index) {
    if (index == -1) {
        return NULL;
    }
    if (index == WORD_SELECT_LIST_END_MARKS) {
        switch ((s32)TWindowDD::window_mode) {
        case LANGUAGE_JAPANESE:
            return &TWindowDD::ws_data_base[280];
        default:
            return &TWindowDD::ws_data_base[292];
        case LANGUAGE_SPANISH:
            return &TWindowDD::ws_data_base[292];
        case LANGUAGE_GERMAN:
            return &TWindowDD::ws_data_base[292];
        case LANGUAGE_FRENCH:
            return &TWindowDD::ws_data_base[293];
        }
    } else {
        if ((index >= 0) && (index < window_dd_element_count)) {
            return &TWindowDD::ws_data_base[index];
        }
        switch (index) {
        default:
            return NULL;
        case WORD_SELECT_LIST_TARGETS:
            return &word_select_lists[2];
        case WORD_SELECT_LIST_PEOPLE:
            return &word_select_lists[3];
        case WORD_SELECT_LIST_ANSWERS:
            return &word_select_lists[0];
        case WORD_SELECT_LIST_RECOMMENDED_ANSWERS:
            return &word_select_lists[1];
        case WORD_SELECT_LIST_SUBJECTS:
            return &word_select_lists[4];
        case WORD_SELECT_LIST_SPEAKER_AND_PLAYERS:
            return &word_select_lists[5];
        }
    }
}

s32 twindowdd_entry_count;
TWindowDDValueList *ws_word_variant_lists;
TWindowDDValueList *ws_word_form_lists;
u8 *ws_word_form_index;
u8 *ws_spanish_prefix_categories;
// ws_word_strings and ws_word_string_index are words 0 and 3 of the ws_data archive (id -> string).
// The loaded ws_data_<lang>.bin archives ws_data_load keeps per language
void *ws_data_jp;
void *ws_data_us;
void *ws_data_es;
void *ws_data_de;
void *TWindowDD::ws_data_fr;
char *word_page_select_label;
s8 word_page_select_label_set;
char *word_page_next_label;
s8 word_page_next_label_set;

void ws_data_load(void) {
    WordSelectDataUS *jp_data;
    WordSelectDataUS *us_data;
    WordSelectDataEU *es_data;
    WordSelectDataDEFR *de_data;
    WordSelectDataDEFR *fr_data;

    switch ((s32)TWindowDD::window_mode) {
    case LANGUAGE_JAPANESE:
        jp_data = (WordSelectDataUS *)load_encrypted_archive_data("ws_data_jp.bin");
        ws_data_jp = jp_data;
        ws_word_strings = jp_data->word_strings;
        TWindowDD::ws_data_base = jp_data->base;
        TWindowDD::ws_data_table = jp_data->table;
        ws_word_string_index = jp_data->word_string_index;
        window_dd_element_count = 0x11A;
        twindowdd_entry_count = 0x12;
        return;
    default:
        us_data = (WordSelectDataUS *)load_encrypted_archive_data("ws_data_us.bin");
        ws_data_us = us_data;
        ws_word_strings = us_data->word_strings;
        TWindowDD::ws_data_base = us_data->base;
        TWindowDD::ws_data_table = us_data->table;
        ws_word_string_index = us_data->word_string_index;
        ws_word_variant_lists = us_data->word_variant_lists;
        ws_word_form_index = us_data->word_form_index;
        ws_word_form_lists = us_data->word_form_lists;
        window_dd_element_count = 0x126;
        twindowdd_entry_count = 0x13;
        return;
    case LANGUAGE_SPANISH:
        es_data = (WordSelectDataEU *)load_encrypted_archive_data("ws_data_es.bin");
        ws_data_es = es_data;
        ws_word_strings = es_data->word_strings;
        TWindowDD::ws_data_base = es_data->base;
        TWindowDD::ws_data_table = es_data->table;
        ws_word_string_index = es_data->word_string_index;
        ws_word_variant_lists = es_data->word_variant_lists;
        ws_word_form_index = es_data->word_form_index;
        ws_word_form_lists = es_data->word_form_lists;
        ws_spanish_prefix_categories = es_data->spanish_prefix_categories;
        window_dd_element_count = 0x126;
        twindowdd_entry_count = 0x13;
        return;
    case LANGUAGE_GERMAN:
        de_data = (WordSelectDataDEFR *)load_encrypted_archive_data("ws_data_de.bin");
        ws_data_de = de_data;
        ws_word_strings = de_data->word_strings;
        TWindowDD::ws_data_base = de_data->base;
        TWindowDD::ws_data_table = de_data->table;
        ws_word_string_index = de_data->word_string_index;
        ws_word_variant_lists = de_data->word_variant_lists;
        ws_word_form_lists = de_data->word_form_lists;
        ws_word_form_index = de_data->word_form_index;
        window_dd_element_count = 0x126;
        twindowdd_entry_count = 0x13;
        return;
    case LANGUAGE_FRENCH:
        fr_data = (WordSelectDataDEFR *)load_encrypted_archive_data("ws_data_fr.bin");
        TWindowDD::ws_data_fr = fr_data;
        ws_word_strings = fr_data->word_strings;
        TWindowDD::ws_data_base = fr_data->base;
        TWindowDD::ws_data_table = fr_data->table;
        ws_word_string_index = fr_data->word_string_index;
        ws_word_variant_lists = fr_data->word_variant_lists;
        ws_word_form_index = fr_data->word_form_index;
        ws_word_form_lists = fr_data->word_form_lists;
        window_dd_element_count = 0x127;
        twindowdd_entry_count = 0x13;
        return;
    }
}

s32 TWindowDD::get_initial_word_select_list() {
    s32 list_base;
    s32 offset;
    list_base = 0;
    switch (get_word_select_context()) {
    case WORD_SELECT_CONTEXT_LOBBY:
        list_base = 1;
        break;
    case WORD_SELECT_CONTEXT_PIONEER2:
        list_base = 3;
        break;
    case WORD_SELECT_CONTEXT_FIELD:
        list_base = 5;
        break;
    case WORD_SELECT_CONTEXT_FIELD_ENEMIES:
        list_base = 7;
        break;
    case WORD_SELECT_CONTEXT_BATTLE:
        list_base = 9;
        break;
    case WORD_SELECT_CONTEXT_CHALLENGE:
        list_base = 0xB;
        break;
    }
    offset = 0;
    if (has_menu_selection()) {
        offset = 1;
    }
    return list_base + offset;
}

void TWindowDD::render() {}

s16 TWindowDD::read_indexed_value(s32 entry_index, s32 value_index) {
    s16 result;
    TWindowDDValueList *entry;
    result = -1;
    entry = TWindowDD::get_entry(entry_index);
    if (entry != NULL) {
        if ((value_index < 0) || (value_index >= entry->count)) {
            result = -1;
        } else {
            result = entry->values[value_index];
        }
    }
    return result;
}

s16 TWindowDD::read_resolved_value(s32 entry_id, s32 value_index) {
    s16 result;
    TWindowDDValueList *entry;
    result = -1;
    entry = TWindowDD::get_element_ptr(entry_id);
    if (entry != NULL) {
        if ((value_index < 0) || (value_index >= entry->count)) {
            result = -1;
        } else {
            result = entry->values[value_index];
        }
    }
    return result;
}

s32 TWindowDD::has_menu_selection() {
    return menu_index != -1;
}

// The caller passes its message; the body does not read it.
void TWindowDD::reset_selection(WordSelectMessage *message) {
    menu_index = -1;
    remembered_word_select_id = -1;
    build_item_list();
}

void WordSelectMessage::remember_selected_id() {
    if ((type == WORD_SELECT_MESSAGE_PHRASE) && TWindowDD::is_rememberable_word(ids[0])) {
        remembered_word_select_id = ids[0];
    }
}

s32 TWindowDD::is_rememberable_word(s16 id) {
    u8 in_range;
    in_range = 0;
    if ((id >= WORD_SELECT_WORD_FIRST_ANSWERABLE_PHRASE) && (id <= WORD_SELECT_WORD_LAST_ANSWERABLE_PHRASE)) {
        in_range = 1;
    }
    return in_range;
}

void TWindowDD::build_player_word_lists() {
    s32 i;
    s32 n;
    s16 *list;
    s32 j;
    s32 j2;
    s32 k;
    s16 *l1;
    s16 *l2;
    s16 *l3;
    TObjPlayer *player;
    s16 v;
    n = 0;
    list = word_select_lists[2].values;
    list[n++] = WORD_SELECT_WORD_EVERYBODY;
    for (i = 0; i < CLIENT_SLOT_COUNT; i++) {
        player = get_player_by_client_id(i);
        if (player != NULL) {
            strncpy(player_name_buffers[i], player->appearance.name, 0x18);
            if (i != local_client_id) {
                list[n++] = i + WORD_SELECT_WORD_FIRST_PLAYER;
                if (n >= 16) {
                    break;
                }
            }
        } else {
            player_name_buffers[i][0] = 0;
        }
    }
    word_select_lists[2].count = n;
    j = 0;
    l1 = word_select_lists[3].values;
    l1[j++] = WORD_SELECT_WORD_I;
    for (k = 0; k < n - 1; k++) {
        l1[j++] = list[k + 1];
    }
    l1[j++] = WORD_SELECT_WORD_HE;
    l1[j++] = WORD_SELECT_WORD_SHE;
    l1[j++] = WORD_SELECT_WORD_EVERYBODY;
    word_select_lists[3].count = j;
    j2 = 0;
    l2 = word_select_lists[4].values;
    l3 = word_select_lists[5].values;
    l2[j2++] = WORD_SELECT_WORD_I;
    *l3++ = WORD_SELECT_WORD_I;
    for (k = 0; k < n - 1; k++) {
        v = list[k + 1];
        l2[j2++] = v;
        *l3++ = v;
    }
    l2[j2++] = WORD_SELECT_WORD_EVERYBODY;
    *l3 = WORD_SELECT_WORD_EVERYBODY;
    l2[j2++] = WORD_SELECT_WORD_OTHER_SUBJECTS;
    word_select_lists[4].count = j2;
    word_select_lists[5].count = j2 - 1;
}

void TWindowDD::open(WordSelectMessage *message, u16 speaker) {
    format_message(message, window_dd_buffer_a, speaker);
    TWindowCtrl::open(speaker, window_dd_buffer_a, 0x4F);
}

// RYUKER and REVERSER have no level.
s32 TWindowDD::is_levelled_technique_word(s16 id) {
    u8 r = 0;
    if (id >= WORD_SELECT_WORD_FIRST_TECHNIQUE && id <= WORD_SELECT_WORD_LAST_TECHNIQUE &&
        id != WORD_SELECT_WORD_RYUKER && id != WORD_SELECT_WORD_REVERSER) {
        r = 1;
    }
    return r;
}

s32 TWindowDD::is_weapon_word(s16 id) {
    u8 in_range;
    in_range = 0;
    if ((id >= WORD_SELECT_WORD_FIRST_WEAPON) && (id <= WORD_SELECT_WORD_LAST_WEAPON)) {
        in_range = 1;
    }
    return in_range;
}

word_select_number_kind TWindowDD::classify_id(s16 id) {
    word_select_number_kind kind;

    if (id == WORD_SELECT_WORD_MESETA) {
        return WORD_SELECT_NUMBER_MESETA;
    }
    if (is_weapon_word(id)) {
        return WORD_SELECT_NUMBER_WEAPON;
    }
    if (is_levelled_technique_word(id)) {
        return WORD_SELECT_NUMBER_TECHNIQUE;
    }
    if (id == WORD_SELECT_WORD_VISUAL_LOBBY) {
        return WORD_SELECT_NUMBER_VISUAL_LOBBY;
    }
    if (id == WORD_SELECT_WORD_LEVEL) {
        return WORD_SELECT_NUMBER_LEVEL;
    }
    kind = WORD_SELECT_NUMBER_NONE;
    if (id == WORD_SELECT_WORD_YEARS_OLD) {
        kind = WORD_SELECT_NUMBER_YEARS_OLD;
    }
    return kind;
}

s32 TWindowDD::get_player_battle_flag_state(u16 client) {
    s32 class_flags;
    TObjPlayer *player;

    player = get_player_by_client_id(client);
    if (player != NULL) {
        class_flags = player->appearance.classFlags;
        if (class_flags & CLASS_FLAG_MALE) {
            return 0;
        }
        if (class_flags & CLASS_FLAG_FEMALE) {
            return 2;
        }
    }
    return 0;
}

void WordSelectMessage::format_list_all_phrase(char *buf, s32 *pos) {
    s32 n_tokens;
    s32 n;
    s32 i;

    n_tokens = count;
    n = n_tokens;
    if (n > 3) {
        n = 3;
    }
    for (i = 0; i < n - 1; i++) {
        TWindowDD::append_word_select_token(ids[i], buf, pos);
        TWindowDD::show_message_by_count(buf, pos);
    }
    TWindowDD::append_word_select_token(ids[n - 1], buf, pos);
    if (n_tokens > 3) {
        TWindowDD::append_prompt_newline(buf, pos);
        TWindowDD::append_word_select_token(ids[3], buf, pos);
    }
}

void TWindowDD::append_word_select_entry_words(WordSelectMessage *entry, char *buf, s32 *pos) {
    append_word_select_word(entry, entry->ids[0], buf, pos);
    if (entry->count > 1) {
        TWindowDD::append_prompt_newline(buf, pos);
        append_word_select_token(entry->ids[1], buf, pos);
    }
}

void TWindowDD::append_word_select_word(WordSelectMessage *entry, s16 id, char *buf, s32 *pos) {
    const char *word = get_word_select_token_text(id);
    append_word_select_word_with_number(entry, id, word, buf, pos);
}

void TWindowDD::append_word_select_word_with_number(WordSelectMessage *entry, s16 id, const char *word, char *buf,
                                                    s32 *pos) {
    char num[20];
    word_select_number_kind kind;
    s32 value;
    s32 limit;
    s32 len;
    s32 split;
    s32 next;
    s32 c;
    const char *p;
    s32 i;

    kind = TWindowDD::classify_id(id);
    if (kind != WORD_SELECT_NUMBER_NONE) {
        value = entry->get_numeric_parameter();
        limit = word_select_numeric_limits[kind];
        if (value > 0) {
            if (value > limit) {
                value = limit;
            }
            format_int_decimal(value, num);
            switch (kind) {
            case WORD_SELECT_NUMBER_MESETA:
            case WORD_SELECT_NUMBER_YEARS_OLD:
                if (kind == WORD_SELECT_NUMBER_YEARS_OLD && TWindowDD::window_mode == LANGUAGE_GERMAN) {
                    len = strlen(word);
                    s32 need = len + strlen(num) + 1;
                    if (!TWindowDD::can_append_chars(need, pos)) {
                        break;
                    }
                    split = len;
                    for (i = 0; i < len - 1; i++) {
                        p = word + i;
                        c = p[0];
                        next = p[1];
                        if ((c == 'J' || c == 'j') && next == 'a') {
                            split = i;
                            break;
                        }
                    }
                    if (split != 0) {
                        strncpy(buf + *pos, word, split);
                        *pos += split;
                    }
                    TWindowDD::append_string(num, buf, pos);
                    TWindowDD::show_message_by_count(buf, pos);
                    len -= split;
                    if (len > 0) {
                        strncpy(buf + *pos, word + split, len);
                        *pos += len;
                    }
                } else {
                    TWindowDD::append_string(num, buf, pos);
                    if (TWindowDD::window_mode != LANGUAGE_JAPANESE) {
                        TWindowDD::append_char(' ', buf, pos);
                    }
                    TWindowDD::append_string(word, buf, pos);
                }
                break;
            case WORD_SELECT_NUMBER_WEAPON:
                TWindowDD::append_string(word, buf, pos);
                TWindowDD::append_char('+', buf, pos);
                TWindowDD::append_string(num, buf, pos);
                break;
            case WORD_SELECT_NUMBER_TECHNIQUE:
                TWindowDD::append_string(word, buf, pos);
                TWindowDD::append_string(" Lv.", buf, pos);
                TWindowDD::append_string(num, buf, pos);
                break;
            case WORD_SELECT_NUMBER_VISUAL_LOBBY:
            case WORD_SELECT_NUMBER_LEVEL:
                TWindowDD::append_string(word, buf, pos);
                TWindowDD::append_string(num, buf, pos);
                break;
            }
            return;
        }
    }
    TWindowDD::append_string(word, buf, pos);
}

// Rewrites a Japanese conversation message for the formatters: a sentence with the words reordered when the
// second word is a verb, a description with the same words otherwise.
void TWindowDD::convert_japanese_conversation(WordSelectMessage *src, WordSelectMessage *dst) {
    s16 id;
    s16 n;
    n = src->count;
    if (n > 1) {
        id = src->ids[1];
        if (is_verb_word(id)) {
            dst->type = WORD_SELECT_MESSAGE_SENTENCE;
            if (n > 3) {
                dst->ids[0] = src->ids[3];
            } else if (n > 2 && src->ids[2] == WORD_SELECT_WORD_QUESTION_MARK) {
                dst->ids[0] = WORD_SELECT_WORD_YOU;
            } else {
                dst->ids[0] = WORD_SELECT_WORD_I;
            }
            dst->ids[1] = id;
            dst->ids[2] = src->ids[0];
            if (n > 2) {
                dst->ids[3] = src->ids[2];
                dst->count = 4;
            } else {
                dst->count = 3;
            }
        } else {
            s32 i;
            dst->type = WORD_SELECT_MESSAGE_DESCRIPTION;
            for (i = 0; i < n; i++) {
                dst->ids[i] = src->ids[i];
            }
            dst->count = src->count;
        }
    }
    dst->numeric_parameter = src->numeric_parameter;
}

s32 TWindowDD::is_topic_word(s16 id) {
    u8 r = 0;
    if (id >= WORD_SELECT_WORD_FIRST_TOPIC && id <= WORD_SELECT_WORD_LAST_TOPIC) {
        r = 1;
    }
    return r;
}

s32 TWindowDD::is_non_topic_word(s16 id) {
    if (id == WORD_SELECT_WORD_OTHER_SUBJECTS) {
        return 0;
    }
    return (u32)__cntlzw(is_topic_word(id)) >> 5;
}

s32 is_verb_word(s16 value) {
    u8 in_range = 0;
    if (value >= WORD_SELECT_WORD_FIRST_VERB && value <= WORD_SELECT_WORD_LAST_VERB) {
        in_range = 1;
    }
    return in_range;
}

void TWindowDD::destroy_menu_entry(s32 offset) {
    if (word_windows[depth + offset] != NULL) {
        word_windows[depth + offset]->queue_destruction();
        word_windows[depth + offset] = NULL;
    }
}

void TWindowDD::set_item_pos(s32 i) {
    TWindowDD_WS_Word *page = word_windows[depth + i];
    if (page != NULL) {
        page->set_pos_and_data(last_word_page_x);
    }
}

TWindowDD_WS_Word *TWindowDD::commit_word_select_level() {
    TWindowDD_WS_Word *child;
    if (depth > 0) {
        child = word_windows[depth - 1];
        if (child != NULL) {
            update(child);
            list_ids[0] = child->get_element_list_id();
        }
    }
    return child;
}

TWindowDD_WS_Word *TWindowDD::init_last_child() {
    s32 level;
    TWindowDD_WS_Word *child;
    child = NULL;
    level = depth;
    if (level > 0) {
        child = word_windows[level - 1];
        if (child != NULL) {
            child->init_and_mark_text_refresh();
            child->set_pos_and_data(word_page_x);
            child->target_size[0] = word_page_width;
        }
    }
    return child;
}

void TWindowDD::take_word_select_word(TWindowDD_WS_Word *word_window) {
    s16 id;
    id = word_window->get_selected_id();
    if (TWindowDD::is_non_topic_word(id)) {
        message.push_token(id);
        refresh_word_select_message(&message);
        token_pushed = 1;
        last_selected_id = id;
        return;
    }
    update_word_select_child_position(3);
    token_pushed = 0;
    last_selected_id = id;
}

TWindowDD_WS_Word *TWindowDD::get_or_create_word_select_child(s32 offset, s32 id) {
    s32 i;
    TWindowDD_WS_Word *win;

    i = depth + offset;
    if (i >= ARRAY_COUNT(word_windows)) {
        return NULL;
    }
    win = word_windows[i];
    if (win == NULL) {
        win = TWindowDD_WS_Word::create(id, (s32)window_dd_visible_rows);
        set_default_coords(win);
        word_windows[depth + offset] = win;
    }
    return win;
}

void TWindowDD::update_selection_state() {
    s16 v;
    v = word_windows[depth]->get_selected_id();
    if (v != last_selected_id) {
        switch (token_pushed) {
        case 0:
            if (TWindowDD::is_non_topic_word(v)) {
                message.push_token(v);
                token_pushed = 1;
            } else {
                message.set_last_token(v);
            }
            break;
        case 1:
            if (TWindowDD::is_non_topic_word(v)) {
                message.set_last_token(v);
            } else {
                message.pop_token();
                token_pushed = 0;
            }
            break;
        }
        refresh_word_select_message(&message);
        last_selected_id = v;
    }
}

void TWindowDD::refresh_word_select_child_list() {
    s32 next;

    next = dispatch_by_window_mode(this, state, list_ids[0], word_windows[depth]->get_selected_token_index());
    if (next != list_ids[1]) {
        list_ids[1] = next;
        word_windows[depth + 1]->init_child(list_ids[1]);
    }
}

void TWindowDD::refresh_word_select_message(WordSelectMessage *message) {
    TWindowDD_WS_String *s;
    WindowTextEntry *e;
    f32 x;
    TWindowDD::format_message(message, TWindowDD::work_buffer, local_client_id);
    s = labels[3];
    if (s != NULL) {
        e = (WindowTextEntry *)s->get_array_entry(0);
        if (e != NULL) {
            measure_message_text_width_default(e);
            x = 10.0f + e->width;
            if (x >= 580.0f) {
                e->x = 580.0f - e->width;
                x = 580.0f;
            } else {
                e->x = 0.0f;
            }
            s->target_size[0] = __fmadds(2.0f, window_dd_frame_margin, x);
            if (x <= 0.0f) {
                s->update_position(window_dd_tween_ticks);
            } else {
                s->move_to_start(window_dd_tween_ticks);
            }
        }
    }
}

s32 TWindowDD::setup_entry(s16 id) {
    s32 result;
    TWindowDD_WS_String *label;

    const char *str;
    result = 0;
    label = labels[2];
    if ((label != NULL) && ((str = get_word_select_token_text(id)) != 0)) {
        label->set_first_entry_text(str);
        label->fit_width_to_text();
        label->move_to_start(window_dd_tween_ticks);
        result = 1;
    }
    return result;
}

void TWindowDD::create_word_select_cursor_label(s32 slot) {
    NJS_POINT2 v;
    NJS_POINT2 a;
    NJS_POINT2 b;
    char *r;
    TWindowDD_WS_String *o;
    word_windows[depth]->get_cursor_pos(&v);
    r = word_windows[depth]->get_selected_row_text();
    if (r != 0) {
        if (slot == 0) {
            a.x = cursor_label_x;
            a.y = cursor_label_y;
        } else {
            a.x = cursor_label2_x;
            a.y = cursor_label2_y;
        }
        b.x = word_label_hidden_x;
        b.y = a.y;
        o = TWindowDD_WS_String::create(cursor_label_width, (f32 *)&a, (f32 *)&b, r, 1);
        if (o != NULL) {
            o->set_depth(word_cursor_depth);
            o->fit_width_to_text();
            copy_vec2(o->frame_position, &v);
            o->move_to_start(window_dd_tween_ticks);
            labels[slot + 4] = o;
        }
    }
}

s16 TWindowDD::get_current_child_index() {
    TWindowDD_WS_Word *word_window;
    word_window = word_windows[depth];
    if (word_window != NULL) {
        return word_window->get_selected_id();
    }
    return -1;
}

TWindowDDStateEntry *TWindowDD::get_state_entry(word_select_state state) {
    return &word_select_state_table[state];
}

void TWindowDD::move_next_label_after_wide_page() {
    TWindowDD_WS_String *label;
    label = labels[1];
    if (label != NULL) {
        label->target_position[0] = wide_next_word_page_x;
        label->tween_ticks = window_dd_tween_ticks;
    }
}

void TWindowDD::move_label_to_start(s32 index) {
    TWindowDD_WS_String *label;
    label = labels[index];
    if (label != NULL) {
        label->move_to_start(window_dd_tween_ticks);
    }
}

void TWindowDD::update_word_select_child_position(s32 index) {
    TWindowDD_WS_String *label;
    label = labels[index];
    if (label != NULL) {
        label->update_position(window_dd_tween_ticks);
    }
}

void TWindowDD::refresh_sub(TWindowDD_WS_Word *page) {
    page->disable_input();
    page->use_dim_strips();
}

void TWindowDD::apply_input(TWindowDD_WS_Word *page) {
    page->disable_input();
    page->use_active_strips();
}

void TWindowDD::dim_next_page(TWindowDD_WS_Word *page) {
    page->disable_input();
    page->use_dim_strips();
}

void TWindowDD::update(TWindowDD_WS_Word *window_dd) {
    window_dd->enable_input();
    window_dd->use_active_strips();
    if (scroll_bar != NULL) {
        scroll_bar->set_range(window_dd->get_token_count(), (s32)window_dd_visible_rows);
        scroll_bar->set_first_index(window_dd->get_scroll_top());
    }
}

void TWindowDD::set_default_coords(TWindowDD_WS_Word *win) {
    refresh_sub(win);
    win->target_position[0] = last_word_page_x;
    win->frame_position[0] = last_word_page_x;
    win->target_position[1] = last_word_page_y;
    win->frame_position[1] = last_word_page_y;
    win->target_size[0] = last_word_page_width;
    win->frame_size[0] = last_word_page_width;
    win->target_size[1] = last_word_page_height;
    win->frame_size[1] = last_word_page_height;
}

void TWindowDD::init_layout(TWindowDD_WS_Word *child) {
    dim_next_page(child);
    child->target_position[0] = next_word_page_x;
    child->frame_position[0] = next_word_page_x;
    child->target_position[1] = next_word_page_y;
    child->frame_position[1] = next_word_page_y;
    child->target_size[0] = next_word_page_width;
    child->frame_size[0] = next_word_page_width;
    child->target_size[1] = next_word_page_height;
    child->frame_size[1] = next_word_page_height;
}

void TWindowDD::set_default_positions(TWindowDD_WS_Word *child) {
    update(child);
    child->target_position[0] = word_page_x;
    child->frame_position[0] = word_page_x;
    child->target_position[1] = word_page_y;
    child->frame_position[1] = word_page_y;
    child->target_size[0] = word_page_width;
    child->frame_size[0] = word_page_width;
    child->target_size[1] = word_page_height;
    child->frame_size[1] = word_page_height;
}

void TWindowDD::spawn_window() {
    play_sound_effect(0x54100, 0, 0, 0);
}

void TWindowDD::play_se() {
    play_sound_effect(0x52F16, 0, 0, 0);
}

void TWindowDD::play_sound() {
    play_sound_effect(0x52D01, 0, 0, 0);
}

s32 TWindowDD::is_word_select_cancel_input() {
    u8 cancel;
    cancel = 0;
    if (TWindowDD_check_input_mask(&menu_index, 2) || (result_flags & 2)) {
        cancel = 1;
    }
    return cancel;
}

int TWindowDD::test_input_flag_4() {
    return TWindowDD_check_input_mask(&menu_index, 4);
}

s32 dispatch_by_window_mode(TWindowDD *window, u32 window_mode, s32 entry_id, s32 value_index) {
    switch ((s32)TWindowDD::window_mode) {
    case LANGUAGE_JAPANESE:
        return window->get_entry_value_japanese(window_mode, entry_id, value_index);
    default:
        return window->get_entry_value_english(window_mode, entry_id, value_index);
    case LANGUAGE_SPANISH:
        return window->get_entry_value_spanish(window_mode, entry_id, value_index);
    case LANGUAGE_GERMAN:
        return window->get_entry_value_german(window_mode, entry_id, value_index);
    case LANGUAGE_FRENCH:
        return window->get_entry_value_french(window_mode, entry_id, value_index);
    }
}

s32 TWindowDD::get_word_select_context() {
    s32 area;
    area = get_current_floor_area();
    if (area == AREA_PIONEER2_EP1 || area == AREA_PIONEER2_EP2) {
        return WORD_SELECT_CONTEXT_PIONEER2;
    }
    if (area == AREA_LOBBY) {
        return WORD_SELECT_CONTEXT_LOBBY;
    }
    if (TObjPlayer::get_player_count() != 0) {
        return WORD_SELECT_CONTEXT_BATTLE;
    }
    if (is_challenge_mode()) {
        return WORD_SELECT_CONTEXT_CHALLENGE;
    }
    return (enemies_active != 0 ? 1 : 0) + WORD_SELECT_CONTEXT_FIELD;
}

// C functions: handle_form_state calls these and push_recent_id.
extern "C" word_select_state get_word_next_state(TWindowDD *window, s32 id) {
    return (word_select_state)get_word_select_type_state(WORD_SELECT_FORM_NEXT_STATE, id);
}

extern "C" word_select_message_type get_word_message_type(TWindowDD *window, s16 id) {
    return (word_select_message_type)get_word_select_type_state(WORD_SELECT_FORM_MESSAGE_TYPE, id);
}

s32 TWindowDD::get_mode_code() {
    s32 mode;
    mode = dialog_state;
    if (mode == WORD_SELECT_FINISHED) {
        return WORD_SELECT_RESULT_FINISHED;
    }
    return ((mode - WORD_SELECT_CLOSED) == 0) ? (s32)WORD_SELECT_RESULT_CLOSED : (s32)WORD_SELECT_RESULT_NONE;
}

void TWindowDD::set_state() {
    dialog_state = WORD_SELECT_CLOSED;
    close_all_windows();
}

void TWindowDD::finish_word_select() {
    dialog_state = WORD_SELECT_FINISHED;
    copy_chat_entry(output, &message);
    if (selection_confirmed != 0) {
        reset_selection(&message);
    }
    close_all_windows();
}

void TWindowDD::close_all_windows() {
    s32 i;
    if (number_window != NULL) {
        number_window->close();
        number_window = NULL;
    }
    if (mode_window != NULL) {
        mode_window->close();
        mode_window = NULL;
    }
    if (scroll_bar != NULL) {
        scroll_bar->close();
        scroll_bar = NULL;
    }
    for (i = 0; i < ARRAY_COUNT(labels); i++) {
        if (labels[i] != NULL) {
            labels[i]->close();
            labels[i] = NULL;
        }
    }
    for (i = ARRAY_COUNT(word_windows) - 1; i >= 0; i--) {
        if (word_windows[i] != NULL) {
            word_windows[i]->close();
            word_windows[i] = NULL;
        }
    }
}

s32 TWindowDD::can_append_chars(s32 len, s32 *pos) {
    s32 t = *pos;
    return (len + t + 1) < 0x80;
}

void TWindowDD::format_message(WordSelectMessage *message, char *text, u16 player) {
    switch ((s32)TWindowDD::window_mode) {
    case LANGUAGE_JAPANESE:
        format_entry_text(message, text);
        return;
    default:
        format_english_message(message, text, player);
        return;
    case LANGUAGE_SPANISH:
        format_spanish_message(message, text, player);
        return;
    case LANGUAGE_GERMAN:
        format_german_message(message, text, player);
        return;
    case LANGUAGE_FRENCH:
        format_french_message(message, text, player);
        return;
    }
}

void TWindowDD::append_prompt_newline(char *buf, s32 *pos) {
    u8 *buffer = (u8 *)buf;
    s32 p = *pos;
    if (TWindowDD::can_append_chars(3, pos)) {
        buffer[p++] = 0xA;
        buffer[p++] = 0x3E;
        buffer[p++] = 0x20;
    }
    *pos = p;
}

s32 TWindowDD::clamp_range_5FA_682(s16 id) {
    if ((id >= 0x5FA) && (id <= 0x682)) {
        return id - 0x5FA;
    }
    return 0;
}

s32 TWindowDD::clamp_range_2C9_552(s16 id) {
    if ((id >= 0x2C9) && (id <= 0x552)) {
        return id - 0x2C9;
    }
    return 0;
}

void TWindowDD::show_message_by_count(char *buf, s32 *pos) {
    if (TWindowDD::count_chars_since_newline(buf, pos) > 0xF) {
        TWindowDD::append_char('\n', buf, pos);
        return;
    }
    TWindowDD::append_char(' ', buf, pos);
}

void TWindowDD::maybe_scroll(char *buf, s32 *pos) {
    if (TWindowDD::count_chars_since_newline(buf, pos) > 15) {
        TWindowDD::append_char('\n', buf, pos);
    }
}

s32 TWindowDD::count_chars_since_newline(const char *buf, s32 *pos) {
    s32 n = 0;
    s32 i;
    for (i = *pos - 1; i >= 0; i--) {
        if (buf[i] == '\n') {
            break;
        }
        n++;
    }
    return n;
}

void TWindowDD::append_char(s8 c, char *buf, s32 *pos) {
    s32 i;
    if (TWindowDD::can_append_chars(1, pos)) {
        i = *pos;
        *pos = i + 1;
        buf[i] = c;
    }
}

void TWindowDD::append_word_select_token(s16 id, char *buf, s32 *pos) {
    TWindowDD::append_string(get_word_select_token_text(id), buf, pos);
}

NJS_POINT2 word_select_quad_points[7][8];

void TWindowDD::append_string(const char *str, char *buf, s32 *pos) {
    s32 len;

    if (str != NULL) {
        len = strlen(str);
        if (TWindowDD::can_append_chars(len, pos)) {
            strncpy(buf + *pos, str, len);
            *pos += len;
        }
    }
}

void TWindowDD_WS_String::draw(WindowDrawContext *ctx, s32 idx, f32 offset) {
    WindowVertex vertices[8];
    s32 draw_count;

    draw_count = get_draw_count(hud_texlist);
    reset_window_vertices(vertices, word_select_inverse_depth(draw_depth, offset), -1);
    copy_window_point_table(vertices, idx);
    set_frame_column_vertices_x(ctx, vertices);
    set_frame_row_vertices_y(ctx, vertices, 0);
    draw_window_vertices(vertices, 8, draw_count, 1);
}

#pragma fp_contract on

void set_frame_row_vertices_y(WindowDrawContext *context, WindowVertex *vertices, s32 row) {
    s32 i;
    f32 hs;
    f32 half;
    f32 v;
    f32 t0;
    f32 step;
    f32 sc;
    half = 0.5f * context->h;
    sc = context->scale[1];
    t0 = context->y + half;
    step = window_dd_row_height * sc;
    hs = half * sc;
    v = t0 - hs;
    FUSED_ADD_TO(v, step, (f32)row);
    for (i = 0; i < 4; i++) {
        vertices[0].y = v;
        vertices[1].y = v + step;
        vertices += 2;
    }
}

#pragma fp_contract reset

void set_frame_column_vertices_x(WindowDrawContext *context, WindowVertex *vertices) {
    f32 center_x;
    f32 inner_right;
    f32 half_scaled;
    f32 inner_left;
    f32 half_width;
    f32 x;
    f32 right;
    f32 edge;
    half_width = 0.5f * context->w;
    half_scaled = half_width * context->scale[0];
    center_x = context->x + half_width;
    x = (0, center_x - half_scaled);
    right = center_x + half_scaled;
    if (half_scaled < window_dd_cap_width) {
        edge = (right - x) / 3.0f;
    } else {
        edge = window_dd_cap_width;
    }
    vertices[1].x = x;
    inner_left = x + edge;
    inner_right = right - edge;
    vertices[0].x = x;
    vertices[3].x = inner_left;
    vertices[2].x = inner_left;
    vertices[5].x = inner_right;
    vertices[4].x = inner_right;
    vertices[7].x = right;
    vertices[6].x = right;
}

void copy_window_point_table(WindowVertex *vertices, s32 idx) {
    WindowVertex *dst = vertices;
    s32 i;
    const NJS_POINT2 *src = word_select_quad_points[idx];
    for (i = 0; i < 8; i++) {
        dst->u = src->x;
        dst->v = src->y;
        src++;
        dst++;
    }
}

f32 word_select_inverse_depth(f32 draw_depth, f32 offset) {
    return -1.0f / __fmadds(0.299f, offset, draw_depth);
}

s32 get_draw_count(const NJS_TEXLIST *textures) {
    return textures->textures[2].texture->surface->id;
}

void TWindowBase::calc_inner_rect(WindowDrawContext *context) {
    f32 y0;
    f32 ky;
    f32 x0;
    f32 x;
    f32 y;
    f32 w;
    f32 h;
    x = frame_position[0];
    y = frame_position[1];
    ky = window_dd_frame_margin_y;
    x0 = x + window_dd_frame_margin;
    w = frame_size[0];
    h = frame_size[1];
    y0 = y + ky;
    context->inner_x = x0;
    context->inner_y = y0;
    context->inner_w = __fnmsubs(2.0f, window_dd_frame_margin, w);
    context->inner_h = __fnmsubs(2.0f, ky, h);
    context->clip_x0 = x0;
    context->clip_y0 = y0;
    context->clip_x1 = (x + w) - window_dd_frame_margin;
    context->clip_y1 = (y + h) - ky;
    context->pivot[0] = __fmadds(0.5f, w, x);
    context->pivot[1] = __fmadds(0.5f, h, y);
}

const char *get_word_select_token_text(s16 id) {
    char **names = TWindowDD::player_name_buffers;
    if (id >= WORD_SELECT_WORD_FIRST_PLAYER && id <= WORD_SELECT_WORD_LAST_PLAYER) {
        return names[id - WORD_SELECT_WORD_FIRST_PLAYER];
    }
    if (id == WORD_SELECT_WORD_YOU) {
        return 0;
    }
    return ws_word_strings[ws_word_string_index[id]];
}

TWindowDDValueList *TWindowDD::get_entry(s32 index) {
    if ((index < 0) || (index >= twindowdd_entry_count)) {
        return NULL;
    }
    return &TWindowDD::ws_data_table[index];
}

void handle_6x74_word_select(G_WordSelect_6x74 *cmd) {
    cmd->bswap_message();
    if (TWindowDD::word_select_lists != NULL) {
        if ((s32)cmd->client_id != (s32)local_client_id) {
            cmd->message.remember_selected_id();
        }
        TWindowDD::build_player_word_lists();
        TWindowDD::open(&cmd->message, cmd->client_id);
    }
}

void G_WordSelect_6x74::bswap_message() {
    message.bswap();
}

void G_WordSelect_6x74::send_message(WordSelectMessage *data) {
    G_WordSelect_6x74 pkt;
    pkt.init_header();
    pkt.client_id = local_client_id;
    TWindowDD::copy_chat_entry(&pkt.message, data);
    pkt.send();
}

void G_WordSelect_6x74::send() {
    bswap_message();
    send_subcommand(this);
}

void G_WordSelect_6x74::init_header() {
    subcommand = SUBCMD_6x74_WORD_SELECT;
    size = 8;
}

void WordSelectMessage::bswap() {
    s32 i;
    bswap_16((u16 *)&count);
    bswap_16((u16 *)&type);
    for (i = 0; i < ARRAY_COUNT(ids); i++) {
        bswap_16((u16 *)&ids[i]);
    }
    bswap_32((u32 *)&numeric_parameter);
    bswap_32((u32 *)&reserved);
}

void WordSelectMessage::reset_numeric_parameter() {
    numeric_parameter = 0;
}

void WordSelectMessage::set_numeric_parameter(s32 value) {
    numeric_parameter = value;
}

s32 WordSelectMessage::get_numeric_parameter() {
    return numeric_parameter;
}

void WordSelectMessage::set_last_token(s16 id) {
    if (count > 0) {
        ids[count - 1] = id;
    }
}

void WordSelectMessage::pop_token() {
    if (count > 0) {
        ids[--count] = -1;
    }
}

void WordSelectMessage::push_token(s16 id) {
    if (count < 8) {
        ids[count++] = id;
    }
}

void WordSelectMessage::init() {
    s32 i;
    type = 0;
    count = 0;
    for (i = 0; i < ARRAY_COUNT(ids); i++) {
        ids[i] = -1;
    }
    numeric_parameter = 0;
    reserved = 0;
}
