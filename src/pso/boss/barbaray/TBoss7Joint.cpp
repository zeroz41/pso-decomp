#include "types.h"
#include "pso/object/base/ActorFlags.h"
#include <stddef.h>
#include "pso/boss/barbaray/TBoss7Joint.h"
#include "pso/enemy/dd/TObjEneDD.h"
#include "pso/system/SoundEffect.h"
#include "pso/enemy/TObjEnemy.h"
#include "pso/network/TLobby.h"
#include "pso/boss/dragon/TBoss1DragonColli.h"
#include "pso/system/vector.h"
#include "pso/boss/barbaray/TBoss7DeRolLeC.h"
#include "pso/object/base/TObjMotion.h"
#include "pso/boss/goldragon/TBoss8Dragon.h"
#include "pso/player/TObjPlayer.h"
#include "pso/boss/barbaray/TBoss7JointBreakUp.h"
#include "pso/system/task/TObject.h"
#include "pso/ui/hud/TRaderMapCore.h"
#include "pso/network/protocol/protocol_types.h"
#include "pso/network/protocol/subcmd_6x.h"
#include "pso/network/TGameProtocol.h"
#include "pso/system/byteswap.h"
#include "pso/enemy/BattleParamTables.h"
#include "pso/enemy/EnemyRtIndex.h"

// The joint's one collision body (init_params copies it), then its class name.
extern const CollisionBody boss7_joint_collision_body_desc = { { 0.0f, 0.0f, 0.0f },
                                                               50.0f,
                                                               0.0f,
                                                               COLLISION_SHAPE_SPHERE,
                                                               COLLISION_BODY_ENABLED | COLLISION_BODY_LOW |
                                                                   COLLISION_BODY_ENEMY };
const char *TBoss7Joint::name = "TBoss7Joint";

EnemyMoveParams boss7_joint_params = { 225.0f, 0.0f, 0x600 };

#pragma push
#pragma opt_common_subs off

void TBoss7Joint::clear_harmful_statuses() {}

void TBoss7Joint::apply_shock_status() {}

void TBoss7Joint::apply_movement_ailment(CollisionBody *) {}

void TBoss7Joint::apply_confusion_status() {}

void TBoss7Joint::apply_slow_status() {}

void TBoss7Joint::apply_paralysis() {}

void TBoss7Joint::apply_poison_status() {}

void TBoss7Joint::run_miss_reaction() {}

void TBoss7Joint::run_death_reaction() {
    this->actorFlags &= ~ACTOR_FLAG_DEAD;
}

void TBoss7Joint::refresh_target() {}

void TBoss7Joint::dispatch_action(u32, s32) {}

TBoss7Joint::TBoss7Joint(TObject *parent, u16 id, s16 set_index, Vec *position, s32 index) : TObjEneDD(parent) {
    m_name = TBoss7Joint::name;
    init_common_from(static_cast<TObjBase *>(parent));
    entity_id = id;
    this->set_index = set_index;
    source_position = position;
    this->index = index;
    initialize_enemy_state(RT_INDEX_BARBA_RAY);
    init_params();
}

s32 TBoss7Joint::init_params() {
    init_position_vectors();
    copy_collision_body(&collision_body, &boss7_joint_collision_body_desc);
    set_collision_body(&collision_body);
    transform_part_positions();
    reset_hp(register_boss(16), dispatch_shared_handler_b(15), register_object(16));
    hp = 20000;
    hpmax = 20000;
    add_altered_beast_attribute();
    movementParameters = &boss7_joint_params;
    referenceHp = hpmax;
    wall_reach = 3.0f;
    clear_intangible();
    part_flags = 0;
    return shell_hp = TBoss7Joint_get_shell_max_hp();
}

#pragma pop

TBoss7Joint::~TBoss7Joint() {
    clear_collision_bodies();
}

void TBoss7Joint::run_task() {
    if (!check_demo_mode()) {
        VecCopy(&position, source_position);
        update_status_effects();
        store_position();
        update_body_colliders();
        if (bodies->flags & COLLISION_BODY_ENABLED) {
            submit_default_cursor_candidate();
            add_radar_scaled_marker(&position, RADAR_ENEMY_COLOR, 1, 1, 1.2f);
        }
    }
}

void TBoss7Joint::run_hit_reaction() {
    s32 damage = hpmax - hp;
    if (is_part_active() != 0U) {
        TBoss7DeRolLeC::spawn_offset_particle(&position, 15.0f, 12.0f);
        static_cast<TBoss7DeRolLeC *>(m_up)->apply_damage_and_set_effect(damage, attacker_id);
    } else {
        shell_hp -= damage;
        if (shell_hp <= 0) {
            shell_hp = 0;
            init_boss_stats();
        }
    }
    hp = (s16)hpmax;
    static_cast<TBoss7DeRolLeC *>(m_up)->mark_hit_received();
    clear_attack_receipts();
}

void TBoss7Joint::store_position() {
    VecCopy(&body_center, &position);
    VecCopy(&center, &body_center);
}

void TBoss7Joint::update_body_colliders() {
    f32 y = position.y;
    if (y < (boss7_sea_level_y - 50.0f)) {
        bodies->flags &= ~(COLLISION_BODY_ENABLED | COLLISION_BODY_LOW | COLLISION_BODY_HIGH);
    } else if (y >= 30.0f) {
        bodies->flags |= COLLISION_BODY_ENABLED | COLLISION_BODY_HIGH;
        bodies->flags &= ~COLLISION_BODY_LOW;
    } else {
        bodies->flags |= COLLISION_BODY_ENABLED | COLLISION_BODY_LOW;
        bodies->flags &= ~COLLISION_BODY_HIGH;
    }
    transform_part_positions();
}

void TBoss7Joint::enable_body_collision() {
    if (bodies->flags & (COLLISION_BODY_LOW | COLLISION_BODY_HIGH)) {
        TObjEneDD::enable_body_collision();
        return;
    }
    TObjEneDD::disable_body_collision();
}

void TBoss7Joint::init_boss_stats() {
    part_flags = part_flags | 1;
    reload_stats_keep_hp_tp(register_boss(16), dispatch_shared_handler_b(15), register_object(16));
    hp = 20000;
    hpmax = 20000;
    new TBoss7JointBreakUp(this, &position, index);
    play_sound_effect(0x3A312, &position, 0, 0);
}

int TBoss7Joint::is_part_active() {
    return part_flags & 0x1;
}

void G_BarbaRayBossActions_6xAA::init() {
    header.subcommand = SUBCMD_6xAA_BARBA_RAY_BOSS_ACTIONS;
    header.size = sizeof(*this) / 4;
}

void G_BarbaRayBossActions_6xAA::send() {
    bswap();
    send_subcommand(this);
}

void G_BarbaRayBossActions_6xA9::init() {
    header.subcommand = SUBCMD_6xA9_BARBA_RAY_BOSS_ACTIONS;
    header.size = sizeof(*this) / 4;
}

void G_BarbaRayBossActions_6xA9::send() {
    bswap();
    send_subcommand(this);
}

void G_BarbaRayBossActions_6xA9::bswap() {
    header.bswap();
    bswap_16((u16 *)&what);
    bswap_16((u16 *)&action_index);
}

void G_BarbaRayBossActions_6xAA::bswap() {
    header.bswap();
    bswap_16((u16 *)&what);
    bswap_16((u16 *)&action_index);
    bswap_32(&target_client_id);
}
