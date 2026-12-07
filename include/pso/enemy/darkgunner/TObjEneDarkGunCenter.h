#ifndef PSO_ENEMY_DARKGUNNER_TOBJENEDARKGUNCENTER_H
#define PSO_ENEMY_DARKGUNNER_TOBJENEDARKGUNCENTER_H

#include "types.h"
#include "pso/enemy/TObjEnemy.h"

class TObject;

// The states of run_task's switch. FIND_PLAYER turns the gunners to face the nearest visible player, PRE_MOVE waits
// 90 frames before the first move_gunners and LANDING waits for all_gunners_landed (210 frames at most). After
// LANDING, ATTACK and HIDE, SELECT_DEATH_GUNNER moves the gunners again and picks the next death gunner.
enum TObjEneDarkGunCenter_state {
    DARK_GUN_CENTER_STATE_FIND_PLAYER = 0,
    DARK_GUN_CENTER_STATE_PRE_MOVE = 1,
    DARK_GUN_CENTER_STATE_LANDING = 2,
    DARK_GUN_CENTER_STATE_SELECT_DEATH_GUNNER = 3,
    DARK_GUN_CENTER_STATE_MOVE = 4,   // move_gunners, 120 frames
    DARK_GUN_CENTER_STATE_ATTACK = 5, // start_gunners_attack, 420 frames
    DARK_GUN_CENTER_STATE_HIDE = 6,   // hide_gunners, 120 frames
};

// Groups the TObjEneDarkGunner of its room that share its parameters[0] and drives them.
struct TObjEneDarkGunCenter : public TObjEnemy {
    TObjEneDarkGunCenter(TObject *parent, EnemyPlacement *set_data);
    virtual ~TObjEneDarkGunCenter();
    virtual void run_task();
    virtual void render();
    static TObjEnemy *create(EnemyPlacement *set_data);
    static void free_resources();
    static void load_resources();
    void send_gunners_home();
    s32 all_gunners_landed();
    void hide_gunners();
    void start_gunners_attack();
    void move_gunners();
    s32 select_death_gunner();
    void gather_gunners();
    void run_demo_task();
    TObjEneDarkGunCenter_state state;
    s32 state_timer;     // counts the current state down
    s32 gunner_count;    // linked gunners, gathered each frame by gather_gunners
    s32 selected_gunner; // the one select_death_gunner picks in turn
    u16 gunner_ids[16];  // their entity ids, sorted by parameters[1]
    s32 despawn_timer;   // runs down once no gunner is left
};

LAYOUT_ASSERT(TObjEneDarkGunCenter_size, sizeof(TObjEneDarkGunCenter) == 0x3A8);

#endif
