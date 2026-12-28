#ifndef PSO_OBJECT_BASE_TOBJMOTIONINLINE_H
#define PSO_OBJECT_BASE_TOBJMOTIONINLINE_H

// TObjMotion's and TObjPlayer's motion accessors, defined inline for the files that include this header.

#include "pso/object/base/TObjMotion.h"
#include "pso/player/TObjPlayer.h"

inline s16 TObjMotion::get_requested_action() {
    return requested_action;
}

inline void TObjMotion::set_frame(f32 frame) {
    this->frame = frame;
}

inline void TObjMotion::pause_motion() {
    this->motion_flags |= MOTION_PAUSED;
}

inline void TObjMotion::resume_motion() {
    this->motion_flags &= ~MOTION_PAUSED;
}

inline f32 TObjPlayer::get_action_rate_entry() {
    return action_table[requested_action].speed;
}

inline void TObjPlayer::set_override_blend_speed(f32 value) {
    this->override_blend_speed = value;
    set_motion_flags(MOTION_OVERRIDE_BLEND_SPEED);
}

inline int TObjPlayer::is_motion_paused() {
    return (this->motion_flags & MOTION_PAUSED) != 0;
}

inline void TObjPlayer::set_action_flag() {
    this->motion_flags |= MOTION_KEEP_FRAME;
}

inline void TObjMotion::set_motion_list(BmlMotionEntry *motions) {
    motion_list = motions;
}

#endif
