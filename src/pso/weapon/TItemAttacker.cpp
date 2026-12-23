#include "pso/system/memory.h"
#include "pso/weapon/TItemAttacker.h"
#include "pso/system/vector.h"

#include "types.h"
#include "pso/network/TLobby.h"
#include "pso/player/TObjPlayer.h"
#include "pso/item/TItem.h"
#include "pso/player/PlayerCommands.h"
#include "pso/object/base/ActorCollision.h"
#include "pso/system/task/TObject.h"
#include "pso/boss/darkfalz/TOBoss4Rock.h"
#include "pso/item/TItemTimer.h"
#include "pso/weapon/TItemWeapon.h"
#include "pso/render/render_util.h"
#include "pso/player/PlayerSlots.h"
#include "pso/object/base/CollisionActorLookup.h"
#include "pso/object/base/EntityId.h"

const char *TItemAttacker::name = "TItemAttacker";

s32 item_buffer_temp_mode;
void *item_buff_buffer;

__declspec(section ".data") char *item_nj_chunk_buffer_table[2];

void *create_item_buff(s32 size) {
    s32 temp_available;

    if (size != 0) {
        free_item_buff();
        temp_available = tmp_buf_is_free();
        item_buffer_temp_mode = temp_available;
        if ((temp_available != 0) && (size < 0x40000)) {
            item_buff_buffer = tmp_buf_use_req("TItemBuff");
        } else {
            item_buff_buffer = ::operator new[](size);
        }
    }
    return item_buff_buffer;
}

void free_item_buff() {
    if (item_buff_buffer != NULL) {
        if (item_buffer_temp_mode != 0) {
            tmp_buf_release("TItemBuff");
        } else {
            ::operator delete[](item_buff_buffer);
        }
        item_buff_buffer = NULL;
    }
}

char *get_item_chunk_buffer(int index) {
    return item_nj_chunk_buffer_table[index];
}

void TItemAttacker::run_task() {
    if (done != 0) {
        queue_destruction();
    }
}

TItemAttacker::~TItemAttacker() {}

void deliver_attacker_timer_hit(TObject *attacker) {
    if (attacker != NULL) {
        ((TItemAttacker *)attacker)->deliver_delayed_weapon_hit();
    }
}

void TItemAttacker::spawn_item_timer(TObject *object, ItemTimerCallback expire, s32 frames) {
    if (object != NULL) {
        new TItemTimer(object, expire, frames);
    }
}

void DelayedWeaponHit::copy_from(DelayedWeaponHit *source_record) {
    reserved = source_record->reserved;
    kind = source_record->kind;
    weapon = source_record->weapon;
    source = source_record->source;
    target = source_record->target;
    collider = source_record->collider;
    damage = source_record->damage;
}

TItemAttacker::TItemAttacker(TObject *parent, const Vec *position, s32 frames, DelayedWeaponHit *attack_record)
    : TObject(parent) {
    TObjColli *entity;
    m_name = name;
    this->hit.copy_from(attack_record);
    done = 0;
    VecCopy(&this->origin, position);
    entity = find_entity_by_id(this->hit.target);
    if (entity != NULL) {
        VecCopy(&target_pos, &entity->bodies[this->hit.collider].center);
    } else {
        done = 1;
    }
}

void spawn_item_attacker(TObject *parent, const Vec *position, s32 frames, DelayedWeaponHit *attack_record) {
    if (parent == NULL) {
        return;
    }
    if (attack_record == NULL) {
        return;
    }
    if (position == NULL) {
        return;
    }
    if (attack_record->source == NO_ENTITY_ID) {
        return;
    }
    if (attack_record->target == NO_ENTITY_ID) {
        return;
    }
    TItemAttacker::spawn_item_timer(new TItemAttacker(parent, position, frames, attack_record),
                                    deliver_attacker_timer_hit, frames);
}

void TItemAttacker::deliver_delayed_weapon_hit() {
    TObjAction *target;
    Vec *target_body;
    TObjPlayer *player;
    TItem *item;
    target = resolve_hittable_target(hit.target, hit.collider);
    if (target != NULL) {
        target_body = &target->bodies[hit.collider].center;
        if (horizontal_distance_squared(&target_pos, target_body) < 64.0f) {
            player = get_player_by_client_id(hit.source);
            item = find_item_by_id(hit.weapon);
            if ((player != NULL) && (item != NULL)) {
                ((TItemWeapon *)item)->deliver_hit(player, target, hit.kind, hit.damage, hit.collider);
            }
        } else {
            if (horizontal_distance_squared(target_body, &origin) < horizontal_distance_squared(&target_pos, &origin)) {
                target->show_miss_for_collider(hit.collider);
            }
        }
    }
    done = 1;
}
