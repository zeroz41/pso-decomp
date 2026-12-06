#ifndef PSO_BOSS_DARKFALZ_DARKFALZMOTIONKIND_H
#define PSO_BOSS_DARKFALZ_DARKFALZMOTIONKIND_H

// How a row of a Dark Falz form's motion table plays (the kind column, copied to anim_mode): it loops,
// holds its last frame, or goes on to the row's next when it ends.
enum dark_falz_motion_kind {
    DARK_FALZ_MOTION_LOOP = 0,
    DARK_FALZ_MOTION_HOLD = 1,
    DARK_FALZ_MOTION_CHAIN = 2,
};

#endif
