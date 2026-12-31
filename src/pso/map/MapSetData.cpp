#include "pso/map/MapSetArchive.h"
#include <stddef.h>
#include "pso/map/FloorPopulation.h"

#include "pso/system/ResourceFile.h"
#include "types.h"
#include "pso/map/MapSetData.h"
#include "pso/system/memory.h"
#include "pso/network/TLobby.h"
#include "pso/map/TSetManager.h"
#include "pso/system/byteswap.h"
#include "pso/map/FloorMapSelection.h"
#include "pso/quest/TQuestVmDownLoadServer.h"
#include "pso/map/FloorWaveEvents.h"
#include "pso/system/MallocLoadFilePrc.h"
#include "pso/system/GameModeQueries.h"
#include "pso/system/TGStream.h"
#include "pso/system/FileExtension.h"
#include "pso/map/FloorArea.h"
#include "pso/object/base/EntityId.h"
#include <string.h>
#include "pso/system/task/TObject.h"
#include "pso/object/base/TObjBase.h"
#include <dolphin/ar.h>
#include "pso/system/task/TMainTask.h"

s32 map_set_data_handle_a;
s32 map_set_data_handle_b;
s32 map_set_object_id_counter;
s32 next_enemy_set_actor_id;
s32 map_object_id_counter;
s32 map_set_enemy_id_counter;
u8 *map_set_file_buffer;
s32 map_set_file_buffer_size;

#ifndef __MWERKS__
// Both step backwards, so that rows widened in place are not written over before they are read.
s32 unpack_object_set_rows(void *rows, const void *file_rows, s32 byte_size) {
    s32 count = byte_size / (s32)sizeof(ObjectSetFileRow);
    s32 i;
    for (i = count - 1; i >= 0; i--) {
        ObjectSetFileRow row;
        FloorObjectSetRow *out = (FloorObjectSetRow *)rows + i;
        memcpy(&row, (const u8 *)file_rows + i * sizeof(row), sizeof(row));
        out->type = row.type;
        out->flags = row.flags;
        out->placement = row.placement;
        out->object = NULL;
    }
    return count * (s32)sizeof(FloorObjectSetRow);
}

s32 unpack_enemy_set_rows(void *rows, const void *file_rows, s32 byte_size) {
    s32 count = byte_size / (s32)sizeof(EnemySetFileRow);
    s32 i;
    for (i = count - 1; i >= 0; i--) {
        EnemySetFileRow row;
        EnemySetRecord *out = (EnemySetRecord *)rows + i;
        memcpy(&row, (const u8 *)file_rows + i * sizeof(row), sizeof(row));
        out->type = row.type;
        out->flags = row.flags;
        out->placement = row.placement;
        out->enemy = NULL;
    }
    return count * (s32)sizeof(EnemySetRecord);
}
#endif

void swap_floor_set_flags_header(FloorSetFlagsHeader *header) {
    bswap_32(&header->object_offset);
    bswap_32(reinterpret_cast<u32 *>(&header->object_count));
    bswap_32(&header->enemy_offset);
    bswap_32(reinterpret_cast<u32 *>(&header->enemy_count));
}

// Copies the received object and enemy set flags of every floor into the floor tables.
void unpack_floor_set_flags(FloorSetFlagsHeader *block) {
    s32 j;
    FloorSavedSetRow *row;
    s32 i;
    s16 *src;
    s32 count;

    swap_floor_set_flags_header(block);
    src = (s16 *)((u8 *)block + block->object_offset);
    for (i = 0; i < FLOOR_COUNT; i++) {
        if (floor_enemy_group_table[i].object_count > 0) {
            count = floor_enemy_group_table[i].object_count;
            row = floor_enemy_group_table[i].object_rows;
            for (j = 0; j < count; j++) {
                s16 flags = *src;
                bswap_16((u16 *)&flags);
                row->flags = flags;
                src++;
                row++;
            }
        }
    }
    src = (s16 *)((u8 *)block + block->enemy_offset);
    for (j = 0; j < FLOOR_COUNT; j++) {
        if (floor_enemy_group_table[j].enemy_count > 0) {
            row = floor_enemy_group_table[j].enemy_rows;
            count = floor_enemy_group_table[j].enemy_count;
            for (i = 0; i < count; i++) {
                s16 flags = *src;
                bswap_16((u16 *)&flags);
                row->flags = flags;
                src++;
                row++;
            }
        }
    }
}

int get_obj_table_entry(int a0) {
    return floor_object_set_counts[a0];
}

int get_object_type(int a0) {
    return floor_enemy_set_counts[a0];
}

s32 load_object_set_entries(s32 floor, FloorObjectSetRow *rows, s32 byte_size) {
    if (TSetManager::load_floor_enemy_group_entries(floor, rows, byte_size) == 1) {
        floor_object_set_counts[floor] = byte_size / sizeof(FloorObjectSetRow);
        return 1;
    }
    floor_object_set_counts[floor] = -1;
    return 0;
}

s32 init_floor_enemy_count(s32 floor, EnemySetRecord *source, s32 size) {
    if (init_quest_floor_enemies(floor, source, size) == 1) {
        floor_enemy_set_counts[floor] = size / sizeof(EnemySetRecord);
        return 1;
    }
    floor_enemy_set_counts[floor] = -1;
    return 0;
}

FloorObjectSetRow *get_active_floor_object_rows(s32) {
    return get_loaded_object_set_rows();
}

EnemySetRecord *get_active_floor_enemy_rows(s32) {
    return get_loaded_enemy_set_rows();
}

s32 get_total_object_set_count(void) {
    s32 sum = 0;
    s32 i;
    for (i = 0; i < FLOOR_COUNT; i++)
        sum += floor_object_set_counts[i];
    return sum;
}

s32 sum_floor_enemy_counts() {
    s32 sum = 0;
    s32 i;
    for (i = 0; i < FLOOR_COUNT; i++)
        sum += floor_enemy_set_counts[i];
    return sum;
}

s32 set_room_group_flags(s32 floor, s16 room, s16 group, s32 bits) {
    LobbyFloorRows *t = &floor_enemy_group_table[floor];
    s32 n = 0;
    FloorSavedSetRow *e;
    s32 i;
    if (t->object_count > 0) {
        e = t->object_rows;
        if (e != NULL) {
            for (i = 0; i < t->object_count; i++, e++) {
                if (e->room == room && e->wave == group) {
                    e->flags |= bits;
                    n++;
                }
            }
        }
    }
    return n;
}

s32 set_flags_on_matching_entries(s32 floor, s16 room, s16 wave, s32 flags) {
    LobbyFloorRows *g = &floor_enemy_group_table[floor];
    FloorSavedSetRow *e;
    s32 n = 0;
    s32 i;
    if (g->enemy_count > 0) {
        e = g->enemy_rows;
        if (e != 0) {
            for (i = 0; i < g->enemy_count; i++, e++) {
                if (e->room == room && e->wave == wave) {
                    n++;
                    e->flags |= flags;
                }
            }
        }
    }
    return n;
}

void load_set_gsl_files() {
    map_set_data_handle_a = 0;
    map_set_data_handle_b = 0;
    map_set_object_id_counter = 0;
    next_enemy_set_actor_id = 0;
    map_object_id_counter = 0;
    map_set_enemy_id_counter = 0;
    map_set_file_buffer_size = 0;
    floor_set_flags = 0;
    if (init_handle(0x8000) != 0) {
        open_gsl_archive("gsl_set_object.gsl");
        if (load_all_floor_object_sets() == 0) {
            close_gsl_archive();
            free_map_set_file();
            floor_set_flags |= 1;
            return;
        }
        close_gsl_archive();
        open_gsl_archive("gsl_set_enemy.gsl");
        if (load_all_floor_enemy_sets() == 0) {
            close_gsl_archive();
            free_map_set_file();
            floor_set_flags |= 1;
            return;
        }
        close_gsl_archive();
        free_map_set_file();
        floor_set_flags |= 1;
    }
}

void clear_map_set_data(void) {
    map_set_object_id_counter = 0;
    next_enemy_set_actor_id = 0;
    map_object_id_counter = 0;
    map_set_enemy_id_counter = 0;
    map_set_file_buffer_size = 0;
    const char *name = get_player_name_copy_buffer();
    if (strncmp(name, "SET", 16) == 0) {
        copy_name("..");
    }
}

s32 init_handle(s32 size) {
#ifdef __MWERKS__
    u8 *buffer = static_cast<u8 *>(alloc(size));
#else
    // Twice the file's size leaves room for the live rows, which are widened in place.
    u8 *buffer = static_cast<u8 *>(alloc(size * 2));
#endif
    map_set_file_buffer = buffer;
    if (buffer != NULL) {
        map_set_file_buffer_size = size;
        return 1;
    }
    map_set_file_buffer = NULL;
    return 0;
}

void free_map_set_file() {
    if (map_set_file_buffer != NULL) {
        safe_free(map_set_file_buffer);
        map_set_file_buffer = NULL;
        map_set_file_buffer_size = 0;
    }
}

s32 load_all_floor_object_sets() {
    FloorMapSelection stack;
    s32 floor;
    floor = 0;
    do {
        if ((get_floor_map_selection(floor, &stack) == 1) && (stack.area >= 0)) {
            if (is_load_reset_pending()) {
                return 0;
            }
            load_area_object_set(floor, stack.area, stack.terrain, stack.entities);
        }
        floor += 1;
    } while (floor < FLOOR_COUNT);
    advance_object_id_counter((u16)map_object_id_counter);
    object_condition_count = map_set_object_id_counter;
    get_total_object_set_count();
    return 1;
}

s32 load_all_floor_enemy_sets() {
    FloorMapSelection stack;
    s32 floor;
    floor = 0;
    do {
        if ((get_floor_map_selection(floor, &stack) == 1) && (stack.area >= 0)) {
            if (is_load_reset_pending()) {
                return 0;
            }
            load_area_enemy_set(floor, stack.area, stack.terrain, stack.entities);
        }
        floor += 1;
    } while (floor < FLOOR_COUNT);
    advance_enemy_id_counter((u16)map_set_enemy_id_counter);
    enemy_condition_count = next_enemy_set_actor_id;
    sum_floor_enemy_counts();
    return 1;
}

s32 load_area_object_set(s32 floor, s32 area, s32 terrain, s32 entities) {
    char name[32];
    MapSetVariant *subs;
    MapSetEntry *items;
    const char *filename;
    s32 len;
    FloorObjectSetRow *r;
    s32 n;
    s32 i;
    subs = map_set_areas[area].variants;
    if (subs == NULL || map_set_areas[area].count - 1 < terrain) {
        file_debug_printf("NOT FOUND SET");
        return 0;
    }
    items = subs[terrain].entries;
    if (items == NULL || subs[terrain].count - 1 < entities) {
        file_debug_printf("NOT FOUND SET");
        return 0;
    }
    filename = items[entities].object_set_name;
    if (area == AREA_PIONEER2_EP1 || area == AREA_PIONEER2_EP2) {
        switch (get_game_play_mode()) {
        case GAME_PLAY_MODE_NORMAL:
            replace_file_extension(name, filename, "o.dat");
            break;
        case GAME_PLAY_MODE_CHALLENGE:
            replace_file_extension(name, filename, "o_c1.dat");
            break;
        case GAME_PLAY_MODE_BATTLE:
            replace_file_extension(name, filename, "o_d.dat");
            break;
        }
    } else {
        replace_file_extension(name, filename, "o.dat");
    }
    len = read_disc_file(name, map_set_file_buffer);
    if (len < 0) {
        return 0;
    }
    if (len > map_set_file_buffer_size) {
        return 0;
    }
    len = unpack_object_set_rows(map_set_file_buffer, map_set_file_buffer, len);
    r = (FloorObjectSetRow *)map_set_file_buffer;
    n = len / sizeof(FloorObjectSetRow);
    for (i = 0; i < n; i++, r++) {
        swap_object_row_endian(r);
        r->flags = 0;
    }
    assign_object_ids((FloorObjectSetRow *)map_set_file_buffer, n, area);
    load_object_set_entries(floor, (FloorObjectSetRow *)map_set_file_buffer, len);
    return 1;
}

int clear_all_object_set_row_flags() {
    return TSetManager::clear_object_set_row_flags();
}

s32 load_area_enemy_set(s32 floor, s32 area, s32 terrain, s32 entities) {
    char buf[40];
    const char *filename;
    s32 size;
    EnemySetRecord *p;
    s32 count;
    s32 i;
    MapSetVariant *t2;
    MapSetEntry *t3;
    t2 = map_set_areas[area].variants;
    if (t2 == NULL || map_set_areas[area].count - 1 < terrain) {
        file_debug_printf("NOT FOUND SET");
        return 0;
    }
    t3 = t2[terrain].entries;
    if (t3 == NULL || t2[terrain].count - 1 < entities) {
        file_debug_printf("NOT FOUND SET");
        return 0;
    }
    filename = t3[entities].enemy_set_name;
    if (area == AREA_PIONEER2_EP1 || area == AREA_PIONEER2_EP2) {
        switch (get_game_play_mode()) {
        case GAME_PLAY_MODE_NORMAL:
            replace_file_extension(buf, filename, "e.dat");
            break;
        case GAME_PLAY_MODE_CHALLENGE:
            replace_file_extension(buf, filename, "e_c1.dat");
            break;
        case GAME_PLAY_MODE_BATTLE:
            replace_file_extension(buf, filename, "e_d.dat");
            break;
        }
    } else {
        replace_file_extension(buf, filename, "e.dat");
    }
    size = read_disc_file(buf, map_set_file_buffer);
    if (size < 0) {
        return 0;
    }
    if (size > map_set_file_buffer_size) {
        return 0;
    }
    size = unpack_enemy_set_rows(map_set_file_buffer, map_set_file_buffer, size);
    p = (EnemySetRecord *)map_set_file_buffer;
    count = (u32)size / sizeof(EnemySetRecord);
    for (i = 0; i < count; i++, p++) {
        bswap_enemy_set_row(p);
        p->flags = 0;
    }
    reserve_enemy_set_actor_ids((EnemySetRecord *)map_set_file_buffer, count, area);
    init_floor_enemy_count(floor, (EnemySetRecord *)map_set_file_buffer, size);
    return 1;
}

int clear_all_enemy_set_row_flags() {
    return TSetManager::clear_enemy_set_row_flags();
}

void assign_object_ids(FloorObjectSetRow *rows, s32 count, s32 area) {
    s32 i;
    s32 r;
    for (i = 0; i < count; i++) {
        rows[i].placement.entity_id = map_object_id_counter++ + FIRST_OBJECT_ID;
        rows[i].placement.set_index = map_set_object_id_counter++;
        r = find_floor_object_factory(area, &rows[i].type);
        if (r >= 0) {
            map_set_object_id_counter += r;
            map_object_id_counter += r;
        }
    }
}

void reserve_enemy_set_actor_ids(EnemySetRecord *records, s32 count, s32 floor) {
    EnemySetRecord *r;
    s32 i;
    s32 n;
    for (i = 0; i < count; i++) {
        r = &records[i];
        r->placement.id = map_set_enemy_id_counter++ + FIRST_ENEMY_ID;
        r->placement.enemy_index = next_enemy_set_actor_id++;
        if (r->placement.child_count > 0) {
            next_enemy_set_actor_id += r->placement.child_count;
            map_set_enemy_id_counter += r->placement.child_count;
        } else {
            n = get_enemy_factory_child_count(floor, &r->type);
            if (n > 0) {
                next_enemy_set_actor_id += n;
                map_set_enemy_id_counter += n;
                r->placement.child_count = n;
            }
        }
    }
}

void load_map_set_data(s32 idx, const char *filename) {
    map_set_data_handle_a = 0;
    map_set_data_handle_b = 0;
    map_set_object_id_counter = 0;
    next_enemy_set_actor_id = 0;
    map_object_id_counter = 0;
    map_set_enemy_id_counter = 0;
    copy_name("SET");
    floor_set_flags = 0;
    if (init_handle(0x8000) != 0) {
        load_object_set_file(idx, filename);
        load_enemy_set_file(idx, filename);
        advance_object_id_counter((u16)map_object_id_counter);
        object_condition_count = map_set_object_id_counter;
        advance_enemy_id_counter((u16)map_set_enemy_id_counter);
        enemy_condition_count = next_enemy_set_actor_id;
        free_map_set_file();
        floor_set_flags |= 1;
    }
    copy_name("..");
}

s32 load_object_set_file(s32 idx, const char *filename) {
    LoadObjectSetFileName name;
    s32 size;
    FloorObjectSetRow *p;
    s32 n;
    s32 i;
    s32 area;
    replace_file_extension(name.s, filename, "o.dat");
    size = read_disc_file(name.s, map_set_file_buffer);
    if (size < 0) {
        return 0;
    }
    if (size > map_set_file_buffer_size) {
        return 0;
    }
    size = unpack_object_set_rows(map_set_file_buffer, map_set_file_buffer, size);
    p = (FloorObjectSetRow *)map_set_file_buffer;
    n = size / sizeof(FloorObjectSetRow);
    for (i = 0; i < n; i++, p++) {
        swap_object_row_endian(p);
        p->flags = 0;
    }
    area = get_floor_area(idx);
    assign_object_ids((FloorObjectSetRow *)map_set_file_buffer, n, area);
    load_object_set_entries(idx, (FloorObjectSetRow *)map_set_file_buffer, size);
    return 1;
}

s32 load_enemy_set_file(s32 idx, const char *filename) {
    LoadEnemySetFileName name;
    s32 size;
    EnemySetRecord *p;
    s32 n;
    s32 i;
    s32 floor;
    replace_file_extension(name.s, filename, "e.dat");
    size = read_disc_file(name.s, map_set_file_buffer);
    if (size < 0) {
        return 0;
    }
    if (size > map_set_file_buffer_size) {
        return 0;
    }
    size = unpack_enemy_set_rows(map_set_file_buffer, map_set_file_buffer, size);
    p = (EnemySetRecord *)map_set_file_buffer;
    n = size / sizeof(EnemySetRecord);
    for (i = 0; i < n; i++, p++) {
        bswap_enemy_set_row(p);
        p->flags = 0;
    }
    floor = get_floor_area(idx);
    reserve_enemy_set_actor_ids((EnemySetRecord *)map_set_file_buffer, n, floor);
    init_floor_enemy_count(idx, (EnemySetRecord *)map_set_file_buffer, size);
    return 1;
}

void init_sub_objects() {
    clear_all_object_set_row_flags();
    clear_all_enemy_set_row_flags();
}

void load_floor_object_set(s32 player) {
    s32 area = get_floor_area(player);
    s32 terrain = get_floor_map_terrain(player);
    MapSetVariant *variants;
    MapSetEntry *entries;

    variants = map_set_areas[area].variants;
    if (variants == NULL || map_set_areas[area].count - 1 < terrain) {
        return;
    }
    entries = variants[terrain].entries;
    if (entries == NULL || variants[terrain].count - 1 < 0) {
        return;
    }
    load_map_set_data(player, entries[0].object_set_name);
}
