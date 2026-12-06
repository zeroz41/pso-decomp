#ifndef PSO_ITEM_STATUSIMMUNITYLOCKS_H
#define PSO_ITEM_STATUSIMMUNITYLOCKS_H

#include "types.h"

// The lock-counted item effects of item_effect_object_table (lock_effect /
// unlock_effect), named after the add/remove callbacks each one runs.
enum item_lock_effect_id {
    ITEM_LOCK_STATUS_CLEANSE = 0,
    ITEM_LOCK_POISON_IMMUNITY = 1,
    ITEM_LOCK_PARALYSIS_IMMUNITY = 2,
    ITEM_LOCK_SHOCK_IMMUNITY = 3,
    ITEM_LOCK_SLOW_IMMUNITY = 4,
    ITEM_LOCK_CONFUSION_IMMUNITY = 5,
    ITEM_LOCK_FREEZE_IMMUNITY = 6,
    ITEM_LOCK_EFFECT_COUNT = 7,
};

void remove_freeze_immunity(int client);
void remove_slow_immunity(int client);
void remove_shock_immunity(int client);
void remove_paralysis_immunity(int client);
void remove_poison_immunity(int client);
void remove_status_cleanse(int client);
void add_freeze_immunity(int client);
void add_confusion_immunity(int client);
void add_paralysis_immunity(int client);
void add_shock_immunity(int client);
void add_slow_immunity(int client);
void remove_confusion_immunity(int client);

void add_poison_immunity(int client);
void add_status_cleanse(int client);
void unlock_effect(u16 client, u32 effect);
void lock_effect(u16 client, u32 effect);
void free_all();

#endif
