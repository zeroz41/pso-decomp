#include "pso/system/memory.h"
#include "pso/map/Episode.h"
#include "pso/map/FloorPopulation.h"
#include "pso/map/FloorMapSelection.h"
#include "pso/map/MapSetArchive.h"
#include "pso/network/FloorEventCommand.h"
#include "pso/system/ResourceFile.h"
#include "pso/network/protocol/protocol_types.h"
#include "pso/map/FloorWaveEvents.h"
#include "pso/object/base/TObjMotion.h"
#include "pso/map/FloorLifecycleTables.h"
#include "pso/ui/frontend/TAdStorySelectGC.h"
#include "pso/system/THeap.h"
#include "pso/network/TLobby.h"
#include "pso/map/AreaEventSet.h"
#include "pso/quest/TQuestVmDownLoadServer.h"
#include "pso/system/scene/TScene.h"
#include "pso/map/FloorArea.h"
#include "ArrayCount.h"

#include "types.h"
#include "pso/system/task/TObject.h"
#include "pso/object/base/TObjAction.h"
#include "pso/ui/keyboard/SystemBootInit.h"
#include "pso/system/byteswap.h"
#include <string.h>
#include "pso/system/MallocLoadFilePrc.h"
#include "pso/ui/TLevelSelect.h"
#include "pso/network/client_id.h"
#include "pso/system/GameModeQueries.h"
#include "pso/map/TSetManager.h"
#include "pso/object/base/EntityId.h"
#include "pso/system/Difficulty.h"
#include "pso/system/scene/OfflineGameScene.h"
#include "pso/network/protocol/subcmd_6x_player.h"

const char *forest_rel_filename_table[6] = { "SetDataTableOff.rel",    "SetDataTableOffUlti.rel",  "SetDataTableOn.rel",
                                             "SetDataTableOnUlti.rel", "SetDataTable_TGS2001.rel", 0 };

MapSetArea *map_set_areas;

// inferred: first word of the loaded SetDataTable*.rel module (update_drop_item/load_item_data)
MapSetArea *forest_rel_set_data_table;
// inferred: the SetDataTable*.rel module load_relocatable_file returns
MapSetModule *forest_rel_module;

// The map set module of the drop item mode loads into this buffer when it fits.
enum ForestRelBufferSize { FOREST_REL_BUFFER_SIZE = 0x24B8 };

void *forest_rel_work_buffer;

u8 *wave_event_stream_base;
s32 wave_event_stream_cursor;
s32 wave_event_stop_requested;
s32 wave_event_trigger_count;
s32 wave_event_first_switch_set;

WaveEventAction wave_event_action_table[16] = {
    { invoke_command, command_exit_stub },
    { invoke_command, request_wave_event_stop },
    { 0, 0 },
    { 0, 0 },
    { 0, 0 },
    { 0, 0 },
    { 0, 0 },
    { 0, 0 },
    { dispatch_opcode_two_u16, (WaveEventActionFunc)wave_event_spawn_objects },
    { dispatch_opcode_two_u16, (WaveEventActionFunc)wave_event_link_objects },
    { dispatch_stream_command, (WaveEventActionFunc)send_6x05_wave_set_switch },
    { dispatch_stream_command, (WaveEventActionFunc)send_6x05_wave_clear_switch },
    { dispatch_wave_event_action, (WaveEventActionFunc)send_6x67_wave_trigger_event },
    { dispatch_opcode_two_u16, (WaveEventActionFunc)relink_objects },
};

void set_wave_event_stream(WaveEventContext *context) {
    wave_event_stream_base = context->stream;
    wave_event_stream_cursor = context->cursor;
}

s32 run_wave_event_actions(void) {
    wave_event_stop_requested = 0;
    wave_event_trigger_count = 0;
    wave_event_first_switch_set = 1;
    while (wave_event_stop_requested == 0) {
        u8 opcode = read_stream_u8();
        wave_event_action_table[opcode].decode(opcode);
    }
    return wave_event_trigger_count;
}

unsigned char read_stream_u8(void) {
    return wave_event_stream_base[wave_event_stream_cursor++];
}

u16 read_stream_u16(void) {
    u16 value;

    memcpy(&value, wave_event_stream_base + wave_event_stream_cursor, sizeof(value));
    wave_event_stream_cursor += sizeof(value);
    bswap_16(&value);
    return value;
}

s32 read_be_u32(void) {
    u32 value;

    memcpy(&value, wave_event_stream_base + wave_event_stream_cursor, sizeof(value));
    wave_event_stream_cursor += sizeof(value);
    bswap_32(&value);
    return value;
}

void invoke_command(u8 opcode) {
    wave_event_action_table[opcode].action();
}

void dispatch_stream_command(u8 opcode) {
    WaveEventU16Action action = (WaveEventU16Action)wave_event_action_table[opcode].action;
    action(read_stream_u16());
}

void dispatch_opcode_two_u16(u8 opcode) {
    WaveEventU16U16Action action = (WaveEventU16U16Action)wave_event_action_table[opcode].action;
    u16 a = read_stream_u16();
    action(a, read_stream_u16());
}

void dispatch_wave_event_action(u8 opcode) {
    WaveEventS32Action action = (WaveEventS32Action)wave_event_action_table[opcode].action;
    action(read_be_u32());
}

void command_exit_stub(void) {}

void request_wave_event_stop(void) {
    wave_event_stop_requested = 1;
}

void wave_event_spawn_objects(s16 room, s16 wave) {
    spawn_objects_at_pos(room, wave);
}

void wave_event_link_objects(s16 room, s16 wave) {
    link_matching_objects(room, wave);
}

void send_6x05_wave_set_switch(u16 switch_id) {
    Send6x05WaveSetSwitchPacket pkt;
    ((G_SwitchStateChanged_6x05 *)&pkt)->init();
    pkt.a = 0xFFFF;
    pkt.b = 0;
    pkt.c = switch_id;
    pkt.d = ((s8)get_current_floor());
    if (wave_event_first_switch_set != 0) {
        pkt.e = 3;
        wave_event_first_switch_set = 0;
    } else {
        pkt.e = 1;
    }
    ((G_SwitchStateChanged_6x05 *)&pkt)->send();
}

void send_6x05_wave_clear_switch(u16 switch_id) {
    Send6x05WaveClearSwitchPacket pkt;
    ((G_SwitchStateChanged_6x05 *)&pkt)->init();
    pkt.a = 0xFFFF;
    pkt.b = 0;
    pkt.c = switch_id;
    pkt.d = get_current_floor();
    pkt.e = 0;
    ((G_SwitchStateChanged_6x05 *)&pkt)->send();
}

void send_6x67_wave_trigger_event(s32 event_id) {
    G_FloorEvent_6x67 pkt;
    wave_event_trigger_count++;
    set_destroy_event_id(1);
    pkt.init();
    pkt.entity_id = NO_ENTITY_ID;
    pkt.floor = get_current_floor();
    pkt.event_id = event_id;
    pkt.sender_client_id = local_client_id;
    pkt.send();
}

void relink_objects(s16 a, s16 b) {
    link_matching_objects(a, b);
    wave_event_stop_requested = 1;
}

void load_item_data() {
    MapSetModule *module;
    MapSetArea *areas;
    s32 drop_item_mode;
    void *buffer;

    forest_rel_set_data_table = 0;
    forest_rel_module = NULL;
    buffer = alloc(FOREST_REL_BUFFER_SIZE);
    forest_rel_work_buffer = buffer;
    if (buffer != NULL) {
        drop_item_mode = get_drop_item_mode();
        if (get_resource_file_size(forest_rel_filename_table[drop_item_mode]) <= FOREST_REL_BUFFER_SIZE) {
            module = (MapSetModule *)load_relocatable_file(forest_rel_filename_table[drop_item_mode],
                                                           forest_rel_work_buffer);
            forest_rel_module = module;
            if (module != NULL) {
                areas = module->areas;
                forest_rel_set_data_table = areas;
                map_set_areas = areas;
            }
        }
    }
}

void free_forest_rel_work_buffer(void) {
    if (forest_rel_work_buffer != NULL) {
        safe_free(forest_rel_work_buffer);
        forest_rel_work_buffer = NULL;
        forest_rel_module = 0;
        forest_rel_set_data_table = 0;
        map_set_areas = 0;
    }
}

void update_drop_item() {
    MapSetModule *module;
    MapSetArea *areas;
    s32 drop_item_mode;

    forest_rel_set_data_table = 0;
    forest_rel_module = NULL;
    if (forest_rel_work_buffer != NULL) {
        drop_item_mode = get_drop_item_mode();
        if (get_resource_file_size(forest_rel_filename_table[drop_item_mode]) <= FOREST_REL_BUFFER_SIZE) {
            module = (MapSetModule *)load_relocatable_file(forest_rel_filename_table[drop_item_mode],
                                                           forest_rel_work_buffer);
            forest_rel_module = module;
            if (module != NULL) {
                areas = module->areas;
                forest_rel_set_data_table = areas;
                map_set_areas = areas;
            }
        }
    }
}

s32 get_drop_item_mode() {
    s32 main_phase;

    main_phase = get_main_phase();
    switch (main_phase) {
    case MAIN_PHASE_ONLINE:
        if ((get_episode() == EPISODE_1) && (game_difficulty_selection == DIFFICULTY_ULTIMATE)) {
            return 3;
        }
        return 2;
    case MAIN_PHASE_OFFLINE_GAME:
        if (is_split_screen() == 1) {
            if ((get_episode() == EPISODE_1) && (game_difficulty_selection == DIFFICULTY_ULTIMATE)) {
                return 3;
            }
            return 2;
        }
        if ((get_episode() == EPISODE_1) && (game_difficulty_selection == DIFFICULTY_ULTIMATE)) {
            return 1;
        }
        return 0;
    default:
        return 3;
    }
}

void bswap_object_row_fields(ObjectSetData *placement) {
    bswap_16((u16 *)&placement->floor);
    bswap_16((u16 *)&placement->wave);
    bswap_16((u16 *)&placement->room);
    bswap_32((u32 *)&placement->position.x);
    bswap_32((u32 *)&placement->position.y);
    bswap_32((u32 *)&placement->position.z);
    bswap_32((u32 *)&placement->rotation[0]);
    bswap_32((u32 *)&placement->rotation[1]);
    bswap_32((u32 *)&placement->rotation[2]);
    bswap_32((u32 *)&placement->scale.x);
    bswap_32((u32 *)&placement->scale.y);
    bswap_32((u32 *)&placement->scale.z);
    bswap_32((u32 *)&placement->set_params[0]);
    bswap_32((u32 *)&placement->set_params[1]);
    bswap_32((u32 *)&placement->set_params[2]);
}

void swap_object_row_endian(FloorObjectSetRow *row) {
    bswap_16((u16 *)&row->type);
    bswap_object_row_fields(&row->placement);
}

void bswap_enemy_set_row_fields(EnemyPlacement *placement) {
    bswap_16((u16 *)&placement->child_count);
    bswap_16((u16 *)&placement->floor);
    bswap_16((u16 *)&placement->wave2);
    bswap_16((u16 *)&placement->room);
    bswap_16((u16 *)&placement->wave);
    bswap_32((u32 *)&placement->position.x);
    bswap_32((u32 *)&placement->position.y);
    bswap_32((u32 *)&placement->position.z);
    bswap_32((u32 *)&placement->rotation[0]);
    bswap_32((u32 *)&placement->rotation[1]);
    bswap_32((u32 *)&placement->rotation[2]);
    bswap_32((u32 *)&placement->parameters[0]);
    bswap_32((u32 *)&placement->parameters[1]);
    bswap_32((u32 *)&placement->parameters[2]);
    bswap_32((u32 *)&placement->parameters[3]);
    bswap_32((u32 *)&placement->parameters[4]);
    bswap_16((u16 *)&placement->variant);
    bswap_16((u16 *)&placement->state);
}

void bswap_enemy_set_row(EnemySetRecord *row) {
    bswap_16((u16 *)&row->type);
    bswap_enemy_set_row_fields(&row->placement);
}

s32 run_current_floor_initialize_callbacks() {
    return run_floor_initialize_callbacks(get_current_floor_area());
}

s32 run_floor_initialize_callbacks(s32 area) {
    FloorLifecycleEntry *p = floor_lifecycle_callback_tables[area];
    FloorLifecycleCallback f;
    if (p == 0) {
        return 1;
    }
    while ((f = p->initialize) != 0) {
        if (is_load_reset_pending()) {
            return 0;
        }
        f();
        p++;
    }
    return 1;
}

void update_current_floor() {
    run_floor_cleanup_callbacks(get_current_floor_area());
}

void run_floor_cleanup_callbacks(int area) {
    FloorLifecycleEntry *p = floor_lifecycle_callback_tables[area];
    s32 n;
    s32 i;
    if (p != 0) {
        n = 0;
        while (p->cleanup != 0) {
            p++;
            n++;
        }
        for (i = 0; i < n; i++) {
            (p--)[-1].cleanup();
        }
    }
}

s32 init_object_set_data(ObjectSetData *set) {
    s32 r;
    memset(set, 0, sizeof(*set));
    set->set_index = -1;
    r = get_current_floor();
    set->floor = r;
    set->entity_id = NO_ENTITY_ID;
    return r;
}

void reset_online_story_select(void) {
    reset_story_select();
}

void reset_reload_story_select(void) {
    reset_story_select();
}
