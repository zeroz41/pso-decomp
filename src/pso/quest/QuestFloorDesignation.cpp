#include "pso/enemy/EnemyStateRecord.h"
#include "pso/system/memory.h"
#include <string.h>
#include "pso/system/ResourceFile.h"
#include "types.h"
#include "pso/quest/QuestFloorDesignation.h"
#include "pso/map/FloorPopulation.h"
#include "pso/map/FloorMapSelection.h"
#include "pso/map/FloorWaveEvents.h"
#include "pso/system/TGStream.h"
#include "pso/object/base/TObjMotion.h"
#include "pso/map/MapSetData.h"
#include "pso/system/byteswap.h"
#include "pso/network/TLobby.h"
#include "pso/map/AreaEventSet.h"
#include "pso/quest/TQuestListOnline.h"
#include "pso/quest/TQuestListVM.h"
#include "pso/quest/TQuestVmDownLoadServer.h"
#include "pso/ui/frontend/TAdSinglePlyChrSelectGC.h"
#include "pso/map/TSetManager.h"
#include "pso/quest/QuestOpcodeHandlers.h"
#include "pso/player/TObjPlayer.h"
#include "pso/quest/QuestFlagCommand.h"

s16 quest_floor_designations[FLOOR_COUNT];
u8 *quest_dat_buffer;

char *get_offline_quest_filename_buffer_b(void) {
    return offline_quest_filename_buffer_b;
}

u8 *TQuestListOnline::get_quest_list_flag() {
    return online_quest_dat_buffer;
}

u8 *TQuestListVM::get_quest_dat() {
    return quest_data_output_cursor;
}

void init_set_drop_ids() {
    s32 i;
    s32 n = 0;
    for (i = 0; i < SET_OBJECT_ROW_COUNT; i++) {
        s16 v = n + 256;
        n++;
        quest_object_entries[i].drop_id_base = v;
    }
    for (i = 0; i < ENEMY_STATE_RECORD_COUNT; i++) {
        s16 v = n + 256;
        n++;
        enemy_state_records[i].drop_id = v;
    }
}

void open_session(const char *path) {
    u8 *quest;
    s32 size;

    size = get_resource_file_size(path);
    if (size >= 0) {
        quest = (quest_dat_buffer = (u8 *)alloc(size));
        if (quest != NULL) {
            read_disc_file(path, quest);
            populate_quest_floor_sets();
            init_set_drop_ids();
            floor_set_flags = 1;
            safe_free(quest_dat_buffer);
            quest_dat_buffer = NULL;
        }
    }
}

void reload_quest_floor_sets(u8 *quest) {
    quest_dat_buffer = quest;
    populate_quest_floor_sets();
    init_set_drop_ids();
    floor_set_flags = 1;
    quest_dat_buffer = NULL;
}

void setup_quest_list() {
    map_set_object_id_counter = 0;
    next_enemy_set_actor_id = 0;
    map_object_id_counter = 0;
    map_set_enemy_id_counter = 0;
    switch (quest_source) {
    case QUEST_SOURCE_OFFLINE_FILE:
        open_session(get_offline_quest_filename_buffer_b());
        break;
    case QUEST_SOURCE_ONLINE:
        reload_quest_floor_sets(TQuestListOnline::get_quest_list_flag());
        break;
    case QUEST_SOURCE_MEMCARD_DOWNLOAD:
        reload_quest_floor_sets(TQuestListVM::get_quest_dat());
        break;
    case QUEST_SOURCE_ONLINE_CHALLENGE:
        load_quest_floor_data(TQuestListOnline::get_quest_list_flag());
        break;
    case QUEST_SOURCE_OFFLINE_FILE_REFRESH:
        refresh_quest_list(get_offline_quest_filename_buffer_b());
        break;
    }
    advance_object_id_counter((u16)map_object_id_counter);
    advance_enemy_id_counter((u16)map_set_enemy_id_counter);
    object_condition_count = map_set_object_id_counter;
    enemy_condition_count = next_enemy_set_actor_id;
    get_total_object_set_count();
    sum_floor_enemy_counts();
}

s32 load_quest_object_sets(s32 floor) {
    s32 type;
    s32 next_offset;
    s32 record_floor;
    s32 byte_size;
    FloorObjectSetRow *rows;
    QuestDatRecord *record;

    if ((record = (QuestDatRecord *)quest_dat_buffer) != NULL) {
        do {
            type = record->type;
            next_offset = record->next_offset;
            record_floor = record->floor;
            byte_size = record->size;
            bswap_32((u32 *)&type);
            bswap_32((u32 *)&next_offset);
            bswap_32((u32 *)&record_floor);
            bswap_32((u32 *)&byte_size);
            if ((type == 1) && (record_floor == floor)) {
#ifdef __MWERKS__
                rows = (FloorObjectSetRow *)(record + 1);
#else
                rows =
                    (FloorObjectSetRow *)alloc((byte_size / sizeof(ObjectSetFileRow) + 1) * sizeof(FloorObjectSetRow));
                byte_size = unpack_object_set_rows(rows, record + 1, byte_size);
#endif
                convert_quest_object_rows(rows, byte_size);
                assign_object_ids(rows, (s32)(byte_size / sizeof(FloorObjectSetRow)), get_floor_area(record_floor));
                load_object_set_entries(record_floor, rows, byte_size);
#ifndef __MWERKS__
                safe_free(rows);
#endif
                return 1;
            }
            if (type == 0) {
                break;
            }
            record = (QuestDatRecord *)((u8 *)record + next_offset);
        } while (1);
    }
    return 0;
}

s32 load_quest_enemy_sets(s32 floor) {
    s32 type;
    s32 next_offset;
    s32 record_floor;
    s32 size;
    EnemySetRecord *rows;
    QuestDatRecord *record;

    if ((record = (QuestDatRecord *)quest_dat_buffer) != NULL) {
        do {
            type = record->type;
            next_offset = record->next_offset;
            record_floor = record->floor;
            size = record->size;
            bswap_32((u32 *)&type);
            bswap_32((u32 *)&next_offset);
            bswap_32((u32 *)&record_floor);
            bswap_32((u32 *)&size);
            if ((type == 2) && (record_floor == floor)) {
#ifdef __MWERKS__
                rows = (EnemySetRecord *)(record + 1);
#else
                rows = (EnemySetRecord *)alloc((size / sizeof(EnemySetFileRow) + 1) * sizeof(EnemySetRecord));
                size = unpack_enemy_set_rows(rows, record + 1, size);
#endif
                bswap_enemy_set_rows(rows, size);
                reserve_enemy_set_actor_ids(rows, size / sizeof(EnemySetRecord), get_floor_area(record_floor));
                init_floor_enemy_count(record_floor, rows, size);
#ifndef __MWERKS__
                safe_free(rows);
#endif
                return 1;
            }
            if (type == 0) {
                break;
            }
            record = (QuestDatRecord *)((u8 *)record + next_offset);
        } while (1);
    }
    return 0;
}

bool load_quest_encounter_section(s32 floor) {
    s32 type;
    s32 next_offset;
    s32 record_floor;
    s32 size;
    QuestDatRecord *record;
    if ((record = (QuestDatRecord *)quest_dat_buffer) != NULL) {
        do {
            type = record->type;
            next_offset = record->next_offset;
            record_floor = record->floor;
            size = record->size;
            bswap_32((u32 *)&type);
            bswap_32((u32 *)&next_offset);
            bswap_32((u32 *)&record_floor);
            bswap_32((u32 *)&size);
            if ((type == 3) && (record_floor == floor)) {
                return add_floor_event_set(record_floor, record + 1, size) != 0;
            }
            if (type == 0) {
                break;
            }
            record = (QuestDatRecord *)((u8 *)record + next_offset);
        } while (1);
    }
    return 0;
}

void populate_quest_floor_sets(void) {
    s32 i;
    FloorMapSelection sel;
    init_handle(0x8000);
    for (i = 0; i < FLOOR_COUNT; i++) {
        switch (quest_floor_designations[i]) {
        case QUEST_FLOOR_DESIGNATION_QUEST_DATA:
            load_quest_object_sets(i);
            load_quest_enemy_sets(i);
            load_quest_encounter_section(i);
            break;
        case QUEST_FLOOR_DESIGNATION_CURRENT_AREA_SETS:
        case QUEST_FLOOR_DESIGNATION_DESIGNATED_AREA_SETS:
            if (get_floor_map_selection(i, &sel) == 1 && sel.area >= 0) {
                open_gsl_archive("gsl_set_object.gsl");
                load_area_object_set(i, sel.area, sel.terrain, sel.entities);
                close_gsl_archive();
                open_gsl_archive("gsl_set_enemy.gsl");
                load_area_enemy_set(i, sel.area, sel.terrain, sel.entities);
                close_gsl_archive();
                open_gsl_archive("gsl_set_event.gsl");
                load_area_event_set(i, sel.area, sel.terrain, sel.entities);
                close_gsl_archive();
            }
            break;
        case QUEST_FLOOR_DESIGNATION_EMPTY:
            break;
        }
    }
    clear_all_object_set_row_flags();
    clear_all_enemy_set_row_flags();
    free_map_set_file();
}

void clear_quest_floor_designations(void) {
    memset(quest_floor_designations, 0, FLOOR_COUNT * sizeof(quest_floor_designations[0]));
}

void set_quest_floor_designation(s16 mode, s32 floor, s32 terrain, s32 unused) {
    if (floor > FLOOR_COUNT - 1) {
        return;
    }
    switch (mode) {
    case QUEST_FLOOR_DESIGNATION_QUEST_DATA:
        set_floor_map_selection(floor, floor, terrain, 0);
        quest_floor_designations[floor] = mode;
        break;
    case QUEST_FLOOR_DESIGNATION_DESIGNATED_AREA_SETS:
        set_floor_map_selection(floor, floor, terrain, 0);
        quest_floor_designations[floor] = mode;
        break;
    case QUEST_FLOOR_DESIGNATION_CURRENT_AREA_SETS:
    case QUEST_FLOOR_DESIGNATION_EMPTY:
        quest_floor_designations[floor] = mode;
        break;
    }
}

void set_quest_floor_designation_ex(s16 mode, s32 floor, s32 area, s32 layout, s32 entities) {
    if (floor > FLOOR_COUNT - 1 || area > AREA_COUNT - 1) {
        return;
    }
    switch (mode) {
    case QUEST_FLOOR_DESIGNATION_QUEST_DATA:
        set_floor_map_selection(floor, area, layout, 0);
        quest_floor_designations[floor] = mode;
        break;
    case QUEST_FLOOR_DESIGNATION_DESIGNATED_AREA_SETS:
        set_floor_map_selection(floor, area, layout, entities);
        quest_floor_designations[floor] = mode;
        break;
    case QUEST_FLOOR_DESIGNATION_CURRENT_AREA_SETS:
    case QUEST_FLOOR_DESIGNATION_EMPTY:
        quest_floor_designations[floor] = mode;
        break;
    default:
        return;
    }
}

void load_quest_floor_data(u8 *quest) {
    quest_dat_buffer = quest;
    load_quest_object_sets_of_quest_floors();
    clear_all_object_set_row_flags();
    init_item_drop_rng();
    init_floor_encounter_sections();
    free_challenge_event_shuffle();
    clear_all_enemy_set_row_flags();
    init_set_drop_ids();
    floor_set_flags = 1;
    quest_dat_buffer = NULL;
}

void load_quest_object_sets_of_quest_floors() {
    s32 i;
    for (i = 0; i < FLOOR_COUNT; i++) {
        switch (quest_floor_designations[i]) {
        case QUEST_FLOOR_DESIGNATION_QUEST_DATA:
            load_quest_object_sets(i);
            break;
        case QUEST_FLOOR_DESIGNATION_CURRENT_AREA_SETS:
        case QUEST_FLOOR_DESIGNATION_DESIGNATED_AREA_SETS:
        case QUEST_FLOOR_DESIGNATION_EMPTY:
            break;
        }
    }
}

void init_floor_encounter_sections() {
    s32 i;
    s32 ok;
    for (i = 0; i < FLOOR_COUNT; i++) {
        ok = 0;
        switch (quest_floor_designations[i]) {
        case QUEST_FLOOR_DESIGNATION_QUEST_DATA:
            if (load_quest_enemy_sets(i) != 0) {
                ok = 1;
            }
            if (ok == 1) {
                load_quest_encounter_section(i);
            }
            break;
        case QUEST_FLOOR_DESIGNATION_CURRENT_AREA_SETS:
        case QUEST_FLOOR_DESIGNATION_DESIGNATED_AREA_SETS:
        case QUEST_FLOOR_DESIGNATION_EMPTY:
            break;
        }
        if (ok == 0) {
            init_challenge_enemy_set_buffers(i, (QuestChunkHeader *)quest_dat_buffer);
        }
    }
}

void convert_quest_object_rows(FloorObjectSetRow *rows, u32 byte_size) {
    FloorObjectSetRow *p = rows;
    u32 count = byte_size / sizeof(FloorObjectSetRow);
    u32 i;
    for (i = 0; i < count; ++i, p++) {
        swap_object_row_endian(p);
        p->flags = 0;
    }
}

void bswap_enemy_set_rows(EnemySetRecord *rows, u32 byte_size) {
    EnemySetRecord *p = rows;
    u32 count = byte_size / sizeof(EnemySetRecord);
    u32 i;
    for (i = 0; i < count; i++, p++) {
        bswap_enemy_set_row(p);
        p->flags = 0;
    }
}

void refresh_quest_list(const char *path) {
    u8 *quest;
    s32 size;

    size = get_resource_file_size(path);
    if (size >= 0) {
        quest = (u8 *)alloc(size);
        if (quest != NULL) {
            read_disc_file(path, quest);
            load_quest_floor_data(quest);
            safe_free(quest);
        }
    }
}
