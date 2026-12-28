#define TOBJECT_OUT_OF_LINE_HELPERS
#include "pso/enemy/EnemyPlacement.h"
#include "pso/enemy/EnemyStateRecord.h"
#include "pso/enemy/BattleParameters.h"
#include "pso/map/FloorPopulation.h"
#include "pso/object/base/EntityId.h"
#include "pso/system/Difficulty.h"
#include "pso/enemy/EnemyRtIndex.h"
#include "pso/object/base/AttackKind.h"
#include "pso/object/base/ActorStatusFlags.h"

#include "types.h"

#include "pso/system/vector.h"

#include "pso/object/base/TObjAction.h"

#include "pso/enemy/beast/TObjEneZako.h"

#include "pso/object/TObjControl.h"

#include "pso/enemy/TObjEnemy.h"

#include "pso/player/TObjPlayer.h"

#include "pso/system/task/TObject.h"

#include "pso/network/TLobby.h"
#include "pso/quest/challenge/ChallengeMode.h"

#include "pso/object/base/TObjMotion.h"

#include "pso/ui/keyboard/SystemBootInit.h"

#include "pso/system/ControllerInputState.h"

#include "pso/npc/TargetPlayerLookup.h"
#include "pso/camera/TCameraCtrl.h"
#include "pso/object/base/ActorCollision.h"
#include "pso/object/base/CollisionActorLookup.h"
#include "pso/quest/challenge/TChallenge4P.h"
#include "pso/player/PlayerAttackParams.h"
#include "pso/player/TPlyDispData.h"
#include "pso/object/base/TObjBase.h"
#include "pso/player/PlayerSlots.h"
#include "pso/ui/hud/TRaderMapCore.h"
#include "pso/network/protocol/subcmd_6x.h"
#include "pso/network/protocol/SubcommandHandlers.h"
#include "pso/ui/TLevelSelect.h"
#include "pso/enemy/EnemyStateSync.h"
#include "pso/player/PlayerCommands.h"
#include "pso/ui/font/TFontSmallTask.h"
#include <ginja/ChunkMaterialState.h>
#include "pso/render/model_render_state.h"
#include "pso/render/render_util.h"
#include "pso/enemy/AreaSoundRemap.h"
#include "pso/object/DisplayNames.h"
#include "pso/item/item_create.h"
#include "pso/map/TSetManager.h"
#include "ArrayCount.h"
#include "pso/quest/challenge/ChallengeModeState.h"
#include "pso/system/scene/OfflineGameScene.h"
#include "pso/system/scene/TScene.h"
#include "pso/network/protocol/subcmd_6x_player.h"

s32 area_random_seed;

#define FIND_LIST_TAIL(q)                                                                                              \
    if (this->next == NULL && tail == NULL) {                                                                          \
        while (q->next != NULL) {                                                                                      \
            q = q->next;                                                                                               \
        }                                                                                                              \
        tail = q;                                                                                                      \
    }

const char *TObjEnemy_class_name = "TObjEnemy";
const char *control_name = "TObjControl";

void TObject::resume_update() {
    m_flags &= ~PAUSE_UPDATE;
}

void TObjColli::set_shadow_flag() {
    this->m_flags |= RENDERING_SHADOWS;
}

void TObjColli::clear_shadow_flag() {
    this->m_flags &= ~RENDERING_SHADOWS;
}

int TObjEnemy::unregister_object() {
    return unregister_object_by_id();
}

s32 TObjEnemy::apply_by_index(s16 index, const EnemyStateRecord *record) {
    if (index > ENEMY_STATE_RECORD_COUNT - 1) {
        return 0;
    }
    enemy_state_records[index] = *record;
    return 1;
}

TObjEnemy::TObjEnemy(TObject *parent) : TObjAction(parent) {
    m_name = TObjEnemy_class_name;
    targetId = NO_ENTITY_ID;
    variant = 0;
    state36C = 0;
    rt_index = RT_INDEX_UNKNOWN;
    subtype = 0;
    group = 0;
    previous = 0;
    next = 0;
    children = 0;
    movementParameters = 0;
    resetTimer = 0;
    timer = 0;
    referenceHp = hp;
    for (int i = 0; i < ARRAY_COUNT(parameters); ++i) {
        parameters[i] = 0.0f;
    }
    actorFlags |= ACTOR_FLAG_ENEMY;
    this->motion_flags |= MOTION_NO_BLEND;
}

TObjEnemy::~TObjEnemy() {
    u16 entity_id;
    this->unregister_object();
    if (this->set_entry != NULL) {
        entity_id = this->entity_id;
        if ((entity_id >= FIRST_ENEMY_ID) && (entity_id < FIRST_OBJECT_ID)) {
            this->mask_enemy_set_row_flags(~SET_ROW_SPAWNED);
            this->set_entry = NULL;
        }
    }
}

void clear_area_seed_if_offline() {
    if (get_main_phase() == MAIN_PHASE_OFFLINE_GAME) {
        area_random_seed = 0;
    }
}

void object_control_on_floor_free_stub(void) {}

s32 TObjEnemy::bind_enemy_combat_stats(player_stats *base_stats, AttackParams *attack_stats,
                                       ActorParamBlock *resistance_stats) {
    s16 atp;
    s16 atp_range;
    s16 evp;
    s16 dfp;
    s16 attack_params_atp_max;
    const player_stats *bound_stats_for_tp;
    const player_stats *bound_stats_for_hp;

    if (base_stats != NULL) {
        stat_block = base_stats;
        bound_stats_for_hp = stat_block;
        this->hpmax = bound_stats_for_hp->hp + bound_stats_for_hp->level;
        this->hp = this->hpmax;
        if (has_target_attribute(TARGET_ATTRIBUTE_MACHINE)) {
            this->tpmax = 0;
            this->tp = 0;
        } else {
            bound_stats_for_tp = stat_block;
            this->tpmax = bound_stats_for_tp->mst + bound_stats_for_tp->level;
            this->tp = this->tpmax;
        }
    } else if (stat_block == NULL) {
        return 0;
    }
    if (attack_stats != NULL) {
        attack_params = attack_stats;
    } else if (attack_params == NULL) {
        return 0;
    }
    if (resistance_stats != NULL) {
        param_block = resistance_stats;
    } else if (param_block == NULL) {
        return 0;
    }
    atp = stat_block->atp;
    this->atp = atp;
    this->base_atp = atp;
    attack_params_atp_max = attack_params->get_atp_max();
    atp_range = attack_params_atp_max - attack_params->get_atp_min();
    this->atp_range = atp_range;
    this->base_atp_range = atp_range;
    evp = stat_block->evp + param_block->evp;
    this->evp = evp;
    this->base_evp = evp;
    dfp = stat_block->dfp + param_block->value_1c;
    this->dfp = dfp;
    this->base_dfp = dfp;
    this->ata = stat_block->ata + attack_params->get_ata();
    this->lck = stat_block->lck;
    this->element_resist[ELEMENT_FIRE] = param_block->efr;
    this->element_resist[ELEMENT_THUNDER] = param_block->eth;
    element_resist[ELEMENT_ICE] = param_block->eic;
    this->element_resist[ELEMENT_DARK] = param_block->edk;
    element_resist[ELEMENT_LIGHT] = param_block->elt;
    this->adjust_atp((s32)((f32)this->get_base_atp() * this->get_status_effect_amount(STATUS_SLOT_ATTACK)));
    this->adjust_atp_range((s32)((f32)this->get_base_atp_range() * this->get_status_effect_amount(STATUS_SLOT_ATTACK)));
    this->adjust_dfp((s32)((f32)this->get_base_dfp() * this->get_status_effect_amount(STATUS_SLOT_DEFENSE)));
    return 1;
}

TObjEnemy *TObjEnemy::groupRoot() {
    TObjEnemy *current = this;
    while (current->previous)
        current = current->previous;
    TObjEnemy *group = current->group;
    if (group)
        return group;
    return 0;
}

s32 TObjEnemy::has_group() {
    return groupRoot() != NULL ? 1 : 0;
}

s32 TObjEneZako::countChildren() {
    TObjEnemy *child = children;
    s32 count = 0;
    if (child) {
        TObjEnemy *cur = child;
        while ((child = cur->next) != NULL) {
            cur = child;
            ++count;
        }
        ++count;
    }
    return count;
}

void TObjEneZako::link_into_group_chain() {
    TObjEnemy *p;
    TObjEnemy *head;
    TObjEnemy *tail;
    s32 i;
    TObjEnemy *q;
    TObjEnemy *r;
    u16 id;
    if ((s32)state36C <= 0) {
        return;
    }
    if (this->group != NULL) {
        return;
    }
    if (this->previous != NULL) {
        return;
    }
    head = NULL;
    tail = NULL;
    for (i = registered_player_count; i < registered_player_count + registered_enemy_count; i++) {
        p = (TObjEnemy *)TObjPlayer::get_player_data(i);
        if (p == NULL || p == this) {
            continue;
        }
        id = p->get_entity_id();
        if (id < FIRST_ENEMY_ID || id >= FIRST_OBJECT_ID) {
            continue;
        }
        if (p->actorFlags & ACTOR_FLAG_DEAD) {
            continue;
        }
        if ((s32)p->state36C != (s32)state36C || p->room != room) {
            continue;
        }
        switch (subtype) {
        case 2:
            switch (p->subtype) {
            case 2:
                FIND_LIST_TAIL(p);
                break;
            }
            break;
        case 1:
            switch (p->subtype) {
            case 2:
                if (head == NULL) {
                    q = p->children;
                    if (q == NULL) {
                        head = p;
                    } else
                        FIND_LIST_TAIL(q);
                }
                break;
            case 1:
                FIND_LIST_TAIL(p);
                break;
            }
            break;
        case 0:
            switch (p->subtype) {
            case 2:
                if (head == NULL) {
                    q = p->children;
                    if (q == NULL) {
                        head = p;
                    } else {
                        r = q->children;
                        if (r == NULL) {
                            head = q;
                        } else
                            FIND_LIST_TAIL(r);
                    }
                }
                break;
            case 1:
                q = p->children;
                if (q == NULL) {
                    head = p;
                } else
                    FIND_LIST_TAIL(q);
                break;
            default:
                FIND_LIST_TAIL(p);
                break;
            }
            break;
        }
    }
    if (head != NULL) {
        this->group = head;
        head->children = this;
    } else if (tail != NULL) {
        this->previous = tail;
        tail->next = this;
    }
}

#undef FIND_LIST_TAIL

void TObjEneZako::unlink_enemy_group_relations() {
    TObjEnemy *head_next_children;
    TObjEnemy *children;
    TObjEnemy *mid_next_children;
    TObjEnemy *previous_children;
    TObjEnemy *root_next_children;
    TObjEnemy *head_next;
    TObjEnemy *mid_next;
    TObjEnemy *last_children;
    TObjEnemy *root_next;
    TObjEnemy *root_only_children;
    TObjEnemy *group;
    TObjEnemy *head_children;
    TObjEnemy *previous;
    TObjEnemy *mid_children;
    TObjEnemy *root_children;
    TObjEnemy *previous_tail;
    TObjEnemy *head_tail;
    TObjEnemy *mid_tail;
    TObjEnemy *root_tail;
    group = this->group;
    if (group != NULL) {
        head_next = this->next;
        if (head_next != NULL) {
            head_children = this->children;
            if (head_children != NULL) {
                head_next_children = head_next->children;
                if (head_next_children != NULL) {
                    head_tail = head_next_children;
                    while (head_tail->next != NULL) {
                        head_tail = head_tail->next;
                    }
                    head_tail->next = head_children;
                    this->children->group = NULL;
                    this->children->previous = head_tail;
                } else {
                    head_next->children = head_children;
                    this->children->group = this->next;
                }
            }
            this->group->children = this->next;
            this->next->group = this->group;
            this->next->previous = NULL;
        } else {
            children = this->children;
            if (children != NULL) {
                group->children = children;
                this->children->group = this->group;
            } else {
                group->children = NULL;
            }
        }
    } else {
        previous = this->previous;
        if (previous != NULL) {
            mid_next = this->next;
            if (mid_next != NULL) {
                mid_children = this->children;
                if (mid_children != NULL) {
                    mid_next_children = mid_next->children;
                    if (mid_next_children != NULL) {
                        mid_tail = mid_next_children;
                        while (mid_tail->next != NULL) {
                            mid_tail = mid_tail->next;
                        }
                        mid_tail->next = mid_children;
                        this->children->group = NULL;
                        this->children->previous = mid_tail;
                    } else {
                        mid_next->children = mid_children;
                        this->children->group = this->next;
                    }
                }
                this->previous->next = this->next;
                this->next->previous = this->previous;
            } else {
                last_children = this->children;
                if (last_children != NULL) {
                    previous_children = previous->children;
                    if (previous_children != NULL) {
                        previous_tail = previous_children;
                        while (previous_tail->next != NULL) {
                            previous_tail = previous_tail->next;
                        }
                        previous_tail->next = last_children;
                        this->children->group = NULL;
                        this->children->previous = previous_tail;
                    } else {
                        previous->children = last_children;
                        this->children->group = this->previous;
                    }
                }
                this->previous->next = NULL;
            }
        } else {
            root_next = this->next;
            if (root_next != NULL) {
                root_children = this->children;
                if (root_children != NULL) {
                    root_next_children = root_next->children;
                    if (root_next_children != NULL) {
                        root_tail = root_next_children;
                        while (root_tail->next != NULL) {
                            root_tail = root_tail->next;
                        }
                        root_tail->next = root_children;
                        this->children->group = NULL;
                        this->children->previous = root_tail;
                    } else {
                        root_next->children = root_children;
                        this->children->group = this->next;
                    }
                }
                this->next->previous = NULL;
            } else {
                root_only_children = this->children;
                if (root_only_children != NULL) {
                    root_only_children->group = NULL;
                }
            }
        }
    }
    this->group = NULL;
    this->previous = NULL;
    this->next = NULL;
    this->children = NULL;
}

void TObjEnemy::link_chain_nodes(TObjEnemy *source, TObjEnemy *destination) {
    TObjEnemy *p = source->children;
    TObjEnemy *q = destination->children;
    if (p != NULL) {
        while (p->next != NULL) {
            p = p->next;
        }
        if (q == NULL) {
            if (p->previous != NULL) {
                p->previous->next = NULL;
                p->previous = NULL;
            }
            p->group = destination;
            destination->children = p;
            return;
        }
        while (q->next != NULL) {
            q = q->next;
        }
        if (p->previous != NULL) {
            p->previous->next = NULL;
        }
        p->previous = q;
        q->next = p;
    }
}

void TObjEnemy::update_prev_position() {
    player_stats *stat_block;
    VecCopy(&this->body_center, &this->position);
    stat_block = this->stat_block;
    if (stat_block != NULL) {
        this->body_center.y = __fmadds(0.5f, stat_block->proportions, this->body_center.y);
    }
}

void TObjEnemy::award_enemy_experience(u16 client) {
    s32 val;
    TObjPlayer *p;

    if (client >= FIRST_ENEMY_ID || (p = get_player_by_client_id(client)) == NULL ||
        p->test_actor_flags(ACTOR_FLAG_DEAD) || p->get_floor() != get_current_floor()) {
        return;
    }
    val = this->stat_block->exp;
    if (client == this->attacker_id) {
        if (lobby_rule_settings.get_rules_active() == 1) {
            p->record_kill(this, 1);
            p->draw_player_status(p, "\tC1");
            p->draw_player_status(this, "\tC4");
        }
        p->add_kill_count(1);
    } else {
        val *= 0.8f;
    }
    if (is_quest_active() == 1) {
        if (is_challenge_mode()) {
            val = (s32)((f32)val * get_challenge_exp_multiplier());
        } else if (is_challenge_mode_active()) {
            val = (s32)((f32)val * get_challenge4p_exp_multiplier());
        }
    }
    p->add_actor_exp(val);
    create_font_small_task(&body_center, 0xFFFF00FF, 20, 20, "EXP", val, p->get_entity_id());
}

void TObjEnemy::distribute_experience() {
    s32 count;
    s32 i;
    u16 id;
    if (!is_split_screen()) {
        award_enemy_experience(local_attacker_id);
    } else {
        count = get_attack_credit_slot_count(this);
        for (i = 0; i < count; i++) {
            id = get_attack_credit_slot(i);
            if (id == NO_ENTITY_ID) {
                break;
            }
            award_enemy_experience(id);
        }
    }
}

void TObjEnemy::query_lobby_state() {
    send_6x60_standard_drop_item_request(this);
}

void TObjEnemy::refresh_lobby_state() {
    distribute_experience();
    query_lobby_state();
}

TObjAction *get_enemy_entity(u16 entity_id) {
    s32 low;
    s32 mid;
    s32 high;
    if (entity_id >= FIRST_ENEMY_ID && entity_id < FIRST_OBJECT_ID) {
        high = (registered_player_count + registered_enemy_count) - 1;
        low = registered_player_count;
        while (low < high) {
            mid = (low + high) / 2;
            if (entity_table[mid]->get_entity_id() < entity_id) {
                low = mid + 1;
            } else {
                high = mid;
            }
        }
        TObjAction *e = static_cast<TObjAction *>(entity_table[low]);
        if (e != 0 && entity_id == e->get_entity_id()) {
            return e;
        }
    }
    return 0;
}

void TObjEnemy::apply_set_data(EnemyPlacement *data) {
    s32 i;
    entity_id = data->id;
    VecCopy(&home_position, &data->position);
    VecCopy(&position, &home_position);
    copy_xyz(&rotation, data->rotation);
    for (i = 0; i < ARRAY_COUNT(parameters); i++) {
        parameters[i] = data->parameters[i];
    }
    variant = data->variant;
    state36C = data->state;
    room = data->room;
    set_group = data->wave;
    set_index = data->enemy_index;
    rng.set_seed(entity_id + area_random_seed);
}

void TObjEnemy::apply_enemy_state(EnemyStateRecord *state) {
    apply_hit_message_flags(state);
}

void TObjEnemy::apply_hit_message_flags(EnemyStateRecord *record) {
    s32 flags;
    DirectAttackPayload p;
    this->hp = this->hpmax - record->damage;
    if (game_difficulty_selection == DIFFICULTY_ULTIMATE) {
        flags = record->flags & ~ACTOR_STATUS_AILMENT_MASK;
    } else {
        flags = record->flags;
        if ((flags & ACTOR_STATUS_PARALYSIS) && !test_actor_flags(ACTOR_STATUS_PARALYSIS)) {
            this->apply_paralysis();
        }
        if ((flags & ACTOR_STATUS_SHOCK) && !test_actor_flags(ACTOR_STATUS_SHOCK)) {
            this->apply_shock_status();
        }
        if ((flags & ACTOR_STATUS_CONFUSE) && !test_actor_flags(ACTOR_STATUS_CONFUSE)) {
            this->apply_confusion_status();
        }
        if ((flags & ACTOR_STATUS_FREEZE) && !test_actor_flags(ACTOR_STATUS_FREEZE)) {
            this->apply_movement_ailment(0);
        }
    }
    set_actor_flags(flags);
    p.kind = record->attack_status;
    p.power = record->attack_status_level;
    record->attack_status = 0;
    record->attack_status_level = 0;
    switch (p.kind) {
    case ATTACK_KIND_SHIFTA:
    case ATTACK_KIND_JELLEN: {
        DirectAttackPayload status = p;
        apply_attack_stat_status(&status);
        break;
    }
    }
    p.kind = record->defense_status;
    p.power = record->defense_status_level;
    record->defense_status = 0;
    record->defense_status_level = 0;
    switch (p.kind) {
    case ATTACK_KIND_DEBAND:
    case ATTACK_KIND_ZALURE: {
        DirectAttackPayload status = p;
        apply_defense_stat_status(&status);
        break;
    }
    }
}

s32 TObjEnemy::sync_enemy_state(s32 status) {
    EnemyStateRecord pkt;
    s32 ret = 0;
    if (this->entity_id >= FIRST_ENEMY_ID && this->entity_id < FIRST_OBJECT_ID) {
        this->exchange_object_state(&pkt, 1);
        pkt.damage = this->hpmax - this->hp;
        pkt.flags = this->actorFlags;
        switch (status) {
        case ATTACK_KIND_SHIFTA:
        case ATTACK_KIND_JELLEN:
            pkt.attack_status = status;
            pkt.attack_status_level = 0.1f * ((f32)this->get_status_effect_timer(STATUS_SLOT_ATTACK) / 30.0f - 40.0f);
            break;
        case ATTACK_KIND_DEBAND:
        case ATTACK_KIND_ZALURE:
            pkt.defense_status = status;
            pkt.defense_status_level = 0.1f * ((f32)this->get_status_effect_timer(STATUS_SLOT_DEFENSE) / 30.0f - 40.0f);
            break;
        }
        ret = this->exchange_object_state(&pkt, 0);
        if (ret != 0) {
            send_6x0A_enemy_state(&pkt);
        }
    }
    return ret;
}

void TObjEnemy::send_6x0A_enemy_state(EnemyStateRecord *state_in) {
    EnemyStateRecord state;
    G_UpdateEnemyState_6x0A msg;
    u32 new_flags;
    if (state_in != NULL) {
        state = *state_in;
    } else if (this->exchange_object_state(&state, 1) == 0) {
        return;
    }
    init_6x0A_enemy_state_packet(&msg);
    msg.entity_id = this->entity_id;
    msg.enemy_index = set_index;
    msg.total_damage = state.damage;
    if (game_difficulty_selection == DIFFICULTY_ULTIMATE) {
        msg.game_flags = state.flags & ~ACTOR_STATUS_AILMENT_MASK;
        new_flags = state.flags & ACTOR_STATUS_AILMENT_MASK;
        new_flags &= ~low_game_flags;
        if (new_flags != 0) {
            this->send_6x9C_enemy_low_game_flags(new_flags);
            low_game_flags = state.flags & ACTOR_STATUS_AILMENT_MASK;
        }
    } else {
        msg.game_flags = state.flags;
    }
    msg.send();
}

void handle_6x0A_update_enemy_state(game_subcommand *subcommand) {
    G_UpdateEnemyState_6x0A *command = static_cast<G_UpdateEnemyState_6x0A *>(subcommand);
    EnemyStateRecord sp;
    u16 idx;
    TObjEnemy *e;
    command->bswap();
    idx = command->enemy_index;
    sp = enemy_state_records[idx];
    sp.damage = command->total_damage;
    if (game_difficulty_selection == DIFFICULTY_ULTIMATE) {
        sp.flags &= ACTOR_STATUS_AILMENT_MASK;
        sp.flags = (command->game_flags & ~ACTOR_STATUS_AILMENT_MASK) | sp.flags;
    } else {
        sp.flags = command->game_flags;
    }
    TObjEnemy::apply_by_index(idx, &sp);
    e = (TObjEnemy *)get_enemy_entity(command->entity_id);
    if (e != NULL) {
        e->apply_hit_message_flags(&sp);
    }
}

void TObjEnemy::send_6x9C_enemy_low_game_flags(s32 arg) {
    G_SetEnemyLowGameFlagsUltimate_6x9C msg;
    init_6x9C_enemy_low_game_flags_packet(&msg);
    msg.entity_id = entity_id;
    msg.status_effect_flags = arg;
    msg.send();
}

void handle_6x9C_set_enemy_low_game_flags_ultimate(game_subcommand *subcommand) {
    G_SetEnemyLowGameFlagsUltimate_6x9C *command = static_cast<G_SetEnemyLowGameFlagsUltimate_6x9C *>(subcommand);
    TObjAction *e;
    s32 flags;
    if (command == NULL) {
        return;
    }
    if (game_difficulty_selection != DIFFICULTY_ULTIMATE) {
        return;
    }
    command->bswap();
    if (command->entity_id < FIRST_ENEMY_ID) {
        return;
    }
    if (command->entity_id >= FIRST_OBJECT_ID) {
        return;
    }
    e = (TObjAction *)find_active_entity_by_id(command->entity_id);
    if (e == NULL) {
        return;
    }
    if (!e->all_parents_unqueued_for_destruction()) {
        return;
    }
    if (e->test_actor_flags(ACTOR_FLAG_DEAD)) {
        return;
    }
    flags = command->status_effect_flags;
    if (e->test_actor_flags(flags)) {
        return;
    }
    e->set_actor_flags(flags);
    switch (flags) {
    case ACTOR_STATUS_PARALYSIS:
        e->apply_paralysis();
        break;
    case ACTOR_STATUS_POISON | ACTOR_STATUS_PARALYSIS:
        break;
    case ACTOR_STATUS_SHOCK:
        e->apply_shock_status();
        break;
    case ACTOR_STATUS_CONFUSE:
        e->apply_confusion_status();
        break;
    case ACTOR_STATUS_FREEZE:
        e->apply_movement_ailment(0);
        break;
    }
}

TObjControl::TObjControl(TObject *parent) : TObject(parent) {
    m_name = control_name;
    m_decision_mode = DECISION_MODE_AI;
    m_reserved = 0;
}

TObjControl::~TObjControl() {}

void TObjControl::run_task() {
    s16 mode;
    TObjAction *enemy;
    ControllerInputContext *input;

    enemy = (TObjAction *)m_down;
    if (enemy == NULL) {
        queue_destruction();
        return;
    }
    if (!check_demo_mode()) {
        if (enemy->is_actor_dead()) {
            enemy->resume_update();
            enemy->run_death_reaction();
            return;
        }
        enemy->update_attack_stat_status();
        enemy->update_defense_stat_status();
        if (enemy->update_evp_status() == 0) {
            enemy->update_confuse_timer();
            if ((enemy->update_action_hold_status() != 0) || (enemy->update_shock_clock() != 0) ||
                (enemy->update_movement_status() != 0)) {
                submit_cursor_candidate(enemy, -1);
                minimap_render_dot(&enemy->position, RADAR_ENEMY_COLOR, 1, 0);
                enemy->refresh_target();
                enemy->pause_update();
                return;
            }
            enemy->resume_update();
        }
        if (enemy->was_hit()) {
            enemy->run_hit_reaction();
            return;
        }
        if (enemy->should_run_miss_reaction() != 0) {
            enemy->run_miss_reaction();
            return;
        }
        if (!(enemy->actorFlags & (ACTOR_FLAG_ATTACKING | ACTOR_FLAG_CASTING))) {
            if (enemy->controller_input != NULL) {
                m_decision_mode = DECISION_MODE_CONTROLLER_INPUT;
            } else {
                m_decision_mode = DECISION_MODE_AI;
            }
            mode = m_decision_mode;
            switch (mode) {
            case DECISION_MODE_CONTROLLER_INPUT:
                input = enemy->controller_input;
                if (input->pressed_buttons & BUTTON_A) {
                    enemy->run_attack_action();
                    return;
                }
                if (input->stick_magnitude > 0.1f) {
                    enemy->run_move_action();
                    return;
                }
                enemy->run_idle_action();
                break;
            case DECISION_MODE_UNUSED:
            case DECISION_MODE_AI:
                enemy->refresh_target();
                if (enemy->has_no_target()) {
                    enemy->run_idle_action();
                    return;
                }
                if (enemy->is_retreating()) {
                    enemy->run_move_action();
                    return;
                }
                if (enemy->is_target_in_attack_range() != 0) {
                    enemy->run_attack_action();
                    return;
                }
                enemy->run_move_action();
                break;
            }
        }
    }
}

s32 TObjEnemy::remap_sound_for_area(s32 sound_id) {
    return ::remap_area_sound_id(sound_id, this->rt_index);
}

const char *TObjEnemy::get_name() {
    return enemy_name_for_rt_index(this->rt_index);
}

void TObjEnemy::render_shadows() {
    if (!test_actor_flags(ACTOR_FLAG_DEAD)) {
        this->set_shadow_flag();
        model_render_flags |= 0xC10;
        set_chunk_material_override_pair(-1, NJD_FST_UA);
        set_shadow_material_state();
        this->render();
        this->clear_shadow_flag();
        model_render_flags &= ~0xC10;
    }
}

void initialize_enemy_photon_effect(TObjEnemy *enemy) {
    enemy->register_by_id();
}

void TObjEnemy::set_param(s32 rt_index) {
    this->rt_index = rt_index;
}

s32 TObjEnemy::get_rt_index() {
    return rt_index;
}

void TObjEnemy::clear_lobby_object_state() {
    EnemyStateRecord record;
    if (this->exchange_object_state(&record, 1) != 0) {
        record.flags = 0;
        record.damage = 0;
        this->exchange_object_state(&record, 0);
    }
}
