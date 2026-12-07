#include "types.h"
#include "pso/item/StatusImmunityLocks.h"
#include "pso/object/base/TObjMotion.h"
#include "pso/enemy/dd/TObjEneDD_ST.h"
#include "pso/item/TItemLockCountCtrl.h"
#include "pso/system/task/TObject.h"
#include "pso/object/base/TObjBase.h"
#include "pso/player/PlayerSlots.h"
#include "pso/player/TObjPlayer.h"
#include "pso/object/base/EntityId.h"
#include "ArrayCount.h"
#include "pso/object/base/ActorStatusFlags.h"
#include "pso/object/base/ActorFlags.h"

// The lock-counted item effects (TItemLockCountCtrl objects), one per effect.
TItemLockCountCtrl *item_effect_object_table[ITEM_LOCK_EFFECT_COUNT];

void TItemLockCountCtrl::init_effect_table() {
    item_effect_object_table[ITEM_LOCK_STATUS_CLEANSE] =
        new TItemLockCountCtrl(0, CLIENT_SLOT_COUNT, add_status_cleanse, remove_status_cleanse);
    item_effect_object_table[ITEM_LOCK_POISON_IMMUNITY] =
        new TItemLockCountCtrl(0, CLIENT_SLOT_COUNT, add_poison_immunity, remove_poison_immunity);
    item_effect_object_table[ITEM_LOCK_PARALYSIS_IMMUNITY] =
        new TItemLockCountCtrl(0, CLIENT_SLOT_COUNT, add_paralysis_immunity, remove_paralysis_immunity);
    item_effect_object_table[ITEM_LOCK_SHOCK_IMMUNITY] =
        new TItemLockCountCtrl(0, CLIENT_SLOT_COUNT, add_shock_immunity, remove_shock_immunity);
    item_effect_object_table[ITEM_LOCK_SLOW_IMMUNITY] =
        new TItemLockCountCtrl(0, CLIENT_SLOT_COUNT, add_slow_immunity, remove_slow_immunity);
    item_effect_object_table[ITEM_LOCK_CONFUSION_IMMUNITY] =
        new TItemLockCountCtrl(0, CLIENT_SLOT_COUNT, add_confusion_immunity, remove_confusion_immunity);
    item_effect_object_table[ITEM_LOCK_FREEZE_IMMUNITY] =
        new TItemLockCountCtrl(0, CLIENT_SLOT_COUNT, add_freeze_immunity, remove_freeze_immunity);
}

void free_all() {
    s32 i;
    for (i = 0; i != ARRAY_COUNT(item_effect_object_table); i++) {
        delete item_effect_object_table[i];
        item_effect_object_table[i] = 0;
    }
}

void add_status_cleanse(int client) {
    TObjPlayer *player = get_player_by_client_id((u16)client);
    if (player != NULL) {
        player->set_actor_flags(ACTOR_FLAG_STATUS_CLEANSE);
    }
}

void add_poison_immunity(int client) {
    TObjPlayer *player = get_player_by_client_id((u16)client);
    if (player != NULL) {
        player->add_immunity_flags(ACTOR_STATUS_POISON);
    }
}

void add_paralysis_immunity(int client) {
    TObjPlayer *player = get_player_by_client_id((u16)client);
    if (player != NULL) {
        player->add_immunity_flags(ACTOR_STATUS_PARALYSIS);
    }
}

void add_shock_immunity(int client) {
    TObjPlayer *player = get_player_by_client_id((u16)client);
    if (player != NULL) {
        player->add_immunity_flags(ACTOR_STATUS_SHOCK);
    }
}

void add_slow_immunity(int client) {
    TObjPlayer *player = get_player_by_client_id((u16)client);
    if (player != NULL) {
        player->add_immunity_flags(ACTOR_STATUS_SLOW);
    }
}

void add_confusion_immunity(int client) {
    TObjPlayer *player = get_player_by_client_id((u16)client);
    if (player != NULL) {
        player->add_immunity_flags(ACTOR_STATUS_CONFUSE);
    }
}

void add_freeze_immunity(int client) {
    TObjPlayer *player = get_player_by_client_id((u16)client);
    if (player != NULL) {
        player->add_immunity_flags(ACTOR_STATUS_FREEZE);
    }
}

void remove_status_cleanse(int client) {
    TObjPlayer *player = get_player_by_client_id((u16)client);
    if (player != NULL) {
        player->clear_actor_flags(ACTOR_FLAG_STATUS_CLEANSE);
    }
}

void remove_poison_immunity(int client) {
    TObjPlayer *player = get_player_by_client_id((u16)client);
    if (player != NULL) {
        player->remove_immunity_flags(ACTOR_STATUS_POISON);
    }
}

void remove_paralysis_immunity(int client) {
    TObjPlayer *player = get_player_by_client_id((u16)client);
    if (player != NULL) {
        player->remove_immunity_flags(ACTOR_STATUS_PARALYSIS);
    }
}

void remove_shock_immunity(int client) {
    TObjPlayer *player = get_player_by_client_id((u16)client);
    if (player != NULL) {
        player->remove_immunity_flags(ACTOR_STATUS_SHOCK);
    }
}

void remove_slow_immunity(int client) {
    TObjPlayer *player = get_player_by_client_id((u16)client);
    if (player != NULL) {
        player->remove_immunity_flags(ACTOR_STATUS_SLOW);
    }
}

void remove_confusion_immunity(int client) {
    TObjPlayer *player = get_player_by_client_id((u16)client);
    if (player != NULL) {
        player->remove_immunity_flags(ACTOR_STATUS_CONFUSE);
    }
}

void remove_freeze_immunity(int client) {
    TObjPlayer *player = get_player_by_client_id((u16)client);
    if (player != NULL) {
        player->remove_immunity_flags(ACTOR_STATUS_FREEZE);
    }
}

// Takes a hold on item effect `effect` for client; the first hold starts it.
void lock_effect(u16 client, u32 effect) {
    TItemLockCountCtrl *ctrl;
    if ((client < CLIENT_SLOT_COUNT) && (effect < ARRAY_COUNT(item_effect_object_table))) {
        ctrl = item_effect_object_table[effect];
        if (ctrl != NULL) {
            ctrl->lock(client);
        }
    }
}

// Releases client's hold on item effect `effect`; the last release stops it.
void unlock_effect(u16 client, u32 effect) {
    TItemLockCountCtrl *ctrl;
    if ((client < CLIENT_SLOT_COUNT) && (effect < ARRAY_COUNT(item_effect_object_table))) {
        ctrl = item_effect_object_table[effect];
        if (ctrl != NULL) {
            ctrl->unlock(client);
        }
    }
}
