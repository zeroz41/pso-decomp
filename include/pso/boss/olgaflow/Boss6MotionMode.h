#ifndef PSO_BOSS_OLGAFLOW_BOSS6MOTIONMODE_H
#define PSO_BOSS_OLGAFLOW_BOSS6MOTIONMODE_H

// How a row of the Olga Flow motion tables (TBoss6Type1::motion_set_table, TBoss6Type2::motion_table and the mag's
// boss6_type2_motion_table) plays. The playback switches also have an empty case 1 that no row uses.
enum boss6_motion_mode {
    BOSS6_MOTION_MODE_LOOP = 0,  // wraps at the motion's end
    BOSS6_MOTION_MODE_CHAIN = 2, // holds the last frame and goes on to the row's next
};

#endif
