#ifndef PSO_SYSTEM_EVENT_SHUFFLE_TABLE_H
#define PSO_SYSTEM_EVENT_SHUFFLE_TABLE_H

#include "types.h"

struct SubtractiveRng;

struct EventShuffleTable {
    SubtractiveRng *rngState;
    s32 *entries;
    s32 cursor;
    s32 count;
    s32 capacity;
};

#include <stddef.h>
LAYOUT_ASSERT(EventShuffleTableSize, sizeof(EventShuffleTable) == 0x14);
LAYOUT_ASSERT(EventShuffleEntriesOffset, offsetof(EventShuffleTable, entries) == 4);
LAYOUT_ASSERT(EventShuffleCursorOffset, offsetof(EventShuffleTable, cursor) == 8);
LAYOUT_ASSERT(EventShuffleCountOffset, offsetof(EventShuffleTable, count) == 12);

LAYOUT_ASSERT(EventShuffleCapacityOffset, offsetof(EventShuffleTable, capacity) == 0x10);

void init_event_shuffle_table(EventShuffleTable *event_shuffle_table, s32 count);
void shuffle_event_entries(EventShuffleTable *event_shuffle_table);
s32 next_event_shuffle_entry(EventShuffleTable *s);

#endif
