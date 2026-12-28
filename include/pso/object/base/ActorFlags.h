#ifndef PSO_OBJECT_BASE_ACTORFLAGS_H
#define PSO_OBJECT_BASE_ACTORFLAGS_H

// Bits of TObjBase::actorFlags above the status ailment bits.
enum actor_flag_id {
    // Set and cleared by add_status_cleanse/remove_status_cleanse: while it is
    // set, TObjAction::update_evp_status clears the harmful statuses.
    ACTOR_FLAG_STATUS_CLEANSE = 0x40,
    // An attack on it missed: set where the accuracy roll fails
    // (TObjAction::roll_physical_accuracy, calc_distance_accuracy_penalty). An
    // enemy answers with run_miss_reaction, a player guards (TObjPlayer::can_guard).
    ACTOR_FLAG_ATTACK_MISSED = 0x100,
    // Set by every damage path; TObjAction::was_hit reads it and the actor's
    // own state code clears it once it has reacted.
    ACTOR_FLAG_HIT = 0x200,
    // Set with HIT when the damage is heavy (TObjAction::check_heavy_damage_flag:
    // over a quarter of the maximum HP) and by the attacks that always knock
    // down: a hit player is knocked down instead of hurt.
    ACTOR_FLAG_HEAVY_DAMAGE = 0x400,
    // Set when damage takes the HP to zero, cleared by TObjAction::resurrect;
    // TObjAction::is_actor_dead reads it.
    ACTOR_FLAG_DEAD = 0x800,
    // The enemy keeps away from its target: Zako and Merill Lia move with their
    // group, Lappy backs off, and TObjControl's AI runs the move action instead of
    // the attack (TObjAction::is_retreating). Zako clears it below an HP threshold.
    // Nothing in this build sets it from clear: it can only arrive in the state
    // another client sends.
    ACTOR_FLAG_RETREATING = 0x1000,
    // Set by TObjAction::apply_action_hold_status; update_action_hold_status
    // clears it when the STATUS_SLOT_ACTION_HOLD timer runs out.
    ACTOR_FLAG_ACTION_HOLD = 0x4000,
    // Set by the Vol Opt parts and the Vol Opt cage; TObjAction::apply_movement_ailment
    // does not freeze an actor that has it.
    ACTOR_FLAG_FREEZE_IMMUNE = 0x8000,
    // A player has an action waiting in its anim_state (TObjPlayer::begin_service_hold,
    // try_request_action): try_change_action enters it at the next status-action
    // phase; a service hold lasts until the bit is cleared (end_service_hold).
    ACTOR_FLAG_ACTION_REQUEST = 0x10000,
    // TObjPlayer::is_action_available is false and the action palette entries
    // are disabled while it is set. The Olga Flow gravity ball, the Vol Opt
    // cage and the battle mode controllers set it on players.
    ACTOR_FLAG_ACTIONS_DISABLED = 0x20000,
    // In the lock-on cursor's actor exclude masks for enemy and object targets
    // (TMainCursor); resolve_hittable_target and TObjBase::is_active refuse it.
    // Enemies set it together with INVULNERABLE (TObjEnemyCustom::set_untargetable_invulnerable),
    // traps keep it until they start holding a player.
    ACTOR_FLAG_UNTARGETABLE = 0x40000,
    // The actor's target is near. TObjPlayer::update_target_lock sets it while
    // the lock-on cursor's nearest target is in lock range and in the facing
    // cone; TObjEneZako::update_target_near_flag by the distance to its
    // target (it picks the near move speed).
    ACTOR_FLAG_TARGET_NEAR = 0x100000,
    // An enemy is in its attack: set where its attack action starts, cleared
    // where it ends or is broken off. TObjControl's AI decides nothing while it
    // or CASTING is set.
    ACTOR_FLAG_ATTACKING = 0x200000,
    // A player casts a technique or runs a photon blast (set on entering either
    // action, cleared on leaving it). A TOSensor of mode 1 switches on when the
    // local player has it in range.
    ACTOR_FLAG_CASTING = 0x400000,
    // Set and cleared by the ground snap of the enemies (the actor rests on the
    // ground).
    ACTOR_FLAG_ON_GROUND = 0x800000,
    // The actor is not drawn (TObjPlayer::render, TObjGrass::render), shows no
    // damage numbers or status effects and is skipped by the nearest-target
    // searches. TObjPlayer::set_hidden sets it.
    ACTOR_FLAG_HIDDEN = 0x02000000,
    // Attacks pass it by: TObjEneDD_Damage::is_target_eligible and the accuracy
    // rolls refuse it. Players have it while their protection frames last.
    ACTOR_FLAG_INVULNERABLE = 0x04000000,
    // The kind of actor. TObjBase::get_or_assign_entity_id picks the entity id
    // pool by these; the lock-on cursor's include masks pick targets by them.
    // TObjPlayer sets PLAYER, the TObjControl constructor ENEMY, map objects
    // OBJECT; objects that can be attacked (boxes, traps) have ENEMY | OBJECT.
    ACTOR_FLAG_PLAYER = 0x10000000,
    ACTOR_FLAG_ENEMY = 0x20000000,
    ACTOR_FLAG_OBJECT = 0x40000000,
    // Set by the TItem constructor: the lock-on window and cursor treat the
    // actor as an item.
    ACTOR_FLAG_ITEM = 0x80000000,
};

#endif
