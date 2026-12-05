#ifndef PSO_OBJECT_BASE_ACTORFLAGS_H
#define PSO_OBJECT_BASE_ACTORFLAGS_H

// Bits of TObjBase::actorFlags above the status ailment bits.
enum actor_flag_id {
    // Set and cleared by add_status_cleanse/remove_status_cleanse: while it is
    // set, TObjChara::update_evp_status clears the harmful statuses.
    ACTOR_FLAG_STATUS_CLEANSE = 0x40,
    // Set by every damage path; TObjChara::was_hit reads it and the actor's
    // own state code clears it once it has reacted.
    ACTOR_FLAG_HIT = 0x200,
    // Set when damage takes the HP to zero, cleared by TObjChara::resurrect;
    // TObjChara::is_actor_dead reads it.
    ACTOR_FLAG_DEAD = 0x800,
    // The kind of actor. TObjBase::get_or_assign_entity_id picks the entity id
    // pool by these; the lock-on cursor's include masks pick targets by them.
    // TObjPlayer sets PLAYER, the TObjControl constructor ENEMY, map objects
    // OBJECT; objects that can be attacked (boxes, traps) have ENEMY | OBJECT.
    ACTOR_FLAG_PLAYER = 0x10000000,
    ACTOR_FLAG_ENEMY = 0x20000000,
    ACTOR_FLAG_OBJECT = 0x40000000,
};

#endif
