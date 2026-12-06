#include <ginja/MatrixTransforms.h>
#include "pso/item/ItemType.h"
#include "pso/player/PlayerSlots.h"
#include "pso/system/SoundEffect.h"
#include "pso/enemy/EnemyMovement.h"
#include "pso/object/TActorLight.h"
#include "pso/player/TPlyDispData.h"
#include "pso/enemy/EnemyTargeting.h"
#include "pso/effect/particle/ParticleFactory.h"

#include "pso/map/CsnQuery.h"
#include "pso/system/MainPhaseState.h"
#include "pso/system/MainPhaseTable.h"
#include "pso/render/BlobShadow.h"

#include <ginja/MatrixReflect.h>

#include "pso/player/PlayerAttackParams.h"

#include "pso/system/vector.h"

#include "pso/system/byteswap.h"
#include "pso/math/InverseTrig.h"
#include <stdlib.h>

#include "pso/network/protocol/protocol_types.h"
#include "pso/network/protocol/subcmd_6x.h"
#include "pso/player/PlayerSubcommandHandlers.h"

#include "pso/network/TGameProtocol.h"

#include "types.h"
#include "pso/object/base/HitEligibility.h"
#include "pso/map/CsnGroundCandidates.h"

#include "pso/effect/particle/TParticleCtrl.h"

#include "pso/system/task/TObject.h"

#include "pso/player/TObjPlayer.h"
#include "pso/player/WeaponSpecialEffects.h"

#include "pso/object/base/TObjMotion.h"

#include "pso/enemy/TObjEnemy.h"

#include "pso/object/base/TObjChara.h"
#include "pso/object/base/ActorFlags.h"
#include "pso/object/base/TObjCharaHelpers.h"
#include "pso/ui/font/TFontSmallTask.h"

#include "pso/ui/keyboard/SystemBootInit.h"

#include "pso/item/TItem.h"

#include "pso/enemy/lappy/TObjEneLappy.h"
#include "pso/enemy/epsilon/TObjEneEpsilonGuard.h"

#include "pso/player/DamageBookkeeping.h"
#include "pso/object/base/TObjCharaData.h"
#include "pso/object/base/CollisionActorLookup.h"
#include "pso/system/scene/TScene.h"

#include "dolphin/mtx.h"

#include <stddef.h>

#include "pso/effect/TEffClitical.h"

#include "pso/boss/derolle/TObjBoss2Tunnel.h"

#include "pso/network/TLobby.h"
#include "pso/system/SubtractiveRng.h"

#include "pso/enemy/dubchik/TOCtrlDubchik.h"

#include "pso/map/FloorArea.h"

#include "pso/ui/TLogo.h"

#include "pso/ui/frontend/TAdMultiChgGameModeGC.h"

#include "pso/ui/keyboard/TKeyBoardControl.h"

#include "pso/ui/frontend/OpeningMovie.h"

#include "pso/system/MainFrame.h"

#include "pso/ui/frontend/TAdEndText.h"

#include "pso/ui/frontend/EndingSequence.h"

#include "pso/system/scene/TEnding.h"

#include "pso/system/scene/OfflineGameScene.h"

#include "pso/system/scene/OnlineLobbyScene.h"

#include "pso/ui/frontend/TAdSinglePlyChrSelectGC.h"

#include "pso/ui/frontend/TAdTrialModemChkGC.h"
#include "pso/effect/TEffHit.h"

#include "pso/item/TItemReverseTech.h"
#include <ginja/MatrixStack.h>
#include "pso/object/base/TObjBase.h"
#include "pso/player/PlayerSlots.h"
#include <ginja/MatrixTransforms.h>
#include <ginja/MatrixVector.h>
#include "pso/math/ScratchVectors.h"
#include "pso/map/CsnQuery.h"
#include "pso/map/area/AreaScene.h"
#include "pso/render/render_util.h"
#include <ginja/MatrixOps.h>
#include <ginja/MatrixStack.h>
#include "pso/technique/TechniqueBoost.h"
#include "pso/ui/TLevelSelect.h"
#include "pso/effect/TObjFreezeShell.h"
#include "pso/player/PlayerCommands.h"
#include "pso/player/LocalClientId.h"
#include "pso/system/task/TMainTask.h"
#include <ginja/DebugFont.h>
#include "AngleUnits.h"
#include "pso/item/Meseta.h"
#include "pso/object/base/EntityId.h"
#include "ArrayCount.h"
#include "fused.h"
#include "pso/system/Difficulty.h"
#include "pso/object/base/AttackKind.h"
#include "pso/object/base/ActorStatusFlags.h"
#include "pso/weapon/WeaponSpecialKind.h"

class TObjPlayer;

s32 calc_freeze_chance(TObjChara *actor, TObjBase *attacker, TObjBase *target, f32 base_chance);
s32 calc_shock_chance(TObjChara *actor, TObjBase *attacker, TObjBase *target, f32 power);

extern "C" {
s32 select_destination_away_from(TObjChara *chara, Vec point);
void obj_setField96_1(TObjCollidable *p);
const f32 player_attack_stat_status_light_colors[4] = { 1.0f, 0.9f, 0.5f, 0.2f };
const f32 player_defense_stat_status_light_colors[4] = { 1.0f, 0.4f, 0.8f, 1.0f };
const f32 status_light_desired[3] = { 0.0f, 1.0f, 0.0f };

// inferred: update_poison_status adds entry [game_difficulty_selection] to each poison tick's damage
const s16 poison_damage_bonus_by_difficulty[DIFFICULTY_COUNT] = { 0, 2, 5, 10 };

// inferred: the zero vector find_nearest_visible_player starts its player-distance vector from
const Vec nearest_player_zero_vec = { 0.0f, 0.0f, 0.0f };

static const f32 subtractive_rng_ratio_divisor = 65536.0f;
}
void apply_actor_gravity(TObjEnemy *enemy, s32 *ground_position, f32 hover_height);
void enemy_set_heading_velocity(f32 speed, TObjEnemy *enemy, s32 heading);
s32 is_entity_locally_controlled(u16 id);
f64 fabs_double(f64 x);

void CsnGroundCandidates::clear() {
    s32 i;
    for (i = 0; i < ARRAY_COUNT(this->groups); i++) {
        this->groups[i] = NULL;
    }
}

CsnGroundCandidates::CsnGroundCandidates() {
    clear();
}

f32 newton_sqrtf(f32 x) {
    volatile f32 y;
    if (x > 0.0f) {
        f64 guess = __frsqrte(x);
        guess = newton_sqrt_half * guess * __fnmsub((f64)x, guess * guess, newton_sqrt_three);
        guess = newton_sqrt_half * guess * __fnmsub((f64)x, guess * guess, newton_sqrt_three);
        guess = newton_sqrt_half * guess * __fnmsub((f64)x, guess * guess, newton_sqrt_three);
        y = (f32)((f64)x * guess);
        return y;
    }
    return x;
}

f64 fabs_double(f64 x) {
    return __fabs(x);
}

f32 atan2_float(f32 y, f32 x) {
    return (f32)atan2((f64)y, (f64)x);
}

f32 fabs_float(f32 x) {
    return (f32)fabs_double((f64)x);
}

s32 PlayerPkState::is_enabled() {
    return enabled;
}

u8 TItem::get_item_group() {
    return this->item_group;
}

TItem *TObjPlayer::get_equipped_weapon() {
    return get_slot_value(equipped_items.items, EQUIP_SLOT_WEAPON);
}

s32 TObjPlayer::get_player_count() {
    return lobby_player_count;
}

s32 TObjPlayer::get_floor() {
    return this->current_floor;
}

s32 get_current_floor(void) {
    return current_floor_index;
}

f32 SubtractiveRng::next_ratio() {
    const u32 sample = static_cast<u32>(next());
    return (f32)(sample >> 16) / *(const volatile f32 *)&subtractive_rng_ratio_divisor;
}

BOOL is_split_screen(void) {
    if (split_screen_view_count == 1) {
        return FALSE;
    }
    return TRUE;
}

void G_UpdateEntityStat_6x9A::init() {
    entity_index = NO_ENTITY_ID;
    what = 0;
    amount = 0;
    header.subcommand = SUBCMD_6x9A_UPDATE_ENTITY_STAT;
    header.size = sizeof(G_UpdateEntityStat_6x9A) / 4;
}

void G_UpdateEntityStat_6x9A::send() {
    bswap();
    send_subcommand(this);
}

void G_ClientIDHeader::bswap() {
    bswap_16(&client_id);
}

void G_UpdateEntityStat_6x9A::bswap() {
    header.bswap();
    bswap_16(&entity_index);
}

void TObjBase::set_actor_flags(s32 flags) {
    actorFlags |= flags;
}

void TObjBase::clear_actor_flags(u32 mask) {
    actorFlags &= ~mask;
}

u16 TObjBase::get_entity_id() {
    return entity_id;
}

s32 TObjCollidable::test_actor_flags(u32 mask) {
    return actorFlags & mask;
}

void obj_setField96_1(TObjCollidable *p) {
    p->hit_receive_state = 1;
}

TObjPlayer *TObjPlayer::get_player_data(int index) {
    return static_cast<TObjPlayer *>(entity_table[index]);
}

s32 obj_is_hit_receivable(const TObjCollidable *target) {
    return target->hit_receive_state == 1;
}

void TObjCollidable::interact(u16 client) {
    this->interactor = client;
}

StatusEffect::StatusEffect() {
    clear();
}

void TObjChara::add_target_attributes(u32 v) {
    (this->target_attribute_mask) |= v;
}

void TObjChara::clear_immunity_flags() {
    this->immunity_flags = 0;
}

s16 AttackParams::get_atp_max() {
    return this->atp_max;
}

s16 TObjChara::get_stats_atp_max() {
    return this->attack_params->get_atp_max();
}

s16 AttackParams::get_ata() {
    return this->ata;
}

s16 TObjChara::get_attack_params_ata() {
    return this->attack_params->get_ata();
}

s32 TObjChara::add_status_effect_timer(s32 i, s32 frames) {
    return this->status_effects[i].timer += frames;
}

f32 AttackParams::get_attack_range() {
    return attack_range;
}

f32 TObjChara::get_attack_range() {
    return this->attack_params->get_attack_range();
}

s32 AttackParams::get_attack_angle() {
    return attack_angle;
}

s32 TObjChara::get_attack_angle() {
    return this->attack_params->get_attack_angle();
}

s16 TObjPlayer::get_ata() {
    return this->ata;
}

#pragma push
#pragma scheduling off

s32 TObjChara::get_status_effect_timer(s32 i) {
    return this->status_effects[i].timer;
}

#pragma pop

s16 TObjChara::test_immunity_flags(s32 mask) {
    return (s16)(this->immunity_flags & mask);
}

void TObjChara::set_status_effect_amount(s32 i, f32 amount) {
    this->status_effects[i].amount = amount;
}

void TObjChara::set_status_effect_type(s32 i, s32 type) {
    this->status_effects[i].type = type;
}

void TObjChara::set_status_effect_timer(s32 i, s32 timer) {
    this->status_effects[i].timer = timer;
}

s16 AttackParams::get_atp_min() {
    return this->atp_min;
}

s16 TObjChara::get_actor_attack_params_atp_min() {
    return this->attack_params->get_atp_min();
}

#pragma push
#pragma scheduling off
#pragma scheduling on
#pragma scheduling off

void obj_copyVec2_0(StatStatusReceipt *d, StatStatusReceipt *s) {
    d->kind = s->kind;
    d->power = s->power;
}

s32 TObjChara::obj_isState3_324() {
    return this->control_state == CONTROL_STATE_LOCAL_NPC;
}

s16 TObjChara::get_special_kind() {
    return this->special_kind;
}

s16 TObjChara::get_special_power() {
    return this->special_power;
}

s32 TObjChara::has_target_attribute(u32 mask) {
    return (u8)((this->target_attribute_mask & mask) != 0);
}

s16 TObjChara::get_actor_hp() {
    return this->hp;
}

s16 TObjChara::get_tpmax() {
    return this->tpmax;
}

int TObjChara::obj_getPtr2B0_1C() {
    return this->stat_block->exp;
}

s32 TObjChara::get_actor_meseta() {
    return this->stat_block->meseta;
}

s16 TObjChara::get_actor_tp() {
    return this->tp;
}

s32 TObjChara::obj_isState2_324() {
    return this->control_state == CONTROL_STATE_REMOTE;
}

#pragma pop
#pragma push
#pragma scheduling off
#pragma scheduling on

void TObjChara::clear_attack_credit_slot(s32 index) {
    attack_credit_slots[index] = 0xFFFF;
}

#pragma pop
#pragma push
#pragma scheduling off

u16 TObjChara::get_attack_credit_slot(s32 index) {
    return attack_credit_slots[index];
}

void TObjChara::set_attack_credit_slot(s32 index, u16 id) {
    attack_credit_slots[index] = id;
}

s32 TObjChara::get_status_effect_type(s32 i) {
    return this->status_effects[i].type;
}

#pragma pop

void StatusEffect::clear() {
    this->type = 0;
    this->amount = 0.0f;
    this->timer = 0;
}

s16 TObjChara::get_base_evp() {
    return (this->base_evp);
}

f32 TObjChara::get_status_effect_amount(s32 i) {
    return this->status_effects[i].amount;
}

void TObjChara::adjust_evp(int amount) {
    this->evp = (this->evp + amount);
}

s16 TObjChara::get_base_atp() {
    return this->base_atp;
}

void TObjChara::adjust_atp(int amount) {
    this->atp = (this->atp + amount);
}

s16 TObjChara::get_base_atp_range() {
    return this->base_atp_range;
}

void TObjChara::adjust_atp_range(int amount) {
    this->atp_range = (this->atp_range + amount);
}

s16 TObjChara::get_base_dfp() {
    return this->base_dfp;
}

void TObjChara::adjust_dfp(int amount) {
    this->dfp = (this->dfp + amount);
}

s16 TObjChara::get_eth() {
    return this->element_resist[ELEMENT_THUNDER];
}

s16 TObjChara::get_eic() {
    return this->element_resist[ELEMENT_ICE];
}

#pragma push
#pragma scheduling off

s32 TObjChara::is_locally_controlled() {
    return (u8)(this->control_state == CONTROL_STATE_LOCAL);
}

Vec *VecCopy(Vec *dst, const Vec *src) {
    dst->x = src->x;
    dst->y = src->y;
    dst->z = src->z;
    return dst;
}

#pragma pop

void TObjChara::get_pos(Vec *out) {
    VecCopy(out, &this->body_center);
}

#pragma push
#pragma opt_common_subs off

TObjChara::TObjChara(TObject *parent) : TObjMotion(parent) {
    s32 i;
    s32 j;
    this->ground_cache = &this->ground_candidates;
    this->mode = 0;
    reset_motion_fields();
    this->stat_block = NULL;
    this->target = NULL;
    this->controller_input = NULL;
    this->attack_params = NULL;
    this->param_block = NULL;
    this->tp_bonus = 0;
    this->hp_bonus = 0;
    this->tp = 0;
    this->hp = 0;
    this->tpmax = 0;
    this->hpmax = 0;
    this->kill_count = 0;
    this->atp = 0;
    this->base_atp = 0;
    this->atp_range = 0;
    this->base_atp_range = 0;
    this->evp = 0;
    this->base_evp = 0;
    this->dfp = 0;
    this->base_dfp = 0;
    this->lck = 0;
    this->ata = 0;
    this->unused = 0;
    this->element_attack[ELEMENT_LIGHT] = 0;
    this->element_attack[ELEMENT_DARK] = 0;
    this->element_attack[ELEMENT_ICE] = 0;
    this->element_attack[ELEMENT_THUNDER] = 0;
    this->element_attack[ELEMENT_FIRE] = 0;
    this->element_resist[ELEMENT_LIGHT] = 0;
    this->element_resist[ELEMENT_DARK] = 0;
    this->element_resist[ELEMENT_ICE] = 0;
    this->element_resist[ELEMENT_THUNDER] = 0;
    this->element_resist[ELEMENT_FIRE] = 0;
    this->rng.set_seed(this->entity_id);
    this->target_attribute_mask = 0;
    this->add_target_attributes(0);
    this->control_state = CONTROL_STATE_NONE;
    this->owner_entity_id = NO_ENTITY_ID;
    for (i = 0; i < ARRAY_COUNT(attack_attributes); i++) {
        attack_attributes[i].area = WEAPON_ATTRIBUTE_NONE;
        attack_attributes[i].percent = 0;
    }
    for (j = 0; j < ARRAY_COUNT(this->status_effects); j++) {
        this->status_effects[j].clear();
    }
    special_kind = WEAPON_SPECIAL_NONE;
    special_power = 0;
    local_attacker_id = NO_ENTITY_ID;
    TObjPlayer::clear_s16_arrays(this);
    this->low_game_flags = 0;
    obj_setField96_1(this);
    clear_immunity_flags();
}

#pragma pop

TObjChara::~TObjChara() {}

void TObjChara::reset_motion_fields() {
    pad_104.x = pad_104.y = pad_104.z = 0.0f;
    move_origin.x = move_origin.y = move_origin.z = 0.0f;
    move_destination.x = move_destination.y = move_destination.z = 0.0f;
    this->ground_normal.x = this->ground_normal.z = 0.0f;
    ground_normal.y = 1.0f;
    this->move_timer = 0;
    this->frame_timer = 0.0f;
    this->attacker_id = NO_ENTITY_ID;
    this->hit_flags = 0;
    this->phase = prev_mode = 0;
    this->mode_mask = 0;
    body_center.x = body_center.y = body_center.z = velocity.x = velocity.y = velocity.z = 0.0f;
}

Vec *TObjChara::get_center() {
    return &body_center;
}

CsnHit *TObjChara::update_actor_ground_y() {
    Vec stack;
    f32 base_y;
    CsnHit *hit;
    player_stats *stats;
    stack.x = position.x;
    stats = this->stat_block;
    base_y = position.y;
    stack.y = base_y + stats->proportions;
    stack.z = position.z;
    hit = csnVectorUnder(&stack, ground_candidates.groups, 0x15);
    if (hit == NULL) {
        return NULL;
    }
    position.y = hit->contact->point.y;
    return hit;
}

CsnHit *TObjChara::update_actor_ground_y_at(Vec *pos) {
    Vec stack;
    f32 y;
    CsnHit *hit;
    player_stats *stat_block;
    stack.x = pos->x;
    stat_block = this->stat_block;
    y = pos->y;
    stack.y = y + stat_block->proportions;
    stack.z = pos->z;
    hit = csnVectorUnder(&stack, ground_candidates.groups, 0x15);
    if (hit == NULL) {
        return NULL;
    }
    position.y = hit->contact->point.y;
    return hit;
}

void TObjChara::calc_attach_pos() {
    if (this->stat_block != NULL) {
        this->body_center.x = (f32)this->position.x;
        this->body_center.y = (f32)__fmadds(0.5f, this->stat_block->proportions, this->position.y);
        this->body_center.z = (f32)this->position.z;
        return;
    }
    VecCopy(&this->body_center, &this->position);
}

s32 TObjChara::recalc_combat_stats(player_stats *base_stats, AttackParams *attack_stats,
                                   ActorParamBlock *resistance_stats, f32 xscale, f32 yscale) {
    if (base_stats != NULL) {
        this->stat_block = base_stats;
        this->hpmax =
            (s16)__fmadds(xscale, (f32)(this->stat_block->stats.hp + this->stat_block->level), (f32)this->hp_bonus);
        this->hp = this->hpmax;
        if (this->has_target_attribute(TARGET_ATTRIBUTE_MACHINE)) {
            this->tpmax = 0;
            this->tp = 0;
        } else {
            this->tpmax = (s16)__fmadds(yscale, (f32)(this->stat_block->stats.mst + this->stat_block->level),
                                        (f32)this->tp_bonus);
            this->tp = this->tpmax;
        }
    } else if (this->stat_block != NULL) {
        this->hpmax =
            (s16)__fmadds(xscale, (f32)(this->stat_block->stats.hp + this->stat_block->level), (f32)this->hp_bonus);
        if (this->has_target_attribute(TARGET_ATTRIBUTE_MACHINE)) {
            this->tpmax = 0;
            this->tp = 0;
        } else {
            this->tpmax = (s16)__fmadds(yscale, (f32)(this->stat_block->stats.mst + this->stat_block->level),
                                        (f32)this->tp_bonus);
        }
    } else {
        return 0;
    }
    if (attack_stats != NULL) {
        this->attack_params = attack_stats;
    } else if (this->attack_params == NULL) {
        return 0;
    }
    if (resistance_stats != NULL) {
        this->param_block = resistance_stats;
    } else if (this->param_block == NULL) {
        return 0;
    }
    this->base_atp = this->atp = this->stat_block->stats.atp;
    this->base_atp_range = this->atp_range = this->get_stats_atp_max() - this->get_actor_attack_params_atp_min();
    this->base_evp = this->evp = this->stat_block->stats.evp + this->param_block->values[0];
    this->base_dfp = this->dfp = this->stat_block->stats.dfp + this->param_block->value_1c;
    this->ata = (s16)(0.1f * (f32)(this->stat_block->stats.ata + get_attack_params_ata()));
    this->lck = this->stat_block->stats.lck;
    this->element_resist[ELEMENT_FIRE] = this->param_block->values[1];
    this->element_resist[ELEMENT_THUNDER] = this->param_block->values[3];
    this->element_resist[ELEMENT_ICE] = this->param_block->values[2];
    this->element_resist[ELEMENT_LIGHT] = this->param_block->values[4];
    this->element_resist[ELEMENT_DARK] = this->param_block->values[5];
    this->adjust_atp((f32)this->get_base_atp() * this->get_status_effect_amount(STATUS_SLOT_ATTACK));
    this->adjust_atp_range((f32)this->get_base_atp_range() * this->get_status_effect_amount(STATUS_SLOT_ATTACK));
    this->adjust_dfp((f32)this->get_base_dfp() * this->get_status_effect_amount(STATUS_SLOT_DEFENSE));
    return 1;
}

s32 TObjChara::set_motion_params(player_stats *base_stats) {
    if (base_stats != NULL) {
        this->stat_block = base_stats;
        this->hpmax = this->stat_block->stats.hp + this->stat_block->level + this->hp_bonus;
        this->tpmax = this->stat_block->stats.mst + this->stat_block->level + this->tp_bonus;
        this->hp = this->hpmax;
        this->tp = this->tpmax;
    } else if (this->stat_block != NULL) {
        this->hpmax = this->stat_block->stats.hp + this->stat_block->level + this->hp_bonus;
        this->tpmax = this->stat_block->stats.mst + this->stat_block->level + this->tp_bonus;
    } else {
        return 0;
    }
    this->base_atp = this->atp = this->stat_block->stats.atp;
    this->base_atp_range = this->atp_range = 0;
    this->base_evp = this->evp = this->stat_block->stats.evp;
    this->base_dfp = this->dfp = this->stat_block->stats.dfp;
    this->ata = (s16)(0.1f * (f32)this->stat_block->stats.ata);
    this->lck = this->stat_block->stats.lck;
    this->element_attack[ELEMENT_DARK] = 0;
    this->element_attack[ELEMENT_LIGHT] = 0;
    this->element_attack[ELEMENT_ICE] = 0;
    this->element_attack[ELEMENT_THUNDER] = 0;
    this->element_attack[ELEMENT_FIRE] = 0;
    this->element_resist[ELEMENT_DARK] = 0;
    this->element_resist[ELEMENT_LIGHT] = 0;
    this->element_resist[ELEMENT_ICE] = 0;
    this->element_resist[ELEMENT_THUNDER] = 0;
    this->element_resist[ELEMENT_FIRE] = 0;
    return 1;
}

f32 TObjPlayer::calc_distance_to_client(const TObjBase *actor, u16 client, Vec *delta) {
    Vec direction;
    f32 distance = 1.0e8f;
    if (client < FIRST_ENEMY_ID) {
        TObjPlayer *player = get_player_by_client_id(client);
        if (player != NULL && !(player->actorFlags & ACTOR_FLAG_DEAD)) {
            if (player->get_floor() == get_current_floor()) {
                distance = calc_xz_distance_sq(actor, player, &direction);
                if (delta != NULL) {
                    VecCopy(delta, &direction);
                }
            }
        }
    }
    return distance;
}

f32 calc_xz_distance_sq(const TObjBase *actor, const TObjBase *target, Vec *offset) {
    Vec diff;
    f32 distance;
    if (target != NULL) {
        VecCopy(&diff, &target->position);
        subtract_vector(&diff, &actor->position);
        diff.y = 0.01f;
        distance = (diff.x * diff.x) + (diff.z * diff.z);
        if (offset != NULL) {
            VecCopy(offset, &diff);
        }
    } else {
        distance = 1.0e8f;
    }
    return distance;
}

s32 TObjEnemy::enemy_turn_toward_dest(s32 turn) {
    Vec d;
    s32 a;
    VecCopy(&d, &this->move_destination);
    subtract_vector(&d, &this->position);
    a = (s32)(angle_units_per_radian * atan2_float(d.x, d.z));
    this->rotation.y = approach_angle_limited(this->rotation.y, a, turn);
    return angle_difference_abs(this->rotation.y, a);
}

s32 TObjEnemy::turn_toward_direction(s32 max_step, Vec *direction) {
    s32 target_angle;

    target_angle = (s32)(angle_units_per_radian * atan2_float(direction->x, direction->z));
    this->rotation.y = approach_angle_limited(this->rotation.y, target_angle, max_step);
    return angle_difference_abs(this->rotation.y, target_angle);
}

void enemy_turn_half_toward_dest(TObjChara *chara) {
    Vec d;
    s32 a;
    VecCopy(&d, &chara->move_destination);
    subtract_vector(&d, &chara->position);
    a = (s32)(angle_units_per_radian * atan2_float(d.x, d.z));
    chara->rotation.y = lerp_angle_half(chara->rotation.y, a);
    angle_difference_abs(chara->rotation.y, a);
}

s32 copy_position_if_valid(TObjChara *chara, Vec pos) {
    if (project_actor_to_ground(chara, &pos, 0) != 0) {
        VecCopy(&chara->move_origin, &chara->position);
        return 1;
    }
    return 0;
}

s32 check_path_obstructed(TObjChara *chara, Vec *target) {
    Vec d;
    s32 a;
    VecCopy(&d, target);
    subtract_vector(&d, &chara->body_center);
    if (90000.0f < (d.x * d.x) + (d.z * d.z)) {
        a = (s32)(angle_units_per_radian * atan2_float(d.x, d.z));
        d.y = d.x = 0.0f;
        d.z = 300.0f;
        push_matrix_from(identity_matrix);
        rotate_matrix_y(0, a);
        rotate_vector_by_matrix(0, &d, &d);
        pop_matrix();
        vec3_add_to(&d, &chara->body_center);
    } else {
        VecCopy(&d, target);
    }
    if (csnLookAt(&chara->body_center, &d) != 0) {
        return 1;
    }
    return 0;
}

s32 select_enemy_destination(TObjChara *chara, Vec dest, s32 flags) {
    Vec d;
    s32 a;
    if (project_actor_to_ground(chara, &dest, 0) != 0) {
        VecCopy(&d, &dest);
        if (!(flags & 1)) {
            d.y = chara->body_center.y;
        } else {
            d.y += chara->body_center.y - chara->position.y;
        }
        if (chara->bodies != NULL) {
            subtract_vector(&d, &chara->body_center);
            a = (s32)(angle_units_per_radian * atan2_float(d.x, d.z));
            scratch_vec.x = scratch_vec.y = 0.0f;
            scratch_vec.z = chara->bodies->radius;
            push_matrix_from(identity_matrix);
            rotate_matrix_y(0, a);
            rotate_vector_by_matrix(0, &scratch_vec, &scratch_vec);
            pop_matrix();
            vec3_add_to(&d, &scratch_vec);
            vec3_add_to(&d, &chara->body_center);
        }
        if (!(flags & 2) && check_path_obstructed(chara, &d) != 0) {
            return 0;
        }
        if (!(flags & 4) && csnVector(&chara->body_center, &d, -1) != 0) {
            return 0;
        }
        VecCopy(&chara->move_destination, &dest);
        return 1;
    }
    return 0;
}

s32 select_destination_away_from(TObjChara *chara, Vec point) {
    Vec d;
    VecCopy(&d, &point);
    subtract_vector(&d, &chara->body_center);
    push_matrix_from(identity_matrix);
    rotate_matrix_y(0, ANGLE_DEGREES(180));
    rotate_vector_by_matrix(0, &d, &d);
    pop_matrix();
    if ((1e-05f) < vec_squared_length(&d)) {
        normalize_vector(&d);
        vec3_add_to(&d, &chara->body_center);
        return select_enemy_destination(chara, d, 1);
    }
    return 0;
}

void calc_velocity_toward_destination(TObjChara *chara, Vec from, Vec to, f32 speed) {
    Vec d;
    s32 a;
    VecCopy(&d, &to);
    subtract_vector(&d, &from);
    if (d.x * d.x + d.z * d.z < (1e-05f)) {
        chara->velocity.z = 0.0f;
        chara->velocity.x = 0.0f;
    } else {
        a = (s32)(angle_units_per_radian * atan2_float(d.x, d.z));
        d.z = speed;
        d.x = d.y = 0.0f;
        push_matrix_from(identity_matrix);
        rotate_matrix_y(0, a);
        rotate_vector_by_matrix(0, &d, &d);
        pop_matrix();
        chara->velocity.x = d.x;
        chara->velocity.z = d.z;
    }
}

void enemy_set_heading_velocity(f32 speed, TObjEnemy *enemy, s32 heading) {
    Vec stack;
    stack.z = speed;
    stack.y = 0.0f;
    stack.x = 0.0f;
    push_matrix_from(identity_matrix);
    rotate_matrix_y(0, heading);
    rotate_vector_by_matrix(0, &stack, &stack);
    pop_matrix();
    enemy->velocity.x = stack.x;
    enemy->velocity.z = stack.z;
}

#pragma push
#pragma opt_common_subs off

void move_with_wall_slide(TObjChara *actor) {
    Vec next;
    Vec direction;
    Vec tangent;
    CsnHit *hit;
    CsnContact *contact;
    f32 speed;
    f32 tangent_x;
    f32 velocity_x_squared;
    f32 velocity_z_squared;

    VecCopy(&actor->prev_position, &actor->position);
    VecCopy(&next, &actor->body_center);
    vec3_add_to(&next, &actor->velocity);
    VecCopy(&direction, &actor->velocity);
    normalize_vector_xz(&direction);
    next.x = __fmadds(5.0f, direction.x, next.x);
    next.z = __fmadds(5.0f, direction.z, next.z);
    hit = csnVector(&actor->body_center, &next, 0x8FE0);
    if (hit != NULL) {
        contact = hit->contact;
        tangent.x = contact->normal.z;
        tangent.z = -contact->normal.x;
        normalize_vector_xz(&tangent);
        velocity_x_squared = actor->velocity.x * actor->velocity.x;
        velocity_z_squared = actor->velocity.z * actor->velocity.z;
        speed = newton_sqrtf(velocity_x_squared + velocity_z_squared);
        if (__fmadds(actor->velocity.x, (tangent_x = tangent.x), actor->velocity.z * tangent.z) >= 0.0f) {
            actor->velocity.x = tangent_x * speed;
            actor->velocity.z = tangent.z * speed;
        } else {
            actor->velocity.x = -tangent_x * speed;
            actor->velocity.z = -tangent.z * speed;
        }
        VecCopy(&next, &actor->body_center);
        vec3_add_to(&next, &actor->velocity);
        VecCopy(&direction, &actor->velocity);
        normalize_vector_xz(&direction);
        next.x = __fmadds(5.0f, direction.x, next.x);
        next.z = __fmadds(5.0f, direction.z, next.z);
        if (csnVector(&actor->body_center, &next, 0x8FE0) != NULL) {
            return;
        }
    }
    VecCopy(&next, &actor->body_center);
    vec3_add_to(&next, &actor->velocity);
    next.y += 10.0f;
    if (csnVecterUnder(&next, 0xE0) == NULL && project_actor_to_ground(actor, &next, NULL) != 0) {
        VecCopy(&actor->position, &next);
    }
}

#pragma pop

f32 update_enemy_wander_move(TObjEnemy *enemy, Vec dest, s32 flags, f32 speed) {
    if (enemy->is_actor_cadence_frame(30)) {
        if (select_enemy_destination(enemy, dest, flags) != 0) {
            copy_position_if_valid(enemy, enemy->body_center);
        }
    }
    calc_velocity_toward_destination(enemy, enemy->move_origin, enemy->move_destination, speed);
    move_with_wall_slide(enemy);
    return horizontal_distance_squared(&dest, &enemy->position);
}

f32 TObjEnemy::enemy_wander_home(f32 speed, f32 range_x, f32 range_z, s32 turn) {
    Vec v;
    f32 dist_sq;
    s32 ang;
    dist_sq = horizontal_distance_squared(&this->body_center, &this->move_destination);
    if ((dist_sq < (speed * speed)) || this->is_actor_cadence_frame(150)) {
        v.x = v.y = 0.0f;
        v.z = 1.0f;
        ang = (s32)(DEGREES_TO_ANGLE * (360.0f * this->random_ratio()));
        push_matrix_from(identity_matrix);
        rotate_matrix_y(0, ang);
        rotate_vector_by_matrix(0, &v, &v);
        pop_matrix();
        v.x *= range_x;
        v.z *= range_z;
        vec3_add_to(&v, &this->home_position);
        select_enemy_destination(this, v, 1);
        this->velocity.x = this->velocity.z = 0.0f;
        this->move_timer = 0;
    } else {
        this->enemy_turn_toward_dest(turn);
        enemy_set_heading_velocity(speed, this, this->rotation.y);
        move_with_wall_slide(this);
        dist_sq = horizontal_distance_squared(&this->move_destination, &this->body_center);
        this->move_timer = this->move_timer + 1;
    }
    return dist_sq;
}

f32 enemy_backstep_from_point(TObjEnemy *enemy, Vec point, f32 speed) {
    if (select_destination_away_from(enemy, point) != 0) {
        copy_position_if_valid(enemy, enemy->body_center);
        calc_velocity_toward_destination(enemy, enemy->move_origin, enemy->move_destination, speed);
        move_with_wall_slide(enemy);
        return horizontal_distance_squared(&point, &enemy->position);
    }
    return 0.0f;
}

f32 enemy_pursue_point(TObjEnemy *enemy, s32 turn_speed, Vec point, f32 speed, f32 step) {
    f32 d0;
    f32 d1;
    f32 d2;
    s32 a;
    Vec d;
    d0 = horizontal_distance_squared(&enemy->body_center, &enemy->move_origin);
    d1 = horizontal_distance_squared(&enemy->move_origin, &enemy->move_destination);
    d2 = horizontal_distance_squared(&enemy->body_center, &enemy->move_destination);
    if (step * step <= d0 || d1 < (1e-05f) || d2 < (1e-05f) || enemy->is_actor_cadence_frame(150)) {
        VecCopy(&d, &point);
        subtract_vector(&d, &enemy->body_center);
        a = (s32)(angle_units_per_radian * atan2_float(d.x, d.z));
        d.z = step;
        d.x = d.y = 0.0f;
        push_matrix_from(identity_matrix);
        rotate_matrix_y(0, a);
        rotate_vector_by_matrix(0, &d, &d);
        pop_matrix();
        vec3_add_to(&d, &enemy->body_center);
        if (select_enemy_destination(enemy, d, 1) != 0) {
            copy_position_if_valid(enemy, enemy->body_center);
        }
    }
    enemy->enemy_turn_toward_dest(turn_speed);
    enemy_set_heading_velocity(speed, enemy, enemy->rotation.y);
    move_with_wall_slide(enemy);
    return horizontal_distance_squared(&point, &enemy->body_center);
}

f32 step_toward_destination(TObjChara *chara, Vec dest, f32 speed) {
    VecCopy(&chara->move_destination, &dest);
    VecCopy(&chara->move_origin, &chara->body_center);
    calc_velocity_toward_destination(chara, chara->move_origin, chara->move_destination, speed);
    chara->position.x += chara->velocity.x;
    chara->position.z += chara->velocity.z;
    return horizontal_distance_squared(&dest, &chara->position);
}

f32 enemy_move_toward(TObjEnemy *enemy, s32 turn_speed, Vec dest, s32 flags, f32 speed) {
    if (horizontal_distance_squared(&enemy->move_destination, &enemy->position) < (1e-05f) ||
        enemy->is_actor_cadence_frame(30)) {
        if (select_enemy_destination(enemy, dest, flags) != 0) {
            copy_position_if_valid(enemy, enemy->body_center);
        }
    }
    enemy->enemy_turn_toward_dest(turn_speed);
    enemy_set_heading_velocity(speed, enemy, enemy->rotation.y);
    move_with_wall_slide(enemy);
    return horizontal_distance_squared(&dest, &enemy->position);
}

s32 TObjChara::is_target_in_attack_range() {
    Vec v;
    Vec base;
    Vec out;
    TObjChara *t;
    s32 i;
    s32 ang;
    f32 range;
    f32 dist;
    f32 prod;
    if (target != NULL && attack_params != NULL && target->all_parents_unqueued_for_destruction() &&
        find_entity_by_id(target->get_entity_id()) != NULL) {
        t = target;
        if (!(t->actorFlags & ACTOR_FLAG_DEAD)) {
            if (t->bodies != NULL) {
                VecCopy(&base, &t->position);
                for (i = 0; i < target->body_count; i++) {
                    if (!(target->bodies[i].flags & COLLISION_BODY_INVULNERABLE)) {
                        VecCopy(&v, &target->bodies[i].offset);
                        push_matrix_from(identity_matrix);
                        rotate_matrix_y(0, target->rotation.y);
                        rotate_vector_by_matrix(0, &v, &v);
                        pop_matrix();
                        vec3_add_to(&v, &base);
                        subtract_vector(&v, &position);
                        dist = v.x * v.x + v.z * v.z;
                        range = (target->bodies[i].radius + get_attack_range()) *
                                (target->bodies[i].radius + get_attack_range());
                        ang = ((s32)angle_difference_abs(this->rotation.y,
                                                         (s32)(angle_units_per_radian * atan2_float(v.x, v.z))));
                        if (dist < range && ang < get_attack_angle()) {
                            return 1;
                        }
                    }
                }
            } else {
                dist = calc_xz_distance_sq(this, t, &out);
                ang = ((s32)angle_difference_abs(this->rotation.y,
                                                 (s32)(angle_units_per_radian * atan2_float(out.x, out.z))));
                if (target->bodies != NULL) {
                    prod =
                        (target->bodies->radius + get_attack_range()) * (target->bodies->radius + get_attack_range());
                } else {
                    prod = get_attack_range() * get_attack_range();
                }
                if (dist <= prod && ang <= get_attack_angle()) {
                    return 1;
                }
            }
        } else {
            target = NULL;
        }
    }
    return 0;
}

s32 TObjChara::update_evp_status() {
    if (this->test_actor_flags(ACTOR_FLAG_STATUS_CLEANSE)) {
        this->clear_harmful_statuses();
        return 1;
    }
    if (this->obj_isState2_324()) {
        if (!this->test_actor_flags(ACTOR_STATUS_SLOT0_MASK)) {
            switch (this->get_status_effect_type(STATUS_SLOT_AILMENT_A)) {
            case ATTACK_KIND_PARALYSIS:
                adjust_evp((s32)(this->get_base_evp() * -this->get_status_effect_amount(STATUS_SLOT_AILMENT_A)));
                break;
            }
            this->status_effects[STATUS_SLOT_AILMENT_A].clear();
        }
        if (!this->test_actor_flags(ACTOR_STATUS_SLOT1_MASK)) {
            switch (this->get_status_effect_type(STATUS_SLOT_AILMENT_B)) {
            case ATTACK_KIND_ICE:
            case ATTACK_KIND_THUNDER:
                adjust_evp((s32)(this->get_base_evp() * -this->get_status_effect_amount(STATUS_SLOT_AILMENT_B)));
                break;
            }
            this->status_effects[STATUS_SLOT_AILMENT_B].clear();
        }
    }
    return 0;
}

s32 TObjChara::update_poison_status() {
    s32 dmg;

    if (this->test_actor_flags(ACTOR_STATUS_POISON)) {
        if ((this->add_status_effect_timer(STATUS_SLOT_AILMENT_A, 1) % 45) == 0) {
            this->spawn_poison_effect(1);
            this->set_status_effect_timer(STATUS_SLOT_AILMENT_A, 0);
            dmg = (s32)(0.006666667f * (f32)get_actor_hp());
            if ((s16)dmg < 1) {
                dmg = 1;
            }
            dmg += poison_damage_bonus_by_difficulty[game_difficulty_selection];
            subtract_actor_hp(this, dmg);
            if (this->clamp_hp() <= 0) {
                if (!this->test_actor_flags(ACTOR_FLAG_DEAD)) {
                    set_hp_clamped(1);
                }
                return 0;
            }
        }
        return 1;
    }
    return 0;
}

s32 TObjChara::update_action_hold_status() {
    f32 evp_scale;
    s32 timer_left;

    if (this->test_actor_flags(ACTOR_FLAG_ACTION_HOLD) && ((u16)this->entity_id >= FIRST_ENEMY_ID)) {
        if (this->add_status_effect_timer(STATUS_SLOT_ACTION_HOLD, -1) <= 0) {
            this->status_effects[STATUS_SLOT_ACTION_HOLD].clear();
            this->clear_actor_flags(ACTOR_FLAG_ACTION_HOLD);
        }
        return 1;
    }
    if (this->test_actor_flags(ACTOR_STATUS_PARALYSIS)) {
        timer_left = this->add_status_effect_timer(STATUS_SLOT_AILMENT_A, -1);
        if ((u16)this->entity_id < FIRST_ENEMY_ID) {
            if (timer_left <= 0) {
                this->spawn_paralysis_feedback_effect(1);
                this->set_status_effect_timer(STATUS_SLOT_AILMENT_A, 45);
            }
            return 1;
        }
        if (timer_left > 0) {
            this->clear_actor_flags(ACTOR_STATUS_SLOT0_MASK);
            set_actor_flags(ACTOR_STATUS_PARALYSIS);
            if ((timer_left % 45) == 0) {
                this->spawn_paralysis_feedback_effect(1);
            }
            return 1;
        }
        this->clear_actor_flags(ACTOR_STATUS_SLOT0_MASK);
        low_game_flags = actorFlags & ACTOR_STATUS_AILMENT_MASK;
        evp_scale = -this->get_status_effect_amount(STATUS_SLOT_AILMENT_A);
        {
            f32 v = this->get_base_evp();
            v *= evp_scale;
            this->adjust_evp((s32)v);
        }
        this->status_effects[STATUS_SLOT_AILMENT_A].clear();
    }
    return 0;
}

s32 TObjChara::update_slow_status() {
    s32 remaining;

    if (this->test_actor_flags(ACTOR_STATUS_SLOW) && ((u16)this->entity_id < FIRST_ENEMY_ID)) {
        remaining = this->add_status_effect_timer(STATUS_SLOT_AILMENT_B, -1);
        if (remaining > 0) {
            if ((remaining % 45) == 0) {
                this->spawn_slow_effect(1);
            }
            return 1;
        }
        this->clear_actor_flags(ACTOR_STATUS_SLOT1_MASK);
        low_game_flags = actorFlags & ACTOR_STATUS_AILMENT_MASK;
        this->status_effects[STATUS_SLOT_AILMENT_B].clear();
    }
    return 0;
}

s32 TObjChara::update_flag30_timer() {
    s32 remaining;

    if (this->test_actor_flags(ACTOR_STATUS_CONFUSE)) {
        remaining = this->add_status_effect_timer(STATUS_SLOT_AILMENT_B, -1);
        if (remaining > 0) {
            this->clear_actor_flags(ACTOR_STATUS_SLOT1_MASK);
            set_actor_flags(ACTOR_STATUS_CONFUSE);
            if ((remaining % 45) == 0) {
                this->spawn_confusion_feedback_effect(1);
            }
            return 1;
        }
        this->clear_actor_flags(ACTOR_STATUS_SLOT1_MASK);
        low_game_flags = actorFlags & ACTOR_STATUS_AILMENT_MASK;
        this->status_effects[STATUS_SLOT_AILMENT_B].clear();
    }
    return 0;
}

s32 TObjChara::update_movement_status() {
    f32 evp_scale;
    f32 fv;
    s32 remaining;

    if (this->test_actor_flags(ACTOR_STATUS_FREEZE)) {
        remaining = this->add_status_effect_timer(STATUS_SLOT_AILMENT_B, -1);
        if (remaining > 0) {
            this->clear_actor_flags(ACTOR_STATUS_SLOT1_MASK);
            set_actor_flags(ACTOR_STATUS_FREEZE);
            if ((remaining % 45) == 0) {
                play_sound_effect(0xB20F, &position, 0, 0);
            }
            return 1;
        }
        this->clear_actor_flags(ACTOR_STATUS_SLOT1_MASK);
        low_game_flags = actorFlags & ACTOR_STATUS_AILMENT_MASK;
        evp_scale = -this->get_status_effect_amount(STATUS_SLOT_AILMENT_B);
        fv = (f32)this->get_base_evp();
        this->adjust_evp((s32)(fv * evp_scale));
        this->status_effects[STATUS_SLOT_AILMENT_B].clear();
    }
    return 0;
}

s32 TObjChara::update_shock_clock() {
    f32 evp_scale;
    f32 fv;
    s32 remaining;
    if (this->test_actor_flags(ACTOR_STATUS_SHOCK)) {
        remaining = this->add_status_effect_timer(STATUS_SLOT_AILMENT_B, -1);
        if (remaining > 0) {
            this->clear_actor_flags(ACTOR_STATUS_SLOT1_MASK);
            set_actor_flags(ACTOR_STATUS_SHOCK);
            if ((remaining % 45) == 0) {
                this->play_shock_feedback(1);
            }
            return 1;
        }
        this->clear_actor_flags(ACTOR_STATUS_SLOT1_MASK);
        low_game_flags = actorFlags & ACTOR_STATUS_AILMENT_MASK;
        if ((u16)this->entity_id >= FIRST_ENEMY_ID) {
            evp_scale = -this->get_status_effect_amount(STATUS_SLOT_AILMENT_B);
            fv = (f32)this->get_base_evp();
            this->adjust_evp((s32)(fv * evp_scale));
        }
        this->status_effects[STATUS_SLOT_AILMENT_B].clear();
    }
    return 0;
}

s32 TObjChara::update_attack_stat_status() {
    s32 remaining;

    if (this->get_status_effect_timer(STATUS_SLOT_ATTACK) > 0) {
        remaining = this->add_status_effect_timer(STATUS_SLOT_ATTACK, -1);
        if (remaining > 0) {
            if (((remaining % 45) == 0) && !this->test_actor_flags(ACTOR_FLAG_HIDDEN)) {
                switch (this->get_status_effect_type(STATUS_SLOT_ATTACK)) {
                case ATTACK_KIND_DEBAND:
                    break;
                case ATTACK_KIND_SHIFTA:
                    this->apply_switch_attack();
                    if (!this->test_actor_flags(ACTOR_FLAG_PLAYER) || this->is_locally_controlled()) {
                        play_sound_effect(0x4002462A, &position, 0, 0);
                    }
                    break;
                case ATTACK_KIND_JELLEN:
                    this->enemy_spawn_jellen_effect();
                    if (!this->test_actor_flags(ACTOR_FLAG_PLAYER) || this->is_locally_controlled()) {
                        play_sound_effect(0x4002442B, &position, 0, 0);
                    }
                    break;
                }
                new TActorLight(0.1f, (NJS_ARGB *)player_attack_stat_status_light_colors, (Vec *)status_light_desired,
                                45, this, tl_07);
            }
            return 1;
        }
        this->adjust_atp((s32)((f32)this->get_base_atp() * -this->get_status_effect_amount(STATUS_SLOT_ATTACK)));
        this->adjust_atp_range(
            (s32)((f32)this->get_base_atp_range() * -this->get_status_effect_amount(STATUS_SLOT_ATTACK)));
        this->status_effects[STATUS_SLOT_ATTACK].clear();
    } else if (this->obj_isState2_324()) {
        this->adjust_atp((s32)((f32)this->get_base_atp() * -this->get_status_effect_amount(STATUS_SLOT_ATTACK)));
        this->adjust_atp_range(
            (s32)((f32)this->get_base_atp_range() * -this->get_status_effect_amount(STATUS_SLOT_ATTACK)));
        this->status_effects[STATUS_SLOT_ATTACK].clear();
    }
    return 0;
}

s32 TObjChara::update_defense_stat_status() {
    s32 remaining;

    if (this->get_status_effect_timer(STATUS_SLOT_DEFENSE) > 0) {
        remaining = this->add_status_effect_timer(STATUS_SLOT_DEFENSE, -1);
        if (remaining > 0) {
            if (((remaining % 45) == 0) && !this->test_actor_flags(ACTOR_FLAG_HIDDEN)) {
                switch (this->get_status_effect_type(STATUS_SLOT_DEFENSE)) {
                case ATTACK_KIND_JELLEN:
                    break;
                case ATTACK_KIND_DEBAND:
                    this->trigger_switch_attack();
                    if (!this->test_actor_flags(ACTOR_FLAG_PLAYER) || this->is_locally_controlled()) {
                        play_sound_effect(0x40022C2C, &position, 0, 0);
                    }
                    break;
                case ATTACK_KIND_ZALURE:
                    this->enemy_spawn_zalure_effect();
                    if (!this->test_actor_flags(ACTOR_FLAG_PLAYER) || this->is_locally_controlled()) {
                        play_sound_effect(0x4002362D, &position, 0, 0);
                    }
                    break;
                }
                new TActorLight(0.1f, (NJS_ARGB *)player_defense_stat_status_light_colors, (Vec *)status_light_desired,
                                45, this, tl_07);
            }
            return 1;
        }
        this->adjust_dfp((s32)((f32)this->get_base_dfp() * -this->get_status_effect_amount(STATUS_SLOT_DEFENSE)));
        this->status_effects[STATUS_SLOT_DEFENSE].clear();
    } else if (this->obj_isState2_324()) {
        this->adjust_dfp((s32)((f32)this->get_base_dfp() * -this->get_status_effect_amount(STATUS_SLOT_DEFENSE)));
        this->status_effects[STATUS_SLOT_DEFENSE].clear();
    }
    return 0;
}

s32 TObjChara::select_melee_contact_body(TObjChara *attacker, f32 factor) {
    s32 selected = -1;
    Vec point;
    s32 i;
    s32 diff;
    f32 dist2;
    f32 r2;
    f32 dist;
    f32 r;
    if (attacker != NULL) {
        if (bodies != NULL) {
            push_matrix();
            set_matrix_identity(0);
            translate_matrix(0, -attacker->position.x, -attacker->position.y, -attacker->position.z);
            post_translate_matrix(&position.x);
            rotate_matrix_y(0, rotation.y);
            for (i = 0; i < body_count; i++) {
                if (!(bodies[i].flags & COLLISION_BODY_INVULNERABLE)) {
                    VecCopy(&point, &bodies[i].offset);
                    matrix_mult_vec(NULL, &point, &point);
                }
                dist = point.x * point.x + point.z * point.z;
                r = (bodies[i].radius + attacker->get_attack_range()) *
                    (bodies[i].radius + attacker->get_attack_range());
                diff = angle_difference_abs(attacker->rotation.y,
                                            (s32)(angle_units_per_radian * atan2_float(point.x, point.z)));
                if (dist < r && diff < attacker->get_attack_angle()) {
                    selected = i;
                    break;
                }
            }
            pop_matrix();
            if (selected == -1) {
                return 0;
            }
        } else {
            VecCopy(&point, &position);
            subtract_vector(&point, &attacker->position);
            dist2 = point.x * point.x + point.z * point.z;
            r2 = attacker->get_attack_range() * attacker->get_attack_range();
            r2 = r2 * r2;
            diff = angle_difference_abs(attacker->rotation.y,
                                        (s32)(angle_units_per_radian * atan2_float(point.x, point.z)));
            if (r2 < dist2 || attacker->get_attack_angle() < diff) {
                return 0;
            }
        }
        if (try_start_action(attacker, selected, factor) != 0) {
            return 1;
        }
    }
    return 0;
}

s32 TObjChara::try_start_action(TObjChara *attacker, s32 collider, f32 accuracy) {
    if (roll_physical_accuracy(attacker, collider, accuracy) != 0) {
        return 1;
    }
    show_miss_for_collider(collider);
    return 0;
}

s32 TObjChara::roll_physical_accuracy(TObjChara *attacker, s32 collider, f32 accuracy) {
    f32 v;

    if (attacker == NULL) {
        return 0;
    }
    if (!this->test_actor_flags(ACTOR_FLAG_DEAD | ACTOR_FLAG_INVULNERABLE)) {
        v = 0.01f * __fmsubs(accuracy, (f32)((TObjPlayer *)attacker)->get_ata(), 0.2f * (f32)evp);
        if (0.0f < v && this->random_ratio() <= v) {
            bodies[collider].flags |= COLLISION_BODY_HIT;
            hit_flags |= 1;
            return 1;
        }
        actorFlags |= ACTOR_FLAG_ATTACK_MISSED;
    }
    return 0;
}

void TObjChara::show_miss_for_collider(s32 collider) {
    show_miss_popup(&bodies[collider].center);
}

void TObjChara::show_miss_popup(Vec *pos) {
    if (!this->test_actor_flags(ACTOR_FLAG_HIDDEN) && !this->is_locally_controlled() && pos != NULL) {
        if (TObjPlayer::get_player_count() == 0 || this->entity_id >= FIRST_ENEMY_ID) {
            TOCtrlDubchik::create_font(pos, 0xFFFF0000, 20, miss_label_text);
        }
    }
}

void TObjChara::try_apply_damage(const Vec *pos, s32 damage) {
    if (!this->test_actor_flags(ACTOR_FLAG_HIDDEN) && !this->is_locally_controlled() && (pos != NULL) &&
        ((s16)damage >= 0) && ((TObjPlayer::get_player_count() == 0) || ((u16)this->entity_id >= FIRST_ENEMY_ID))) {
        // CodeWarrior: the original moves pos into place before extending damage; a plain (s16) cast reverses that.
#ifdef __MWERKS__
        TObjEneEpsilonGuard::create_damage_font(pos, -1, 20, (s16)(s64)damage);
#else
        TObjEneEpsilonGuard::create_damage_font(pos, -1, 20, (s16)damage);
#endif
    }
}

void draw_hp_label(TObjChara *chara, Vec *pos, s32 delay, s16 value) {
    if (!chara->test_actor_flags(ACTOR_FLAG_HIDDEN) && !chara->is_locally_controlled() && (pos != NULL)) {
        create_font_small_task_default_color(pos, 0xFF00FF00, 20, delay, "HP", value);
    }
}

void show_tp_font(TObjChara *chara, Vec *pos, s32 delay, s16 value) {
    if (!chara->test_actor_flags(ACTOR_FLAG_HIDDEN) && !chara->is_locally_controlled() && (pos != NULL)) {
        create_font_small_task_default_color(pos, 0xFF00B2FF, 20, delay, "TP", value);
    }
}

void show_meseta_label(TObjChara *chara, Vec *pos, s32 delay, s16 value) {
    s32 size;
    if (!chara->test_actor_flags(ACTOR_FLAG_HIDDEN) && pos != NULL) {
        size = 20;
        if (chara->is_locally_controlled()) {
            size <<= 1;
        }
        create_font_small_task(pos, 0xFFFFFF00, size, delay, meseta_label_text, value, chara->get_entity_id());
    }
}

void display_exp_gain(TObjChara *chara, Vec *pos, s32 delay, s16 value) {
    if (!chara->test_actor_flags(ACTOR_FLAG_HIDDEN) && !chara->is_locally_controlled() && (pos != NULL)) {
        create_font_small_task(pos, 0xFFFF00FF, 20, delay, "EXP", value, chara->get_entity_id());
    }
}

int TObjChara::calc_distance_accuracy_penalty(TObjChara *attacker, CollisionBody *body, const Vec *origin,
                                              float multiplier) {
    Vec delta;
    if (attacker && body && !(this->actorFlags & ACTOR_FLAG_INVULNERABLE)) {
        float chance =
            0.01f * __fmsubs(multiplier, (float)((TObjPlayer *)attacker)->get_ata(), 0.2f * (float)this->evp);
        VecCopy(&delta, &body->center);
        if (!attacker->has_target_attribute(0x20)) {
            if (origin) {
                subtract_vector(&delta, origin);
            } else {
                subtract_vector(&delta, &attacker->position);
            }
            const float squared = delta.x * delta.x + delta.z * delta.z;
            const float dist = newton_sqrtf(squared);
            float pen = (float)(dist * accuracy_distance_penalty_scale);
            pen *= 0.33333334f;
            chance -= pen;
        }
        if (0.0f < chance && this->random_ratio() <= chance) {
            body->flags |= COLLISION_BODY_HIT;
            attach_mine_trap(attacker);
            this->hit_flags |= 2;
            return 1;
        }
        this->actorFlags |= ACTOR_FLAG_ATTACK_MISSED;
        VecCopy(&delta, &body->center);
        this->show_miss_popup(&delta);
    }
    return 0;
}

WeaponAttribute *TObjPlayer::get_attribute_entry(s32 i) {
    if (i < ARRAY_COUNT(attack_attributes)) {
        return &attack_attributes[i];
    }
    return 0;
}

void WeaponAttribute::copy(WeaponAttribute *src) {
    area = src->area;
    percent = src->percent;
}

void TObjPlayer::set_attribute_entry(s32 i, WeaponAttribute *attribute) {
    if (i < ARRAY_COUNT(attack_attributes)) {
        attack_attributes[i].copy(attribute);
    }
}

void TObjChara::trigger_switch_attack(const Vec *pos) {
    if (!this->test_actor_flags(ACTOR_FLAG_HIDDEN)) {
        switch (this->target_attribute_mask) {
        case TARGET_ATTRIBUTE_NATIVE:
            spawn_particle_effect_with_flags(pos, 241, PARTICLE_FLAG_ANY_DISTANCE);
            return;
        case TARGET_ATTRIBUTE_A_BEAST:
            spawn_particle_effect_with_flags(pos, 242, PARTICLE_FLAG_ANY_DISTANCE);
            return;
        case TARGET_ATTRIBUTE_MACHINE:
            spawn_particle_effect_with_flags(pos, 227, PARTICLE_FLAG_ANY_DISTANCE);
            return;
        case TARGET_ATTRIBUTE_DARK:
            spawn_particle_effect_with_flags(pos, 269, PARTICLE_FLAG_ANY_DISTANCE);
            break;
        }
    }
}

void TObjPlayer::spawn_recovery_effect() {
    if (!this->test_actor_flags(ACTOR_FLAG_HIDDEN)) {
        create_timed_particle_emitter_with_flags(&body_center, 266, 0, 10, PARTICLE_FLAG_ANY_DISTANCE);
    }
}

void TObjChara::apply_poison_status() {
    f32 evp_scale;

    if (!this->has_target_attribute(TARGET_ATTRIBUTE_MACHINE) && ((u16)this->entity_id < FIRST_ENEMY_ID) &&
        !this->test_immunity_flags(ACTOR_STATUS_POISON)) {
        this->spawn_poison_effect(0);
        if (this->get_status_effect_type(STATUS_SLOT_AILMENT_A) == ATTACK_KIND_PARALYSIS) {
            f32 base_evp;
            evp_scale = -this->get_status_effect_amount(STATUS_SLOT_AILMENT_A);
            base_evp = (f32)this->get_base_evp();
            adjust_evp((s32)(base_evp * evp_scale));
        }
        this->set_status_effect_type(STATUS_SLOT_AILMENT_A, ATTACK_KIND_POISON);
        this->set_status_effect_amount(STATUS_SLOT_AILMENT_A, 0.0f);
        this->set_status_effect_timer(STATUS_SLOT_AILMENT_A, 45);
        actorFlags &= ~ACTOR_STATUS_SLOT0_MASK;
        actorFlags |= ACTOR_STATUS_POISON;
    }
}

void TObjChara::apply_paralysis() {
    if (!this->has_target_attribute(TARGET_ATTRIBUTE_MACHINE) && !this->test_actor_flags(0x01000000U) &&
        !this->test_immunity_flags(ACTOR_STATUS_PARALYSIS)) {
        this->spawn_paralysis_feedback_effect(0);
        if (this->get_status_effect_type(STATUS_SLOT_AILMENT_A) == ATTACK_KIND_PARALYSIS) {
            adjust_evp((s32)((f32)this->get_base_evp() * -this->get_status_effect_amount(STATUS_SLOT_AILMENT_A)));
        }
        this->set_status_effect_type(STATUS_SLOT_AILMENT_A, ATTACK_KIND_PARALYSIS);
        if ((u16)this->entity_id >= FIRST_ENEMY_ID) {
            this->set_status_effect_amount(STATUS_SLOT_AILMENT_A, -0.15f);
            adjust_evp((s32)(-0.15f * (f32)this->get_base_evp()));
            this->set_status_effect_timer(STATUS_SLOT_AILMENT_A, 210);
        } else {
            this->set_status_effect_amount(STATUS_SLOT_AILMENT_A, 0.0f);
            this->set_status_effect_timer(STATUS_SLOT_AILMENT_A, 0);
        }
        actorFlags &= ~ACTOR_STATUS_SLOT0_MASK;
        actorFlags |= ACTOR_STATUS_PARALYSIS;
    }
}

void TObjChara::apply_slow_status() {
    if (((u16)this->entity_id <= 0x1000U) && !this->test_immunity_flags(ACTOR_STATUS_SLOW)) {
        this->spawn_slow_effect(0);
        switch (this->get_status_effect_type(STATUS_SLOT_AILMENT_B)) {
        case ATTACK_KIND_ICE:
        case ATTACK_KIND_THUNDER:
            adjust_evp((s32)((f32)this->get_base_evp() * -this->get_status_effect_amount(STATUS_SLOT_AILMENT_B)));
            break;
        }
        this->set_status_effect_type(STATUS_SLOT_AILMENT_B, ATTACK_KIND_SLOW);
        this->set_status_effect_amount(STATUS_SLOT_AILMENT_B, 0.0f);
        this->set_status_effect_timer(STATUS_SLOT_AILMENT_B, 210);
        actorFlags &= ~ACTOR_STATUS_SLOT1_MASK;
        actorFlags |= ACTOR_STATUS_SLOW;
    }
}

void TObjChara::apply_confusion_status() {
    if (!this->has_target_attribute(0x10) && !this->test_immunity_flags(ACTOR_STATUS_CONFUSE)) {
        this->spawn_confusion_feedback_effect(0);
        switch (this->get_status_effect_type(STATUS_SLOT_AILMENT_B)) {
        case ATTACK_KIND_ICE:
        case ATTACK_KIND_THUNDER:
            adjust_evp((s32)((f32)this->get_base_evp() * -this->get_status_effect_amount(STATUS_SLOT_AILMENT_B)));
            break;
        }
        this->set_status_effect_type(STATUS_SLOT_AILMENT_B, ATTACK_KIND_CONFUSE);
        this->set_status_effect_amount(STATUS_SLOT_AILMENT_B, 0.0f);
        this->set_status_effect_timer(STATUS_SLOT_AILMENT_B, 300);
        actorFlags &= ~ACTOR_STATUS_SLOT1_MASK;
        actorFlags |= ACTOR_STATUS_CONFUSE;
    }
}

void TObjChara::apply_movement_ailment(CollisionBody *body) {
    if (!this->test_actor_flags(0x8000U) && !this->test_actor_flags(0x01000000U) &&
        !this->test_immunity_flags(ACTOR_STATUS_FREEZE) &&
        (!this->test_actor_flags(ACTOR_STATUS_FREEZE) || (this->get_status_effect_timer(STATUS_SLOT_AILMENT_B) <= 0))) {
        spawn_freeze_shell_effect(body, 1);
        switch (this->get_status_effect_type(STATUS_SLOT_AILMENT_B)) {
        case ATTACK_KIND_ICE:
        case ATTACK_KIND_THUNDER:
            adjust_evp((s32)((f32)this->get_base_evp() * -this->get_status_effect_amount(STATUS_SLOT_AILMENT_B)));
            break;
        }
        this->set_status_effect_type(STATUS_SLOT_AILMENT_B, ATTACK_KIND_ICE);
        this->set_status_effect_amount(STATUS_SLOT_AILMENT_B, (f32)(-0.3f));
        this->set_status_effect_timer(STATUS_SLOT_AILMENT_B, 150);
        actorFlags &= ~ACTOR_STATUS_SLOT1_MASK;
        actorFlags |= ACTOR_STATUS_FREEZE;
        adjust_evp((s32)(-0.3f * (f32)this->get_base_evp()));
    }
}

void TObjChara::apply_shock_status() {
    s32 ok;
    f32 k;
    f32 v;

    ok = 0;
    if (this->get_entity_id() >= FIRST_ENEMY_ID && this->get_entity_id() < FIRST_OBJECT_ID &&
        this->has_target_attribute(TARGET_ATTRIBUTE_MACHINE) && !this->test_actor_flags(0x01000000) &&
        !this->test_immunity_flags(ACTOR_STATUS_SHOCK)) {
        ok = 1;
    }
    if (this->get_entity_id() < FIRST_ENEMY_ID && !this->test_immunity_flags(ACTOR_STATUS_SHOCK)) {
        ok = 1;
    }
    if (ok != 0) {
        if (!this->test_actor_flags(ACTOR_FLAG_HIDDEN)) {
            this->play_shock_feedback(1);
        }
        switch (this->get_status_effect_type(STATUS_SLOT_AILMENT_B)) {
        case ATTACK_KIND_ICE:
        case ATTACK_KIND_THUNDER:
            k = -this->get_status_effect_amount(STATUS_SLOT_AILMENT_B);
            v = (f32)this->get_base_evp();
            v *= k;
            adjust_evp((s32)v);
            break;
        }
        this->set_status_effect_type(STATUS_SLOT_AILMENT_B, ATTACK_KIND_THUNDER);
        if (this->get_entity_id() < FIRST_ENEMY_ID) {
            this->set_status_effect_amount(STATUS_SLOT_AILMENT_B, 0.0f);
        } else {
            this->set_status_effect_amount(STATUS_SLOT_AILMENT_B, -0.15f);
        }
        this->set_status_effect_timer(STATUS_SLOT_AILMENT_B, 300);
        this->actorFlags &= ~ACTOR_STATUS_SLOT1_MASK;
        this->actorFlags |= ACTOR_STATUS_SHOCK;
        if (this->entity_id >= FIRST_ENEMY_ID) {
            adjust_evp((s32)(-0.15f * (f32)this->get_base_evp()));
        }
    }
}

void TObjChara::clear_harmful_statuses() {
    switch (this->get_status_effect_type(STATUS_SLOT_AILMENT_A)) {
    case ATTACK_KIND_PARALYSIS:
        adjust_evp((s32)((f32)this->get_base_evp() * -this->get_status_effect_amount(STATUS_SLOT_AILMENT_A)));
        break;
    }
    switch (this->get_status_effect_type(STATUS_SLOT_AILMENT_B)) {
    case ATTACK_KIND_ICE:
    case ATTACK_KIND_THUNDER:
        adjust_evp((s32)((f32)this->get_base_evp() * -this->get_status_effect_amount(STATUS_SLOT_AILMENT_B)));
        break;
    }
    this->actorFlags = (s32)(this->actorFlags & ~ACTOR_STATUS_AILMENT_MASK);
    this->low_game_flags = this->actorFlags & ACTOR_STATUS_AILMENT_MASK;
    this->status_effects[STATUS_SLOT_AILMENT_A].clear();
    this->status_effects[STATUS_SLOT_AILMENT_B].clear();
    switch (this->get_status_effect_type(STATUS_SLOT_ATTACK)) {
    case ATTACK_KIND_JELLEN:
        this->adjust_atp((s32)((f32)this->get_base_atp() * -this->get_status_effect_amount(STATUS_SLOT_ATTACK)));
        this->adjust_atp_range(
            (s32)((f32)this->get_base_atp_range() * -this->get_status_effect_amount(STATUS_SLOT_ATTACK)));
        this->status_effects[STATUS_SLOT_ATTACK].clear();
        break;
    }
    switch (this->get_status_effect_type(STATUS_SLOT_DEFENSE)) {
    case ATTACK_KIND_ZALURE:
        this->adjust_dfp((s32)((f32)this->get_base_dfp() * -this->get_status_effect_amount(STATUS_SLOT_DEFENSE)));
        this->status_effects[STATUS_SLOT_DEFENSE].clear();
        break;
    }
}

void TObjChara::apply_attack_stat_status(StatStatusReceipt *receipt) {
    f32 new_amount;
    f32 scale;
    f32 status_effect_amount;

    if ((s32)receipt->kind != ATTACK_KIND_JELLEN) {
        new_amount = 0.01f * __fmadds(1.3f, receipt->power, 10.0f);
    } else {
        new_amount = -0.01f * __fmadds(1.3f, receipt->power, 10.0f);
    }
    status_effect_amount = this->get_status_effect_amount(STATUS_SLOT_ATTACK);
    scale = fabs_float(new_amount);
    if (!(fabs_float(status_effect_amount) > scale)) {
        scale = -this->get_status_effect_amount(STATUS_SLOT_ATTACK);
        {
            f32 v = this->get_base_atp();
            v *= scale;
            this->adjust_atp((s32)v);
        }
        scale = -this->get_status_effect_amount(STATUS_SLOT_ATTACK);
        {
            f32 v = this->get_base_atp_range();
            v *= scale;
            this->adjust_atp_range((s32)v);
        }
        this->set_status_effect_type(STATUS_SLOT_ATTACK, receipt->kind);
        this->set_status_effect_amount(STATUS_SLOT_ATTACK, new_amount);
        this->adjust_atp((s32)(new_amount * (f32)this->get_base_atp()));
        this->adjust_atp_range((s32)(new_amount * (f32)this->get_base_atp_range()));
        this->set_status_effect_timer(STATUS_SLOT_ATTACK, (s32)(30.0f * __fmadds(10.0f, receipt->power, 40.0f)));
        if (!this->test_actor_flags(ACTOR_FLAG_HIDDEN)) {
            new TActorLight(0.1f, (NJS_ARGB *)player_attack_stat_status_light_colors, (Vec *)status_light_desired, 45,
                            this, tl_07);
        }
    }
}

void TObjChara::apply_defense_stat_status(StatStatusReceipt *receipt) {
    f32 scale;
    f32 new_amount;
    f32 status_effect_amount;

    if (receipt->kind != ATTACK_KIND_ZALURE) {
        new_amount = 0.01f * __fmadds(1.3f, receipt->power, 10.0f);
    } else {
        new_amount = -0.01f * __fmadds(1.3f, receipt->power, 10.0f);
    }
    status_effect_amount = this->get_status_effect_amount(STATUS_SLOT_DEFENSE);
    scale = fabs_float(new_amount);
    if (!(fabs_float(status_effect_amount) > scale)) {
        scale = -this->get_status_effect_amount(STATUS_SLOT_DEFENSE);
        {
            f32 v = this->get_base_dfp();
            v *= scale;
            this->adjust_dfp((s32)v);
        }
        this->set_status_effect_type(STATUS_SLOT_DEFENSE, receipt->kind);
        this->set_status_effect_amount(STATUS_SLOT_DEFENSE, new_amount);
        this->adjust_dfp((s32)(new_amount * (f32)this->get_base_dfp()));
        this->set_status_effect_timer(STATUS_SLOT_DEFENSE, (s32)(30.0f * __fmadds(10.0f, receipt->power, 40.0f)));
        if (!this->test_actor_flags(ACTOR_FLAG_HIDDEN)) {
            new TActorLight(0.1f, (NJS_ARGB *)player_defense_stat_status_light_colors, (Vec *)status_light_desired, 45,
                            this, tl_07);
        }
    }
}

void TObjChara::cure_poison_ailment() {
    switch (this->get_status_effect_type(STATUS_SLOT_AILMENT_A)) {
    case ATTACK_KIND_POISON:
        actorFlags &= ~ACTOR_STATUS_SLOT0_MASK;
        low_game_flags = actorFlags & ACTOR_STATUS_AILMENT_MASK;
        this->status_effects[STATUS_SLOT_AILMENT_A].clear();
        break;
    }
}

void TObjChara::cure_paralysis() {
    switch (this->get_status_effect_type(STATUS_SLOT_AILMENT_A)) {
    case ATTACK_KIND_PARALYSIS:
        adjust_evp((s32)((f32)this->get_base_evp() * -this->get_status_effect_amount(STATUS_SLOT_AILMENT_A)));
        actorFlags &= ~ACTOR_STATUS_SLOT0_MASK;
        low_game_flags = actorFlags & ACTOR_STATUS_AILMENT_MASK;
        this->status_effects[STATUS_SLOT_AILMENT_A].clear();
        break;
    }
}

void TObjChara::clear_all_status_effects() {
    switch (this->get_status_effect_type(STATUS_SLOT_AILMENT_A)) {
    case ATTACK_KIND_PARALYSIS:
        this->adjust_evp((s32)((f32)this->get_base_evp() * -this->get_status_effect_amount(STATUS_SLOT_AILMENT_A)));
        break;
    }
    switch (this->get_status_effect_type(STATUS_SLOT_AILMENT_B)) {
    case ATTACK_KIND_ICE:
    case ATTACK_KIND_THUNDER:
        this->adjust_evp((s32)((f32)this->get_base_evp() * -this->get_status_effect_amount(STATUS_SLOT_AILMENT_B)));
        break;
    }
    this->actorFlags = (s32)(this->actorFlags & ~ACTOR_STATUS_AILMENT_MASK);
    low_game_flags = actorFlags & ACTOR_STATUS_AILMENT_MASK;
    this->status_effects[STATUS_SLOT_AILMENT_A].clear();
    this->status_effects[STATUS_SLOT_AILMENT_B].clear();
    this->adjust_atp((s32)((f32)this->get_base_atp() * -this->get_status_effect_amount(STATUS_SLOT_ATTACK)));
    this->adjust_atp_range(
        (s32)((f32)this->get_base_atp_range() * -this->get_status_effect_amount(STATUS_SLOT_ATTACK)));
    this->status_effects[STATUS_SLOT_ATTACK].clear();
    this->adjust_dfp((s32)((f32)this->get_base_dfp() * -this->get_status_effect_amount(STATUS_SLOT_DEFENSE)));
    this->status_effects[STATUS_SLOT_DEFENSE].clear();
    clear_actor_flags((u32)ACTOR_FLAG_ACTION_HOLD);
    this->status_effects[STATUS_SLOT_ACTION_HOLD].clear();
}

void TObjChara::apply_action_hold_status(f32 power) {
    set_status_effect_type(STATUS_SLOT_ACTION_HOLD, ATTACK_KIND_ACTION_HOLD);
    set_status_effect_timer(STATUS_SLOT_ACTION_HOLD, (s32)power);
    set_actor_flags((u32)ACTOR_FLAG_ACTION_HOLD);
}

void TObjChara::run_idle_action() {}

void TObjChara::run_move_action() {}

void TObjChara::run_attack_action() {}

void TObjChara::run_miss_reaction() {}

void TObjChara::run_hit_reaction() {}

void TObjChara::run_death_reaction() {}

void TObjChara::resurrect() {
    clear_actor_flags(ACTOR_FLAG_DEAD);
    this->hp = this->hpmax;
    this->tp = this->tpmax;
}

void TObjChara::get_anim_node_position(s32, Vec *) {}

u32 TObjChara::vfunc_66(s32) {
    return 0;
}

int TObjChara::deliver_attack_hits(f32) {
    return 0;
}

#pragma push
#pragma fp_contract on
#pragma opt_loop_invariants off

f32 TObjChara::receive_physical_attack(TObjChara *attacker, f32 scale) {
    Vec hit;
    s32 immune;
    s32 i;
    s32 j;
    f32 scl0;
    f32 dmg;
    f32 elem;
    f32 total;
    f32 d;
    f32 crit;
    f32 lck;
    f32 boss;

    if (attacker == NULL || attacker->get_entity_id() == NO_ENTITY_ID || this->test_actor_flags(ACTOR_FLAG_DEAD)) {
        return 0.0f;
    }
    if (this->test_actor_flags(ACTOR_FLAG_INVULNERABLE) && !this->test_actor_flags(ACTOR_FLAG_HIDDEN)) {
        this->try_apply_damage(&body_center, 0);
        return 0.0f;
    }
    attach_mine_trap(attacker);
    if (this->obj_isState2_324()) {
        immune = 1;
    } else if (attacker->obj_isState2_324()) {
        if (this->is_locally_controlled() && ((TObjPlayer *)attacker)->pk_state.is_enabled()) {
            immune = 0;
        } else {
            immune = 1;
        }
    } else {
        immune = 0;
    }
    scl0 = this->random_ratio();
    dmg = 0.2f * __fmadds(attacker->atp_range, scl0, attacker->atp);
    elem = 0.2f * attacker->get_actor_attack_params_atp_min();
    for (j = 0; j < ARRAY_COUNT(attacker->attack_attributes); j++) {
        switch (this->target_attribute_mask) {
        case TARGET_ATTRIBUTE_NATIVE:
            if (attacker->attack_attributes[j].area == WEAPON_ATTRIBUTE_NATIVE) {
                elem *= FUSED_MUL_ADD(0.01f, attacker->attack_attributes[j].percent, 1.0f);
            }
            break;
        case TARGET_ATTRIBUTE_A_BEAST:
            if (attacker->attack_attributes[j].area == WEAPON_ATTRIBUTE_A_BEAST) {
                elem *= FUSED_MUL_ADD(0.01f, attacker->attack_attributes[j].percent, 1.0f);
            }
            break;
        case TARGET_ATTRIBUTE_MACHINE:
            if (attacker->attack_attributes[j].area == WEAPON_ATTRIBUTE_MACHINE) {
                elem *= FUSED_MUL_ADD(0.01f, attacker->attack_attributes[j].percent, 1.0f);
            }
            break;
        case TARGET_ATTRIBUTE_DARK:
            if (attacker->attack_attributes[j].area == WEAPON_ATTRIBUTE_DARK) {
                elem *= FUSED_MUL_ADD(0.01f, attacker->attack_attributes[j].percent, 1.0f);
            }
            break;
        }
    }
    dmg += elem;
    FUSED_ADD_TO(dmg, attacker->element_attack[ELEMENT_FIRE], (0.01f * (f32)(100 - element_resist[ELEMENT_FIRE])));
    FUSED_ADD_TO(dmg, attacker->element_attack[ELEMENT_THUNDER],
                 (0.01f * (f32)(100 - element_resist[ELEMENT_THUNDER])));
    FUSED_ADD_TO(dmg, attacker->element_attack[ELEMENT_ICE], (0.01f * (f32)(100 - element_resist[ELEMENT_ICE])));
    FUSED_ADD_TO(dmg, attacker->element_attack[ELEMENT_DARK], (0.01f * (f32)(100 - element_resist[ELEMENT_DARK])));
    FUSED_ADD_TO(dmg, attacker->element_attack[ELEMENT_LIGHT], (0.01f * (f32)(100 - element_resist[ELEMENT_LIGHT])));
    total = 0.0f;
    for (i = 0; i < this->body_count; i++) {
        if (bodies[i].flags & COLLISION_BODY_HIT) {
            bodies[i].flags &= ~COLLISION_BODY_HIT;
            VecCopy(&hit, &bodies[i].center);
            d = FUSED_SUB_MUL(dmg, 0.2f, this->dfp) - bodies[i].defense;
            if (d < 0.0f) {
                d = 0.0f;
                this->try_apply_damage(&hit, (s32)d);
            } else {
                d *= scale;
                if (!this->test_actor_flags(ACTOR_FLAG_HIDDEN)) {
                    boss = this->random_ratio();
                    if (attacker->get_entity_id() < FIRST_ENEMY_ID) {
                        crit = boss;
                        crit *= 500.0f;
                    } else {
                        crit = boss;
                        crit *= 200.0f;
                    }
                    lck = attacker->lck;
                    if (100.0f < lck) {
                        lck = 100.0f;
                    }
                    if (crit <= lck) {
                        TEffClitical::create(&hit);
                        play_sound_effect(0x4001A31F, &hit, 0, 0);
                        d *= 1.5f;
                    } else {
                        TEffHit::create(&hit);
                    }
                    this->trigger_switch_attack(&hit);
                    this->try_apply_damage(&hit, (s32)d);
                }
                total += d;
            }
        }
    }
    if (total <= 0.0f) {
        this->actorFlags |= ACTOR_FLAG_ATTACK_MISSED;
        return 0.0f;
    }
    set_actor_flags(ACTOR_FLAG_HIT);
    this->check_heavy_damage_flag(total);
    if (immune == 0) {
        subtract_actor_hp(this, total);
        if (this->hp <= 0) {
            this->actorFlags |= ACTOR_FLAG_DEAD;
        }
    }
    if (immune == 0) {
        this->sync_enemy_state(0);
    }
    if (this->is_locally_controlled()) {
        gain_photon_blast_charge(TObjPlayer::calc_photon_blast_charge(this, (s32)(20.0f * total)));
    }
    record_local_damage_if_enabled(this, attacker, (s32)total);
    empty_post_damage_hook(this, attacker);
    return total;
}

#pragma pop
#undef play_sound_effect

void TObjChara::apply_knockback_from_attacker(TObjBase *attacker, f32) {
    Vec diff;
    f32 scale;
    if (this->obj_isState2_324() != 1 && !this->test_actor_flags(ACTOR_FLAG_INVULNERABLE)) {
        VecCopy(&diff, &attacker->position);
        subtract_vector(&diff, &position);
        if ((diff.x * diff.x) + (diff.z * diff.z) < (1e-05f)) {
            velocity.x = 0.0f;
            this->velocity.z = 0.0f;
            return;
        }
        scale = 10.0f + (10.0f - this->stat_block->knockback_resist);
        if (scale < 0.0f) {
            scale = 0.0f;
        }
        normalize_vector_safe(&diff);
        velocity.x = -scale * diff.x;
        this->velocity.z = -scale * diff.z;
    }
}

f32 TObjChara::receive_direct_attack(TObjBase *att, DirectAttackPayload payload, CollisionBody *coll, s32 tech,
                                     s32 anti_level) {
    StatStatusReceipt info;
    Vec pos;
    s32 immune;
    u16 aid;
    f32 mst;
    f32 dmg;
    f32 f;
    f32 heal;
    obj_copyVec2_0(&info, (StatStatusReceipt *)&payload);
    if (info.power < 0.0f) {
        info.power = 0.0f;
    }
    if (coll != NULL) {
        VecCopy(&pos, &coll->center);
    } else {
        VecCopy(&pos, &body_center);
    }
    if (att == NULL || att->get_entity_id() == NO_ENTITY_ID ||
        (info.kind != ATTACK_KIND_REVIVE && test_actor_flags(ACTOR_FLAG_DEAD))) {
        return 0.0f;
    }
    if (info.kind != ATTACK_KIND_HEAL && info.kind != ATTACK_KIND_ANTI && info.kind != ATTACK_KIND_REVIVE &&
        info.kind != ATTACK_KIND_SHIFTA && info.kind != ATTACK_KIND_DEBAND && info.kind != ATTACK_KIND_ACTION_HOLD &&
        (test_actor_flags(ACTOR_FLAG_INVULNERABLE) ||
         (coll != NULL && (coll->flags & (COLLISION_BODY_IGNORE_ATTACK | COLLISION_BODY_INVULNERABLE))))) {
        if (!obj_isState2_324()) {
            try_apply_damage(&pos, 0);
        }
        return 0.0f;
    }
    attach_mine_trap(att);
    if (obj_isState2_324()) {
        if ((u32)(info.kind - ATTACK_KIND_HEAL) <= 3 || info.kind == ATTACK_KIND_DEBAND) {
            immune = 0;
        } else {
            immune = 1;
        }
    } else if (this->attacker_id < FIRST_ENEMY_ID && get_main_phase() == MAIN_PHASE_ONLINE) {
        if (((TObjChara *)att)->obj_isState2_324()) {
            if (this->is_locally_controlled() || obj_isState3_324()) {
                if ((u32)(info.kind - ATTACK_KIND_HEAL) <= 4 || ((TObjPlayer *)att)->pk_state.is_enabled()) {
                    immune = 0;
                } else {
                    immune = 1;
                }
            } else {
                immune = 1;
            }
        } else {
            immune = 0;
        }
    } else {
        immune = 0;
    }
    if (this->attacker_id < FIRST_OBJECT_ID) {
        mst = ((TObjChara *)att)->stat_block->stats.mst;
        if (mst < 0.0f) {
            mst = 0.0f;
        }
    } else {
        mst = 0.0f;
    }
    aid = att->get_entity_id();
    if (aid < CLIENT_SLOT_COUNT) {
        dmg = info.power + mst;
        if (tech != -1) {
            dmg *= 1.0f + calc_technique_boost(tech, aid);
        }
    } else {
        dmg = __fmadds(0.5f, mst, info.power);
    }
    switch (info.kind) {
    case ATTACK_KIND_PHYSICAL:
        if (!test_actor_flags(ACTOR_FLAG_PLAYER) || !obj_isState2_324()) {
            dmg *= 0.2f;
            if (immune == 0) {
                subtract_actor_hp(this, dmg);
                if (clamp_hp() <= 0) {
                    set_actor_flags(ACTOR_FLAG_DEAD);
                }
            }
            set_actor_flags(ACTOR_FLAG_HIT);
            this->check_heavy_damage_flag(dmg);
            this->hit_flags |= 4;
            if (!test_actor_flags(ACTOR_FLAG_HIDDEN)) {
                TEffHit::create(&pos);
                trigger_switch_attack(&pos);
                try_apply_damage(&pos, (s32)dmg);
            }
        }
        break;
    case ATTACK_KIND_FIRE:
        if (!test_actor_flags(ACTOR_FLAG_PLAYER) || !obj_isState2_324()) {
            dmg *= 0.002f * (f32)(100 - this->element_resist[ELEMENT_FIRE]);
            if (immune == 0) {
                subtract_actor_hp(this, dmg);
                if (clamp_hp() <= 0) {
                    set_actor_flags(ACTOR_FLAG_DEAD);
                }
            }
            set_actor_flags(ACTOR_FLAG_HIT);
            this->check_heavy_damage_flag(dmg);
            this->hit_flags |= 4;
            if (!test_actor_flags(ACTOR_FLAG_HIDDEN)) {
                TEffHit::create(&pos);
                trigger_switch_attack(&pos);
                try_apply_damage(&pos, (s32)dmg);
            }
        }
        break;
    case ATTACK_KIND_ICE:
        if (!test_actor_flags(ACTOR_FLAG_PLAYER) || !obj_isState2_324()) {
            dmg *= 0.002f * (f32)(100 - this->element_resist[ELEMENT_ICE]);
            if (immune == 0) {
                subtract_actor_hp(this, dmg);
                if (clamp_hp() <= 0) {
                    set_actor_flags(ACTOR_FLAG_DEAD);
                }
            }
            set_actor_flags(ACTOR_FLAG_HIT);
            this->hit_flags |= 4;
            if (this->is_locally_controlled() || ((TObjPlayer *)att)->is_local_player()) {
                f = info.power - 250.0f;
                if (f < 0.0f) {
                    f = 0.0f;
                }
                if (calc_freeze_chance(this, att, this, 0.025f * __fmadds(0.025f, f, 5.0f)) != 0) {
                    this->apply_movement_ailment(coll);
                }
            }
            if (!test_actor_flags(ACTOR_FLAG_HIDDEN)) {
                TEffHit::create(&pos);
                trigger_switch_attack(&pos);
                try_apply_damage(&pos, (s32)dmg);
            }
        }
        break;
    case ATTACK_KIND_THUNDER:
        if (!test_actor_flags(ACTOR_FLAG_PLAYER) || !obj_isState2_324()) {
            dmg *= 0.002f * (f32)(100 - this->element_resist[ELEMENT_THUNDER]);
            if (immune == 0) {
                subtract_actor_hp(this, dmg);
                if (clamp_hp() <= 0) {
                    set_actor_flags(ACTOR_FLAG_DEAD);
                }
            }
            set_actor_flags(ACTOR_FLAG_HIT);
            this->check_heavy_damage_flag(dmg);
            this->hit_flags |= 4;
            if ((this->is_locally_controlled() || ((TObjPlayer *)att)->is_local_player()) &&
                calc_shock_chance(this, att, this, info.power) != 0) {
                this->apply_shock_status();
            }
            activate_switch_attacks(&pos);
            if (!test_actor_flags(ACTOR_FLAG_HIDDEN)) {
                try_apply_damage(&pos, (s32)dmg);
            }
        }
        break;
    case ATTACK_KIND_LIGHT:
        if (!test_actor_flags(ACTOR_FLAG_PLAYER) || !obj_isState2_324()) {
            dmg *= 0.002f * (f32)(100 - this->element_resist[ELEMENT_LIGHT]);
            if (immune == 0) {
                subtract_actor_hp(this, dmg);
                if (clamp_hp() <= 0) {
                    set_actor_flags(ACTOR_FLAG_DEAD);
                }
            }
            set_actor_flags(ACTOR_FLAG_HIT);
            this->check_heavy_damage_flag(dmg);
            this->hit_flags |= 4;
            if (!test_actor_flags(ACTOR_FLAG_HIDDEN)) {
                TEffHit::create(&pos);
                trigger_switch_attack(&pos);
                try_apply_damage(&pos, (s32)dmg);
            }
        }
        break;
    case ATTACK_KIND_DARK:
        if (!test_actor_flags(ACTOR_FLAG_PLAYER) || !obj_isState2_324()) {
            if (!is_boss_area() ||
                (game_difficulty_selection == DIFFICULTY_ULTIMATE && this->attacker_id >= FIRST_ENEMY_ID)) {
                if (!test_actor_flags(ACTOR_FLAG_HIDDEN)) {
                    TEffHit::create(&pos);
                }
                this->hit_flags |= 4;
                dmg = 0.01f * (info.power - (f32)this->element_resist[ELEMENT_DARK]);
                if (immune == 0 && this->random_ratio() < dmg) {
                    set_hp_clamped(0);
                    set_actor_flags(ACTOR_FLAG_HIT | ACTOR_FLAG_DEAD);
                }
            } else {
                dmg = 0.0f;
            }
        }
        break;
    case ATTACK_KIND_HEAL:
        heal = __fmadds(0.5f, mst, info.power);
        if (immune == 0) {
            add_actor_hp(this, heal);
            clamp_hp();
        }
        draw_hp_label(this, &pos, 0, heal);
        dmg = 0.0f;
        break;
    case ATTACK_KIND_ANTI:
        dmg = 0.0f;
        if (obj_isState3_324()) {
            this->clear_harmful_statuses();
        } else {
            this->apply_anti_technique(anti_level);
        }
        break;
    case ATTACK_KIND_SHIFTA:
        dmg = 0.0f;
        if (!test_actor_flags(ACTOR_FLAG_HIDDEN)) {
            this->apply_switch_attack();
        }
        {
            StatStatusReceipt copy = info;
            apply_attack_stat_status(&copy);
        }
        // Never true: no id is both at most FIRST_ENEMY_ID and above FIRST_OBJECT_ID.
        if (this->entity_id <= FIRST_ENEMY_ID && this->entity_id > FIRST_OBJECT_ID) {
            this->sync_enemy_state(info.kind);
        }
        break;
    case ATTACK_KIND_DEBAND:
        dmg = 0.0f;
        if (!test_actor_flags(ACTOR_FLAG_HIDDEN)) {
            this->trigger_switch_attack();
        }
        {
            StatStatusReceipt copy = info;
            apply_defense_stat_status(&copy);
        }
        // Never true: no id is both at most FIRST_ENEMY_ID and above FIRST_OBJECT_ID.
        if (this->entity_id <= FIRST_ENEMY_ID && this->entity_id > FIRST_OBJECT_ID) {
            this->sync_enemy_state(info.kind);
        }
        break;
    case ATTACK_KIND_JELLEN:
        dmg = 0.0f;
        if (!test_actor_flags(ACTOR_FLAG_HIDDEN)) {
            this->enemy_spawn_jellen_effect();
        }
        {
            StatStatusReceipt copy = info;
            apply_attack_stat_status(&copy);
        }
        // Never true: no id is both at most FIRST_ENEMY_ID and above FIRST_OBJECT_ID.
        if (this->entity_id <= FIRST_ENEMY_ID && this->entity_id > FIRST_OBJECT_ID) {
            this->sync_enemy_state(info.kind);
        }
        break;
    case ATTACK_KIND_ZALURE:
        dmg = 0.0f;
        if (!test_actor_flags(ACTOR_FLAG_HIDDEN)) {
            this->enemy_spawn_zalure_effect();
        }
        {
            StatStatusReceipt copy = info;
            apply_defense_stat_status(&copy);
        }
        // Never true: no id is both at most FIRST_ENEMY_ID and above FIRST_OBJECT_ID.
        if (this->entity_id <= FIRST_ENEMY_ID && this->entity_id > FIRST_OBJECT_ID) {
            this->sync_enemy_state(info.kind);
        }
        break;
    case ATTACK_KIND_POISON:
        dmg = 0.0f;
        if (immune == 0) {
            this->apply_poison_status();
        }
        break;
    case ATTACK_KIND_PARALYSIS:
        dmg = 0.0f;
        if (immune == 0) {
            this->apply_paralysis();
        }
        break;
    case ATTACK_KIND_SLOW:
        dmg = 0.0f;
        if (immune == 0) {
            this->apply_slow_status();
        }
        break;
    case ATTACK_KIND_CONFUSE:
        dmg = 0.0f;
        if (immune == 0) {
            this->apply_confusion_status();
        }
        break;
    case ATTACK_KIND_ICE_NO_FREEZE:
        if (!test_actor_flags(ACTOR_FLAG_PLAYER) || !obj_isState2_324()) {
            dmg *= 0.002f * (f32)(100 - this->element_resist[ELEMENT_ICE]);
            if (immune == 0) {
                subtract_actor_hp(this, dmg);
                if (clamp_hp() <= 0) {
                    this->actorFlags |= ACTOR_FLAG_DEAD;
                }
            }
            this->actorFlags |= ACTOR_FLAG_HIT;
            this->check_heavy_damage_flag(dmg);
            this->hit_flags |= 4;
            if (!test_actor_flags(ACTOR_FLAG_HIDDEN)) {
                TEffHit::create(&pos);
                trigger_switch_attack(&pos);
                try_apply_damage(&pos, (s32)dmg);
            }
        }
        break;
    case ATTACK_KIND_ACTION_HOLD:
        dmg = 0.0f;
        this->apply_action_hold_status(info.power);
        break;
    case ATTACK_KIND_REVIVE:
        dmg = 0.0f;
        this->resurrect();
        break;
    case ATTACK_KIND_FIXED_DAMAGE:
        if (!test_actor_flags(ACTOR_FLAG_PLAYER) || !obj_isState2_324()) {
            dmg = info.power;
            if (immune == 0) {
                subtract_actor_hp(this, dmg);
                if (clamp_hp() <= 0) {
                    set_actor_flags(ACTOR_FLAG_DEAD);
                }
            }
            set_actor_flags(ACTOR_FLAG_HIT);
            this->check_heavy_damage_flag(dmg);
            this->hit_flags |= 4;
            if (!test_actor_flags(ACTOR_FLAG_HIDDEN)) {
                TEffHit::create(&pos);
                trigger_switch_attack(&pos);
                try_apply_damage(&pos, (s32)dmg);
            }
        }
        break;
    default:
        dmg = 0.0f;
        break;
    }
    if (immune == 0) {
        this->sync_enemy_state(0);
    }
    if (this->is_locally_controlled()) {
        gain_photon_blast_charge(TObjPlayer::calc_photon_blast_charge(this, (s32)(20.0f * dmg)));
    }
    record_local_damage_if_enabled(this, att, (s32)dmg);
    empty_post_damage_hook(this, att);
    return dmg;
}

#pragma push
#pragma opt_common_subs off

f32 TObjChara::receive_weapon_special_attack(TObjChara *att, CollisionBody *coll) {
    DirectAttackPayload rec;
    Vec pos;
    s16 kind;
    s16 power;
    s32 blocked;
    s32 immune;
    f32 dmg;
    f32 mul;
    f32 cap;
    f32 amt;
    f32 chance;
    if (coll != NULL) {
        VecCopy(&pos, &coll->center);
    } else {
        VecCopy(&pos, &body_center);
    }
    if (att == NULL) {
        return 0.0f;
    }
    if (att->get_entity_id() == NO_ENTITY_ID) {
        return 0.0f;
    }
    kind = att->get_special_kind();
    power = att->get_special_power();
    blocked = 0;
    if (test_actor_flags(ACTOR_FLAG_INVULNERABLE)) {
        blocked = 1;
    }
    if (coll != NULL && (coll->flags & COLLISION_BODY_INVULNERABLE)) {
        blocked = 1;
    }
    if (blocked != 0) {
        switch (kind) {
        case WEAPON_SPECIAL_NONE:
            break;
        case WEAPON_SPECIAL_HP_DRAIN:
        case WEAPON_SPECIAL_TP_DRAIN:
        case WEAPON_SPECIAL_SPIRIT:
        case WEAPON_SPECIAL_BERSERK:
        case WEAPON_SPECIAL_FREEZE:
        case WEAPON_SPECIAL_FIRE:
        case WEAPON_SPECIAL_THUNDER:
            try_apply_damage(&pos, 0);
            break;
        case WEAPON_SPECIAL_EXP_DRAIN:
        case WEAPON_SPECIAL_CHARGE:
        case WEAPON_SPECIAL_PARALYSIS:
        case WEAPON_SPECIAL_INSTANT_DEATH:
        case WEAPON_SPECIAL_CONFUSE:
        case WEAPON_SPECIAL_HP_CUT:
            show_miss_popup(&pos);
            break;
        }
        if (coll != NULL) {
            coll->flags &= ~COLLISION_BODY_HIT;
        }
        return 0.0f;
    }
    attach_mine_trap(att);
    if (obj_isState2_324()) {
        immune = 1;
    } else if (att->obj_isState2_324()) {
        if (this->is_locally_controlled() && ((TObjPlayer *)att)->pk_state.is_enabled()) {
            immune = 0;
        } else {
            immune = 1;
        }
    } else {
        immune = 0;
    }
    if (game_difficulty_selection == DIFFICULTY_ULTIMATE && attacker_id < FIRST_ENEMY_ID &&
        att->has_target_attribute(TARGET_ATTRIBUTE_MACHINE) && kind != WEAPON_SPECIAL_INSTANT_DEATH &&
        kind != WEAPON_SPECIAL_FIRE && kind != WEAPON_SPECIAL_THUNDER) {
        power += 30;
    }
    dmg = 0.0f;
    rec.kind = ATTACK_KIND_PHYSICAL;
    rec.power = dmg;
    if (attacker_id < FIRST_ENEMY_ID) {
        TItem *item = ((TObjPlayer *)att)->get_equipped_weapon();
        if (item == NULL) {
            mul = 1.0f;
        } else {
            switch (item->get_item_group()) {
            case WEAPON_GROUP_SWORD:
            case WEAPON_GROUP_DAGGER:
            case WEAPON_GROUP_PARTISAN:
                mul = 0.5f;
                break;
            case WEAPON_GROUP_SLICER:
            case WEAPON_GROUP_MECHGUN:
            case WEAPON_GROUP_SHOT:
                mul = 0.33f;
                break;
            default:
                mul = 1.0f;
                break;
            }
        }
    } else {
        mul = 1.0f;
    }
    switch (kind) {
    case WEAPON_SPECIAL_HP_DRAIN:
        dmg = 0.01f * (f32)(power * this->get_actor_hp());
        cap = 30.0f * (game_difficulty_selection + 1);
        if (cap < dmg) {
            dmg = cap;
        }
        dmg *= mul;
        if (dmg < 1.0f) {
            dmg = 1.0f;
        }
        if (TObjPlayer::get_player_count() != 0) {
            if (this->is_locally_controlled() && att->obj_isState2_324()) {
                att->send_update_entity_stat(attacker_id, ENTITY_STAT_ADD_HP, (s32)dmg);
                this->send_update_entity_stat(attacker_id, ENTITY_STAT_SUBTRACT_HP, (s32)dmg);
                receive_physical_attack(att, 0.6f);
            } else if (!obj_isState2_324() || att->get_entity_id() >= FIRST_ENEMY_ID) {
                if (att->is_locally_controlled()) {
                    att->send_update_entity_stat(attacker_id, ENTITY_STAT_ADD_HP, (s32)dmg);
                    draw_hp_label(this, &pos, 10, dmg);
                    subtract_actor_hp(this, dmg);
                } else if (!att->obj_isState2_324()) {
                    add_actor_hp(att, dmg);
                    dispatch_weapon_special_effect(att, this, &pos, 1);
                    subtract_actor_hp(this, dmg);
                }
                receive_physical_attack(att, 0.6f);
            }
        } else {
            if (att->is_locally_controlled()) {
                att->send_update_entity_stat(attacker_id, ENTITY_STAT_ADD_HP, (s32)dmg);
                draw_hp_label(this, &pos, 10, dmg);
                subtract_actor_hp(this, dmg);
            } else if (!att->obj_isState2_324()) {
                add_actor_hp(att, dmg);
                dispatch_weapon_special_effect(att, this, &pos, 1);
                subtract_actor_hp(this, dmg);
            }
            receive_physical_attack(att, 0.6f);
        }
        if (this->clamp_hp() <= 0) {
            set_actor_flags(ACTOR_FLAG_HIT | ACTOR_FLAG_DEAD);
            empty_post_damage_hook(this, att);
        } else {
            set_actor_flags(ACTOR_FLAG_HIT);
        }
        if (!test_actor_flags(ACTOR_FLAG_HIDDEN)) {
            TEffHit::create(&pos);
        }
        break;
    case WEAPON_SPECIAL_TP_DRAIN:
        if (att->has_target_attribute(TARGET_ATTRIBUTE_MACHINE)) {
            dmg = 0.0f;
            if (coll != NULL) {
                coll->flags &= ~COLLISION_BODY_HIT;
            }
        } else {
            dmg = 0.01f * (f32)(power * att->get_tpmax());
            cap = 25.0f * (game_difficulty_selection + 1);
            if (cap < dmg) {
                dmg = cap;
            }
            dmg *= mul;
            if (dmg < 1.0f) {
                dmg = 1.0f;
            }
            if (TObjPlayer::get_player_count() != 0) {
                if (this->is_locally_controlled() && att->obj_isState2_324()) {
                    att->send_update_entity_stat(attacker_id, ENTITY_STAT_ADD_TP, (s32)dmg);
                    this->send_update_entity_stat(attacker_id, ENTITY_STAT_SUBTRACT_TP, (s32)dmg);
                    receive_physical_attack(att, 0.6f);
                } else if (!obj_isState2_324() || att->get_entity_id() >= FIRST_ENEMY_ID) {
                    if (att->is_locally_controlled()) {
                        att->send_update_entity_stat(attacker_id, ENTITY_STAT_ADD_TP, (s32)dmg);
                        show_tp_font(this, &pos, 10, dmg);
                        subtract_actor_tp((s32)dmg);
                    } else if (!att->obj_isState2_324()) {
                        add_actor_tp(att, dmg);
                        dispatch_weapon_special_effect(att, this, &pos, 1);
                        subtract_actor_tp((s32)dmg);
                    }
                    receive_physical_attack(att, 0.6f);
                }
            } else {
                if (att->is_locally_controlled()) {
                    att->send_update_entity_stat(attacker_id, ENTITY_STAT_ADD_TP, (s32)dmg);
                    show_tp_font(this, &pos, 10, dmg);
                    subtract_actor_tp((s32)dmg);
                } else if (!att->obj_isState2_324()) {
                    add_actor_tp(att, dmg);
                    dispatch_weapon_special_effect(att, this, &pos, 1);
                    subtract_actor_tp((s32)dmg);
                }
                receive_physical_attack(att, 0.6f);
            }
        }
        set_actor_flags(ACTOR_FLAG_HIT);
        if (!test_actor_flags(ACTOR_FLAG_HIDDEN)) {
            TEffHit::create(&pos);
        }
        break;
    case WEAPON_SPECIAL_EXP_DRAIN:
        if (is_boss_area()) {
            if (coll != NULL) {
                coll->flags &= ~COLLISION_BODY_HIT;
            }
        } else if (entity_id < FIRST_ENEMY_ID) {
            dmg = 0.0f;
            show_miss_popup(&pos);
            if (coll != NULL) {
                coll->flags &= ~COLLISION_BODY_HIT;
            }
        } else {
            dmg = 0.01f * (f32)(power * this->obj_getPtr2B0_1C());
            cap = 20.0f * (game_difficulty_selection + 1);
            if (cap < dmg) {
                dmg = cap;
            }
            dmg *= mul;
            if (dmg < 1.0f) {
                dmg = 1.0f;
            }
            if (immune == 0) {
                if (this->is_locally_controlled()) {
                    consume_timer_field((s32)dmg);
                }
                att->add_actor_exp((s32)dmg);
            }
            set_actor_flags(ACTOR_FLAG_HIT);
            dispatch_weapon_special_effect(att, this, &pos, 1);
            if (!test_actor_flags(ACTOR_FLAG_HIDDEN)) {
                TEffHit::create(&pos);
                display_exp_gain(this, &pos, 10, dmg);
            }
        }
        receive_physical_attack(att, 0.6f);
        break;
    case WEAPON_SPECIAL_CHARGE: {
        f32 cost = 200.0f;
        if (!test_actor_flags(ACTOR_FLAG_HIDDEN)) {
            dispatch_weapon_special_effect(att, this, &pos, 1);
        }
        if (cost <= (f32)att->get_actor_meseta()) {
            if (TObjPlayer::get_player_count() != 0) {
                if (this->is_locally_controlled() && att->obj_isState2_324()) {
                    att->send_update_entity_stat(attacker_id, ENTITY_STAT_SPEND_MESETA, (s32)cost);
                    receive_physical_attack(att, 3.0f);
                } else if (!obj_isState2_324() || att->get_entity_id() >= FIRST_ENEMY_ID) {
                    att->try_spend_actor_meseta((s32)cost);
                    show_meseta_label(att, &att->body_center, 0, -cost);
                    receive_physical_attack(att, 3.0f);
                }
            } else {
                if (immune == 0) {
                    att->try_spend_actor_meseta((s32)cost);
                    show_meseta_label(att, &att->body_center, 0, -cost);
                }
                receive_physical_attack(att, 3.0f);
            }
        } else {
            actorFlags |= ACTOR_FLAG_ATTACK_MISSED;
            show_miss_popup(&pos);
            if (coll != NULL) {
                coll->flags &= ~COLLISION_BODY_HIT;
            }
        }
        dmg = 0.0f;
        break;
    }
    case WEAPON_SPECIAL_SPIRIT:
        if (!test_actor_flags(ACTOR_FLAG_HIDDEN)) {
            dispatch_weapon_special_effect(att, this, &pos, 1);
        }
        amt = 0.2f * (f32)att->get_actor_tp();
        if (10.0f <= (f32)att->get_actor_tp()) {
            if (TObjPlayer::get_player_count() != 0) {
                if (this->is_locally_controlled() && att->obj_isState2_324()) {
                    att->send_update_entity_stat(attacker_id, ENTITY_STAT_SUBTRACT_TP, (s32)amt);
                    receive_physical_attack(att, 3.0f);
                } else if (!obj_isState2_324() || att->get_entity_id() >= FIRST_ENEMY_ID) {
                    att->subtract_actor_tp((s32)amt);
                    receive_physical_attack(att, 3.0f);
                }
            } else {
                att->subtract_actor_tp((s32)amt);
                receive_physical_attack(att, 3.0f);
            }
        } else {
            actorFlags |= ACTOR_FLAG_ATTACK_MISSED;
            show_miss_popup(&pos);
            if (coll != NULL) {
                coll->flags &= ~COLLISION_BODY_HIT;
            }
        }
        dmg = 0.0f;
        break;
    case WEAPON_SPECIAL_BERSERK:
        if (!test_actor_flags(ACTOR_FLAG_HIDDEN)) {
            dispatch_weapon_special_effect(att, this, &pos, 1);
        }
        amt = 0.25f * (f32)att->get_actor_hp();
        if (1.0f < (f32)att->get_actor_hp()) {
            if (TObjPlayer::get_player_count() != 0) {
                if (this->is_locally_controlled() && att->obj_isState2_324()) {
                    att->send_update_entity_stat(attacker_id, ENTITY_STAT_SUBTRACT_HP, (s32)amt);
                    receive_physical_attack(att, 3.0f);
                } else if (!obj_isState2_324() || att->get_entity_id() >= FIRST_ENEMY_ID) {
                    subtract_actor_hp(att, amt);
                    receive_physical_attack(att, 3.0f);
                }
            } else {
                att->damage_hp((s32)amt);
                if (att->is_locally_controlled()) {
                    u16 id = att->get_entity_id();
                    send_6x2F_change_player_hp(id, id, att->get_actor_hp());
                }
                receive_physical_attack(att, 3.0f);
            }
        } else {
            actorFlags |= ACTOR_FLAG_ATTACK_MISSED;
            show_miss_popup(&pos);
            if (coll != NULL) {
                coll->flags &= ~COLLISION_BODY_HIT;
            }
        }
        dmg = 0.0f;
        break;
    case WEAPON_SPECIAL_FREEZE:
        chance = mul * (0.01f * (f32)(power - stat_block->esp));
        if (chance < 0.0f) {
            chance = 0.0f;
        }
        if (calc_freeze_chance(this, att, this, chance) != 0) {
            if (!test_actor_flags(ACTOR_FLAG_HIDDEN)) {
                TEffHit::create(&pos);
                dispatch_weapon_special_effect(att, this, &pos, 1);
            }
            if (immune == 0) {
                apply_movement_ailment(0);
                receive_physical_attack(att, 0.6f);
            }
        } else {
            show_miss_popup(&pos);
            if (coll != NULL) {
                coll->flags &= ~COLLISION_BODY_HIT;
            }
        }
        dmg = 0.0f;
        break;
    case WEAPON_SPECIAL_PARALYSIS:
        if (random_ratio() < mul * (0.01f * (f32)(power - stat_block->esp))) {
            if (!test_actor_flags(ACTOR_FLAG_HIDDEN)) {
                TEffHit::create(&pos);
                dispatch_weapon_special_effect(att, this, &pos, 1);
            }
            if (immune == 0) {
                if (entity_id >= FIRST_ENEMY_ID) {
                    apply_paralysis();
                }
                receive_physical_attack(att, 0.6f);
            }
        } else {
            show_miss_popup(&pos);
            if (coll != NULL) {
                coll->flags &= ~COLLISION_BODY_HIT;
            }
        }
        dmg = 0.0f;
        break;
    case WEAPON_SPECIAL_FIRE:
        rec.kind = ATTACK_KIND_FIRE;
        rec.power = 5.0f * __fmadds(20.0f, 1.0f + (f32)power, (f32)att->get_actor_level_index() / (5.0f - (f32)power));
        dmg = rec.power * (0.002f * (f32)(100 - element_resist[ELEMENT_FIRE]));
        if (immune == 0) {
            subtract_actor_hp(this, dmg);
            if (this->clamp_hp() <= 0) {
                set_actor_flags(ACTOR_FLAG_DEAD);
                empty_post_damage_hook(this, att);
            }
        }
        set_actor_flags(ACTOR_FLAG_HIT);
        this->check_heavy_damage_flag(dmg);
        hit_flags |= 4;
        if (!test_actor_flags(ACTOR_FLAG_HIDDEN)) {
            TEffHit::create(&pos);
            this->trigger_switch_attack(&pos);
            try_apply_damage(&pos, (s32)dmg);
            dispatch_weapon_special_effect(att, this, &pos, 1);
        }
        break;
    case WEAPON_SPECIAL_THUNDER:
        rec.kind = ATTACK_KIND_THUNDER;
        rec.power = 5.0f * __fmadds(20.0f, 1.0f + (f32)power, (f32)att->get_actor_level_index() / (5.0f - (f32)power));
        dmg = rec.power * (0.002f * (f32)(100 - element_resist[ELEMENT_THUNDER]));
        if (immune == 0) {
            subtract_actor_hp(this, dmg);
            if (this->clamp_hp() <= 0) {
                set_actor_flags(ACTOR_FLAG_DEAD);
                empty_post_damage_hook(this, att);
            }
        }
        set_actor_flags(ACTOR_FLAG_HIT);
        this->check_heavy_damage_flag(dmg);
        hit_flags |= 4;
        if ((this->is_locally_controlled() || ((TObjPlayer *)att)->is_local_player()) &&
            calc_shock_chance(this, att, this, dmg) != 0) {
            apply_shock_status();
        }
        if (!test_actor_flags(ACTOR_FLAG_HIDDEN)) {
            dispatch_weapon_special_effect(att, this, &pos, 1);
            activate_switch_attacks(&pos);
            try_apply_damage(&pos, (s32)dmg);
        }
        break;
    case WEAPON_SPECIAL_INSTANT_DEATH:
        mul *= 0.01f * (f32)(power - element_resist[ELEMENT_DARK]);
        if (entity_id < FIRST_ENEMY_ID) {
            mul -= 0.5f;
        }
        if (random_ratio() < mul && !is_boss_area()) {
            if (!test_actor_flags(ACTOR_FLAG_HIDDEN)) {
                dispatch_weapon_special_effect(att, this, &pos, 1);
            }
            if (immune == 0) {
                this->get_actor_hp();
                set_hp_clamped(0);
                set_actor_flags(ACTOR_FLAG_HIT | ACTOR_FLAG_DEAD);
                empty_post_damage_hook(this, att);
            }
        } else {
            show_miss_popup(&pos);
            if (coll != NULL) {
                coll->flags &= ~COLLISION_BODY_HIT;
            }
        }
        dmg = 0.0f;
        break;
    case WEAPON_SPECIAL_CONFUSE:
        if (random_ratio() < mul * (0.01f * (f32)(power - stat_block->esp))) {
            rec.kind = ATTACK_KIND_CONFUSE;
            rec.power = 0.0f;
            receive_direct_attack(att, rec, coll, -1, -1);
            if (!test_actor_flags(ACTOR_FLAG_HIDDEN)) {
                dispatch_weapon_special_effect(att, this, &pos, 1);
            }
        }
        receive_physical_attack(att, 0.6f);
        dmg = 0.0f;
        break;
    case WEAPON_SPECIAL_HP_CUT:
        if (is_boss_area()) {
            dmg = 0.0f;
            show_miss_popup(&pos);
            if (coll != NULL) {
                coll->flags &= ~COLLISION_BODY_HIT;
            }
        } else if (entity_id < FIRST_ENEMY_ID) {
            dmg = 0.0f;
            show_miss_popup(&pos);
            if (coll != NULL) {
                coll->flags &= ~COLLISION_BODY_HIT;
            }
        } else if (random_ratio() < 0.5f) {
            dmg = mul * (__fnmsubs(0.01f, (f32)power, 1.0f) * (f32)this->get_actor_hp());
            if (dmg < 1.0f) {
                dmg = 1.0f;
            }
            if (immune == 0) {
                subtract_actor_hp(this, dmg);
                if (this->clamp_hp() <= 0) {
                    set_actor_flags(ACTOR_FLAG_DEAD);
                    empty_post_damage_hook(this, att);
                }
            }
            set_actor_flags(ACTOR_FLAG_HIT);
            if (!test_actor_flags(ACTOR_FLAG_HIDDEN)) {
                dispatch_weapon_special_effect(att, this, &pos, 1);
            }
        } else {
            dmg = 0.0f;
            show_miss_popup(&pos);
            if (coll != NULL) {
                coll->flags &= ~COLLISION_BODY_HIT;
            }
        }
        break;
    default:
        dmg = 0.0f;
        break;
    }
    if (immune == 0) {
        sync_enemy_state(0);
    }
    if (this->is_locally_controlled()) {
        gain_photon_blast_charge(TObjPlayer::calc_photon_blast_charge(this, (s32)(20.0f * dmg)));
    }
    record_local_damage_if_enabled(this, att, (s32)dmg);
    return dmg;
}

#pragma pop

void apply_actor_gravity(TObjEnemy *enemy, s32 *ground_position, f32 hover_height) {
    Vec position;
    f32 y;
    s32 grounded;
    VecCopy(&position, &enemy->position);
    grounded = project_actor_to_ground(enemy, &position, &enemy->ground_normal);
    if (ground_position != NULL) {
        VecCopy((Vec *)ground_position, &position);
    }
    if (grounded != 0) {
        enemy->velocity.y += -0.10888889f;
        enemy->position.y += enemy->velocity.y;
        y = position.y + hover_height;
        position.y = y;
        if (enemy->position.y <= y) {
            enemy->position.y = y;
            enemy->velocity.y = 0.0f;
            enemy->actorFlags = (s32)(enemy->actorFlags | ACTOR_FLAG_ON_GROUND);
            return;
        }
        enemy->actorFlags = (s32)(enemy->actorFlags & ~ACTOR_FLAG_ON_GROUND);
        return;
    }
    enemy->actorFlags = (s32)(enemy->actorFlags & ~ACTOR_FLAG_ON_GROUND);
}

s32 TObjChara::is_actor_cadence_frame(s32 x) {
    s32 g = actor_frame_tick % x;
    if ((this->entity_id % x) == g) {
        return 1;
    }
    return 0;
}

u16 find_nearest_visible_player(TObjChara *searcher, Vec *direction, f32 range) {
    f32 best = range * range;
    u16 result = NO_ENTITY_ID;
    Vec diff = nearest_player_zero_vec;
    f32 dist;
    TObjPlayer *player;
    s32 i;
    for (i = 0; i < registered_player_count; i++) {
        player = TObjPlayer::get_player_data(i);
        if (player != NULL && player->entity_id < FIRST_ENEMY_ID &&
            !(player->actorFlags & (ACTOR_FLAG_DEAD | ACTOR_FLAG_HIDDEN))) {
            if (player->get_floor() == get_current_floor()) {
                VecCopy(&diff, &player->body_center);
                subtract_vector(&diff, &searcher->body_center);
                dist = (diff.x * diff.x) + (diff.z * diff.z);
                if (dist < best && check_path_obstructed(searcher, &player->body_center) == 0) {
                    best = dist;
                    result = player->entity_id;
                    if (direction != NULL) {
                        VecCopy(direction, &diff);
                    }
                }
            }
        }
    }
    return result;
}

u16 find_nearest_hittable_enemy(TObjBase *searcher, Vec *direction, f32 range) {
    Vec pos;
    f32 best;
    f32 dist;
    u16 result;
    s32 i;
    TObjCollidable *p;
    best = range * range;
    result = NO_ENTITY_ID;
    for (i = registered_player_count; i < registered_player_count + registered_enemy_count; i++) {
        p = TObjPlayer::get_player_data(i);
        if (p == NULL) {
            break;
        }
        if (obj_is_hit_receivable(p)) {
            u16 id = p->get_entity_id();
            if (id >= FIRST_ENEMY_ID && id < FIRST_OBJECT_ID &&
                !(p->actorFlags & (ACTOR_FLAG_DEAD | ACTOR_FLAG_HIDDEN))) {
                dist = calc_xz_distance_sq(searcher, p, &pos);
                if (dist < best) {
                    best = dist;
                    result = p->entity_id;
                    if (direction != NULL) {
                        VecCopy(direction, &pos);
                    }
                }
            }
        }
    }
    return result;
}

s32 TObjChara::damage_hp(s32 amount) {
    if (obj_isState2_324()) {
        return 0;
    }
    return subtract_actor_hp(this, amount);
}

// Callers pass whole s32 damage sums; only the low 16 bits count, the width of hp.
s32 subtract_actor_hp(TObjChara *actor, s32 amount) {
    if (static_cast<s16>(amount) < 0) {
        return 0;
    }
    actor->hp = static_cast<s16>(actor->hp - amount);
    if (actor->hp < 0) {
        actor->hp = 0;
        return 0;
    }
    return 1;
}

#pragma push
#pragma scheduling off

s32 add_actor_hp(TObjChara *actor, s16 amount) {
    if (amount < 0) {
        return 0;
    }
    actor->hp = static_cast<s16>(actor->hp + amount);
    if (actor->hp > actor->hpmax) {
        actor->hp = actor->hpmax;
        return 0;
    }
    return 1;
}

#pragma pop

void TObjChara::set_hp_clamped(s16 value) {
    this->hp = value;
    clamp_hp_value(&this->hp);
}

s32 TObjChara::clamp_hp_value(s16 *value) {
    s16 hpmax;
    s16 current;
    current = *value;
    if (current < 0) {
        *value = 0;
        return 0;
    }
    hpmax = this->hpmax;
    if (current > hpmax) {
        *value = hpmax;
        return 0;
    }
    return 1;
}

s32 add_actor_hp_bonus(TObjChara *actor, s32 amount) {
    actor->hp_bonus = static_cast<s16>(static_cast<u32>(actor->hp_bonus) + static_cast<u32>(amount));
    if (actor->hp_bonus < 0) {
        actor->hp_bonus = 0;
        return 0;
    }
    return 1;
}

int TObjPlayer::get_hp_material_points() {
    int raw_bonus;
    s16 bonus;
    raw_bonus = this->hp_bonus;
    bonus = raw_bonus;
    if (bonus < 0) {
        return 0U;
    }
    if (bonus <= 250) {
        return (u8)bonus;
    }
    return 0xFAU;
}

s32 TObjChara::check_can_act(s32 dmg) {
    if (obj_isState2_324()) {
        return 0;
    }
    return subtract_actor_tp(dmg);
}

s32 TObjChara::subtract_actor_tp(s32 amount) {
    tp = static_cast<s16>(static_cast<u32>(tp) - static_cast<u32>(amount));
    if (tp < 0) {
        tp = 0;
        return 0;
    }
    return 1;
}

s32 add_actor_tp(TObjChara *actor, s16 amount) {
    actor->tp += amount;
    if (actor->tp > actor->tpmax) {
        actor->tp = actor->tpmax;
        return 0;
    }
    return 1;
}

s32 add_actor_tp_bonus(TObjChara *actor, s32 amount) {
    actor->tp_bonus = static_cast<s16>(static_cast<u32>(actor->tp_bonus) + static_cast<u32>(amount));
    if (actor->tp_bonus < 0) {
        actor->tp_bonus = 0;
        return 0;
    }
    return 1;
}

int TObjPlayer::get_tp_materials_clamped() {
    int raw_bonus;
    s16 bonus;
    raw_bonus = this->tp_bonus;
    bonus = raw_bonus;
    if (bonus < 0) {
        return 0U;
    }
    if (bonus <= 250) {
        return (u8)bonus;
    }
    return 0xFAU;
}

s32 TObjChara::add_actor_exp(s32 amount) {
    player_stats *stats;
    int max_exp;
    player_stats *first_stats;
    first_stats = this->stat_block;
    first_stats->exp = first_stats->exp + amount;
    stats = this->stat_block;
    max_exp = 99999999;
    if (max_exp < (s32)stats->exp) {
        stats->exp = max_exp;
        return 0;
    }
    return 1;
}

s32 TObjChara::consume_timer_field(s32 amount) {
    this->stat_block->exp -= amount;
    if (this->stat_block->exp < 0) {
        this->stat_block->exp = 0;
        return 0;
    }
    return 1;
}

s32 TObjPlayer::add_capped_counter_999(s32 amount) {
    this->kill_count = (s16)(this->kill_count + amount);
    if (this->kill_count > 999) {
        this->kill_count = 999;
        return 0;
    }
    return 1;
}

s32 TObjChara::get_actor_level_index() {
    return this->stat_block->level;
}

s32 TObjPlayer::add_meseta(s32 amount) {
    s32 limit = MESETA_MAX;
    int maximum;
    this->stat_block->meseta += amount;
    maximum = limit;
    if (maximum < (s32)this->stat_block->meseta) {
        this->stat_block->meseta = maximum;
        return 0;
    }
    return 1;
}

s32 TObjChara::try_spend_actor_meseta(s32 amount) {
    player_stats *stats = this->stat_block;
    s32 held = stats->meseta;
    if (held < amount) {
        return 0;
    }
    stats->meseta = held - amount;
    return 1;
}

void TObjEnemy::draw_ground_shadow(const Vec *scale, s32 forceDraw) {
    s32 rotationX;
    s32 rotationZ;

    (void)&subtractive_rng_ratio_divisor;
    push_matrix();
    direction_to_rotation_xz((u8 *)&ground_normal, &rotationX, &rotationZ);
    translate_matrix(0, position.x, 0.3f + position.y, position.z);
    rotate_matrix_z(0, rotationZ);
    rotate_matrix_x(0, rotationX);
    rotate_matrix_y(0, rotation.y);
    rotate_matrix_x(0, -ANGLE_DEGREES(90));
    if (scale != NULL) {
        scale_matrix(0, scale->x, scale->z, 1.0f);
    }
    draw_blob_shadow(forceDraw);
    pop_matrix();
}

f32 TObjChara::random_ratio() {
    if (get_main_phase() == MAIN_PHASE_OFFLINE_GAME) {
        return (1.0f / 32768.0f) * (f32)rand();
    }
    return rng.next_ratio();
}

void TObjChara::refresh_target() {}

void TObjChara::attach_mine_trap(TObjBase *attacker) {
    if (attacker != NULL) {
        record_attack_source(attacker->get_entity_id());
    }
}

void TObjChara::record_attack_source(u16 id) {
    if (id != NO_ENTITY_ID) {
        attacker_id = id;
        if (attacker_id < FIRST_ENEMY_ID && is_entity_locally_controlled(attacker_id)) {
            if (!is_split_screen()) {
                local_attacker_id = attacker_id;
            } else {
                add_id_to_slots(id);
            }
        }
    }
}

u16 TObjChara::get_local_attacker_id() {
    return this->local_attacker_id;
}

void TObjChara::assign_slots_from_list(TObjChara *source) {
    s32 i;

    if (source != NULL) {
        if (is_split_screen()) {
            i = 0;
            do {
                add_id_to_slots(source->get_attack_credit_slot(i));
                i += 1;
            } while (i != 4);
            return;
        }
        if (local_attacker_id == NO_ENTITY_ID) {
            local_attacker_id = source->get_local_attacker_id();
        }
    }
}

void TObjChara::gain_photon_blast_charge(f32) {}

void TObjChara::spend_photon_blast_charge(f32) {}

void TObjChara::gain_photon_blast_chain_charge(f32) {}

void TObjChara::send_status_effect_add(StatStatusReceipt) {}

#pragma push
#pragma opt_pointer_analysis on

void record_local_damage_if_enabled(TObjChara *victim, TObjBase *attacker, s32 damage) {
    if ((((lobby_rule_settings.get_rules_active() == 1) && victim->is_locally_controlled()) && (damage > 0)) &&
        (attacker != NULL)) {
        record_damage_stats(victim, attacker, damage);
    }
}

#pragma pop

void empty_post_damage_hook(void *defender, void *attacker) {}

void TObjChara::send_update_entity_stat(u16 target, s32 which, s32 amount) {
    G_UpdateEntityStat_6x9A pkt;
    pkt.init();
    pkt.header.client_id = entity_id;
    pkt.entity_index = target;
    pkt.what = which;
    pkt.amount = amount;
    pkt.send();
}

void handle_6x9A_update_entity_stat(game_subcommand *subcommand) {
    G_UpdateEntityStat_6x9A *command = static_cast<G_UpdateEntityStat_6x9A *>(subcommand);
    s16 v;
    TObjPlayer *player;
    s32 amount;
    if (command == NULL) {
        return;
    }
    command->bswap();
    if (command->header.client_id >= FIRST_ENEMY_ID) {
        return;
    }
    player = get_player_by_client_id(command->header.client_id);
    if (player == NULL) {
        return;
    }
    amount = command->amount;
    switch (command->what) {
    case ENTITY_STAT_SUBTRACT_HP: {
        v = amount;
        subtract_actor_hp(player, v);
        if (is_entity_locally_controlled(command->entity_index)) {
            draw_hp_label(player, &player->body_center, 10, v);
        } else {
            draw_hp_label(player, &player->body_center, 10, -amount);
        }
        break;
    }
    case ENTITY_STAT_SUBTRACT_TP: {
        v = amount;
        player->subtract_actor_tp(v);
        if (is_entity_locally_controlled(command->entity_index)) {
            show_tp_font(player, &player->body_center, 10, v);
        } else {
            show_tp_font(player, &player->body_center, 10, -amount);
        }
        break;
    }
    case ENTITY_STAT_SPEND_MESETA:
        player->try_spend_actor_meseta(amount);
        show_meseta_label(player, &player->body_center, 10, -amount);
        break;
    case ENTITY_STAT_ADD_HP: {
        v = amount;
        add_actor_hp(player, v);
        draw_hp_label(player, &player->body_center, 10, v);
        player->spawn_recovery_effect();
        break;
    }
    case ENTITY_STAT_ADD_TP: {
        v = amount;
        add_actor_tp(player, v);
        show_tp_font(player, &player->body_center, 10, v);
        player->spawn_recovery_effect();
        break;
    }
    }
}

s32 is_entity_locally_controlled(u16 id) {
    TObjCollidable *p;
    if (id == NO_ENTITY_ID || id >= FIRST_ENEMY_ID) {
        return 0;
    }
    p = find_entity_by_id(id);
    if (p == 0) {
        return 0;
    }
    return static_cast<TObjChara *>(p)->is_locally_controlled();
}

void TObjChara::apply_switch_attack() {
    TParticleCtrl *particle_effect_with_flags;

    particle_effect_with_flags = spawn_particle_effect_with_flags(&this->body_center, 509, 0x50);
    if (particle_effect_with_flags != 0) {
        particle_effect_with_flags->set_owner_id(get_entity_id());
    }
}

void TObjChara::enemy_spawn_jellen_effect() {
    Angle3 rotation;
    TParticleCtrl *oneshot_particle_emitter;
    rotation.y = 0;
    rotation.x = 0;
    rotation.z = -ANGLE_DEGREES(180);
    oneshot_particle_emitter = create_oneshot_particle_emitter(&this->body_center, &rotation, 509, 0x50);
    if (oneshot_particle_emitter != 0) {
        oneshot_particle_emitter->set_owner_id(get_entity_id());
    }
}

void TObjChara::trigger_switch_attack() {
    TParticleCtrl *particle_effect_with_flags;

    particle_effect_with_flags = spawn_particle_effect_with_flags(&this->body_center, 510, 0x50);
    if (particle_effect_with_flags != 0) {
        particle_effect_with_flags->set_owner_id(get_entity_id());
    }
}

void TObjChara::enemy_spawn_zalure_effect() {
    Angle3 rotation;
    TParticleCtrl *oneshot_particle_emitter;
    rotation.y = 0;
    rotation.x = 0;
    rotation.z = -ANGLE_DEGREES(180);
    oneshot_particle_emitter = create_oneshot_particle_emitter(&this->body_center, &rotation, 510, 0x50);
    if (oneshot_particle_emitter != 0) {
        oneshot_particle_emitter->set_owner_id(get_entity_id());
    }
}

void TObjChara::recalc_stats() {}

s32 TObjChara::sync_enemy_state(s32) {
    return 0;
}

void TObjPlayer::clear_s16_arrays(TObjChara *p) {
    for (s32 i = 0; i < 4; i++) {
        p->clear_attack_credit_slot(i);
    }
}

void TObjChara::add_id_to_slots(u16 id) {
    s32 i;

    i = 0;
    do {
        if (id == get_attack_credit_slot(i)) {
            return;
        }
        if (get_attack_credit_slot(i) == 0xFFFF) {
            set_attack_credit_slot(i, id);
            return;
        }
        i++;
    } while (i < 4);
}

void TObjChara::apply_anti_technique(s32 level) {
    if (level >= 0) {
        switch (this->get_status_effect_type(STATUS_SLOT_AILMENT_A)) {
        case ATTACK_KIND_POISON:
            this->actorFlags &= ~ACTOR_STATUS_SLOT0_MASK;
            this->status_effects[STATUS_SLOT_AILMENT_A].clear();
        }
    }
    if (level >= 1) {
        switch (this->get_status_effect_type(STATUS_SLOT_AILMENT_B)) {
        case ATTACK_KIND_THUNDER:
            adjust_evp((int)((f32)this->get_base_evp() * -this->get_status_effect_amount(STATUS_SLOT_AILMENT_B)));
            this->actorFlags &= ~ACTOR_STATUS_SLOT1_MASK;
            this->status_effects[STATUS_SLOT_AILMENT_B].clear();
        }
    }
    if (level >= 2) {
        switch (this->get_status_effect_type(STATUS_SLOT_AILMENT_A)) {
        case ATTACK_KIND_PARALYSIS:
            adjust_evp((int)((f32)this->get_base_evp() * -this->get_status_effect_amount(STATUS_SLOT_AILMENT_A)));
            this->actorFlags &= ~ACTOR_STATUS_SLOT0_MASK;
            this->status_effects[STATUS_SLOT_AILMENT_A].clear();
        }
    }
    if (level >= 3) {
        switch (this->get_status_effect_type(STATUS_SLOT_AILMENT_B)) {
        case ATTACK_KIND_CONFUSE:
            this->actorFlags &= ~ACTOR_STATUS_SLOT1_MASK;
            this->status_effects[STATUS_SLOT_AILMENT_B].clear();
        }
    }
    if (level >= 4) {
        switch (this->get_status_effect_type(STATUS_SLOT_AILMENT_B)) {
        case ATTACK_KIND_SLOW:
            this->actorFlags &= ~ACTOR_STATUS_SLOT1_MASK;
            this->status_effects[STATUS_SLOT_AILMENT_B].clear();
        }
    }
    if (level >= 5) {
        switch (this->get_status_effect_type(STATUS_SLOT_ATTACK)) {
        case ATTACK_KIND_JELLEN:
            this->adjust_atp((int)((f32)this->get_base_atp() * -this->get_status_effect_amount(STATUS_SLOT_ATTACK)));
            this->adjust_atp_range(
                (int)((f32)this->get_base_atp_range() * -this->get_status_effect_amount(STATUS_SLOT_ATTACK)));
            this->status_effects[STATUS_SLOT_ATTACK].clear();
        }
        switch (this->get_status_effect_type(STATUS_SLOT_DEFENSE)) {
        case ATTACK_KIND_ZALURE:
            this->adjust_dfp((int)((f32)this->get_base_dfp() * -this->get_status_effect_amount(STATUS_SLOT_DEFENSE)));
            this->status_effects[STATUS_SLOT_DEFENSE].clear();
        }
    }
    if (level >= 6) {
        switch (this->get_status_effect_type(STATUS_SLOT_AILMENT_B)) {
        case ATTACK_KIND_ICE:
            adjust_evp((int)((f32)this->get_base_evp() * -this->get_status_effect_amount(STATUS_SLOT_AILMENT_B)));
            this->actorFlags &= ~ACTOR_STATUS_SLOT1_MASK;
            this->status_effects[STATUS_SLOT_AILMENT_B].clear();
        }
    }
    low_game_flags = actorFlags & ACTOR_STATUS_AILMENT_MASK;
    clear_actor_flags(ACTOR_FLAG_ACTION_HOLD);
    this->status_effects[STATUS_SLOT_ACTION_HOLD].clear();
}

s16 TObjChara::clamp_hp() {
    s16 max_hp;
    s16 hp;

    hp = (this->hp);
    if (hp < 0) {
        (this->hp) = 0;
    } else {
        max_hp = (this->hpmax);
        if (max_hp < hp) {
            (this->hp) = max_hp;
        }
    }
    return (this->hp);
}

s16 TObjPlayer::clamp_tp() {
    s16 max_tp;
    s16 current;

    current = this->tp;
    if (current < 0) {
        this->tp = 0;
    } else {
        max_tp = this->tpmax;
        if (max_tp < current) {
            this->tp = max_tp;
        }
    }
    return this->tp;
}

void TObjPlayer::apply_velocity() {
    this->position.x = (f32)(this->position.x + this->velocity.x);
    this->position.y = (f32)(this->position.y + this->velocity.y);
    this->position.z = (f32)(this->position.z + this->velocity.z);
}

void TObjChara::clear_velocity() {
    velocity.z = 0.0f;
    velocity.y = 0.0f;
    velocity.x = 0.0f;
}

s32 calc_shock_chance(TObjChara *actor, TObjBase *attacker, TObjBase *target, f32 power) {
    f32 chance;

    if ((attacker->get_entity_id() >= FIRST_ENEMY_ID) && (target->get_entity_id() < FIRST_ENEMY_ID)) {
        chance = 0.75f - ((f32)(actor)->get_eth() / 100.0f);
        if (chance < 0.0f) {
            chance = 0.0f;
        }
    } else if ((s32)game_difficulty_selection == DIFFICULTY_ULTIMATE) {
        chance = 0.025f;
    } else {
        chance = 0.06666667f;
    }
    return actor->random_ratio() < chance;
}

s32 calc_freeze_chance(TObjChara *actor, TObjBase *attacker, TObjBase *target, f32 base_chance) {
    f32 chance;

    chance = base_chance;
    if ((attacker->get_entity_id() >= FIRST_ENEMY_ID) && (attacker->get_entity_id() < FIRST_OBJECT_ID) &&
        (target->get_entity_id() < FIRST_ENEMY_ID)) {
        chance = 0.75f - ((f32)(actor)->get_eic() / 100.0f);
        if (chance < 0.0f) {
            chance = 0.0f;
        }
    } else if (((s32)game_difficulty_selection == DIFFICULTY_ULTIMATE) && (0.2f < chance)) {
        chance = 0.2f;
    } else if (0.4f < chance) {
        chance = 0.4f;
    }
    return actor->random_ratio() < chance;
}

void TObjChara::spawn_poison_effect(s32 play_sound) {
    TParticleCtrl *effect;
    if (!this->test_actor_flags(ACTOR_FLAG_HIDDEN)) {
        effect = spawn_particle_effect_with_flags(&this->body_center, 37, 0x50);
        if (effect != 0) {
            effect->set_owner_id(get_entity_id());
        }
        if (play_sound != 0) {
            play_sound_effect(0xCD0B, &this->position, 0, 0);
        }
    }
}

void TObjChara::spawn_paralysis_feedback_effect(s32 play_sound) {
    TParticleCtrl *effect;
    if (!this->test_actor_flags(ACTOR_FLAG_HIDDEN)) {
        effect = spawn_particle_effect_with_flags(&this->body_center, 38, 0x50);
        if (effect != 0) {
            effect->set_owner_id(get_entity_id());
        }
        if (play_sound != 0) {
            play_sound_effect(0xB20C, &this->position, 0, 0);
        }
    }
}

void TObjChara::spawn_slow_effect(s32 play_sound) {
    TParticleCtrl *effect;
    if (!this->test_actor_flags(ACTOR_FLAG_HIDDEN)) {
        effect = spawn_particle_effect_with_flags(&this->body_center, 39, 0x50);
        if (effect != 0) {
            effect->set_owner_id(get_entity_id());
        }
        if (play_sound != 0) {
            play_sound_effect(0xB20D, &this->position, 0, 0);
        }
    }
}

void TObjChara::spawn_confusion_feedback_effect(s32 play_sound) {
    TParticleCtrl *effect;
    if (!this->test_actor_flags(ACTOR_FLAG_HIDDEN)) {
        effect = spawn_particle_effect_with_flags(&this->body_center, 36, 0x50);
        if (effect != 0) {
            effect->set_owner_id(get_entity_id());
        }
        if (play_sound != 0) {
            play_sound_effect(0xB20E, &this->position, 0, 0);
        }
    }
}

extern "C" {
void TObjChara::play_shock_feedback(s32 play_sound) {
    TParticleCtrl *effect;
    if (!this->test_actor_flags(ACTOR_FLAG_HIDDEN)) {
        effect = spawn_particle_effect_with_flags(&this->body_center, 33, 0x50);
        if (effect != 0) {
            effect->set_owner_id(get_entity_id());
        }
        if (play_sound != 0) {
            play_sound_effect(0xB210, &this->position, 0, 0);
        }
    }
}

void TObjChara::spawn_freeze_shell_effect(CollisionBody *body, s32 play_sound) {
    if (!this->test_actor_flags(ACTOR_FLAG_HIDDEN)) {
        if (body != NULL) {
            TObjFreezeShell::create(this, body, 150);
        } else if (this->bodies != NULL) {
            TObjFreezeShell::create(this, this->bodies, 150);
        }
        if (play_sound != 0) {
            play_sound_effect(0xB20F, &position, 0, 0);
        }
    }
}

void TObjChara::activate_switch_attacks(const Vec *pos) {
    if (!test_actor_flags(ACTOR_FLAG_HIDDEN)) {
        spawn_particle_effect_with_flags(pos, 185, PARTICLE_FLAG_ANY_DISTANCE);
        spawn_particle_effect_with_flags(pos, 186, PARTICLE_FLAG_ANY_DISTANCE);
        trigger_switch_attack(pos);
    }
}

s32 TObjPlayer::is_local_player() {
    if (this->get_entity_id() < FIRST_ENEMY_ID) {
        return this->is_locally_controlled();
    }
    return 0;
}

u16 TObjPlayer::get_attacker_id() {
    return this->attacker_id;
}

void TObjPlayer::set_attacker_id(u16 id) {
    this->attacker_id = id;
}

int TObjChara::has_no_target() {
    if (this->target == NULL) {
        return TRUE;
    }
    return FALSE;
}

int TObjChara::test_flag_256() {
    return this->test_actor_flags(ACTOR_FLAG_ATTACK_MISSED);
}

int TObjChara::was_hit() {
    return this->test_actor_flags(ACTOR_FLAG_HIT);
}

int TObjChara::is_actor_dead() {
    return this->test_actor_flags(ACTOR_FLAG_DEAD);
}

int TObjChara::test_flag_1000() {
    return this->test_actor_flags(0x1000);
}

s32 TObjChara::check_heavy_damage_flag(f32 dmg) {
    if ((0.25f * (f32)this->hpmax) < dmg) {
        actorFlags |= ACTOR_FLAG_HEAVY_DAMAGE;
        return 1;
    }
    return 0;
}
}
