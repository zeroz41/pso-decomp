#ifndef PSO_BOSS_GALGRYPHON_TOBJBOSS5CTRL_H
#define PSO_BOSS_GALGRYPHON_TOBJBOSS5CTRL_H

#include "pso/system/task/TObject.h"

class TObjBoss5PillarDemo;
class TObjBoss5PillarCtrl;
class TObjBoss5FloorStone;

class TObjBoss5Ctrl : public TObject {
public:
    static const char *class_name;
    TObject *floor_grass;
    TObjBoss5FloorStone *floor_stone;
    TObjBoss5PillarCtrl *pillar_controller;
    TObjBoss5PillarDemo *pillar_demo;
    s16 sound_countdown;

    TObjBoss5Ctrl(TObject *parent);
    virtual ~TObjBoss5Ctrl();
    virtual void run_task();

    static void play_pillar_sound();
    static TObjBoss5Ctrl *create();
};

extern "C" {
extern TObjBoss5Ctrl *boss5_ctrl_instance;
}

LAYOUT_ASSERT(TObjBoss5Ctrl_size, sizeof(TObjBoss5Ctrl) == 0x30);

#include <dolphin/mtx/GeoTypes.h>

struct DragonAttackParams;
struct NJS_OBJECT;

void load_gryphon_area_objects();
void free_gryphon_area_objects();

s32 is_within_xz_distance(const Vec *pos, const NJS_OBJECT *node, f32 range_squared);
f32 calc_sq_offset(const DragonAttackParams *params, f32 padding);
// Gal Gryphon attack hits on the arena: the grass and stone floors, and the pillars (boss5_ctrl_instance).
void boss5_attack_floor_in_range(const Vec *pos, const DragonAttackParams *params);
void boss5_attack_pillars_in_range(const Vec *pos, const DragonAttackParams *params);

struct NJS_OBJECT;
struct NJS_TEXLIST;

// Draws object, its children and its siblings, each visible node also as a projected-shadow receiver.
void draw_shadowed_node_tree(NJS_OBJECT *object);
// Draws object's tree with shadows, its textures taken from texlist.
void draw_shadowed_object(NJS_TEXLIST *texlist, NJS_OBJECT *object);

#endif
