#include "types.h"
#include <ask/AskDicLookup.h>
#include <ask/AskMatchTables.h>
#include <ask/AskWorkspace.h>
#include <stddef.h>
#include <ask/AskDicFile.h>
#include <ask/AskShared.h>
#include <ask/AskDicConvert.h>

AskWorkspace conversion_workspace;
AskSlot ask_slot_chain_table[80];
AskDisplayPrefix ask_display_prefix;
AskTextBuffer ask_text_buffer;

s32 ask_tokens_only;
s32 lbl_805D7884;
s32 ask_convert_mode;

// The small kana and iteration marks, which can't start a syllable.
inline s32 is_non_initial_kana(u8 cmd) {
    if ((ask_convert_mode - 1) <= 1U) {
        return 0;
    }
    switch (cmd) {
    case 0x9D:
    case 0xA1:
    case 0xA3:
    case 0xA5:
    case 0xA7:
    case 0xA9:
    case 0xC3:
    case 0xE3:
    case 0xE5:
    case 0xE7:
    case 0xEE:
    case 0xF2:
    case 0xF3:
        return 1;
    default:
        return 0;
    }
}

// set_non_initial_kana_run calls the test out of line.
s32 is_non_initial_kana_code(u8 cmd) {
    return is_non_initial_kana(cmd);
}

// Inferred: true for the characters that end a name (space, punctuation, SJIS-range markers).
inline s32 is_name_break_char(u8 c) {
    if (c >= 0xA0) {
        return 0;
    }
    switch (c) {
    case 0x20:
    case 0x21:
    case 0x2C:
    case 0x2E:
    case 0x3A:
    case 0x3B:
    case 0x3F:
    case 0x98:
    case 0x9B:
    case 0x9C:
        return 1;
    default:
        return 0;
    }
}
AskSegment *find_segments_at(s32 pos, s32 end, u8 a, u8 b) {
    s32 n;
    const AskMatchToken *sub;
    const AskMatchToken *e;
    AskSegment *head = NULL;
    if (pos >= end) {
        if (ask_convert_mode < 3) {
            return NULL;
        }
        return (AskSegment *)-1;
    }
    if ((e = ask_slot_chain_table[pos].tokens) == (const AskMatchToken *)-1) {
        return (AskSegment *)-1;
    }
    if (e == NULL && is_name_break_char(ask_scratch_storage[pos])) {
        if (a == 0 || is_valid_item_for_slot(a, b)) {
            AskSegment *s = alloc_ask_segment();
            if (s != NULL) {
                s->off = 1;
                s->a = 0xFF;
                s->reserved_2[0] = 0xFF;
                s->b = 0;
                s->reserved_2[1] = 0;
                s->next = NULL;
            }
            return s;
        }
    }
    // Entries that end at this position.
    for (; e != NULL; e -= (s8)e->d) {
        if (is_valid_item_for_slot(e->a, e->b)) {
            if (a == 0 || can_connect_word_class(a, b, e->a)) {
                u8 *text = ask_scratch_storage + pos;
                n = ask_lz_match_strings[e->off];
                if (pos + n >= end || !is_non_initial_kana(text[n])) {
                    AskSegment *s = alloc_ask_segment();
                    if (s != NULL) {
                        s->off = n;
                        s->reserved_2[0] = s->a = e->a;
                        s->reserved_2[1] = s->b = e->b;
                        s->next = head;
                        head = s;
                    }
                }
            }
        }
        if ((s8)e->d == 0) {
            break;
        }
    }
    // Entries continued by the segments that follow them.
    for (sub = ask_slot_chain_table[pos].tokens; sub != NULL; sub -= (s8)sub->d) {
        if (a == 0 || can_connect_word_class(a, b, sub->a)) {
            AskSegment *r;
            n = ask_lz_match_strings[sub->off];
            r = find_segments_at(pos + n, end, sub->a, sub->b);
            if (r == (AskSegment *)-1) {
                free_ask_segment_chain(head);
                return (AskSegment *)-1;
            }
            if (r != NULL) {
                AskSegment *s;
                for (s = r;; s = s->next) {
                    s->off += n;
                    s->reserved_2[0] = sub->a;
                    s->reserved_2[1] = sub->b;
                    if (s->next == NULL) {
                        break;
                    }
                }
                s->next = head;
                head = r;
            }
        }
        if ((s8)sub->d == 0) {
            break;
        }
    }
    return head;
}

const AskMatchToken *find_longest_match_entry(u8 *text, s32 remaining, s32 *length) {
    const u8 *s;
    u8 *a;
    s32 k;
    s32 rem;
    const AskMatchToken *p;
    s32 m;
    s32 best = 1;
    u8 c = text[0];
    if (c < 0xA0) {
        *length = 1;
        return NULL;
    }
    c -= 0xA0;
    for (p = &ask_lz_match_entry_table[ask_lz_match_index_table[c + 1]] - 1; p >= &ask_lz_match_entry_table[ask_lz_match_index_table[c]]; p--) {
        a = text + 1;
        rem = remaining - 1;
        s = &ask_lz_match_strings[p->off];
        m = 1;
        k = *s++ - 1;
        while (1) {
            if (k == 0) {
                if (m > best) {
                    best = m;
                }
                *length = best;
                return p;
            }
            if (rem == 0) {
                if (ask_convert_mode >= 3) {
                    return (const AskMatchToken *)-1;
                }
                break;
            }
            m++;
            if (*s != *a) {
                if (m > best) {
                    best = m;
                }
                break;
            }
            a++;
            s++;
            rem--;
            k--;
        }
    }
    *length = best;
    return NULL;
}

void latch_slot_value(s32 index) {
    AskSlot *slot = &ask_slot_chain_table[index];
    if (slot->latched_length == 0 && slot->fixed != 0) {
        slot->latched_length = slot->length;
    }
}

s32 get_slot_entry_length(s32 slot_index) {
    AskSlot *r;
    if (slot_index >= ask_text_end) {
        return 0;
    }
    r = &ask_slot_chain_table[slot_index];
    if (text_input_mode == 2 && r->fixed == 0) {
        return 0;
    }
    return r->length;
}

AskEntryNode *insert_ask_entry(AskEntryNode *head, AskEntryNode *entry) {
    AskEntryNode *cur;
    AskEntryNode *prev;
    s16 k = entry->prefix.off;
    if (head == NULL || head->prefix.off < k) {
        entry->next = head;
        return entry;
    }
    cur = head->next;
    prev = head;
    while (cur != NULL) {
        if (cur->prefix.off < k) {
            break;
        }
        prev = cur;
        cur = cur->next;
    }
    prev->next = entry;
    entry->next = cur;
    return head;
}

AskEntryNode *expand_item_entries(s32 start, s32 end, const AskItemNode *t) {
    s32 off;
    AskEntryNode *head;
    AskEntryNode *tail;
    s32 pos;
    AskSegment *s;
    AskSegment *first;
    AskEntryNode *o;
    off = t->off;
    head = NULL;
    tail = NULL;
    pos = start + off;
    s = find_segments_at(pos, end, t->a, t->b);
    if (s == (AskSegment *)-1) {
        return (AskEntryNode *)-1;
    }
    for (first = s; s != NULL; s = s->next) {
        o = alloc_ask_entry_node();
        if (o == NULL) {
            break;
        }
        if (head == NULL) {
            head = o;
        }
        o->prefix.off = off + s->off;
        o->prefix.a = s->a;
        o->prefix.b = s->b;
        o->prefix.source = t;
        o->cost = 0;
        o->base = 0;
        o->next = NULL;
        if (tail != NULL) {
            tail->next = o;
        }
        tail = o;
    }
    free_ask_segment_chain(first);
    if (off > 0 && is_valid_item_for_slot(t->a, t->b)) {
        if (pos >= end || !is_non_initial_kana(ask_scratch_storage[pos])) {
            o = alloc_ask_entry_node();
            if (o != NULL) {
                if (head == NULL) {
                    head = o;
                }
                o->prefix.off = off;
                o->prefix.a = t->a;
                o->prefix.b = t->b;
                o->prefix.source = t;
                o->cost = 0;
                o->base = 0;
                o->next = NULL;
                if (tail != NULL) {
                    tail->next = o;
                }
            }
        }
    }
    return head;
}

inline AskEntryNode *merge_sorted_nodes(AskEntryNode *head, AskEntryNode *list) {
    AskEntryNode *n;
    AskEntryNode *next;
    for (n = list; n != NULL; n = next) {
        next = n->next;
        head = insert_ask_entry(head, n);
    }
    return head;
}
// inferred: stores the length of the run of non-initial kana after start
inline void set_non_initial_kana_run(AskEntryNode *o, s32 start, s32 end) {
    s32 i;
    for (i = start + 1; i < end; i++) {
        if (!is_non_initial_kana_code(ask_scratch_storage[i])) {
            break;
        }
    }
    o->prefix.off = i - start;
}
s32 build_slot_entries(s32 start, s32 end) {
    AskSlot *e = &ask_slot_chain_table[start];
    AskItemNode *tok;
    AskEntryNode *list;
    AskEntryNode *o;
    if (e->items != (AskItemNode *)-1) {
        for (tok = e->items; tok != NULL; tok = tok->next) {
            list = expand_item_entries(start, end, tok);
            if (list == (AskEntryNode *)-1) {
                if (e->head != NULL) {
                    free_ask_entry_chain(e->head);
                    e->head = NULL;
                }
                return 0;
            }
            if (list != NULL) {
                e->head = merge_sorted_nodes(e->head, list);
            }
        }
    }
    list = expand_item_entries(start, end, &ask_lz_default_tokens);
    if (list == (AskEntryNode *)-1) {
        if (e->head != NULL) {
            free_ask_entry_chain(e->head);
            e->head = NULL;
        }
        return 0;
    }
    if (list != NULL) {
        ask_slot_chain_table[start].head = merge_sorted_nodes(ask_slot_chain_table[start].head, list);
    }
    if (e->head == NULL) {
        o = alloc_ask_entry_node();
        if (o == NULL) {
            return -1;
        }
        set_non_initial_kana_run(o, start, end);
        o->prefix.a = 0x28;
        o->prefix.b = 0;
        o->prefix.source = NULL;
        o->cost = 0;
        o->base = 0;
        o->next = NULL;
        e->head = o;
        return 1;
    }
    return 1;
}

AskItemNode *build_item_list(s32 start, AskQueryResult *query) {
    s16 id;
    s32 x4;
    s32 n;
    AskQueryEntry *it;
    AskItemNode *head;
    AskItemNode *prev;
    AskItemNode *node;
    u8 unused[8];
    it = query->entries;
    head = NULL;
    prev = NULL;
    id = query->len;
    x4 = query->x4;
    n = query->count;
    while (n-- != 0) {
        node = alloc_ask_item_node();
        if (node == NULL) {
            break;
        }
        if (head == NULL) {
            head = node;
        }
        node->off = id;
        node->a = it->a;
        node->b = it->b;
        node->x4 = x4;
        node->c = it->key;
        node->next = NULL;
        if (prev != NULL) {
            prev->next = node;
        }
        prev = node;
        it++;
    }
    return head;
}


inline void append_candidate_items(AskItemNode *item, AskItemNode **tail) {
    while (*tail != NULL) {
        tail = &(*tail)->next;
    }
    *tail = item;
}
inline void set_candidate_span(AskSlot *slot, s32 maximum) {
    slot->width = maximum;
}

#pragma push
#pragma opt_lifetimes off
#pragma opt_propagation off
s32 build_slot_items(s32 start, s32 end) {
    AskSlot *slot;
    s32 stop;
    u32 candidateLength;
    u8 *text;
    AskInputEntry *last;
    u8 runKind;
    u32 length;
    u8 kind;
    AskWorkspaceAddress workspace(&conversion_workspace);

    length = end - start;
    if (length == 0) {
        return 0;
    }
    text = ask_scratch_storage + start;
    slot = &ask_slot_chain_table[start];
    kind = 0;
    if (ask_char_is_digit(*text)) {
        kind = 0x1F;
        for (end = 1; end < length; end++) {
            if (!ask_char_is_digit(text[end])) {
                break;
            }
        }
        if (ask_convert_mode >= 3 && end >= length) {
            return 0;
        }
    } else if (ask_char_is_letter(*text)) {
        kind = 0x19;
        for (end = 1; end < length; end++) {
            if (!ask_char_is_alnum(text[end])) {
                break;
            }
        }
        if (ask_convert_mode >= 3 && end >= length) {
            return 0;
        }
    } else if (ask_char_is_closing_mark(*text)) {
        if (ask_convert_mode >= 3 && length <= 1) {
            return 0;
        }
        candidateLength = 1;
        end = 1;
        kind = 0x19;
        goto candidates;
    } else if ((s8)*text != 0 && *text < 0xA0) {
        if (ask_convert_mode >= 3 && length <= 1) {
            return 0;
        }
        candidateLength = 1;
        end = 1;
        kind = 0x29;
        goto candidates;
    } else if ((s8)*text == 0 && ((ask_entry_table)[start].ch & 0xFF00) == 0) {
        for (stop = start + 1; stop < end; stop++) {
            if (((ask_entry_table)[stop].ch & 0xFF00) != 0) {
                break;
            }
        }
        runKind = 0x19;
        goto emit_run;
    } else if ((s8)*text == 0 && is_katakana_code((ask_entry_table)[start].ch, 0)) {
        for (stop = start + 1; stop < end; stop++) {
            if (!is_katakana_code((ask_entry_table)[stop].ch, 1)) {
                break;
            }
        }
        runKind = 0x19;
    emit_run:
        if (ask_convert_mode >= 3 && stop == end) {
            return 0;
        }
        AskItemNode *item = alloc_ask_item_node();
        if (item != NULL) {
            item->off = stop - start;
            item->a = runKind;
            item->b = 0;
            item->x4 = -1;
            item->c = 0;
            item->next = NULL;
            ask_slot_chain_table[start].width = stop - start + 1;
            append_candidate_items(item, &slot->items);
        }
        return 1;
    } else if ((s8)*text == 0) {
        for (stop = start + 1, text++; stop < end; stop++, text++) {
            if ((s8)*text != 0) {
                break;
            }
        }
        AskInputEntry *table = ask_entry_table;
        last = table + stop;
        if (is_jis_kanji_code((--last)->ch)) {
            runKind = 0x28;
        } else if (is_valid_sjis_code(last->ch)) {
            runKind = 0x29;
        } else {
            runKind = 0x19;
        }
        goto emit_run;
    } else {
        end = 1;
    }

    {
        u8 *p = text;
        u32 remaining = length;
        candidateLength = 0;
        for (; candidateLength < remaining; candidateLength++) {
            if ((s8)*p++ == 0) {
                break;
            }
        }
        switch (query_prefix_matches((const char *)text, (s16)candidateLength, &workspace.address->result)) {
        case 2:
            if (ask_convert_mode >= 3) {
                return 0;
            }
            break;
        case 1:
            if (kind != 0 && workspace.address->result.len <= end) {
                release_slot_entry(workspace.address->result.x4);
                candidateLength = end;
                slot->width = workspace.address->result.len2;
            } else {
                AskItemNode *item = build_item_list(start, &workspace.address->result);
                append_candidate_items(item, &slot->items);
                slot->width = workspace.address->result.len2;
                candidateLength = workspace.address->result.len - 1;
            }
            break;
        case 0:
        default:
            if (kind != 0) {
                candidateLength = end;
            } else {
                slot->items = (AskItemNode *)-1;
                return -1;
            }
        }
    }
candidates:
    AskItemNode **items = &slot->items;
    for (; candidateLength >= end; candidateLength--) {
        if (kind != 0 && candidateLength == end) {
            AskItemNode *item = alloc_ask_item_node();
            if (item != NULL) {
                s8 maximum = end + 1;
                item->off = end;
                item->a = kind;
                item->b = 0;
                item->x4 = -1;
                item->c = 0;
                item->next = NULL;
                set_candidate_span(slot, maximum);
                append_candidate_items(item, items);
            }
        }
        if (query_exact_matches((const char *)text, (s16)candidateLength, &workspace.address->result) == 1) {
            if (slot->width == -1) {
                slot->width = workspace.address->result.len2;
            }
            AskItemNode *item = build_item_list(start, &workspace.address->result);
            append_candidate_items(item, items);
        }
    }
    return 1;
}
#pragma pop

s32 count_leading_entries(s32 i, s32 end) {
    AskSlot *e = &ask_slot_chain_table[i];
    s32 n;
    s32 total = 0;
    while (i < end) {
        n = e->length;
        if (n == 0) {
            return -1;
        }
        if (e->head != NULL && e->head != (AskEntryNode *)-1 && e->head->prefix.a != 0x28) {
            break;
        }
        total += n;
        i += n;
        e += n;
    }
    if (total == 0 || i >= end) {
        return total;
    }
    return total + n;
}


inline s32 borrow_selection_limit(const s32 &limit) {
    return limit;
}
inline s32 select_ask_length(s32 start, s32 end) {
    s32 length = select_best_slot_entry(start, end, -1);
    return length;
}

#pragma push
#pragma opt_lifetimes off
#pragma opt_propagation off
void convert_input_range(s32 start, s32 inputEnd, s32 mode, s32 selectedLength) {
    s32 selectedEnd;
    u8 *text;
    AskSlot *first;
    s32 groupPos;
    s32 entryEnd;
    s32 remaining;
    AskSlot *following;
    AskSlot *slot;
    s32 pos;
    AskEntryNode **link;
    s32 groupLength;
    AskSlot *walk;
    s32 next;
    const AskMatchToken *tokens;
    s32 length;
    AskEntryNode *entry;
    AskEntryNode *prunedEntry;
    s32 covered;
    s32 limit = borrow_selection_limit(inputEnd);
    AskEntryNode *allocated;
    s32 tokenLength;

    first = &ask_slot_chain_table[start];
    text = ask_scratch_storage + start;
    ask_convert_mode = mode;
    slot = first;
    remaining = limit - start;
    while (remaining > 0) {
        if (slot->tokens == (const AskMatchToken *)-1) {
            tokens = find_longest_match_entry(text, remaining, &tokenLength);
            if (tokens == (const AskMatchToken *)-1) {
                break;
            }
            slot->token_length = tokenLength;
            slot->tokens = tokens;
        }
        text++;
        remaining--;
        slot++;
    }
    if (ask_convert_mode == 3 && ask_tokens_only != 0) {
        return;
    }
    pos = start;
    selectedEnd = start + selectedLength;
    while (pos < limit) {
        slot = &ask_slot_chain_table[pos];
        if (slot->length > 0) {
            pos += slot->length;
            continue;
        }
        if (slot->items == NULL && build_slot_items(pos, limit) == 0) {
            break;
        }
        if (slot->head == NULL && build_slot_entries(pos, limit) == 0) {
            break;
        }
        entry = slot->head;
        while (entry != NULL) {
            entryEnd = pos + entry->prefix.off;
            next = entryEnd;
            if (entryEnd >= limit) {
                if (ask_convert_mode >= 3) {
                    if (entry->prefix.a != 0xFF) {
                        break;
                    }
                    ask_convert_mode = 0;
                }
            } else {
                following = &ask_slot_chain_table[next];
                if (following->items == NULL && build_slot_items(next, limit) == 0) {
                    break;
                }
                if (following->head == NULL && build_slot_entries(next, limit) == 0) {
                    break;
                }
            }
            entry = entry->next;
        }

        if (pos == start) {
            if (ask_convert_mode == 1) {
                select_best_slot_entry(pos, limit, selectedLength);
                first->fixed = 1;
                length = selectedLength;
                goto chosen_length;
            } else if (ask_convert_mode == 2) {
                first->fixed = 1;
                length = selectedLength;
                goto chosen_length;
            }
        } else if (pos == selectedEnd && ask_convert_mode == 2) {
            reset_slot_chain_timers(pos);
        }
        length = select_ask_length(pos, limit);
        if (length == -1) {
            break;
        }
    chosen_length:
        prunedEntry = slot->head;
        link = &slot->head;
        while (prunedEntry != NULL) {
            if (prunedEntry->prefix.off == length) {
                link = &prunedEntry->next;
            } else {
                *link = prunedEntry->next;
                release_ask_pool_cell(prunedEntry);
            }
            prunedEntry = *link;
        }
        build_best_candidate(pos, length);
        slot->length = length;
        pos += length;
    }
    for (groupPos = start; groupPos < limit;) {
        slot = &ask_slot_chain_table[groupPos];
        walk = slot;
        covered = walk->length;

        if (walk->fixed != 0) {
            groupLength = covered;
        } else {
            groupLength = count_leading_entries(groupPos, limit);
            if (groupLength < 0) {
                return;
            }
            if (groupLength == 0) {
                groupLength = covered;
            }
            if (groupLength == covered) {
                walk->fixed = 1;
            } else {
                while (covered < groupLength) {
                    if (walk->head != (AskEntryNode *)-1) {
                        free_ask_entry_chain(walk->head);
                    }
                    walk->head = NULL;
                    walk->length = 0;
                    free_ask_text_chain(walk->chain);
                    walk->chain = NULL;
                    covered += (walk = &ask_slot_chain_table[groupPos + covered])->length;
                }
                if (walk->head != (AskEntryNode *)-1) {
                    free_ask_entry_chain(walk->head);
                }
                walk->head = NULL;
                walk->length = 0;
                free_ask_text_chain(walk->chain);
                walk->chain = NULL;
                slot->length = groupLength;
                allocated = alloc_ask_entry_node();
                if (allocated != NULL) {
                    allocated->prefix.off = groupLength;
                    allocated->prefix.a = 0x28;
                    allocated->prefix.b = 0;
                    allocated->prefix.source = NULL;
                    allocated->cost = 0;
                    allocated->base = 0;
                    allocated->next = NULL;
                    slot->head = allocated;
                    slot->fixed = 1;
                    build_best_candidate(groupPos, groupLength);
                }
            }
        }
        groupPos += groupLength;
    }
}
#pragma pop

void reset_slot(AskSlot *slot, s32 mode) {
    if (mode == 0) {
        slot->tokens = reinterpret_cast<const AskMatchToken *>(0xFFFFFFFFU);
        slot->token_length = -1;
        if (slot->items != (AskItemNode *)-1) {
            release_node_chain(slot->items);
        }
        slot->items = NULL;
        slot->width = -1;
        slot->x19 = -1;
        slot->latched_length = 0;
    }
    if (slot->head != NULL && slot->head != (AskEntryNode *)-1) {
        free_ask_entry_chain(slot->head);
    }
    slot->head = NULL;
    if (slot->chain != NULL) {
        free_ask_text_chain(slot->chain);
    }
    slot->chain = NULL;
    slot->timer = 0;
    slot->fixed = 0;
    slot->length = 0;
}

void reset_slot_range(s32 begin, s32 end, s32 mode) {
    AskSlot *slot;
    AskSlot *limit = &ask_slot_chain_table[end];
    slot = &ask_slot_chain_table[begin];
    for (; slot < limit; slot++) {
        reset_slot(slot, mode);
    }
}

void init_entries() {
    AskSlot *slot;
    for (slot = ask_slot_chain_table; slot < ask_slot_chain_table + 80; slot++) {
        slot->tokens = reinterpret_cast<const AskMatchToken *>(0xFFFFFFFFU);
        slot->items = NULL;
        slot->head = NULL;
        slot->chain = NULL;
        slot->timer = 0;
        slot->fixed = 0;
        slot->length = 0;
        slot->latched_length = 0;
        slot->width = -1;
        slot->token_length = -1;
        slot->x19 = -1;
    }
}
