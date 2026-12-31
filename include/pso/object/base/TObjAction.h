#ifndef PSO_OBJECT_BASE_TOBJACTION_H
#define PSO_OBJECT_BASE_TOBJACTION_H
#include "types.h"
#include "pso/object/base/TObjMotion.h"
#include "pso/player/PlayerStats.h"
#include "pso/player/PlayerAttackParams.h"
#include "pso/system/vector.h"
#include "pso/map/CsnGroundCandidates.h"
#include "pso/system/SubtractiveRng.h"
#include "pso/item/WeaponAttribute.h"
#include "pso/object/base/DirectAttackPayload.h"
#include "pso/object/base/ElementId.h"
#include "pso/object/base/StatusEffectSlot.h"
#include "pso/enemy/EnemyTargeting.h"
#include "pso/object/base/HitEligibility.h"
#include "pso/player/LocalClientId.h"

struct Vec;
struct TObjEnemy;
struct player_stats;
struct ActorParamBlock;
struct AttackParams;
struct ControllerInputContext;
struct CsnGroup;
struct CsnHit;

// What a 6x9A (TObjAction::send_update_entity_stat) does to the player, named after the calls
// handle_6x9A_update_entity_stat makes for each.
enum entity_stat_change {
    ENTITY_STAT_SUBTRACT_HP = 0,
    ENTITY_STAT_SUBTRACT_TP = 1,
    ENTITY_STAT_SPEND_MESETA = 2,
    ENTITY_STAT_ADD_HP = 3,
    ENTITY_STAT_ADD_TP = 4,
};

// One row of a character's status effects (status_effect_slot).
struct StatusEffect {
    StatusEffect();
    void clear();
    void bswap();
    s32 type;
    f32 amount;
    s32 timer; // frames left
};

// TObjAction::target_attribute_mask bits: the kind of target a weapon's attribute bonus (WeaponAttribute::area) hits.
enum target_attribute {
    TARGET_ATTRIBUTE_NATIVE = 0x1,
    TARGET_ATTRIBUTE_A_BEAST = 0x2,
    TARGET_ATTRIBUTE_MACHINE = 0x4, // also androids
    TARGET_ATTRIBUTE_DARK = 0x8,
    // Olga Flow's, whose attribute changes: the lock-on window shows "???" for its type (LOCK_ON_ENEMY_TYPE_HIDDEN)
    TARGET_ATTRIBUTE_HIDDEN = 0x40,
};

// TObjAction::control_state: what drives the actor. TObjPlayer::setup_control_role picks it from the player's
// control role; other actors keep NONE.
enum chara_control_state {
    CONTROL_STATE_NONE = 0,
    CONTROL_STATE_LOCAL = 1,      // this machine's pad (is_locally_controlled)
    CONTROL_STATE_REMOTE = 2,     // another machine: its packets
    CONTROL_STATE_LOCAL_NPC = 3,  // an NPC partner this machine's TNpcPlayer drives
    CONTROL_STATE_SCRIPT = 6,     // a script (is_script_controlled)
    CONTROL_STATE_FIXED_POSE = 7, // none: it holds a fixed pose (is_in_fixed_pose)
};

class TObjAction : public TObjMotion {
public:
    TObjAction(TObject *parent);
    f32 random_ratio();
    // A random integer from 0 up to `range` (random_ratio scaled).
    s32 actor_rand_int(s32 range);
    virtual ~TObjAction();
    f32 get_frame();
    s16 get_actor_hp();
    s16 get_hpmax();
    s16 get_actor_tp();
    s16 get_tpmax();
    // The meseta in its stat block.
    s32 get_actor_meseta();
    // Takes `amount` meseta from its stat block; 0 when it holds less.
    s32 try_spend_actor_meseta(s32 amount);
    s32 is_local_npc();
    s32 is_remotely_controlled();
    // CONTROL_STATE_LOCAL: this machine drives it.
    s32 is_locally_controlled();
    // CONTROL_STATE_SCRIPT: a script drives it.
    s32 is_script_controlled();
    // A player this machine drives.
    s32 is_local_player();
    // CONTROL_STATE_FIXED_POSE: the owner holds a fixed pose its mag aligns to.
    s32 is_in_fixed_pose();
    void calc_attach_pos();
    // move_destination = position, then move_origin and prev_position follow it.
    void init_position_vectors();
    void copy_position();
    void add_target_attributes(u32);
    // Alive and nothing blocks the line from `from` to its body centre (csnLookAt).
    s32 is_target_unobstructed(const Vec *from);
    s16 get_stats_atp_max();
    s16 get_attack_params_ata();
    f32 get_attack_range();
    s32 get_attack_angle();
    s16 test_immunity_flags(s32);
    void add_immunity_flags(s32 mask);
    void remove_immunity_flags(s32 mask);
    f32 get_status_effect_amount(s32 i);
    s32 get_status_effect_type(s32 i);
    void set_status_effect_timer(s32 i, s32 timer);
    void set_status_effect_type(s32 i, s32 type);
    void set_status_effect_amount(s32 i, f32 amount);
    s32 get_status_effect_timer(s32 i);
    s32 add_status_effect_timer(s32 i, s32 frames);
    s16 get_actor_attack_params_atp_min();
    s32 has_target_attribute(u32);
    int obj_getPtr2B0_1C();
    // The character's stat block (ATP, MST, EVP, HP, DFP, ATA, LCK first).
    player_stats *get_stats();
    s16 get_base_evp();
    void adjust_evp(int);
    s16 get_base_atp();
    void adjust_atp(int);
    s16 get_base_atp_range();
    void adjust_atp_range(int);
    s16 get_base_dfp();
    void adjust_dfp(int);
    // Thunder and ice resistance (element_resist 1 and 2), named as in the item help window.
    s16 get_eth();
    s16 get_eic();
    s16 get_dfp();
    // Fire, dark and light resistance (element_resist 0, 3 and 4).
    s16 get_efr();
    s16 get_edk();
    s16 get_elt();
    s32 recalc_combat_stats(player_stats *base_stats, AttackParams *attack_stats, ActorParamBlock *resistance_stats,
                            f32 xscale, f32 yscale);
    s32 set_motion_params(player_stats *base_stats);
    void show_miss_popup(Vec *pos);
    void show_miss_for_collider(s32 collider);
    void try_apply_damage(const Vec *pos, s32 damage);
    s32 subtract_actor_tp(s32);
    // Spends dmg of its TP (subtract_actor_tp) unless it is in state 2; 0 when it cannot act.
    s32 check_can_act(s32 dmg);
    // Tells the other clients (6x9A) that `target` changed this one's HP,
    // TP or meseta (`which`: an entity_stat_change) by `amount`.
    void send_update_entity_stat(u16 target, s32 which, s32 amount);
    // Sets attacker_id; a local player's id also becomes local_attacker_id
    // (single screen) or goes to TObjPlayer::add_id_to_slots (split screen).
    void record_attack_source(u16 id);
    // Puts `id` in the first free attack-credit slot unless a slot holds it.
    void add_id_to_slots(u16 id);
    // Takes over `source`'s credit: its slots (split screen) or its local attacker.
    void assign_slots_from_list(TObjAction *source);
    // Subtracts `amount` HP unless it is in state 2.
    s32 damage_hp(s32 amount);
    // Hit sparks at `pos` and its switch attack, unless it is hidden (ACTOR_FLAG_HIDDEN).
    void activate_switch_attacks(const Vec *pos);
    void clear_velocity();
    // Records a non-null attacker's entity id as the attack source.
    void attach_mine_trap(TObjBase *attacker);
    u16 get_local_attacker_id();
    u16 get_attacker_id();
    void set_attacker_id(u16 id);
    void clear_immunity_flags();
    // Status-effect particles at body_center; play_sound adds the cue.
    void spawn_poison_effect(s32 play_sound);
    void spawn_paralysis_feedback_effect(s32 play_sound);
    void spawn_slow_effect(s32 play_sound);
    void spawn_confusion_feedback_effect(s32 play_sound);
    void play_shock_feedback(s32 play_sound);
    s16 clamp_hp();
    // Clamps *value to 0..hpmax; 1 when it was already in range.
    s32 clamp_hp_value(s16 *value);
    void set_hp_clamped(s16 value);
    void spawn_freeze_shell_effect(CollisionBody *body, s32 play_sound);
    s32 check_heavy_damage_flag(f32);
    virtual s32 add_actor_exp(s32);
    virtual s32 consume_timer_field(s32);
    virtual s32 get_actor_level_index();
    virtual CsnHit *update_actor_ground_y();
    virtual CsnHit *update_actor_ground_y_at(Vec *pos);
    virtual s32 is_actor_cadence_frame(s32);
    virtual s32 select_melee_contact_body(TObjAction *, f32);
    virtual int calc_distance_accuracy_penalty(TObjAction *, CollisionBody *, const Vec *, float);
    virtual f32 receive_physical_attack(TObjAction *, f32);
    virtual f32 receive_direct_attack(TObjBase *, DirectAttackPayload, CollisionBody *, s32, s32);
    virtual f32 receive_weapon_special_attack(TObjAction *, CollisionBody *);
    virtual void apply_knockback_from_attacker(TObjBase *, f32);
    virtual s32 try_start_action(TObjAction *attacker, s32 collider, f32 accuracy);
    virtual s32 roll_physical_accuracy(TObjAction *, s32, f32);
    virtual void refresh_target();
    virtual int has_no_target();
    virtual s32 is_target_in_attack_range();
    virtual int should_run_miss_reaction();
    virtual int was_hit();
    virtual int is_actor_dead(); // ACTOR_FLAG_DEAD, set just before run_death_reaction
    virtual int is_retreating();
    virtual s32 update_poison_status();
    virtual s32 update_action_hold_status();
    virtual s32 update_slow_status();
    virtual s32 update_confuse_timer();
    virtual s32 update_movement_status();
    virtual s32 update_shock_clock();
    virtual s32 update_attack_stat_status();
    virtual s32 update_defense_stat_status();
    // Under a status cleanse (ACTOR_FLAG_STATUS_CLEANSE) clears every harmful status and
    // returns 1, which skips the other status updates.
    virtual s32 update_evp_status();
    virtual void apply_poison_status();
    virtual void apply_paralysis();
    virtual void apply_slow_status();
    virtual void apply_confusion_status();
    virtual void apply_movement_ailment(CollisionBody *body);
    virtual void apply_shock_status();
    virtual void clear_harmful_statuses();
    virtual void apply_attack_stat_status(DirectAttackPayload *receipt);
    virtual void apply_defense_stat_status(DirectAttackPayload *receipt);
    virtual void cure_poison_ailment();
    virtual void cure_paralysis();
    virtual void clear_all_status_effects();
    virtual void apply_action_hold_status(f32);
    virtual void apply_anti_technique(s32);
    virtual void run_idle_action();
    virtual void run_move_action();
    virtual void run_attack_action();
    virtual void run_miss_reaction();
    virtual void run_hit_reaction();
    virtual void run_death_reaction();
    // Clears ACTOR_FLAG_DEAD and refills HP and TP.
    virtual void resurrect();
    virtual void get_anim_node_position(s32 node, Vec *out);
    // Nonzero: the weapon in attach_slot leaves the action provider variant alone when it is unequipped.
    virtual u32 keeps_action_provider_variant(s32 attach_slot);
    virtual int deliver_attack_hits(f32 damage_scale);
    virtual void get_pos(Vec *out);
    virtual void apply_switch_attack();
    virtual void enemy_spawn_jellen_effect();
    virtual void trigger_switch_attack();
    void trigger_switch_attack(const Vec *pos);
    virtual void enemy_spawn_zalure_effect();
    // Recomputes the combat stats and clamps HP and TP to their maxima.
    virtual void recalc_stats();
    // Sends an enemy's HP lost and Jellen/Zalure stat drop (status 9-12) to the
    // other clients in a 6x0A packet; a player sends nothing (0).
    virtual s32 sync_enemy_state(s32 status);
    virtual void gain_photon_blast_charge(f32);
    // Spends photon blast charge; TObjPlayer forwards it to subtract_photon_blast_charge (param name inferred).
    virtual void spend_photon_blast_charge(f32 charge);
    virtual void gain_photon_blast_chain_charge(f32 amount);
    virtual void send_status_effect_add(DirectAttackPayload effect);
    virtual Vec *get_center();
    virtual void reset_motion_fields();
    u16 get_attack_credit_slot(s32 index);
    void set_attack_credit_slot(s32 index, u16 id);
    void clear_attack_credit_slot(s32 index);
    void set_model_param(s16 v);
    void set_model_id(s16 v);
    s16 get_special_kind();
    s16 get_special_power();
    void apply_actor_gravity(Vec *ground_position, f32 hover_height);
    s32 calc_freeze_chance(TObjBase *attacker, TObjBase *target, f32 base_chance);
    s32 calc_shock_chance(TObjBase *attacker, TObjBase *target, f32 power);
    void record_local_damage_if_enabled(TObjBase *attacker, s32 damage);
    f32 enemy_backstep_from_point(Vec point, f32 speed);
    // Turns rotation_y half way toward move_destination.
    void enemy_turn_half_toward_dest();
    f32 step_toward_destination(Vec dest, f32 speed);
    f32 update_enemy_wander_move(Vec dest, s32 flags, f32 speed);
    // The nearest hit-receivable enemy within range (NO_ENTITY_ID for none), with its offset if requested.
    u16 find_nearest_hittable_enemy(Vec *direction, f32 range);
    // The nearest visible player on the current floor, with its direction if requested.
    u16 find_nearest_visible_player(Vec *direction, f32 range);
    s16 get_ata();
    s32 add_actor_hp(s16 amount);
    void set_meseta(s32 meseta);
    void set_tp_bonus(s16);
    void set_hp_bonus(s16);
    void set_tp(s16 tp);
    s32 get_tp_bonus();
    s32 get_hp_bonus();
    s32 add_actor_hp_bonus(s32 amount);
    s32 add_actor_tp(s16 amount);
    s32 add_actor_tp_bonus(s32 amount);
    s32 subtract_actor_hp(s32 amount);
    // Sets the velocity that carries `from` toward `to` at `speed`.
    void calc_velocity_toward_destination(Vec from, Vec to, f32 speed);
    // 1 when csnLookAt finds a wall between the body centre and `target` (a far target is
    // pulled in to 300 units along the same heading), else 0.
    s32 check_path_obstructed(Vec *target);
    // Starts a new move at the current position when `pos` is on the ground.
    s32 copy_position_if_valid(Vec pos);
    // Advances position through the wall and ground probes.
    void move_with_wall_slide();
    // Makes `dest` the new move_destination when it is on the ground and reachable (flags: 2 skips
    // the check_path_obstructed test, 4 the csnVector line test).
    s32 select_enemy_destination(Vec dest, s32 flags);
    // Floating damage/heal numbers over a character: green HP, blue TP, yellow meseta and
    // magenta EXP, shown at `pos`.
    void display_exp_gain(Vec *pos, s32 delay, s16 value);
    void show_meseta_label(Vec *pos, s32 delay, s16 value);
    void show_tp_font(Vec *pos, s32 delay, s16 value);
    void draw_hp_label(Vec *pos, s32 delay, s16 value);
    s32 select_destination_away_from(Vec point);

    // The union and its byte view are kept: dropping these two anonymous types
    // renumbers the compiler's local statics in every includer.
    union {
        u16 attack_credit_slots[4];

        struct {
            u8 pad_FC[0x8];
        } credit_slot_bytes;
    };

    Vec pad_104;
    WeaponAttribute attack_attributes[3]; // the equipped weapon's special attributes
    s16 special_kind;   // the special attack it hits with (set_model_id); Epsilon is immune to one kind
    s16 special_power;  // that attack's strength (set_model_param)
    s16 kill_count;     // TObjPlayer::get_kill_count, capped at 999
    s16 immunity_flags; // test_immunity_flags
    u8 pad_11E[0x2];
    CsnGroundCandidates ground_candidates; // ground_cache points here
    SubtractiveRng rng;
    Vec ground_normal;
    StatusEffect status_effects[STATUS_SLOT_COUNT];
    Vec move_origin;      // where the current move started (calc_velocity_toward_destination's from)
    Vec move_destination; // where the current move goes
    TObjAction *target;
    s32 move_timer;           // frames spent on the current move; reset when a new destination is picked
    player_stats *stat_block; // the stat block get_stats returns
    f32 frame_timer;          // frames counted up or down by the current behaviour
    s16 hpmax;
    s16 tpmax;
    s16 hp_bonus; // what items add to the HP maximum (add_actor_hp_bonus)
    s16 tp_bonus; // and to the TP maximum
    // Combat stats filled by recalc_combat_stats: base_* are the stat block's
    // values plus the item bonuses, the others the current values after the
    // Shifta/Deband boosts and status effects.
    s16 base_atp;       // stat block ATP
    s16 base_atp_range; // the attack params' ATP max - min
    s16 base_evp;       // stat block EVP plus the item bonus
    s16 base_dfp;       // the stat block's DFP plus the item bonus
    s16 atp;            // base_atp with Shifta
    s16 atp_range;      // base_atp_range with Shifta
    s16 evp;
    s16 dfp;         // base_dfp with Deband; the guard formulas subtract it from the attacker's ATP
    s16 ata;         // stat block ATA plus the attack params' bonus
    s16 lck;         // stat block LCK
    u16 attacker_id; // entity id of whoever last hit it; 6x89 sets a player's killer
    u16 local_attacker_id; // the last local player that hit it (record_attack_source, single screen); distribute_experience awards it
    u16 owner_entity_id; // entity id of the object that set it (TOMineTrap: the setting player); NO_ENTITY_ID none
    u8 pad_2DA[0x2];
    // Bit 1: hit by a ranged attack (calc_distance_accuracy_penalty); bit 2: a
    // Recon whose Recobox died. Cleared with the attack receipts.
    u32 hit_flags;
    s32 unused;                        // the constructor clears it; nothing in the game reads or writes it again
    u32 target_attribute_mask;         // target_attribute bits: what a weapon's attribute bonus targets
    s16 element_attack[ELEMENT_COUNT]; // added to a physical hit, each scaled by the target's element_resist
    s16 element_resist[ELEMENT_COUNT]; // percent of the attacker's element_attack taken away
    Vec body_center;                   // position raised to mid-body; effects spawn and distances are measured here
    Vec velocity;
    // The pad driving it in place of its AI; TObjControl::run_task reads the
    // attack button and the stick (inferred).
    ControllerInputContext *controller_input;
    AttackParams *attack_params;
    ActorParamBlock *param_block; // get_actor_param_block
    s32 mode_mask;                // 1 << mode, kept by set_action_state
    s16 control_state;            // chara_control_state: who drives it
    s16 mode;
    s16 phase;
    s16 prev_mode; // the mode before the last set_action_state
    s16 hp;
    s16 tp;
    // The enemy's status effect bits (actorFlags & ACTOR_STATUS_AILMENT_MASK) the 6x9C packet last sent.
    u32 low_game_flags;
};

LAYOUT_ASSERT(TObjActionHpMaxOffset, offsetof(TObjAction, hpmax) == 0x2B8);
LAYOUT_ASSERT(TObjActionTpMaxOffset, offsetof(TObjAction, tpmax) == 0x2BA);
LAYOUT_ASSERT(TObjActionHpBonusOffset, offsetof(TObjAction, hp_bonus) == 0x2BC);
LAYOUT_ASSERT(TObjActionTpBonusOffset, offsetof(TObjAction, tp_bonus) == 0x2BE);
LAYOUT_ASSERT(TObjActionHpOffset, offsetof(TObjAction, hp) == 0x32C);
LAYOUT_ASSERT(TObjActionBodyCenterOffset, offsetof(TObjAction, body_center) == 0x2FC);
LAYOUT_ASSERT(TObjActionTpOffset, offsetof(TObjAction, tp) == 0x32E);
LAYOUT_ASSERT(TObjActionBaseStatsOffset, offsetof(TObjAction, stat_block) == 0x2B0);
LAYOUT_ASSERT(TObjActionAttackParamsOffset, offsetof(TObjAction, attack_params) == 0x318);
LAYOUT_ASSERT(TObjActionResistanceParamsOffset, offsetof(TObjAction, param_block) == 0x31C);
LAYOUT_ASSERT(TObjActionSize, sizeof(TObjAction) == 0x334);
LAYOUT_ASSERT(TObjActionGroundNormalOffset, offsetof(TObjAction, ground_normal) == 0x248);

LAYOUT_ASSERT(TObjActionAttackCreditSlotsOffset, offsetof(TObjAction, attack_credit_slots) == 0xFC);

f32 atan2_float(f32 y, f32 x);
void enemy_set_heading_velocity(f32 speed, TObjEnemy *enemy, s32 heading);
f32 fabs_float(f32 x);
s32 get_current_floor(void);
BOOL is_split_screen(void);

inline void TObjAction::get_pos(Vec *out) {
    VecCopy(out, &this->body_center);
}

inline Vec *VecCopy(Vec *dst, const Vec *src) {
    dst->x = src->x;
    dst->y = src->y;
    dst->z = src->z;
    return dst;
}

inline s32 TObjAction::actor_rand_int(s32 range) {
    return (s32)((f32)range * random_ratio());
}

inline s32 TObjAction::is_locally_controlled() {
    return (u8)(this->control_state == CONTROL_STATE_LOCAL);
}

inline s32 TObjAction::is_script_controlled() {
    return this->control_state == CONTROL_STATE_SCRIPT;
}

inline s16 TObjAction::get_eic() {
    return this->element_resist[ELEMENT_ICE];
}

inline s16 TObjAction::get_eth() {
    return this->element_resist[ELEMENT_THUNDER];
}

inline s16 TObjAction::get_dfp() {
    return dfp;
}

inline s16 TObjAction::get_efr() {
    return element_resist[ELEMENT_FIRE];
}

inline s16 TObjAction::get_edk() {
    return element_resist[ELEMENT_DARK];
}

inline s16 TObjAction::get_elt() {
    return element_resist[ELEMENT_LIGHT];
}

inline void TObjAction::adjust_dfp(int amount) {
    this->dfp = (this->dfp + amount);
}

inline s16 TObjAction::get_base_dfp() {
    return this->base_dfp;
}

inline void TObjAction::adjust_atp_range(int amount) {
    this->atp_range = (this->atp_range + amount);
}

inline s16 TObjAction::get_base_atp_range() {
    return this->base_atp_range;
}

inline void TObjAction::adjust_atp(int amount) {
    this->atp = (this->atp + amount);
}

inline s16 TObjAction::get_base_atp() {
    return this->base_atp;
}

inline void TObjAction::adjust_evp(int amount) {
    this->evp = (this->evp + amount);
}

inline f32 TObjAction::get_status_effect_amount(s32 i) {
    return this->status_effects[i].amount;
}

inline s16 TObjAction::get_base_evp() {
    return (this->base_evp);
}

inline void StatusEffect::clear() {
    this->type = 0;
    this->amount = 0.0f;
    this->timer = 0;
}

inline s32 TObjAction::get_status_effect_type(s32 i) {
    return this->status_effects[i].type;
}

inline void TObjAction::set_attack_credit_slot(s32 index, u16 id) {
    attack_credit_slots[index] = id;
}

inline u16 TObjAction::get_attack_credit_slot(s32 index) {
    return attack_credit_slots[index];
}

inline void TObjAction::clear_attack_credit_slot(s32 index) {
    attack_credit_slots[index] = 0xFFFF;
}

inline s32 TObjAction::is_remotely_controlled() {
    return this->control_state == CONTROL_STATE_REMOTE;
}

inline s16 TObjAction::get_actor_tp() {
    return this->tp;
}

inline s32 TObjAction::get_actor_meseta() {
    return this->stat_block->meseta;
}

inline int TObjAction::obj_getPtr2B0_1C() {
    return this->stat_block->exp;
}

inline s16 TObjAction::get_tpmax() {
    return this->tpmax;
}

inline s16 TObjAction::get_actor_hp() {
    return this->hp;
}

inline s32 TObjAction::has_target_attribute(u32 mask) {
    return (u8)((this->target_attribute_mask & mask) != 0);
}

inline s16 TObjAction::get_special_power() {
    return this->special_power;
}

inline s16 TObjAction::get_special_kind() {
    return this->special_kind;
}

inline s32 TObjAction::is_local_npc() {
    return this->control_state == CONTROL_STATE_LOCAL_NPC;
}

inline s16 TObjAction::get_actor_attack_params_atp_min() {
    return this->attack_params->get_atp_min();
}

inline s16 AttackParams::get_atp_min() {
    return this->atp_min;
}

inline void TObjAction::set_status_effect_timer(s32 i, s32 timer) {
    this->status_effects[i].timer = timer;
}

inline void TObjAction::set_status_effect_type(s32 i, s32 type) {
    this->status_effects[i].type = type;
}

inline void TObjAction::set_status_effect_amount(s32 i, f32 amount) {
    this->status_effects[i].amount = amount;
}

inline s16 TObjAction::test_immunity_flags(s32 mask) {
    return (s16)(this->immunity_flags & mask);
}

inline s32 TObjAction::get_status_effect_timer(s32 i) {
    return this->status_effects[i].timer;
}

inline s32 TObjAction::get_attack_angle() {
    return this->attack_params->get_attack_angle();
}

inline s32 AttackParams::get_attack_angle() {
    return attack_angle;
}

inline f32 TObjAction::get_attack_range() {
    return this->attack_params->get_attack_range();
}

inline f32 AttackParams::get_attack_range() {
    return attack_range;
}

inline f32 AttackParams::get_damage_radius() {
    return damage_radius;
}

inline s32 TObjAction::add_status_effect_timer(s32 i, s32 frames) {
    return this->status_effects[i].timer += frames;
}

inline s16 TObjAction::get_attack_params_ata() {
    return this->attack_params->get_ata();
}

inline s16 AttackParams::get_ata() {
    return this->ata;
}

inline s16 TObjAction::get_stats_atp_max() {
    return this->attack_params->get_atp_max();
}

inline s16 AttackParams::get_atp_max() {
    return this->atp_max;
}

inline void TObjAction::clear_immunity_flags() {
    this->immunity_flags = 0;
}

inline void TObjAction::add_target_attributes(u32 v) {
    (this->target_attribute_mask) |= v;
}

inline StatusEffect::StatusEffect() {
    clear();
}

inline s16 TObjAction::get_ata() {
    return this->ata;
}

#include "pso/system/float_math.h"

#include "pso/network/protocol/subcmd_6x.h"

inline void TObjAction::set_meseta(s32 meseta) {
    this->stat_block->meseta = meseta;
}

inline void TObjAction::set_tp_bonus(s16 v) {
    this->tp_bonus = v;
}

inline void TObjAction::set_hp_bonus(s16 v) {
    this->hp_bonus = v;
}

inline void TObjAction::set_tp(s16 value) {
    tp = value;
}

inline s32 TObjAction::get_tp_bonus() {
    return tp_bonus;
}

inline s32 TObjAction::get_hp_bonus() {
    return hp_bonus;
}

inline void DirectAttackPayload::bswap() {
    bswap_32((u32 *)&kind);
    bswap_32((u32 *)&power);
}

inline s32 TObjAction::is_in_fixed_pose() {
    return control_state == CONTROL_STATE_FIXED_POSE;
}

inline player_stats *TObjAction::get_stats() {
    return stat_block;
}

inline void TObjMotion::clear_motion_flags(s32 flags) {
    motion_flags &= ~flags;
}

#endif
