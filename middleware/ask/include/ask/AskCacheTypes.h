#ifndef ASK_ASKCACHETYPES_H
#define ASK_ASKCACHETYPES_H

#include "types.h"
#include <stddef.h>

struct AskCacheEntry {
    u8 referenceCount;
    u8 value;
    u16 pageIndex;
    s16 fileOffset;
    s16 cachedId;
};

struct AskCachePage {
    s32 pageIndex;
    s32 state;
    AskCachePage *next;
    u8 bytes[1024];
};

// The 128 slot records precede the ten file pages in ask_slot_table.
struct AskFileCache {
    AskCacheEntry entries[128];
    AskCachePage pages[10];
};

struct AskCachedNameNode {
    // Two little-endian size bytes and a name-length byte precede the name.
    u8 *encodedRecord;
    AskCachedNameNode *next;
};

// Each bucket points into the shared pool of 512 nodes.
struct AskCachedNameIndex {
    AskCachedNameNode *heads[80];
    AskCachedNameNode nodes[512];
};

LAYOUT_ASSERT(AskCacheEntry_extent, sizeof(AskCacheEntry) == 8);
LAYOUT_ASSERT(AskCacheEntry_value, offsetof(AskCacheEntry, value) == 1);
LAYOUT_ASSERT(AskCacheEntry_page, offsetof(AskCacheEntry, pageIndex) == 2);
LAYOUT_ASSERT(AskCacheEntry_file, offsetof(AskCacheEntry, fileOffset) == 4);
LAYOUT_ASSERT(AskCacheEntry_cached, offsetof(AskCacheEntry, cachedId) == 6);
LAYOUT_ASSERT(AskCachePage_extent, sizeof(AskCachePage) == 0x40C);
LAYOUT_ASSERT(AskCachePage_state, offsetof(AskCachePage, state) == 4);
LAYOUT_ASSERT(AskCachePage_next, offsetof(AskCachePage, next) == 8);
LAYOUT_ASSERT(AskCachePage_bytes, offsetof(AskCachePage, bytes) == 0xC);
LAYOUT_ASSERT(AskFileCache_pages, offsetof(AskFileCache, pages) == 0x400);
LAYOUT_ASSERT(AskFileCache_extent, sizeof(AskFileCache) == 0x2C78);
LAYOUT_ASSERT(AskCachedNameNode_extent, sizeof(AskCachedNameNode) == 8);
LAYOUT_ASSERT(AskCachedNameNode_next, offsetof(AskCachedNameNode, next) == 4);
LAYOUT_ASSERT(AskCachedNameIndex_nodes, offsetof(AskCachedNameIndex, nodes) == 0x140);
LAYOUT_ASSERT(AskCachedNameIndex_extent, sizeof(AskCachedNameIndex) == 0x1140);

#endif
