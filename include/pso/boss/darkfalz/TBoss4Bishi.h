#ifndef PSO_BOSS_DARKFALZ_TBOSS4BISHI_H
#define PSO_BOSS_DARKFALZ_TBOSS4BISHI_H

#include "types.h"
#include "pso/boss/darkfalz/TBoss4Zako.h"

// TBoss4Bishi's own state (its run_task table; it rises and sinks in the TBoss4Zako states): the
// straight charge (vt1).
enum TBoss4Bishi_state_id {
    BOSS4_BISHI_STATE_CHARGE = 2,
};

// The minion TBoss4Type2::spawn_bishi_around_players spawns; it rises next to a
// player and charges in a straight line (TBoss4Zako.cpp).
struct TBoss4Bishi : public TBoss4Zako {
    TBoss4Bishi(TObject *parent, TBoss4ZakoSetData *set_data);
    virtual ~TBoss4Bishi();
    virtual void run_task();
    virtual void run_death_reaction();
    static TBoss4Bishi *create(TBoss4ZakoSetData *set_data);
    void enter_state_3();
    void update_rise_state();
    void vt1();
    void update_sink_state();
    static const char *name;
};

LAYOUT_ASSERT(TBoss4Bishi_size, sizeof(TBoss4Bishi) == 0x3C4);

#endif
