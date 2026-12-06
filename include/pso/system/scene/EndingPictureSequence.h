#ifndef PSO_SYSTEM_SCENE_ENDINGPICTURESEQUENCE_H
#define PSO_SYSTEM_SCENE_ENDINGPICTURESEQUENCE_H

// TEndingPic::animation_state and TEndingAB::fade_sequence_state: each cycle shows a pair of pictures
// (TEndingPicStage::set_picture), the first drawn in the SHOW_FIRST state and the second in SHOW_SECOND, with
// nothing drawn before each; after the sixth pair the second picture stays (LAST).
enum ending_picture_state {
    ENDING_PICTURE_STATE_OFF = 0,
    ENDING_PICTURE_STATE_WAIT_FIRST = 1,
    ENDING_PICTURE_STATE_SHOW_FIRST = 2,
    ENDING_PICTURE_STATE_WAIT_SECOND = 3,
    ENDING_PICTURE_STATE_SHOW_SECOND = 4,
    ENDING_PICTURE_STATE_LAST = 5,
};

#endif
