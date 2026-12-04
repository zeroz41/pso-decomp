#ifndef PSO_MAP_TSETMANAGER_H
#define PSO_MAP_TSETMANAGER_H

#include "pso/system/task/TObject.h"
#include "types.h"

class TEnemyTaskList;

// Capacities of the set tables: object set rows (and the quest object entry for each),
// enemy set rows, and enemy state records.
enum set_table_capacity {
    SET_OBJECT_ROW_COUNT = 2976,
    SET_ENEMY_ROW_COUNT = 1448,
    ENEMY_STATE_RECORD_COUNT = 2896,
};

class TSetManager : public TObject {
public:
    TSetManager(TObject *parent);
    virtual ~TSetManager();
    virtual void run_task();

public:
    static void create();
    static const char *class_name;
    void update_decoration_spawning();
    void apply_floor_set_rows();
    void post_step(); // empty; run_task calls it after every step

    s32 step; // which of run_task's steps (apply_floor_set_rows, update_decoration_spawning) runs
};

LAYOUT_ASSERT(TSetManagerSize, sizeof(TSetManager) == 0x20);

// Floor set state: allocated by init_item_drop_tables and released by free_item_drop_tables (a scene callback
// pair); arrive/depart_floor_population restore and save a floor's set rows around a floor change.
void init_item_drop_tables(void);
void free_item_drop_tables();
void alloc_item_drop_memory_pool();
void free_item_drop_memory_pool();
void reset_id_tables();
void clear_floor_population(void);
void arrive_floor_population();
void depart_floor_population();
void setup_floor_decorations();
void clear_floor_flags_and_depart();
void free_floor_decorations();
// Entry counts of quest_object_entries and the enemy state records, sent and received as the object and enemy
// condition packets.
extern s32 object_condition_count;
extern s32 enemy_condition_count;

struct IsRoomFreeOfActiveEnemiesRow {
    s16 type, flags;
    u8 u4[8];
    s16 room;
    u8 ue[0x3a];
};

s32 link_matching_objects(s16 room, s16 wave);
s32 find_floor_object_factory(s32 area, s16 *object_type);
s32 count_quest_enemies_flag8();
s32 spawn_matching_objects(s16 room, s16 wave, TEnemyTaskList *wave_members);

#endif
