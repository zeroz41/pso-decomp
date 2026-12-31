#ifndef PSO_QUEST_QUESTFLOORDESIGNATION_H
#define PSO_QUEST_QUESTFLOORDESIGNATION_H

#include "types.h"

struct EnemySetRecord;
struct FloorObjectSetRow;

// One entry per quest object (ObjectSetData::set_index): the state flags the
// 6x0B update carries; drop_id_base seeds the ids of the items the object
// drops (init_set_drop_ids).
struct QuestObjectEntry {
    s16 flags;
    u16 drop_id_base;

    void bswap();
};

extern QuestObjectEntry *quest_object_entries;

// Stores entry as quest object index's state; 0 when index is past the table.
s32 set_quest_object_entry(s16 index, QuestObjectEntry *entry);

// quest_floor_designations[floor], set by the map_designate / map_designate_ex quest opcodes. Named after what
// populate_quest_floor_sets loads for the floor: the sets in the quest's own data, the stock object / enemy / event
// sets of the floor's map selection, or nothing. Designations 0 and 2 also set the floor's map selection; 1 keeps
// the one the floor has.
enum quest_floor_designation_id {
    QUEST_FLOOR_DESIGNATION_QUEST_DATA = 0,
    QUEST_FLOOR_DESIGNATION_CURRENT_AREA_SETS = 1,
    QUEST_FLOOR_DESIGNATION_DESIGNATED_AREA_SETS = 2,
    QUEST_FLOOR_DESIGNATION_EMPTY = 3,
};

void clear_quest_floor_designations(void);
bool load_quest_encounter_section(s32 floor);
void populate_quest_floor_sets(void);
void set_quest_floor_designation(s16 mode, s32 floor, s32 terrain, s32 unused);
void set_quest_floor_designation_ex(s16 mode, s32 floor, s32 area, s32 layout, s32 entities);

// One record of the loaded quest dat: type, bytes to the next record, floor and the size of the data that follows.
struct QuestDatRecord {
    s32 type;
    s32 next_offset;
    s32 floor;
    s32 size;
};

void setup_quest_list();
void refresh_quest_list(const char *path);
void open_session(const char *path);
void convert_quest_object_rows(FloorObjectSetRow *rows, u32 byte_size);
void bswap_enemy_set_rows(EnemySetRecord *rows, u32 byte_size);

// The offline quest's second file name (offline_quest_filename_buffer_b).
char *get_offline_quest_filename_buffer_b(void);

void init_floor_encounter_sections();

void load_quest_object_sets_of_quest_floors();

void load_quest_floor_data(u8 *quest);

s32 load_quest_enemy_sets(s32 floor);

s32 load_quest_object_sets(s32 floor);

void reload_quest_floor_sets(u8 *quest);

void init_set_drop_ids();

#endif
