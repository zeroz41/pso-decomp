#ifndef PSO_WEAPON_WEAPONOPENSTATE_H
#define PSO_WEAPON_WEAPONOPENSTATE_H

// A weapon model part that opens on a shot or swing and closes again: the Yasminkov slides
// (slide_state, the 7000V's state) and the Hildebear canes' heads (open_state). update_weapon
// moves the part and steps OPENING -> OPEN and CLOSING -> CLOSED.
enum weapon_open_state {
    WEAPON_OPEN_STATE_CLOSED = 0,
    WEAPON_OPEN_STATE_CLOSING = 1,
    WEAPON_OPEN_STATE_OPENING = 2,
    WEAPON_OPEN_STATE_OPEN = 3,
};

#endif
