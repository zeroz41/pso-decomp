#ifndef PSO_BOSS_VOLOPT_TBOSS3VOLOPTMONITOR_H
#define PSO_BOSS_VOLOPT_TBOSS3VOLOPTMONITOR_H

#include "types.h"
#include "pso/enemy/TObjEnemyCustom.h"
#include "pso/system/vector.h"

// The modes, named after their handlers in dispatch_state.
enum TBoss3VoloptMonitor_mode {
    VOLOPT_MONITOR_MODE_WAIT = 0,
    VOLOPT_MONITOR_MODE_IDLE = 1,
    VOLOPT_MONITOR_MODE_HIT = 4,
    VOLOPT_MONITOR_MODE_DESTROYED = 5,
};

// Vol Opt's wall monitors: six walls of four, slot = wall * 4 + position.
#define VOLOPT_MONITOR_SLOTS 24

struct TBoss3VoloptMonitor : public TObjEnemyCustom {
    TBoss3VoloptMonitor(TObjBase *parent, u16 id, s32 index, s32 slot_index, s32 start_timer);
    TBoss3VoloptMonitor(TObject *parent, EnemyPlacement *set_data);
    virtual ~TBoss3VoloptMonitor();
    virtual void run_task();
    virtual void render();

    void set_hit_flags_and_notify();
    void spawn_effects();
    void damage_player_if_aligned();
    void update_wait();
    void update_idle();
    void update_destroyed();
    void update_hit();
    void run_demo_task();
    void dispatch_state();
    static void release();
    static void load_resources();
    static void *create(EnemyPlacement *set_data);
    void init_params();
    void set_model(s32 index);

    s16 slot;
    s16 anim_frame;
    s16 anim_timer;
    u8 pad_392[0x2];
};

LAYOUT_ASSERT(TBoss3VoloptMonitor_size, sizeof(TBoss3VoloptMonitor) == 0x394);

extern s8 volopt_target_slot_used[VOLOPT_MONITOR_SLOTS];
extern Vec volopt_slot_positions[VOLOPT_MONITOR_SLOTS];

struct BossStats {
    u8 pad_0[0x6];
    s16 hp;
};

struct MonitorStatTable {
    u8 pad_0[0x18];
    s32 hp[2];
};

#endif
