#ifndef PSO_MAP_FLOORWAVEEVENTS_H
#define PSO_MAP_FLOORWAVEEVENTS_H

#include "types.h"

struct EnemyPlacement;
struct EnemySetRecord;
struct ObjectSetData;
struct FloorObjectSetRow;

// Where the wave event action stream is read from: its start and the byte the next read takes.
struct WaveEventContext {
    u8 *stream;
    s32 cursor;
};

void copy_game_variations(u32 *variations, s32 size);
void init_city_area_stub(void);
void randomize_offline_maps(void);
void reset_story_select(void);
void reset_reload_story_select(void);
void reset_online_story_select(void);
void free_forest_rel_work_buffer(void);
void command_exit_stub(void);
void set_wave_event_stream(WaveEventContext *context);
s32 activate_first_floor_event(s32 idx, s32 id);
void activate_triggered_floor_events(void);
void bswap_enemy_set_row(EnemySetRecord *row);
void bswap_enemy_set_row_fields(EnemyPlacement *placement);
void bswap_floor_event_set(s32 idx);
void bswap_object_row_fields(ObjectSetData *placement);
struct SetDestroyEventRecord;
void create_empty_floor_event(SetDestroyEventRecord *event);
void spawn_destroy_event(SetDestroyEventRecord *event);
void dispatch_wave_event_action(u8 opcode);
// Wave event opcode 9: links the objects of a room's wave.
void wave_event_link_objects(s16 room, s16 wave);
s32 load_area_event_set(s32 floor, s32 area, s32 terrain, s32 entities);
s32 read_be_u32(void);
u16 read_stream_u16(void);
unsigned char read_stream_u8(void);
void request_wave_event_stop(void);
s32 run_floor_initialize_callbacks(s32 area);
s32 run_wave_event_actions(void);
void send_6x05_wave_clear_switch(u16 switch_id);
void send_6x05_wave_set_switch(u16 switch_id);
void send_6x67_wave_trigger_event(s32 event_id);
s32 set_floor_event_flags(s32 floor, s32 id, s32 flags);
// Wave event opcode 8: spawns the objects of a room's wave.
void wave_event_spawn_objects(s16 room, s16 wave);
void swap_object_row_endian(FloorObjectSetRow *row);

// One map variant of an area: the area's file name ("map_city00": TScene loads the floor's textures from its
// .gvm) and the variant's own file name ("map_city00_00": its map, collision, sky and radar files). An area
// without variants (the boss floors) gives its own name for both.
struct FloorSceneFiles {
    const char *area_name;
    const char *map_name;
};

struct FloorSceneEntry {
    FloorSceneFiles *variants;
    s32 count;
};

// The variants of an area's maps (the Ultimate set when is_ult_map), indexed by terrain; NULL past the last area.
FloorSceneFiles *get_floor_scene_table(s32 area);

struct Send6x05WaveSetSwitchPacket {
    u8 hdr[2];
    u16 a;
    s16 b;
    s16 pad;
    s16 c;
    s8 d;
    s8 e;
};

struct Send6x05WaveClearSwitchPacket {
    u8 cmd;
    u8 size;
    u16 a;
    u16 b;
    u16 pad;
    u16 c;
    u8 d;
    u8 e;
};

// Wave event script opcodes, indexed by the opcode byte: decode reads the opcode's operands from the script
// stream and calls action with them, so each action has the signature its decoder calls it with.
typedef void (*WaveEventActionFunc)();
// The shapes the decoders call an action with: one u16 operand, two u16 operands, one 32-bit operand.
typedef void (*WaveEventU16Action)(u16);
typedef void (*WaveEventU16U16Action)(u16, u16);
typedef void (*WaveEventS32Action)(s32);

struct WaveEventAction {
    void (*decode)(u8 opcode);
    WaveEventActionFunc action;
};

void update_drop_item();
void load_item_data();
void dispatch_opcode_two_u16(u8 opcode);
void dispatch_stream_command(u8 opcode);
void invoke_command(u8 opcode);
void update_current_floor();
void relink_objects(s16 a, s16 b);
void run_floor_cleanup_callbacks(int area);
s32 get_drop_item_mode();

s32 is_scene_ready();

s32 run_current_floor_initialize_callbacks();

#endif
