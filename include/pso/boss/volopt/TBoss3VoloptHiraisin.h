#ifndef PSO_BOSS_VOLOPT_TBOSS3VOLOPTHIRAISIN_H
#define PSO_BOSS_VOLOPT_TBOSS3VOLOPTHIRAISIN_H

#include "types.h"
#include "pso/enemy/TObjEnemyCustom.h"
#include "pso/enemy/TObjEnemyCustom.h"

struct TBoss3VoloptHiraisin : public TObjEnemyCustom {
    // The modes, named after their handlers in dispatch_state. WAIT and HOVER both run update_hover.
    enum mode_id {
        MODE_WAIT = 0,  // from construction until start_attack
        MODE_HOVER = 1, // run_move_action: after the descent and after a hit
        MODE_HIT = 4,
        MODE_DROP = 5,
        MODE_DESCEND = 7,
    };

    // The steps of update_drop in TObjEnemyCustom::state, after STATE_ENTER.
    enum drop_step_id {
        DROP_STEP_FALL = 1,
        DROP_STEP_LAND = 2, // on the floor: the drop motion plays to its end
        DROP_STEP_DONE = 3,
    };

    TBoss3VoloptHiraisin(TObjBase *parent, u16 id, s32 index);
    TBoss3VoloptHiraisin(TObject *parent, EnemyPlacement *set_data);
    virtual ~TBoss3VoloptHiraisin();
    virtual void run_task();
    virtual void render();

    void update_descend();
    void start_attack();
    void update_hover();
    void update_drop();
    void update_hit();
    void dispatch_state();
    static void destroy();
    static void init_models();
    static TObjEnemy *create(EnemyPlacement *set_data);
    void init_params();
    void load_params_from_table(s32 index);
    // Body 0's COLLISION_BODY_NO_LOCK_ON: the lock-on cursor skips the body while it is set.
    void include_in_lock_on();
    void exclude_from_lock_on();
    s32 is_grounded();

    s32 hover_angle;
};

LAYOUT_ASSERT(TBoss3VoloptHiraisin_size, sizeof(TBoss3VoloptHiraisin) == 0x390);

#endif
