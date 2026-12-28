#ifndef PSO_MAP_FLOORTRANSITION_H
#define PSO_MAP_FLOORTRANSITION_H

#include "types.h"
#include <stddef.h>

// A 0x28-byte .bss global (no symbol, string or vtable names its class). Its methods were
// spelled as TLobby members, but TLobby is a 0x1C-byte TObject and init_range writes 0x00-0x20 of this object.
// Field names are inferred from the area code: promote_area_floor copies current -> previous and next -> current,
// load_area_scene_and_init hands current_floor to set_current_floor_area and current_map to TScene::set_scene, and
// set_area stores next_floor and get_floor_map_terrain(next_floor) into next_map.
class FloorTransition {
public:
    FloorTransition() {
        init_range(0);
    }

    void init_range(s32 floor);
    s32 get_next_floor();
    void set_next_floor_index(s32 floor);
    void set_next_floor(s32 floor, s32 terrain_hint);
    void clear_ready_flag_unless_locked();

    s32 previous_floor;
    s32 current_floor;
    s32 f8;
    s32 next_floor;
    s32 current_map;
    s32 f14;
    s32 next_map;
    s32 f1C;
    s32 state_flags;
    u8 pad_24[4];
};

LAYOUT_ASSERT(FloorTransitionState_size, sizeof(FloorTransition) == 0x28);
LAYOUT_ASSERT(FloorTransitionState_next_floor_offset, offsetof(FloorTransition, next_floor) == 0xC);
LAYOUT_ASSERT(FloorTransitionState_flags_offset, offsetof(FloorTransition, state_flags) == 0x20);
extern FloorTransition floor_transition_state;

void initialize_floor_transition(FloorTransition *transition, s32 floor, s32 map);
void set_floor_transition_ready(FloorTransition *transition);
s32 select_area_entrance(FloorTransition *transition);
void run_area_scene_cleanup(FloorTransition *transition);
void promote_area_floor(FloorTransition *transition);

// --- Free functions defined in FloorTransition.cpp ---
struct NJS_SPRITE;

void draw_screen_sprite(NJS_SPRITE *sprite, s32 frame_index, s32 flags, f32 depth);
// Returns the area initializer's result.
s32 load_area_scene_and_init(FloorTransition *transition);

// --- end of free functions

struct TLobbyScreenQuad {
    f32 x0, y0, x1, y1;
    f32 u0, v0, u1, v1;
};

// inferred: the area's name, the function that loads and sets it up, and the one that tears it down
// (load_area_scene_and_init calls init; run_area_scene_cleanup and promote_area_floor call cleanup).
struct AreaInitializer {
    const char *name;
    s32 (*init)();
    void (*cleanup)();
};

#endif
