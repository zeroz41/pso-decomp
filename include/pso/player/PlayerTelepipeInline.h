#ifndef PSO_PLAYER_PLAYERTELEPIPEINLINE_H
#define PSO_PLAYER_PLAYERTELEPIPEINLINE_H

// PlayerTelepipe's constructor and two small members of PlayerMotionKey and TObjPlayer, defined inline for the
// player files that include this header.

inline PlayerTelepipe::PlayerTelepipe() {
    owner_client_id = NO_ENTITY_ID;
    room_id = 0;
    pos.x = 0.0f;
    pos.y = 0.0f;
    pos.z = 0.0f;
    angle_y = 0;
    floor = 0;
    travel_owner.set_bits(0xFFFF);
}

inline void PlayerMotionKey::set_body_type(s32 body_type) {
    this->body_type = body_type;
}

inline int TObjPlayer::default_action_provider_variant() {
    return 0;
}

#endif
