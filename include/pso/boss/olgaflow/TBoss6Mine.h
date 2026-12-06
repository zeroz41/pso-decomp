#ifndef PSO_BOSS_OLGAFLOW_TBOSS6MINE_H
#define PSO_BOSS_OLGAFLOW_TBOSS6MINE_H

#include "types.h"
#include <dolphin/mtx.h>
#include "pso/enemy/TObjEnemy.h"
#include "pso/enemy/EnemyPlacement.h"

struct BmlResource;
class TParticleCtrl;
struct TBoss6Type1;

// What TBoss6Type1's mine attack (TBoss6Type1::spawn_mines) hands TBoss6Mine::create: the
// placement copied from the plot's (copy_set_entry), passed to apply_set_data, followed by the
// mine's own spawn data.
struct TBoss6MineSetData {
    EnemyPlacement placement;
    TBoss6Type1 *owner;
    Vec origin;
    Vec offset;
    s32 heading;
    s32 seed;
};

// TBoss6Mine::state: the index of run_task's handler (state_0 .. state_7).
enum TBoss6Mine_state {
    BOSS6_MINE_STATE_TRAVEL = 0,        // arcs travel_distance along heading, for 30 frames
    BOSS6_MINE_STATE_RISE_DELAY = 1,    // waits rise_delay frames
    BOSS6_MINE_STATE_RISE = 2,          // rises to y 75; the only state it collides and can be targeted in
    BOSS6_MINE_STATE_SPREAD = 3,        // moves out to radius 120 over spread_frames
    BOSS6_MINE_STATE_ARM_DELAY = 4,     // waits arm_delay frames
    BOSS6_MINE_STATE_FLY_TO_TARGET = 5, // flies at target_pos until it reaches it or the ground
    BOSS6_MINE_STATE_EXPLODE = 6,       // explode_damage_players, then destroyed
    BOSS6_MINE_STATE_DEAD = 7,          // set by run_death_reaction: destroyed without the blast
    BOSS6_MINE_STATE_COUNT = 8,
};

struct TBoss6Mine : public TObjEnemy {
    static const char *class_name;
    TBoss6Mine(TObject *parent, TBoss6MineSetData *set_data);
    virtual ~TBoss6Mine();
    virtual void run_task();
    virtual void run_death_reaction();
    virtual void run_hit_reaction();
    virtual void render_shadows();
    virtual void render();
    BmlResource *scene_archive;
    TBoss6Type1 *owner;
    s32 heading;
    TBoss6Mine_state state;
    s32 damage; // boss parameter 0x2D, each player in the blast takes about this much
    s32 seed;   // state of next_random_float's sequence
    s32 state_frames;
    s32 yaw;   // turned towards its flight direction
    s32 pitch; // tilted to the climb of its flight, at most 45 degrees
    s32 spin;  // spins 12 degrees per frame while it flies
    f32 anim_frame;
    u32 rise_delay;
    u32 spread_frames;
    u32 arm_delay;
    f32 travel_distance;
    Vec start_pos;
    Vec target_pos;
    f32 fade_amount;
    TParticleCtrl *emitter;
    void copy_pos();
    void draw();
    void update_facing_angles();
    s32 is_far_from_origin();
    static TBoss6Mine *create(TBoss6MineSetData *set_data);
    static f32 next_random_float(s32 *seed);
    void explode_damage_players();
    void state_0();
    void state_1();
    void state_2();
    void state_3();
    void state_4();
    void state_5();
    void state_6();
    void state_7();
    static CollisionBody collision_body_template[1];
};

LAYOUT_ASSERT(TBoss6MineSetData_size, sizeof(TBoss6MineSetData) == 0x64);
LAYOUT_ASSERT(TBoss6Mine_size, sizeof(TBoss6Mine) == 0x3D0);

#endif
