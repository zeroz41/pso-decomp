#ifndef PSO_MAP_TSETMANAGER_H
#define PSO_MAP_TSETMANAGER_H

#include "pso/system/task/TObject.h"
#include "types.h"
#include <stddef.h>

class TEnemyTaskList;

// Capacities of the set tables: object set rows (and the quest object entry for each),
// enemy set rows, and enemy state records.
enum set_table_capacity {
    SET_OBJECT_ROW_COUNT = 2976,
    SET_ENEMY_ROW_COUNT = 1448,
    ENEMY_STATE_RECORD_COUNT = 2896,
};

struct FloorObjectSetRow;
struct QuestChunkHeader;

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
    void spawn_decorations_in_range();

    s32 step; // which of run_task's steps (apply_floor_set_rows, update_decoration_spawning) runs
public:
    static s32 load_floor_enemy_group_entries(s32 idx, FloorObjectSetRow *src, u32 size);

public:
    static s32 clear_enemy_set_row_flags();

public:
    static s32 clear_object_set_row_flags();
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
s32 count_finished_quest_enemies();
s32 spawn_matching_objects(s16 room, s16 wave, TEnemyTaskList *wave_members);

enum challenge_buffer_size {
    ChallengeEnemyBufferSize = 0x9000,
    ChallengeEventBufferSize = 0x1400,
    ChallengeCommandBufferSize = 0x1000,
};

struct ChallengeEventHeader {
    s32 commandOffset;
    s32 eventOffset;
    s32 eventCount;
    u32 format;

    void swap_endian();
};

struct ChallengeRandomEvent {
    s32 id;
    s16 flags;
    s16 eventType;
    s16 room;
    s16 wave;
    s16 minDelay;
    s16 maxDelay;
    u8 minEnemies;
    u8 maxEnemies;
    s16 maxWaves;
    s32 commandOffset;

    void swap_endian();
};

struct ChallengeEventCommand {
    enum Opcode {
        Stop = 0x01,
        TriggerEvent = 0x0C,
    };

    u8 opcode;

    void append() const;
};

LAYOUT_ASSERT(ChallengeEventHeaderSize, sizeof(ChallengeEventHeader) == 0x10);
LAYOUT_ASSERT(ChallengeRandomEventSize, sizeof(ChallengeRandomEvent) == 0x18);

// The challenge floor's fixed events, built in the floor event set's record form (pso/map/TSetEvtDestroy.h).
struct SetDestroyEventRecord;

extern "C" {
extern u8 *challenge_event_source;
extern u8 *challenge_enemy_buffer;
extern SetDestroyEventRecord *challenge_event_buffer;
extern s32 challenge_event_count;
extern u8 *challenge_action_buffer;
extern s32 challenge_action_size;
extern s32 challenge_event_source_size;
}

void build_challenge_enemy_set(s32 floor);

u32 item_drop_rng_at_least(u32 min, u32 max);

void init_challenge_enemy_set_buffers(int floor, QuestChunkHeader *chunks);

void free_challenge_event_shuffle();

#endif
