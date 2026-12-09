#ifndef PSO_OBJECT_BASE_ACTORSTATUSFLAGS_H
#define PSO_OBJECT_BASE_ACTORSTATUSFLAGS_H

// The ailment bits of a character's actorFlags (set by TObjAction::apply_poison_status ..
// apply_movement_ailment), also used as its immunity_flags.
enum actor_status_flag {
    ACTOR_STATUS_POISON = 0x01,
    ACTOR_STATUS_PARALYSIS = 0x02,
    ACTOR_STATUS_SHOCK = 0x04,
    ACTOR_STATUS_SLOW = 0x08,
    ACTOR_STATUS_CONFUSE = 0x10,
    ACTOR_STATUS_FREEZE = 0x20,
    ACTOR_STATUS_SLOT0_MASK = 0x03, // the status_effects[0] ailments: poison, paralysis
    ACTOR_STATUS_SLOT1_MASK = 0x3C, // the status_effects[1] ailments: shock, slow, confuse, freeze
    ACTOR_STATUS_AILMENT_MASK = 0x3F,
};

#endif
