#ifndef PSO_OBJECT_AMBIENT_TOBJFISH_H
#define PSO_OBJECT_AMBIENT_TOBJFISH_H

#include "types.h"

struct NJS_OBJECT;
#include "pso/object/base/TObjMotion.h"
#include <stddef.h>
#include "pso/system/BmlResourceDescriptor.h"

enum TObjFishEntry_mode {
    FISH_WANDER = 0,
    FISH_RETURN_TO_TARGET = 1, // set once it is more than 100 from its target, cleared within it
};

// One fish of a school (0x44 bytes; init_fish_school allocates fish_count of them at fish).
struct TObjFishEntry {
    Vec pos; // relative to the school's position
    Vec target;
    Vec velocity;
    s32 yaw;
    f32 frame;
    s16 angle;
    s16 target_angle;
    s16 anim;
    s16 timer;
    s32 seen; // render sets it when it retargets the fish at the camera; run_task clears it
    s32 mode; // TObjFishEntry_mode
    u8 pad_3c[0x8];
};

// The school's visibility (update_state): hidden while a lobby event runs, back 40 frames after it ends.
enum TObjFish_school_state {
    FISH_SCHOOL_HIDDEN = 0,
    FISH_SCHOOL_APPEARING = 2,
    FISH_SCHOOL_SHOWN = 3,
};

struct TObjFish : public TObjBase {
    TObjFish(TObject *parent, ObjectSetData *data);
    virtual ~TObjFish();
    s32 init_fish_school(Vec *bounds, s32 anim0_count, s32 anim1_count);
    s32 update_state();
    virtual void render();
    virtual void run_task();
    s16 school_state; // TObjFish_school_state
    s16 state_timer;
    u32 fish_count;      // fish count
    u32 frame_counter;   // frame counter
    f32 school_radius;   // the larger of scale.x and scale.y
    TObjFishEntry *fish; // the fish
    static void free_resource();
    static void load_area_resource();
    static void *create(ObjectSetData *set_data);
};

LAYOUT_ASSERT(TObjFishEntry_size, sizeof(TObjFishEntry) == 0x44);
LAYOUT_ASSERT(TObjFishEntry_target_offset, offsetof(TObjFishEntry, target) == 0xC);
LAYOUT_ASSERT(TObjFishEntry_velocity_offset, offsetof(TObjFishEntry, velocity) == 0x18);
LAYOUT_ASSERT(TObjFishEntry_yaw_offset, offsetof(TObjFishEntry, yaw) == 0x24);
LAYOUT_ASSERT(TObjFishEntry_frame_offset, offsetof(TObjFishEntry, frame) == 0x28);
LAYOUT_ASSERT(TObjFishEntry_angle_offset, offsetof(TObjFishEntry, angle) == 0x2C);
LAYOUT_ASSERT(TObjFishEntry_target_angle_offset, offsetof(TObjFishEntry, target_angle) == 0x2E);
LAYOUT_ASSERT(TObjFishEntry_anim_offset, offsetof(TObjFishEntry, anim) == 0x30);
LAYOUT_ASSERT(TObjFishEntry_timer_offset, offsetof(TObjFishEntry, timer) == 0x32);
LAYOUT_ASSERT(TObjFishEntry_seen_offset, offsetof(TObjFishEntry, seen) == 0x34);
LAYOUT_ASSERT(TObjFishEntry_mode_offset, offsetof(TObjFishEntry, mode) == 0x38);
LAYOUT_ASSERT(TObjFish_size, sizeof(TObjFish) == 0xA4);

// The rows of fish_resource_name_table and the frame tables (fish_area_event_stage), named after each row's archive
// (bm_sakana_obj_lobby.bml, ...): load_area_resource picks one per floor area.
enum fish_area_stage {
    FISH_AREA_LOBBY = 0,   // AREA_LOBBY and any other area
    FISH_AREA_JUNGLE2 = 1, // AREA_JUNGLE_NORTH
    FISH_AREA_JUNGLE5 = 2, // AREA_SEASIDE, AREA_SEASIDE_NIGHT
    FISH_AREA_SEABED1 = 3, // AREA_SEABED_UPPER
    FISH_AREA_SEABED2 = 4, // AREA_SEABED_LOWER
    FISH_AREA_COUNT = 5,
};

struct TObjFishAreaResource {
    const char *models[4];
    const char *motions[4];
    BmlResourceDescriptor descriptor;
};

#endif
