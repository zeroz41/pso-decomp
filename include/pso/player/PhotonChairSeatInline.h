#ifndef PSO_PLAYER_PHOTONCHAIRSEATINLINE_H
#define PSO_PLAYER_PHOTONCHAIRSEATINLINE_H

// PhotonChairSeat's members, defined inline for the player files that include this header.

inline void PhotonChairSeat::set_owner_id(u16 id) {
    owner_id = id;
}

inline PhotonChairSeat::PhotonChairSeat() {
    reset();
}

inline void PhotonChairSeat::set_move_angle(s32 v) {
    move_angle = v;
}

inline void PhotonChairSeat::set_target_angle(s32 angle) {
    target_angle = angle;
}

inline s32 PhotonChairSeat::get_target_angle() {
    return target_angle;
}

inline s16 PhotonChairSeat::get_animation() {
    return animation;
}

inline void PhotonChairSeat::set_animation(s16 v) {
    animation = v;
}

inline void PhotonChairSeat::start_delay_6xAF() {
    delay_6xAF = 8;
}

inline void PhotonChairSeat::tick_delay_6xAF() {
    if (--delay_6xAF < 0) {
        delay_6xAF = 0;
    }
}

inline s32 PhotonChairSeat::is_delay_6xAF_over() {
    return delay_6xAF <= 0;
}

inline void PhotonChairSeat::start_delay_6xB0() {
    delay_6xB0 = 8;
}

inline void PhotonChairSeat::tick_delay_6xB0() {
    if (--delay_6xB0 < 0) {
        delay_6xB0 = 0;
    }
}

inline s32 PhotonChairSeat::is_delay_6xB0_over() {
    return delay_6xB0 <= 0;
}

#endif
