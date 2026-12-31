#ifndef PSO_MAP_MAPSETDATA_H
#define PSO_MAP_MAPSETDATA_H

#include "types.h"
#include "pso/map/TSetManager.h"
#include "pso/system/byteswap.h"

struct EventShuffleTableIndexEntry;
struct AppendRecord;
struct ItemDataTableHeader;
struct EventShuffleTable;
struct FloorObjectSetRow;

struct ChallengeRandomEvent;

// Header of each chunk of a challenge quest file (big-endian on disc); the
// chunk list ends at a chunk of type 0.
struct QuestChunkHeader {
    s32 type;
    s32 size; // whole chunk, header included
    s32 id;
    s32 data_size;
    void bswap();
};

// Find the chunk of quest `id` of each type; they return the data after the
// header, or NULL. find_header_by_id also stores the chunk's data_size in
// challenge_event_source_size (-1 when missing).
QuestChunkHeader *find_header_by_id(QuestChunkHeader *chunks, s32 id);
QuestChunkHeader *find_chunk_by_id(QuestChunkHeader *chunks, s32 id);
QuestChunkHeader *find_type5_header(QuestChunkHeader *chunks, s32 id);

// Gives each of the count object rows just read for a floor of `area` its
// entity id and set index, and reserves the extra ids its object type spawns.
void assign_object_ids(FloorObjectSetRow *rows, s32 count, s32 area);

// The loaders are in MapSetData.cpp, the event shuffle and item drop RNG functions in ChallengeEnemySet.cpp; the
// bswap_* functions are inline below.
EventShuffleTable *construct_event_shuffle_table(EventShuffleTable *table, s32 capacity);
void select_event_shuffle_table(s16 id);
void init_item_drop_rng(void);
void bswap_event_table_entry(EventShuffleTableIndexEntry *entry);
void bswap_item_data_record(AppendRecord *record);
void bswap_table_header(ItemDataTableHeader *header);
void load_floor_object_set(s32 player);
s32 get_total_object_set_count(void);

// Id counters of the map set loaders; setup_quest_list resets them.
extern s32 map_set_object_id_counter;
extern s32 next_enemy_set_actor_id;
extern s32 map_object_id_counter;
extern s32 map_set_enemy_id_counter;
extern u32 item_drop_server_seed;

struct DestroyEventShuffleTableEntry {
    f32 a, b, c;
    u32 d, e, f;
    u16 g, h;
    void bswap();
};

struct EnemySetRecord;

// Fills a challenge enemy's position and rotation from the next entry of the room's shuffle table.
void pick_random_entry(EnemySetRecord *out);

// The head of item_data_table_buffer: where its AppendRecord table (sorted by key, searched by
// lookup_item_data_record) and its PickWeightedEntryEntry table (pick_weighted_entry) start, and their counts.
struct ItemDataTableHeader {
    s32 record_offset;
    s32 weighted_offset;
    s32 record_count;
    s32 weighted_count;
};

struct AppendRecord {
    f32 f[5];
    s16 state;
    s16 variant;
    s16 key;
    s16 reserved;
    s16 child_count_min;
    s16 child_count_max;
};

// slot_index indexes lobby_random_slot_id_table (enemy set types, ENEMY_TYPE_*), record_key is the
// lookup_item_data_record key.
struct PickWeightedEntryEntry {
    u8 slot_index;
    u8 record_key;
    u8 weight;
    u8 pad;
};

// Head of the destroy event data: offsets of the id-sorted index and of the entries, and the index's length.
struct EventShuffleTableHeader {
    s32 table;
    s32 data;
    s32 count;

    void bswap();
};

struct EventShuffleTableIndexEntry {
    s16 id;
    s16 count;
    s32 offset;
};

// Gives each EnemySetRecord row of a set-file buffer its actor id and set index, reserving the ids of
// its child enemies as well.
void reserve_enemy_set_actor_ids(EnemySetRecord *records, s32 count, s32 floor);

struct LoadEnemySetFileName {
    char s[32];
};

struct LoadObjectSetFileName {
    char s[32];
};

s32 load_enemy_set_file(s32 idx, const char *filename);
void load_map_set_data(s32 idx, const char *filename);
s32 load_object_set_file(s32 idx, const char *filename);

s32 load_area_enemy_set(s32 floor, s32 area, s32 terrain, s32 entities);

s32 load_area_object_set(s32 floor, s32 area, s32 terrain, s32 entities);

void clear_map_set_data(void);
void append_swapped_u32(s32 *value);
AppendRecord *bsearch_record(AppendRecord *records, int n, int key);
s32 pick_random_slot(EnemySetRecord *record);
void init_sub_objects();
s32 set_flags_on_matching_entries(s32 floor, s16 room, s16 wave, s32 flags);
s32 set_room_group_flags(s32 floor, s16 room, s16 group, s32 bits);
int get_obj_table_entry(int a0);
void pick_weighted_entry(s32 *key, s32 *slot);
int get_object_type(int a0);
void load_set_gsl_files();
s32 load_all_floor_enemy_sets();
s32 load_all_floor_object_sets();
void free_map_set_file();
s32 init_handle(s32 size);
s32 sum_floor_enemy_counts();

int clear_all_enemy_set_row_flags();

int clear_all_object_set_row_flags();

s32 init_floor_enemy_count(s32 floor, EnemySetRecord *source, s32 size);

s32 load_object_set_entries(s32 floor, FloorObjectSetRow *rows, s32 byte_size);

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
