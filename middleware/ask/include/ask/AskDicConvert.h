#ifndef ASK_ASKDICCONVERT_H
#define ASK_ASKDICCONVERT_H

#include "types.h"
#include <ask/AskRecords.h>
#include <ask/AskText.h>

struct AskItemNode;
struct AskQueueNode;
struct AskSegment;
struct AskTextNode;
struct AskEntryNode;
struct AskTextRecord;

AskItemNode *alloc_ask_item_node(void);
AskQueueNode *alloc_ask_queue_node(void);
AskSegment *alloc_ask_segment(void);
AskTextNode *alloc_ask_text_node(void);
s32 build_all_entry_text(void);
s32 calc_ask_entry_cost(const AskEntryNode *a, const AskEntryNode *b);
s32 calc_ask_item_cost(const AskEntryNode *entry, u8 k, u8 v, s32 base);
u16 calc_ask_entry_score(const AskEntryNode *entry, u16 attribute);
u8 *convert_all_entry_text(void);
s32 convert_romaji_to_kana(u16 *src, s32 count, u16 *out, s32 *written);
s32 format_number_text_all_modes(const u8 *format, s32 length, AskTextRecord *out, s32 *count);
void free_ask_entry_chain(AskEntryNode *p);
void free_ask_queue_chain(AskQueueNode *p);
void free_ask_segment_chain(AskSegment *p);
void free_slot_node_chain(s32 slot, s32 mode);
u16 *get_entry_text(s32 start, s32 len);
s32 is_jis_kanji_code(u16 ch);
s32 is_sjis_double_byte(u16 code);
u8 jis_to_single_byte(u16 code);
s32 measure_entry_group_len(AskTextNode *node);
AskTextNode *next_ask_text_entry(AskTextNode *chain);
void pack_entry_text_chain(s32 start, AskTextNode *node);
void process_entry_text_range(s32 pos, s32 end);
s32 ask_text_next_page(s32 mode, s32 force);
s32 ask_text_prev_page(s32 mode, s32 force);
void rebuild_current_slot_text_chain(s32 mode);
void render_ask_text_page(void);
void reset_entry_text_accumulator(void);
void seek_ask_text_page(s32 pos, s32 mode);

union AskPoolCell;

struct AskFreeLink { AskPoolCell *next; };

// Every block is either free or occupied by one live node.
union AskPoolCell {
    AskFreeLink free;
    AskTextNode text;
    AskEntryNode entry;
    AskQueueNode queue;
    AskSegment segment;
    AskItemNode item;
};

struct AskRequestStorage {
    AskRequest request;
    u8 reserved[0x18];
};

struct AskDecoderState {
    u16 lead;
    AskDecoderState() : lead(0) {}
};

struct FormatNumberTextAllModesTable {
    u8 units[20];
    u8 fullwidth_digits[24];
    u8 kanji_digits[24];
    const u8 *sets[3];
};

// The number in front of each conversion candidate ("  1."; the page writer sets the digit).
extern u8 candidate_number_label[];

#endif
