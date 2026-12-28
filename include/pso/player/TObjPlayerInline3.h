#ifndef PSO_PLAYER_TOBJPLAYERINLINE3_H
#define PSO_PLAYER_TOBJPLAYERINLINE3_H

// TObjPlayer's action and lobby chair members, defined inline for the player files that include this header.

inline void TObjPlayer::update_lobby_chair(s32 value) {
    chair_seat.set_move_angle(value);
}

inline void TObjPlayer::get_chair_state(s32 value) {
    chair_seat.set_target_angle(value);
}

inline void TObjPlayer::leave_chair_seat() {
    this->chair_seat.update();
}

inline void TObjPlayer::clear_chair_seated() {
    this->state_flags &= ~STATE_FLAG_CHAIR_SEATED;
}

inline void TObjPlayer::clear_opposite_gender_motions() {
    this->state_flags &= ~STATE_FLAG_OPPOSITE_GENDER_MOTIONS;
}

inline void TObjPlayer::clear_alt_chair() {
    this->state_flags &= ~STATE_FLAG_ALT_CHAIR;
}

inline s32 TObjPlayer::get_chair_target_angle() {
    return chair_seat.get_target_angle();
}

inline short TObjPlayer::get_chair_seat_animation() {
    return chair_seat.get_animation();
}

inline int TObjPlayer::create_photon_chair() {
    return this->chair_seat.create_chair();
}

inline void TObjPlayer::set_chair_seated() {
    this->state_flags |= STATE_FLAG_CHAIR_SEATED;
}

inline int TObjPlayer::uses_opposite_gender_motions() {
    return (this->state_flags & STATE_FLAG_OPPOSITE_GENDER_MOTIONS) != 0;
}

inline void TObjPlayer::set_chair_seat_animation(s16 value) {
    chair_seat.set_animation(value);
}

inline int TObjPlayer::uses_alt_chair() {
    return (this->state_flags & STATE_FLAG_ALT_CHAIR) != 0;
}

inline void TObjPlayer::set_opposite_gender_motions() {
    this->state_flags |= STATE_FLAG_OPPOSITE_GENDER_MOTIONS;
}

inline void TObjPlayer::set_alt_chair() {
    this->state_flags |= STATE_FLAG_ALT_CHAIR;
}

inline void TObjPlayer::clear_lobby_pose_hold() {
    this->state_flags &= ~STATE_FLAG_LOBBY_POSE_HOLD;
}

inline int TObjPlayer::has_lobby_pose_hold() {
    return (this->state_flags & STATE_FLAG_LOBBY_POSE_HOLD) != 0;
}

inline s32 TObjPlayer::test_action_mask(s32 bits) {
    return (u8)((mode_mask & bits) != 0);
}

inline short TObjPlayer::get_stand_up_action() {
    return action_provider->get_stand_up_action();
}

inline void release_control_lock(TObjPlayer *player) {
    player->clear_frozen_flag();
}

inline void TObjPlayer::clear_frozen_flag() {
    this->state_flags &= ~STATE_FLAG_FROZEN;
}

inline void TObjPlayer::set_frozen_flag() {
    this->state_flags |= STATE_FLAG_FROZEN;
}

inline Vec *PhotonBlastAim::get_position() {
    return &position;
}

inline Vec *PhotonBlastAim::set_position(const Vec *src) {
    return VecCopy(&position, src);
}

inline void TObjPlayer::set_float_param(s16 value) {
    this->photon_blast_gauge.set_charge((f32)value);
}

inline void TObjPlayer::update_player_action_palette(u8 slot) {
    action_palette_state.set_slot(slot);
}

inline int TObjPlayer::is_android_player() {
    return (appearance.class_flags & CLASS_FLAG_ANDROID) != 0;
}

#endif
