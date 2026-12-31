#ifndef ASK_ASKRECORDS_H
#define ASK_ASKRECORDS_H

#include "types.h"
#include <stddef.h>

typedef struct AskMatchToken AskMatchToken;
typedef struct AskSegment AskSegment;
typedef struct AskTextNode AskTextNode;
typedef struct AskEntryPrefix AskEntryPrefix;
typedef struct AskEntryNode AskEntryNode;
typedef struct AskItemNode AskItemNode;
typedef struct AskQueueNode AskQueueNode;
typedef struct AskSlot AskSlot;

struct AskMatchToken { u8 a; u8 b; u8 off; u8 d; };
LAYOUT_ASSERT(AskMatchTokenSize, sizeof(AskMatchToken) == 4);

// A matched sequence segment produced by the recursive dictionary search.
struct AskSegment {
    s16 off;
    u8 reserved_2[2];
    u8 a;
    u8 b;
    u8 reserved_6[2];
    AskSegment *next;
};

LAYOUT_ASSERT(AskSegmentSize, sizeof(AskSegment) == 0xC);
LAYOUT_ASSERT(AskSegmentNext, offsetof(AskSegment, next) == 8);

// One fragment in an ASK text entry. The low flag bit joins the next
// fragment to this entry. The other fields are used by headed fragments.
struct AskTextNode {
    u8 flags;
    // Up to 4 text bytes in a headed fragment; a continuation fragment (flags 2)
    // runs its 14 bytes on over the fields below.
    u8 text[5];
    u8 len;
    u8 extra; // the text record's extra byte
    const AskItemNode *source;
    u16 key;
    u16 attribute;
    AskTextNode *next;
};

// A prefix is shared by candidate scoring and formatting.
struct AskEntryPrefix {
    s16 off;
    u8 a;
    u8 b;
    const AskItemNode *source;
};

struct AskEntryNode {
    AskEntryPrefix prefix;
    u16 cost;
    u16 base;
    AskEntryNode *next;
};

LAYOUT_ASSERT(AskEntryPrefixSize, sizeof(AskEntryPrefix) == 8);
LAYOUT_ASSERT(AskEntryPrefixSource, offsetof(AskEntryPrefix, source) == 4);
LAYOUT_ASSERT(AskEntryNodeSize, sizeof(AskEntryNode) == 0x10);
LAYOUT_ASSERT(AskEntryNodeNext, offsetof(AskEntryNode, next) == 0xC);

// The decoded cache item or default item prefix, distinct from a four-byte match token.
struct AskItemNode {
    s16 off;
    u8 a;
    u8 b;
    s32 x4;
    u16 c;
    u8 reserved_a[2];
    AskItemNode *next;
};

// A pending scored candidate and the remainder of its text fragments.
struct AskQueueNode {
    AskEntryNode *entry;
    u16 score;
    u8 reserved_6[2];
    AskTextNode *text;
    AskQueueNode *next;
};

LAYOUT_ASSERT(AskQueueNodeSize, sizeof(AskQueueNode) == 0x10);
LAYOUT_ASSERT(AskQueueNodeNext, offsetof(AskQueueNode, next) == 0xC);
LAYOUT_ASSERT(AskTextAttributeOffset, offsetof(AskTextNode, attribute) == 0xE);

struct AskSlot {
    const AskMatchToken *tokens;
    AskItemNode *items;
    AskEntryNode *head;
    AskTextNode *chain;
    s32 timer;
    s8 fixed;          // the segment starting here is settled
    s8 length;         // characters in the segment starting here
    s8 latched_length; // length when the segment was first settled
    s8 width;
    s8 token_length;   // length of the longest dictionary match starting here
    s8 x19;
    u8 reserved_1a[2];
};

LAYOUT_ASSERT(AskTextNodeSize, sizeof(AskTextNode) == 0x14);
LAYOUT_ASSERT(AskTextNodeTextOffset, offsetof(AskTextNode, text) == 1);
LAYOUT_ASSERT(AskTextNodeSourceOffset, offsetof(AskTextNode, source) == 8);
LAYOUT_ASSERT(AskTextNodeNextOffset, offsetof(AskTextNode, next) == 0x10);
LAYOUT_ASSERT(AskItemNodeSize, sizeof(AskItemNode) == 0x10);
LAYOUT_ASSERT(AskItemNextOffset, offsetof(AskItemNode, next) == 0xC);
LAYOUT_ASSERT(AskSlotSize, sizeof(AskSlot) == 0x1C);
LAYOUT_ASSERT(AskSlotItemsOffset, offsetof(AskSlot, items) == 4);
LAYOUT_ASSERT(AskSlotHeadOffset, offsetof(AskSlot, head) == 8);
LAYOUT_ASSERT(AskSlotTextOffset, offsetof(AskSlot, chain) == 0xC);

extern AskSlot ask_slot_chain_table[80];
#ifdef __cplusplus
extern "C" {
#endif
s32 count_ask_text_entries(const AskTextNode *chain);
AskTextNode *advance_ask_text_entries(AskTextNode *chain, s32 count);
AskTextNode *detach_ask_text_tail(AskTextNode *chain);
void free_ask_text_chain(AskTextNode *chain);
#ifdef __cplusplus
}
#endif

#endif
