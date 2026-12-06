#include "pso/enemy/TObjEnemy.h"
#include "types.h"
#include "pso/boss/goldragon/TBoss8DragonPart.h"
#include "pso/system/task/TObject.h"
#include "pso/boss/goldragon/TBoss8Dragon.h"
#include "pso/enemy/dd/TObjEneDD.h"
#include "pso/system/GameModeQueries.h"
#include "pso/player/TObjPlayer.h"
#include "pso/ui/hud/TRaderMapCore.h"
#include "pso/network/client_id.h"
#include "pso/enemy/EnemyStateEvent.h"

TBoss8DragonPart::TBoss8DragonPart(TObject *parent, EnemyPlacement *set_data, s32 hp) : TBoss8Dragon(parent, set_data) {
    this->flags |= 0x40;
    this->finalHpThreshold = -1;
    this->hp = hp;
    this->hpmax = hp;
}

TBoss8DragonPart::~TBoss8DragonPart() {}

void TBoss8DragonPart::run_task() {
    s16 mode;
    boss_run_mode state;
    boss_run_mode old_state;
    s32 teammate_state;
    if (check_demo_mode()) {
        this->run_demo_task();
        return;
    }
    if (this->flags & GOL_DRAGON_FLAG_ALREADY_BEATEN) {
        this->send_entity_set_flags();
        this->TObject::queue_destruction();
        return;
    }
    if (this->player_controlled != 0) {
        this->freeze_player_at_self();
        this->controlTimer = this->controlTimer + 1;
    } else if (is_online() && (this->run_mode_locked == 0)) {
        old_state = this->run_mode;
        if (this->is_local_floor_leader()) {
            this->run_mode = BOSS_RUN_MODE_OWNER;
            if (this->run_mode != old_state) {
                this->run_mode_changed = 1;
            }
        } else {
            this->run_mode = BOSS_RUN_MODE_FOLLOWER;
        }
    }
    teammate_state = TObjEneDD::query_teammate_state();
    this->update_attack_stat_status();
    this->update_defense_stat_status();
    if (teammate_state == 0) {
        mode = this->mode;
        if ((mode == GOL_DRAGON_MODE_DEATH) || (mode == GOL_DRAGON_MODE_FADE_OUT)) {
            this->actorFlags |= ACTOR_FLAG_DEAD;
        } else {
            this->actorFlags &= ~ACTOR_FLAG_DEAD;
        }
        if (this->player_controlled != 0) {
            if (this->target_client_id == local_client_id) {
                if (boss8_dragon_player_control == 0) {
                    this->release_grabbed_player();
                } else {
                    this->check_death();
                }
                this->dispatch_action(this->mode, ENEMY_STATE_OWNER_UPDATE);
                this->dispatch_action(this->mode, ENEMY_STATE_UPDATE);
            } else {
                if (boss8_dragon_player_control == 0) {
                    this->release_grabbed_player();
                }
                this->dispatch_action(this->mode, ENEMY_STATE_UPDATE);
            }
        } else {
            state = this->run_mode;
            if (state != BOSS_RUN_MODE_FOLLOWER) {
                if (state == BOSS_RUN_MODE_DEBUG) {
                    this->dispatch_action(this->mode, ENEMY_STATE_DEBUG_DECIDE);
                } else {
                    this->select_next_action();
                }
                this->dispatch_action(this->mode, ENEMY_STATE_OWNER_UPDATE);
                this->dispatch_action(this->mode, ENEMY_STATE_UPDATE);
            } else {
                this->dispatch_action(this->mode, ENEMY_STATE_UPDATE);
            }
        }
    }
    this->save_mode();
    this->update_body_colliders();
    this->update_position_history();
    this->submit_default_cursor_candidate();
    add_radar_scaled_marker(&this->position, RADAR_ENEMY_COLOR, 1, 1, 2.0f);
    if (teammate_state == 0) {
        this->sub_tasks.run_tasks();
    }
    project_sound_origin_from_camera(&this->position, &this->sound_origin, 0.4f);
}
