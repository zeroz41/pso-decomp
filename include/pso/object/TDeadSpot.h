#ifndef PSO_OBJECT_TDEADSPOT_H
#define PSO_OBJECT_TDEADSPOT_H

#include "types.h"
#include <ginja/ParticleStrip.h>
#include "pso/system/task/TObject.h"
#include <dolphin/mtx/GeoTypes.h>

struct NJS_TEXLIST;
struct BmlResource;

class TDeadSpot : public TObject {
public:
    TDeadSpot(TObject *parent, const Vec *point, NJS_TEXLIST *texture, s32 selector, s32 delay, f32 maxScale);
    virtual ~TDeadSpot();
    virtual void run_task();
    virtual void render();
    // Spawns a dead spot with the given texture selector and maximum scale.
    static void spawn(const Vec *point, s32 selector, s32 delay, f32 maxScale);
    // The shared corpse mark model the spots draw with, loaded and freed with the floor.
    static void load_resource();
    static void free_resource();
    static BmlResource *corpse_mark_resource; // model 0 of bm_ene_common_all.bml (corpse_mark_resource_descriptor)
    ParticleStripVertex verts[4];             // 0x1C
    Vec center;                               // 0x7C
    Vec corners[4];                           // 0x88
    NJS_TEXLIST *texture;                     // 0xB8
    s32 selector;                             // 0xBC, texture number
    f32 max_scale;                            // 0xC0
    f32 scale;                                // 0xC4, drawn while above zero
};

class TDeadSpot_Dark : public TDeadSpot {
public:
    TDeadSpot_Dark(TObject *parent, const Vec *point, NJS_TEXLIST *texture, s32 selector, s32 delay, f32 maxScale);
    virtual ~TDeadSpot_Dark();
    virtual void run_task();
    f32 alpha; // 0-1, fades the spot in once it is drawn
};

// TDeadSpot::spawn (kinds 1 and 2) or spawn_dead_spot_dark (kind 0) with the selector and maximum scale fixed.
void spawn_dead_spot_kind0_scale2_5(const Vec *point, s32 delay);
void spawn_dead_spot_kind0_scale7_5(const Vec *point, s32 delay);
void spawn_dead_spot_kind0_scale15(const Vec *point, s32 delay);
void spawn_dead_spot_kind0_scale25(const Vec *point, s32 delay);
void spawn_dead_spot_kind1_scale2_5(const Vec *point, s32 delay);
void spawn_dead_spot_kind1_scale7_5(const Vec *point, s32 delay);
void spawn_dead_spot_kind1_scale15(const Vec *point, s32 delay);
void spawn_dead_spot_kind1_scale25(const Vec *point, s32 delay);
void spawn_dead_spot_kind2_scale2_5(const Vec *point, s32 delay);
void spawn_dead_spot_kind2_scale7_5(const Vec *point, s32 delay);
void spawn_dead_spot_kind2_scale15(const Vec *point, s32 delay);
void spawn_dead_spot_kind2_scale25(const Vec *point, s32 delay);

LAYOUT_ASSERT(TDeadSpot_size, sizeof(TDeadSpot) == 0xC8);
LAYOUT_ASSERT(TDeadSpot_Dark_size, sizeof(TDeadSpot_Dark) == 0xCC);

extern const char *dead_spot_class_name;

struct CornerRow {
    u8 pad[0x88];
    Vec corners[4];
};

#endif
