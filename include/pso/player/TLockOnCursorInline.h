#ifndef PSO_PLAYER_TLOCKONCURSORINLINE_H
#define PSO_PLAYER_TLOCKONCURSORINLINE_H

// TLockOnCursor's and LockOnNearestTarget's accessors, defined inline for the player files that include this header.

inline void TLockOnCursor::set_flags_bit2() {
    flags.set(2);
}

inline void TLockOnCursor::set_flags_bit1() {
    flags.set(1);
}

inline void TLockOnCursor::clear_flag_1_at_1c() {
    flags.clear(1);
}

inline s32 LockOnNearestTarget::get_candidate_part_index() {
    return candidate_part_index;
}

inline f32 LockOnNearestTarget::get_published_target_dist() {
    return published_target_dist;
}

inline u16 LockOnNearestTarget::get_published_target_id() {
    return published_target_id;
}

#endif
