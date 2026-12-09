#ifndef PSO_OBJECT_BASE_STATUSEFFECTSLOT_H
#define PSO_OBJECT_BASE_STATUSEFFECTSLOT_H

// An index into TObjAction::status_effects: one row per group of effects that replace each other.
enum status_effect_slot {
    STATUS_SLOT_AILMENT_A = 0, // poison or paralysis (ACTOR_STATUS_SLOT0_MASK)
    STATUS_SLOT_AILMENT_B = 1, // shock, slow, confusion or freeze (ACTOR_STATUS_SLOT1_MASK)
    STATUS_SLOT_ATTACK = 2,    // Shifta or Jellen
    STATUS_SLOT_DEFENSE = 3,   // Deband or Zalure
    STATUS_SLOT_ACTION_HOLD = 4,
    STATUS_SLOT_COUNT = 5,
};

#endif
