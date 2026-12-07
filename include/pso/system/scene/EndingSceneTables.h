#ifndef PSO_SYSTEM_SCENE_ENDINGSCENETABLES_H
#define PSO_SYSTEM_SCENE_ENDINGSCENETABLES_H
#include "types.h"
#include <dolphin/mtx.h>

struct EndingPlayerAngle {
    s32 x, y, z;
};

// Alpha first, as TEndingPicStage::publish_light hands it on as an NJS_ARGB (every entry's alpha is 255).
struct EndingLightColor {
    u8 a, r, g, b;
};

extern const Vec ending_player_positions_hunter[12];
extern const EndingPlayerAngle ending_player_angles_hunter[12];
extern const Vec ending_player_positions_ranger[12];
extern const EndingPlayerAngle ending_player_angles_ranger[12];
extern const Vec ending_player_positions_force[12];
extern const EndingPlayerAngle ending_player_angles_force[12];
extern const EndingLightColor player_light_color_argb_table[21];
extern const Vec player_light_direction_color_table[12];
extern Vec ending_player_start_position;
extern Vec ending_camera_position;
extern Vec ending_camera_direction;

#endif
