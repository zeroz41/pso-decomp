#ifndef PSO_PLAYER_PLAYERPADBINDINGINLINE_H
#define PSO_PLAYER_PLAYERPADBINDINGINLINE_H

// PlayerPadBinding's accessors, defined inline for the player files that include this header.

inline void PlayerPadBinding::set_controller(ControllerInputContext *context) {
    controller = context;
}

inline ControllerInputContext *PlayerPadBinding::get_controller() {
    return controller;
}

#endif
