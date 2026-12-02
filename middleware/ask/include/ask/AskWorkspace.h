#ifndef ASK_ASKWORKSPACE_H
#define ASK_ASKWORKSPACE_H

#include "types.h"
#include <ask/AskRecords.h>
#include <stddef.h>

struct AskItemNode;
struct AskMatchToken;

struct AskQueryEntry {
    u8 a;
    u8 b;
    u8 c;
    u8 pad;
    u16 key;
};

// The original query appends six-byte entries and stops at 32.
struct AskQueryResult {
    s16 len;
    u32 x4;
    s16 len2;
    s16 xa;
    s16 count;
    AskQueryEntry entries[32];
};

struct AskWorkspace {
    u8 reserved[0x8C0];
    AskQueryResult result;
};

struct AskDisplayPrefix { u8 text[12]; };

// Text scratch used synchronously as bytes, character codes, or item IDs.
union AskTextBuffer {
    u8 bytes[1028];
    u16 words[514];
    s32 ids[257];
};

extern "C" {
extern AskWorkspace conversion_workspace;
extern AskDisplayPrefix ask_display_prefix;
extern AskTextBuffer ask_text_buffer;
}

LAYOUT_ASSERT(AskQueryEntrySize, sizeof(AskQueryEntry) == 6);
LAYOUT_ASSERT(AskQueryEntriesOffset, offsetof(AskQueryResult, entries) == 14);
LAYOUT_ASSERT(AskQueryResultSize, sizeof(AskQueryResult) == 0xD0);
LAYOUT_ASSERT(AskWorkspaceResultOffset, offsetof(AskWorkspace, result) == 0x8C0);
LAYOUT_ASSERT(AskWorkspaceSize, sizeof(AskWorkspace) == 0x990);
LAYOUT_ASSERT(AskDisplayPrefixSize, sizeof(AskDisplayPrefix) == 0xC);
LAYOUT_ASSERT(AskTextBufferSize, sizeof(AskTextBuffer) == 0x404);

#endif
