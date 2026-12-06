#pragma defer_codegen off
#include "pso/enemy/flower/TObjEneRe2FlowerShared.h"
#include "pso/enemy/TObjEnemy.h"
#include "types.h"
#include "pso/enemy/sinowzoa/TObjEneMe3SinowZoa.h"
#include "pso/enemy/dd/TObjEneDD.h"
#include "pso/boss/goldragon/TBoss8Dragon.h"
#include "pso/enemy/shinowa/TObjEneMe3ShinowaReal.h"
#include "pso/enemy/flower/TObjEneRe2Flower.h"
#include "pso/player/TObjPlayer.h"
#include "pso/system/task/TObject.h"
#include "pso/system/SoundEffect.h"
#include <ginja/AngleLookup.h>
#include <ginja/MatrixOps.h>
#include "pso/boss/volopt/EnemyEffectHelpers.h"
#include "pso/object/TDeadSpot.h"
#include "pso/enemy/flower/TObjEneRe2Flower_EffCurse3.h"
#include "pso/object/base/TObjCharaHelpers.h"
#include "pso/object/base/TObjChara.h"
#include "pso/object/base/TObjMotion.h"
#include "pso/object/base/TObjBase.h"
#include "pso/player/PlayerCommands.h"
#include "pso/audio/SoundRequests.h"
#include "pso/enemy/EnemyStateEvent.h"
#include "pso/object/base/AttackKind.h"

void TObjEneRe2Flower::state_destroy(s32 reason) {
    switch (reason) {
    case ENEMY_STATE_UPDATE:
        return;
    case ENEMY_STATE_DECIDE:
        queue_destruction();
        return;
    }
}

void TObjEneRe2Flower::state_die(s32 reason) {
    Vec effect_pos;
    f32 x;
    switch (reason) {
    case ENEMY_STATE_ENTER:
        requested_action = 5;
        clear_intangible();
        clear_child_flags();
        flags &= ~8;
        refresh_and_send_entity_flags();
        debug_effect_hook(242);
        state_step = 0;
        sink_depth = re2_flower_zero;
        play_sound_effect(remap_sound_for_variant(0x4003A812), &position, 0, 0);
        play_effect_if_v2(-0x200);
        return;
    case ENEMY_STATE_DECIDE:
        if (state_step == 2) {
            transition_enemy_state(FLOWER_STATE_DESTROY);
        }
    case ENEMY_STATE_LEAVE:
        return;
    case ENEMY_STATE_UPDATE:
        switch (state_step) {
        case 0:
            advance_animation();
            if (test_motion_held()) {
                state_step = 1;
                x = re2_flower_ten * sin_table_lookup(rotation.y);
                effect_pos.y = re2_flower_zero;
                effect_pos.x = x;
                effect_pos.z = re2_flower_ten * cos_table_lookup(rotation.y);
                vec3_add_to(&effect_pos, &position);
                if (is_tower_variant()) {
                    spawn_dead_spot_kind0_scale7_5(&effect_pos, 50);
                    create_particle_emitter_pair(&effect_pos);
                    appear_fade.init_death_params();
                } else {
                    spawn_dead_spot_kind1_scale2_5(&effect_pos, 50);
                    spawn_ground_effect(&effect_pos, 70);
                }
            }
            update_ground_contact();
            return;
        case 1:
            if (is_tower_variant()) {
                if (appear_fade.decay_value_toward_floor() != 0) {
                    state_step = 2;
                    return;
                }
            } else {
                position.y -= 0.1f;
                sink_depth += 0.1f;
                if (sink_depth > 20.0f) {
                    state_step = 2;
                }
            }
            break;
        }
        break;
    }
}

// The curse's hit on a target that is not a player.
const DirectAttackPayload flower_curse_attack[1] = { { ATTACK_KIND_PARALYSIS, 0 } };

void TObjEneRe2Flower::state_damaged(s32 reason) {
    switch (reason) {
    case ENEMY_STATE_ENTER:
        requested_action = 4;
        clear_intangible();
        clear_child_flags();
        flags &= ~8;
        debug_effect_hook(242);
        play_sound_effect(remap_sound_for_variant(0x4003AB13), &position, 0, 0);
        play_effect_if_v2(-0x200);
        break;
    case ENEMY_STATE_DECIDE:
        if (test_motion_held()) {
            if (next_mode == FLOWER_STATE_SELF_DESTRUCT) {
                transition_enemy_state(next_mode);
            } else if (hp < hpmax / 4) {
                transition_enemy_state(FLOWER_STATE_SELF_DESTRUCT);
            } else if (random_ratio() < 0.3f) {
                transition_enemy_state(FLOWER_STATE_CURSE);
            } else {
                transition_enemy_state(next_mode);
            }
        }
        break;
    case ENEMY_STATE_UPDATE:
        advance_animation();
        update_ground_contact();
        update_body_colliders();
        noop();
        break;
    case ENEMY_STATE_LEAVE:
        actorFlags &= ~ACTOR_FLAG_HIT;
        flags &= ~2;
        clear_attack_receipts();
        break;
    }
}

void TObjEneRe2Flower::state_curse(s32 reason) {
    TObjPlayer *t;
    switch (reason) {
    case ENEMY_STATE_ENTER:
        requested_action = 1;
        clear_intangible();
        set_invulnerable();
        clear_child_flags();
        flags &= ~8;
        state_step = 0;
        state_timer = 0;
        break;
    case ENEMY_STATE_DECIDE:
        if (state_step >= 30) {
            transition_enemy_state(FLOWER_STATE_CHASE_TARGET);
        }
        break;
    case ENEMY_STATE_UPDATE:
        advance_animation();
        if (state_step == 6) {
            t = find_target_in_range();
            if (t != NULL) {
                new TObjEneRe2Flower_EffCurse3(this, (TObjBase *)t);
                current_target = (TObjChara *)t;
                state_timer = 1;
                play_sound_effect(remap_sound_for_variant(0x4003A50F), &position, 0, 0);
                play_effect_if_v2(-0x200);
            }
        } else if (state_step == 25 && state_timer != 0 && current_target->is_alive()) {
            if (is_tower_variant()) {
                if (is_player_entity_id(current_target->get_entity_id())) {
                    send_6x2F_change_player_hp(entity_id, current_target->get_entity_id(), 1);
                }
            } else {
                DirectAttackPayload p = flower_curse_attack[0];
                current_target->receive_direct_attack(this, p, current_target->bodies, -1, -1);
            }
        }
        state_step++;
        update_ground_contact();
        update_body_colliders();
        noop();
        break;
    case ENEMY_STATE_LEAVE:
        actorFlags &= ~ACTOR_FLAG_INVULNERABLE;
        flags &= ~2;
        break;
    }
}

__declspec(section ".sdata2") extern const f32 re2_flower_three = 3.0f;
__declspec(section ".sdata2") extern const f32 re2_flower_fifteen = 15.0f;
__declspec(section ".sdata2") extern const f32 re2_flower_twelve = 12.0f;
__declspec(section ".sdata2") extern const f32 re2_flower_lose_target_distance = 300.0f;
__declspec(section ".sdata2") extern const f32 re2_flower_attack_distance = 50.0f;
__declspec(section ".sdata2") extern const f32 re2_flower_track_timeout = 100.0f;
__declspec(section ".sdata2") extern const f32 re2_flower_retarget_margin = 30.0f;
__declspec(section ".sdata2") extern const f32 re2_flower_acquire_range = 250.0f;
__declspec(section ".sdata2") extern const f32 re2_flower_player_range_sq = 10000.0f;
__declspec(section ".sdata2") extern const f32 re2_flower_body_center_height = 8.0f;
__declspec(section ".sdata2") extern const f32 re2_flower_rare_chance = 0.002f;
