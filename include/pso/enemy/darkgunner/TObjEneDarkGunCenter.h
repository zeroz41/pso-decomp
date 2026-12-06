#ifndef PSO_ENEMY_DARKGUNNER_TOBJENEDARKGUNCENTER_H
#define PSO_ENEMY_DARKGUNNER_TOBJENEDARKGUNCENTER_H

#include "types.h"
#include "pso/enemy/TObjEnemy.h"

class TObject;

// TObjEneDarkGunCenter::state.
enum TObjEneDarkGunCenter_state {
    DARK_GUN_CENTER_STATE_SEARCH = 0, // looks for a visible player, else send_gunners_home
    DARK_GUN_CENTER_STATE_DELAY = 1,  // 90 frames after a player was found, then move_gunners
    DARK_GUN_CENTER_STATE_LAND = 2,   // until all_gunners_landed
    DARK_GUN_CENTER_STATE_SELECT = 3, // move_gunners and select_death_gunner while a player is visible
    DARK_GUN_CENTER_STATE_MOVE = 4,   // set by move_gunners; start_gunners_attack ends it
    DARK_GUN_CENTER_STATE_ATTACK = 5, // set by start_gunners_attack
    DARK_GUN_CENTER_STATE_HIDE = 6,   // set by hide_gunners
};

// Groups the TObjEneDarkGunner of its room that share its parameters[0] and drives them.
struct TObjEneDarkGunCenter : public TObjEnemy {
    TObjEneDarkGunCenter(TObject *parent, EnemyPlacement *set_data);
    virtual ~TObjEneDarkGunCenter();
    virtual void run_task();
    virtual void render();
    static void *create(EnemyPlacement *set_data);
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
