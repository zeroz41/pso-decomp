#ifndef PSO_MAP_MAPSETDATAINLINE_H
#define PSO_MAP_MAPSETDATAINLINE_H

#include "pso/map/MapSetData.h"
#include "pso/map/TSetManager.h"
#include "pso/system/byteswap.h"

inline void QuestChunkHeader::bswap() {
    bswap_32((u32 *)&type);
    bswap_32((u32 *)&size);
    bswap_32((u32 *)&id);
    bswap_32((u32 *)&data_size);
}

inline void bswap_event_table_entry(EventShuffleTableIndexEntry *entry) {
    bswap_16((u16 *)&entry->id);
    bswap_16((u16 *)&entry->count);
    bswap_32((u32 *)&entry->offset);
}

inline void EventShuffleTableHeader::bswap() {
    bswap_32((u32 *)&table);
    bswap_32((u32 *)&data);
    bswap_32((u32 *)&count);
}

inline void DestroyEventShuffleTableEntry::bswap() {
    bswap_32((u32 *)&a);
    bswap_32((u32 *)&b);
    bswap_32((u32 *)&c);
    bswap_32(&d);
    bswap_32(&e);
    bswap_32(&f);
    bswap_16(&g);
    bswap_16(&h);
}

inline void bswap_item_data_record(AppendRecord *record) {
    bswap_32((u32 *)&record->f[0]);
    bswap_32((u32 *)&record->f[1]);
    bswap_32((u32 *)&record->f[2]);
    bswap_32((u32 *)&record->f[3]);
    bswap_32((u32 *)&record->f[4]);
    bswap_16((u16 *)&record->state);
    bswap_16((u16 *)&record->variant);
    bswap_16((u16 *)&record->key);
    bswap_16((u16 *)&record->reserved);
    bswap_16((u16 *)&record->child_count_min);
    bswap_16((u16 *)&record->child_count_max);
}

inline void bswap_table_header(ItemDataTableHeader *header) {
    bswap_32((u32 *)&header->record_offset);
    bswap_32((u32 *)&header->weighted_offset);
    bswap_32((u32 *)&header->record_count);
    bswap_32((u32 *)&header->weighted_count);
}

inline void ChallengeRandomEvent::swap_endian() {
    bswap_32(reinterpret_cast<u32 *>(&id));
    bswap_16(reinterpret_cast<u16 *>(&flags));
    bswap_16(reinterpret_cast<u16 *>(&eventType));
    bswap_16(reinterpret_cast<u16 *>(&room));
    bswap_16(reinterpret_cast<u16 *>(&wave));
    bswap_16(reinterpret_cast<u16 *>(&minDelay));
    bswap_16(reinterpret_cast<u16 *>(&maxDelay));
    bswap_16(reinterpret_cast<u16 *>(&maxWaves));
    bswap_32(reinterpret_cast<u32 *>(&commandOffset));
}

inline void ChallengeEventHeader::swap_endian() {
    bswap_32(reinterpret_cast<u32 *>(&commandOffset));
    bswap_32(reinterpret_cast<u32 *>(&eventOffset));
    bswap_32(reinterpret_cast<u32 *>(&eventCount));
}

#endif
