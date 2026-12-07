#include "pso/map/FloorMapSelection.h"
#include "pso/map/AreaEventSet.h"
#include "pso/map/MapSetArchive.h"
// Area event sets: the per-floor event records (".evt" files from gsl_set_event.gsl), their
// byte swapping, sync records and the destroy-event spawn. One TU: its .rodata opens 8-aligned
// after FloorWaveEvents's padded strings, its .sbss after that unit's 4-byte pad.
#include "pso/system/ResourceFile.h"
#include "pso/network/protocol/protocol_types.h"
#include "pso/map/FloorWaveEvents.h"
#include "pso/map/FloorLifecycleTables.h"
#include "pso/ui/frontend/TAdStorySelectGC.h"
#include "pso/system/THeap.h"
#include "pso/network/TLobby.h"
#include "pso/quest/TQuestVmDownLoadServer.h"
#include "pso/system/scene/TScene.h"
#include "pso/ui/frontend/TAdSinglePlyChrSelectGC.h"
#include "pso/map/FloorArea.h"

#include "types.h"
#include "pso/system/task/TObject.h"
#include "pso/object/base/TObjCharaHelpers.h"
#include "pso/ui/keyboard/SystemBootInit.h"
#include "pso/system/task/TMainTask.h"
#include "pso/map/TSetEvtDestroy.h"
#include "pso/system/byteswap.h"
#include <ginja/MemoryMove.h>
#include "pso/npc/NpcPartnerControl.h"
#include "pso/system/GslArchive.h"
#include "pso/system/TGStream.h"
#include "pso/system/MallocLoadFilePrc.h"
#include "pso/system/FileExtension.h"

int set_event_destroy_id;
THeap *area_event_set_heap;
s32 lbl_805D6098;

// Indexed by a floor event record's create_type: 0 creates nothing, 1 a TSetEvtDestroy.
typedef void (*FloorEventCreateFunc)(SetDestroyEventRecord *event);

FloorEventSet *floor_event_sets[FLOOR_COUNT];

__declspec(section ".data") FloorEventCreateFunc floor_event_create_table[] = {
    create_empty_floor_event,
    spawn_destroy_event,
};

int get_destroy_event_id() {
    return set_event_destroy_id;
}

void create_area_event_set_heap() {
    area_event_set_heap = new THeap(0x8000, 0x20);
}

void free_area_event_set_heap() {
    delete area_event_set_heap;
    area_event_set_heap = NULL;
}

void load_area_event_sets() {
    s32 i;
    for (i = 0; i < FLOOR_COUNT; i++) {
        floor_event_sets[i] = NULL;
    }
    set_event_destroy_id = -1;
    lbl_805D6098 = 0;
    open_gsl_archive("gsl_set_event.gsl");
    if (load_all_floor_event_sets() == 0) {
        close_gsl_archive();
        return;
    }
    close_gsl_archive();
}

void free_area_event_sets() {
    free_floor_event_sets();
}

s32 load_all_floor_event_sets() {
    FloorMapSelection selection;
    s32 floor;
    for (floor = 0; floor < FLOOR_COUNT; floor++) {
        if (get_floor_map_selection(floor, &selection) == 1 && selection.area >= 0) {
            if (is_area_transfer_pending()) {
                return 0;
            }
            load_area_event_set(floor, selection.area, selection.terrain, selection.entities);
        }
    }
    return 1;
}

s32 load_area_event_set(s32 floor, s32 area, s32 terrain, s32 entities) {
    char path[32];
    s32 n;
    FloorEventSet *set;
    if (map_set_areas[area].variants == 0 || map_set_areas[area].count - 1 < terrain) {
        return 0;
    }
    if (map_set_areas[area].variants[terrain].entries == 0 ||
        map_set_areas[area].variants[terrain].count - 1 < entities) {
        return 0;
    }
    replace_file_extension(path, (char *)map_set_areas[area].variants[terrain].entries[entities].enemy_set_name,
                           ".evt");
    n = get_resource_file_size(path);
    if (n > 0) {
        set = (FloorEventSet *)area_event_set_heap->heap_alloc(n);
        if (set != NULL) {
            read_disc_file(path, set);
            floor_event_sets[floor] = set;
            bswap_floor_event_set(floor);
            return 1;
        }
    }
    return 0;
}

void free_floor_event_sets() {
    s32 i;
    for (i = FLOOR_COUNT - 1; i >= 0; i--) {
        if (floor_event_sets[i] != NULL) {
            area_event_set_heap->heap_free(floor_event_sets[i]);
            floor_event_sets[i] = NULL;
        }
    }
}

s32 add_floor_event_set(s32 floor, const void *data, s32 size) {
    u8 *set;

    if (floor > FLOOR_COUNT - 1) {
        return 0;
    }
    if (floor_event_sets[floor] != NULL) {
        return 0;
    }
    set = (u8 *)area_event_set_heap->heap_alloc(size);
    if (set != NULL) {
        move_data(set, data, size);
        floor_event_sets[floor] = (FloorEventSet *)set;
        bswap_floor_event_set(floor);
        return 1;
    }
    return 0;
}

u8 *alloc_floor_event_set(s32 floor, s32 size) {
    u8 *set;
    if (floor > FLOOR_COUNT - 1) {
        return NULL;
    }
    if (floor_event_sets[floor] != NULL) {
        return NULL;
    }
    set = (u8 *)area_event_set_heap->heap_alloc(size);
    if (set != NULL) {
        floor_event_sets[floor] = (FloorEventSet *)set;
        return set;
    }
    return NULL;
}

s32 activate_first_floor_event(s32 floor, s32 id) {
    FloorEventSet *set = floor_event_sets[floor];
    SetDestroyEventRecord *r;
    s32 i;
    if (set == NULL) {
        return 0;
    }
    r = set->records;
    for (i = set->count; i > 0; i--, r++) {
        if (r->id == id && !(r->flags & 2)) {
            floor_event_create_table[r->create_type](r);
            r->flags |= 6;
            return 1;
        }
    }
    return 0;
}

void activate_triggered_floor_events(void) {
    FloorEventCreateFunc *tbl;
    s32 n;
    SetDestroyEventRecord *r;
    s32 i;
    FloorEventSet *set = floor_event_sets[get_current_floor()];
    if (set != NULL) {
        n = set->count;
        r = set->records;
        i = 0;
        tbl = floor_event_create_table;
        for (; i < n; i++, r++) {
            if (!(r->flags & 2) && (r->flags & 4)) {
                tbl[r->create_type](r);
                r->flags |= 6;
            }
        }
    }
}

s32 set_floor_event_flags(s32 floor, s32 id, s32 flags) {
    FloorEventSet *set = floor_event_sets[floor];
    SetDestroyEventRecord *r;
    s32 n;
    if (set == 0) {
        return 0;
    }
    n = set->count;
    r = set->records;
    s32 i;
    for (i = 0; i < n; i++) {
        if (r->id == id) {
            r->flags |= flags;
        }
        r++;
    }
    return 1;
}

s32 export_floor_event_flags(s16 *dest) {
    s32 ret;
    FloorEventSet **t;
    s16 *src;
    s32 i;
    s32 n;
    SetDestroyEventRecord *r;
    s32 j;
    s16 tmp;
    ret = count_floor_event_sync_bytes();
    src = dest;
    t = floor_event_sets;
    i = 0;
    do {
        FloorEventSet *set = t[i];
        if (set != NULL) {
            n = set->count;
            r = set->records;
            for (j = 0; j < n; j++, src++, r++) {
                tmp = r->flags & ~2;
                bswap_16((u16 *)&tmp);
                *src = tmp;
            }
        }
        i++;
    } while (i < FLOOR_COUNT);
    return ret;
}

void import_floor_event_flags(s16 *records, u16 size) {
    FloorEventSet **t;
    s16 *src;
    s32 i;
    s32 n;
    SetDestroyEventRecord *r;
    s32 j;
    s16 tmp;
    count_floor_event_sync_bytes();
    src = records;
    t = floor_event_sets;
    i = 0;
    do {
        FloorEventSet *set = t[i];
        if (set != NULL) {
            n = set->count;
            r = set->records;
            for (j = 0; j < n; j++, src++, r++) {
                tmp = *src;
                bswap_16((u16 *)&tmp);
                r->flags = tmp;
            }
        }
        i++;
    } while (i < FLOOR_COUNT);
}

s32 count_floor_event_sync_bytes() {
    s32 sum = 0;
    s32 i;
    for (i = 0; i < FLOOR_COUNT; i++) {
        if (floor_event_sets[i] != NULL)
            sum += floor_event_sets[i]->count;
    }
    return sum * 2;
}

void clear_floor_event_flags(void) {
    FloorEventSet **t;
    FloorEventSet *set;
    s32 i;
    s32 n;
    SetDestroyEventRecord *r;
    s32 j;
    i = 0;
    t = floor_event_sets;
    do {
        set = t[i];
        if (set != NULL) {
            n = set->count;
            r = set->records;
            for (j = 0; j < n; j++, r++) {
                r->flags = 0;
            }
        }
        i++;
    } while (i < FLOOR_COUNT);
}

void bswap_floor_event_set(s32 floor) {
    FloorEventSet *set = floor_event_sets[floor];
    SetDestroyEventRecord *r;
    s32 n;
    s32 i;
    if (set != NULL) {
        bswap_32((u32 *)&set->action_stream_offset);
        bswap_32((u32 *)&set->entries_offset);
        bswap_32((u32 *)&set->count);
        n = set->count;
        r = set->records;
        i = 0;
        for (; i < n; i++, r++) {
            bswap_32((u32 *)&r->id);
            bswap_16((u16 *)&r->flags);
            bswap_16((u16 *)&r->create_type);
            bswap_16((u16 *)&r->spawn_arg0);
            bswap_16((u16 *)&r->spawn_arg1);
            bswap_32((u32 *)&r->delay_ticks);
            bswap_32((u32 *)&r->action_offset);
        }
    }
}

void create_empty_floor_event(SetDestroyEventRecord *event) {}

void spawn_destroy_event(SetDestroyEventRecord *event) {
    if (get_destroy_event_id() != -1) {
        show_partner_chatter_for_key(event->spawn_arg0);
    }
    new TSetEvtDestroy(tl_01, event);
    set_destroy_event_id(-1);
}

void set_destroy_event_id(int destroy_event) {
    set_event_destroy_id = destroy_event;
}
