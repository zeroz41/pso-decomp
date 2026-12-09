#ifndef PSO_OBJECT_BASE_ELEMENTID_H
#define PSO_OBJECT_BASE_ELEMENTID_H

// An index into TObjAction::element_attack / element_resist: the resistances the item help
// window shows as EFR, ETH, EIC, EDK and ELT (get_efr .. get_elt).
enum element_id {
    ELEMENT_FIRE = 0,
    ELEMENT_THUNDER = 1,
    ELEMENT_ICE = 2,
    ELEMENT_DARK = 3,
    ELEMENT_LIGHT = 4,
    ELEMENT_COUNT = 5,
};

#endif
