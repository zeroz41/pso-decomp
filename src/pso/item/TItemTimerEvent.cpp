#include "pso/effect/particle/ParticleFactory.h"
#include "types.h"
#include "pso/item/TItemTimerEvent.h"
#include "pso/item/TItemTimerEventParalysisCurse.h"
#include "pso/item/TItemRandomConfuse.h"
#include "pso/item/TItemRandomSlow.h"
#include "pso/item/TItemTimerParticle.h"
#include "pso/item/TItemRandomFreeze.h"
#include "pso/item/TItemUpPB.h"
#include "pso/item/TItemUpTP.h"
#include "pso/item/TItemUpHP.h"
#include "pso/item/TItemDownTP.h"
#include "pso/item/TItemDownHP.h"
#include "pso/item/TItemLockCountCtrl.h"
#include "pso/weapon/TItemWeapon.h"
#include "pso/player/TObjPlayer.h"
#include "pso/system/task/TObject.h"
#include "pso/object/base/TObjAction.h"
#include "pso/object/base/TObjMotion.h"
#include <stdlib.h>
#include "pso/effect/particle/TParticleCtrl.h"
#include "pso/object/base/TObjBase.h"
#include "pso/player/PlayerSlots.h"
#include "pso/system/scene/TScene.h"
#include "pso/object/base/EntityId.h"
#include "pso/object/base/AttackKind.h"

const char TItemTimerEvent::class_name_string[] = "TItemTimerEvent";
const char *TItemTimerEvent::class_name = TItemTimerEvent::class_name_string;

void TObjPlayer::set_state_flags(u32 v) {
    state_flags |= v;
}

void TObjPlayer::set_trap_vision_flag() {
    set_state_flags(STATE_FLAG_TRAP_VISION);
}

TItemLockCountCtrl *item_timer_event_instance;

void TObjPlayer::clear_state_flags(s32 mask) {
    state_flags &= ~mask;
}

void clear_timer_flag_unless_android(TObjPlayer *player) {
    if (!(player->appearance.class_flags & CLASS_FLAG_ANDROID)) {
        player->clear_state_flags(TObjPlayer::STATE_FLAG_TRAP_VISION);
    }
}

void TItemLockCountCtrl::create_instance() {
    item_timer_event_instance = new TItemLockCountCtrl(0, CLIENT_SLOT_COUNT, TItemTimerEvent::notify_if_active,
                                                       TItemTimerEvent::check_battle_ctrl);
}

void TItemTimerEvent::clear_active() {
    delete item_timer_event_instance;
    item_timer_event_instance = NULL;
}

void TItemTimerEvent::notify_if_active(int client) {
    TObjPlayer *player;
    if ((player = get_player_by_client_id((u16)client)) != NULL) {
        player->set_trap_vision_flag();
    }
}

void TItemTimerEvent::check_battle_ctrl(int client) {
    TObjPlayer *player = get_player_by_client_id((u16)client);
    if (player != NULL) {
        clear_timer_flag_unless_android(player);
    }
}

void TItemTimerEvent::start_event_by_index(u16 client_id) {
    if ((item_timer_event_instance != NULL) && (client_id < (u32)CLIENT_SLOT_COUNT)) {
        item_timer_event_instance->lock(client_id);
    }
}

void TItemTimerEvent::clear_timer_slot(u16 client_id) {
    if ((item_timer_event_instance != NULL) && (client_id < (u32)CLIENT_SLOT_COUNT)) {
        item_timer_event_instance->unlock(client_id);
    }
}

TItemDownHP::~TItemDownHP() {}

TItemDownTP::~TItemDownTP() {}

TItemUpHP::~TItemUpHP() {}

TItemUpTP::~TItemUpTP() {}

TItemUpPB::~TItemUpPB() {}

TItemRandomFreeze::~TItemRandomFreeze() {}

TItemTimerParticle::~TItemTimerParticle() {}

TItemRandomSlow::~TItemRandomSlow() {}

TItemRandomConfuse::~TItemRandomConfuse() {}

TItemTimerEventParalysisCurse::~TItemTimerEventParalysisCurse() {}

TItemTimerEvent::TItemTimerEvent(TItemHeapObject *parent, u16 client, s32 period) : TItemHeapObject(parent) {
    m_name = class_name;
    client_id = client;
    player = 0;
    interval = period;
    elapsed = 0;
    disallow_rendering();
}

TItemTimerEvent::~TItemTimerEvent() {}

void TItemTimerEvent::run_task() {
    this->player = get_player_by_client_id(this->client_id);
    if (this->player == NULL) {
        queue_destruction();
        return;
    }
    if ((s32)this->elapsed == (s32)this->interval) {
        this->apply_effect();
        this->elapsed = 0;
        return;
    }
    this->advance_timer();
}

void TItemTimerEvent::advance_timer() {
    this->elapsed = (this->elapsed + 1);
}

void TItemDownHP::advance_timer() {
    if (this->player->test_action_mask(0x1C)) {
        this->elapsed = (this->elapsed + 1);
    }
}

void TItemDownHP::apply_effect() {
    if (is_item_area_enabled(this->player->get_area()) != 1) {
        return;
    }
    if (this->player->is_local_npc()) {
        return;
    }
    if (this->player->test_actor_flags(ACTOR_FLAG_DEAD)) {
        return;
    }
    this->player->subtract_actor_hp(1);
}

void TItemDownTP::advance_timer() {
    if (this->player->test_action_mask(0x1C)) {
        this->elapsed = (this->elapsed + 1);
    }
}

void TItemDownTP::apply_effect() {
    if (is_item_area_enabled(this->player->get_area()) != 1) {
        return;
    }
    if (this->player->is_local_npc()) {
        return;
    }
    if (this->player->test_actor_flags(ACTOR_FLAG_DEAD)) {
        return;
    }
    this->player->subtract_actor_tp(1);
}

void TItemUpHP::apply_effect() {
    if (!this->player->test_actor_flags(ACTOR_FLAG_DEAD)) {
        this->player->add_actor_hp(1);
    }
}

void TItemUpTP::apply_effect() {
    if (!this->player->test_actor_flags(ACTOR_FLAG_DEAD)) {
        this->player->add_actor_tp(1);
    }
}

void TItemUpPB::apply_effect() {
    if (!this->player->test_actor_flags(ACTOR_FLAG_DEAD)) {
        this->player->gain_photon_blast_charge(1.0f);
    }
}

void TItemRandomFreeze::apply_effect() {
    if (!this->player->is_remotely_controlled()) {
        if (!this->player->is_actor_dead()) {
            if ((is_item_area_enabled(this->player->get_area()) == 1) &&
                (((1.0f / 32768.0f) * (f32)rand()) < this->chance)) {
                this->player->apply_movement_ailment(0);
                this->player->sync_enemy_state(0);
            }
        }
    }
}

void TItemTimerParticle::apply_effect() {
    TParticleCtrl *particle;

    if (!this->player->is_hidden() && !this->player->are_items_hidden()) {
        if ((is_item_area_enabled(this->player->get_area()) == 1) && !this->player->test_actor_flags(ACTOR_FLAG_DEAD)) {
            particle = spawn_particle_effect_with_flags(&this->player->body_center, this->particle_id, 0x10);
            if (particle != 0) {
                particle->set_owner_id(this->player->get_entity_id());
            }
        }
    }
}

void TItemRandomSlow::apply_effect() {
    DirectAttackPayload attack;
    if (is_item_area_enabled(player->get_area()) == 1 && (1.0f / 32768.0f) * (f32)rand() < chance) {
        attack.kind = ATTACK_KIND_SLOW;
        attack.power = 0.0f;
        player->receive_direct_attack(player, attack, NULL, -1, -1);
    }
}

void TItemRandomConfuse::apply_effect() {
    DirectAttackPayload attack;
    if (is_item_area_enabled(player->get_area()) == 1 && (1.0f / 32768.0f) * (f32)rand() < chance) {
        attack.kind = ATTACK_KIND_CONFUSE;
        attack.power = 0.0f;
        player->receive_direct_attack(player, attack, NULL, -1, -1);
    }
}

void TItemTimerEventParalysisCurse::apply_effect() {
    DirectAttackPayload attack;
    if (is_item_area_enabled(player->get_area()) == 1 && (1.0f / 32768.0f) * (f32)rand() < chance) {
        attack.kind = ATTACK_KIND_PARALYSIS;
        attack.power = 0.0f;
        player->receive_direct_attack(player, attack, NULL, -1, -1);
    }
}
