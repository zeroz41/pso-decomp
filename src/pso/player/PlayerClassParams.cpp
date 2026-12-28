#include "pso/player/PlayerAttackParams.h"
#include "pso/map/Episode.h"
#include "pso/player/PlayerRequirementStats.h"
#include "pso/player/PlayerLevelTable.h"
#include "pso/item/InventoryEntryCopy.h"
#include "types.h"
#include <ginja/ChunkModelDraw.h>
#include "pso/item/TItem.h"
#include "pso/player/TPlyCharData.h"
#include "pso/player/TObjEndingPlayer.h"
#include "pso/system/vector.h"
#include "pso/network/TLobby.h"
#include "pso/player/TObjPlayer.h"
#include "pso/player/PlayerClassStats.h"
#include "pso/map/FloorArea.h"

#include <stddef.h>

#include "pso/item/TItemData.h"
#include "pso/object/base/TObjAction.h"
#include "pso/object/base/TObjMotion.h"

#include "pso/boss/darkfalz/TBoss4DarkFalz.h"
#include "pso/ui/keyboard/SystemBootInit.h"
#include "pso/object/base/TObjBase.h"
#include "pso/ui/TLevelSelect.h"
#include "pso/system/MallocLoadFilePrc.h"
#include "pso/player/PlayerClassFlags.h"
#include "AngleUnits.h"

extern const PlayerProfessionStatFactors player_profession_stat_factors[3] = {
    { 2.0f, 1.0f },
    { 1.850000023841858f, 1.0f },
    { 1.4500000476837158f, 1.5f },
};

extern const player_stats player_class_stat_caps[CHAR_CLASS_COUNT] = {
    { 1387, 732, 756, 613, 579, 1355, 100, 100, 0.0f, 0.0f, 0, 0, 0 },
    { 1227, 1177, 811, 596, 589, 1388, 100, 100, 0.0f, 0.0f, 0, 0, 0 },
    { 1629, 0, 660, 889, 601, 1300, 100, 100, 0.0f, 0.0f, 0, 0, 0 },
    { 1255, 665, 715, 725, 515, 1739, 100, 100, 0.0f, 0.0f, 0, 0, 0 },
    { 1345, 0, 699, 1072, 606, 1530, 100, 100, 0.0f, 0.0f, 0, 0, 0 },
    { 1170, 0, 787, 1081, 688, 1580, 100, 100, 0.0f, 0.0f, 0, 0, 0 },
    { 869, 1284, 588, 770, 498, 1088, 100, 100, 0.0f, 0.0f, 0, 0, 0 },
    { 811, 1500, 679, 739, 463, 1200, 100, 100, 0.0f, 0.0f, 0, 0, 0 },
    { 580, 1750, 883, 702, 390, 1260, 100, 100, 0.0f, 0.0f, 0, 0, 0 },
    { 1291, 0, 877, 750, 525, 1500, 100, 100, 0.0f, 0.0f, 0, 0, 0 },
    { 999, 1340, 651, 716, 470, 1010, 100, 100, 0.0f, 0.0f, 0, 0, 0 },
    { 1140, 1031, 900, 719, 577, 1730, 100, 100, 0.0f, 0.0f, 0, 0, 0 },
};

extern const stats player_class_base_stats_00 = { 35, 29, 45, 20, 17, 30, 10 };
extern const stats player_class_base_stats_01 = { 30, 40, 60, 19, 22, 25, 10 };
extern const stats player_class_base_stats_02 = { 35, 0, 35, 22, 18, 35, 10 };
extern const stats player_class_base_stats_03 = { 18, 20, 36, 16, 13, 40, 10 };
extern const stats player_class_base_stats_04 = { 25, 0, 31, 18, 18, 45, 10 };
extern const stats player_class_base_stats_05 = { 20, 0, 31, 17, 23, 45, 10 };
extern const stats player_class_base_stats_06 = { 13, 53, 35, 20, 10, 15, 10 };
extern const stats player_class_base_stats_07 = { 13, 60, 50, 19, 7, 12, 10 };
extern const stats player_class_base_stats_08 = { 10, 58, 53, 19, 13, 10, 10 };
extern const stats player_class_base_stats_09 = { 35, 0, 35, 22, 18, 35, 10 };
extern const stats player_class_base_stats_10 = { 13, 53, 35, 20, 10, 15, 10 };
extern const stats player_class_base_stats_11 = { 18, 20, 36, 16, 13, 40, 10 };

const stats *player_class_base_stat_tables[CHAR_CLASS_COUNT] = {
    &player_class_base_stats_00, &player_class_base_stats_01, &player_class_base_stats_02, &player_class_base_stats_03,
    &player_class_base_stats_04, &player_class_base_stats_05, &player_class_base_stats_06, &player_class_base_stats_07,
    &player_class_base_stats_08, &player_class_base_stats_09, &player_class_base_stats_10, &player_class_base_stats_11,
};

LAYOUT_ASSERT(StatsSize, sizeof(stats) == 14);
LAYOUT_ASSERT(PlayerStatsSize, sizeof(player_stats) == 36);
LAYOUT_ASSERT(ProfessionFactorsSize, sizeof(PlayerProfessionStatFactors) == 8);

extern const ActorParamBlock class_defense_template_table[CHAR_CLASS_COUNT] = { 0 };
extern const AttackParams class_attack_template_table[CHAR_CLASS_COUNT] = {
    { 5, 10, 650, 0, 30.0f, ANGLE_DEGREES(45), 10.0f }, { 5, 10, 610, 0, 20.0f, ANGLE_DEGREES(45), 10.0f },
    { 5, 10, 610, 0, 20.0f, ANGLE_DEGREES(45), 10.0f }, { 1, 5, 760, 0, 20.0f, ANGLE_DEGREES(45), 10.0f },
    { 1, 5, 710, 0, 20.0f, ANGLE_DEGREES(45), 10.0f },  { 1, 5, 730, 0, 20.0f, ANGLE_DEGREES(45), 10.0f },
    { 1, 3, 620, 0, 20.0f, ANGLE_DEGREES(45), 10.0f },  { 1, 3, 600, 0, 20.0f, ANGLE_DEGREES(45), 10.0f },
    { 1, 3, 600, 0, 20.0f, ANGLE_DEGREES(45), 10.0f },  { 5, 10, 680, 0, 20.0f, ANGLE_DEGREES(45), 10.0f },
    { 1, 3, 620, 0, 20.0f, ANGLE_DEGREES(45), 10.0f },  { 1, 5, 680, 0, 20.0f, ANGLE_DEGREES(45), 10.0f },
};
extern const f32 attack_marker_table[19][3] = {
    { 17.0f, 19.0f, 19.0f }, { 13.0f, 19.0f, 14.0f }, { 13.0f, 17.0f, 22.0f }, { 0.0f, 0.0f, 0.0f },
    { 16.0f, 18.0f, 17.0f }, { 19.0f, 13.0f, 27.0f }, { 3.0f, 3.0f, 3.0f },    { 3.0f, 3.0f, 3.0f },
    { 2.0f, 2.0f, 2.0f },    { 4.0f, 4.0f, 4.0f },    { 13.0f, 19.0f, 14.0f }, { 16.0f, 17.0f, 25.0f },
    { 8.0f, 15.0f, 20.0f },  { 21.0f, 9.0f, 30.0f },  { 0.0f, 0.0f, 0.0f },    { 0.0f, 0.0f, 0.0f },
    { 13.0f, 19.0f, 14.0f }, { 4.0f, 4.0f, 4.0f },    { 17.0f, 19.0f, 27.0f },
};
extern const f32 attack_marker_table_dagger[3][3] = {
    { 12.0f, 12.0f, 20.0f },
    { 29.0f, 24.0f, 46.0f },
    { 0.0f, 0.0f, 0.0f },
};
extern const f32 attack_marker_table_double_saber[4][3] = {
    { 19.0f, 12.0f, 13.0f },
    { 24.0f, 0.0f, 28.0f },
    { 0.0f, 0.0f, 38.0f },
    { 0.0f, 0.0f, 0.0f },
};
extern const f32 twin_sword_male_marker_table[3][3] = {
    { 16.0f, 14.0f, 14.0f },
    { 0.0f, 24.0f, 33.0f },
    { 0.0f, 0.0f, 0.0f },
};
extern const f32 twin_sword_female_marker_table[3][3] = {
    { 16.0f, 20.0f, 15.0f },
    { 0.0f, 24.0f, 23.0f },
    { 0.0f, 0.0f, 0.0f },
};
extern const u8 attack_recovery_count_table[20][3] = {
    { 2, 1, 1 },  { 9, 7, 1 },    { 15, 9, 1 },   { 12, 8, 1 },   { 15, 9, 1 }, { 12, 13, 1 }, { 6, 7, 3 },
    { 7, 6, 4 },  { 31, 29, 27 }, { 18, 15, 10 }, { 9, 7, 1 },    { 8, 6, 1 },  { 9, 7, 1 },   { 4, 4, 1 },
    { 10, 9, 1 }, { 12, 8, 1 },   { 9, 7, 1 },    { 18, 15, 10 }, { 8, 6, 1 },  { 0, 0, 0 },
};
extern const s32 footstep_floor_table_default[AREA_COUNT][5] = {
    { 0x40003804, 0x3c07, 0x40003a01, 0x40004e1f, 0x40003804 },
    { 0x40004b00, 0x3c07, 0x40003a01, 0x40004e1f, 0x40004b00 },
    { 0x40004b00, 0x3c07, 0x40003a01, 0x40004e1f, 0x40004b00 },
    { 0x40003802, 0x3c07, 0x40003703, 0x40004e1f, 0x40003802 },
    { 0x40003802, 0x3c07, 0x40003703, 0x40004e1f, 0x40003802 },
    { 0x40003802, 0x3c07, 0x40003703, 0x40004e1f, 0x40003802 },
    { 0x40003804, 0x3c07, 0x40003a01, 0x40004e1f, 0x40003804 },
    { 0x40003804, 0x3c07, 0x40003a01, 0x40004e1f, 0x40003804 },
    { 0x40003804, 0x3c07, 0x40003a01, 0x40004e1f, 0x40003804 },
    { 0x40003804, 0x3c07, 0x40003a01, 0x40004e1f, 0x40003804 },
    { 0x40003804, 0x3c07, 0x40003a01, 0x40004e1f, 0x40003804 },
    { 0x40004b00, 0x3c07, 0x40003a01, 0x40004e1f, 0x40004b00 },
    { 0x40003802, 0x3c07, 0x40003a01, 0x40004e1f, 0x40003802 },
    { 0x40003804, 0x3c07, 0x40003a01, 0x40004e1f, 0x40003804 },
    { 0x40003804, 0x3c07, 0x40003a01, 0x40004e1f, 0x40003804 },
    { 0x40003804, 0x3c07, 0x40003a01, 0x40004e1f, 0x40003804 },
    { 0x40003804, 0x3c07, 0x40003a01, 0x40004e1f, 0x40003804 },
    { 0x40004b00, 0x3c07, 0x40003a01, 0x40004e1f, 0x40004b00 },
    { 0x40003804, 0x3c07, 0x40003a01, 0x40004e1f, 0x40003804 },
    { 0x40004b00, 0x3c07, 0x40003a01, 0x40004e1f, 0x40003804 },
    { 0x40004b00, 0x3c07, 0x40003a01, 0x40004e1f, 0x40003804 },
    { 0x40003804, 0x3c07, 0x40003a01, 0x40004e1f, 0x40003804 },
    { 0x40003804, 0x3c07, 0x40003a01, 0x40004e1f, 0x40003804 },
    { 0x40003804, 0x3c07, 0x40004419, 0x40004e1f, 0x40003804 },
    { 0x40004b00, 0x3c07, 0x40004419, 0x40004e1f, 0x5b17 },
    { 0x40004b00, 0x3c07, 0x40004419, 0x40004e1f, 0x5b17 },
    { 0x40004b00, 0x3c07, 0x40004419, 0x40004e1f, 0x5b17 },
    { 0x40004b00, 0x3c07, 0x40004419, 0x40004e1f, 0x5b17 },
    { 0x40003804, 0x4000461c, 0x40003a01, 0x40004e1f, 0x4000411a },
    { 0x40003804, 0x4000461c, 0x40003a01, 0x40004e1f, 0x4000411a },
    { 0x40004b00, 0x3c07, 0x40003a01, 0x40004e1f, 0x40004b00 },
    { 0x40003804, 0x3c07, 0x40003a01, 0x40004e1f, 0x40003804 },
    { 0x40003804, 0x3c07, 0x40003a01, 0x40004e1f, 0x40003804 },
    { 0x40003804, 0x3c07, 0x40003a01, 0x40004e1f, 0x40003804 },
    { 0x40004b00, 0x3c07, 0x40004419, 0x40004e1f, 0x5b17 },
    { 0x40003804, 0x3c07, 0x40003a01, 0x40004e1f, 0x40003804 },
};
extern const s32 footstep_floor_table_cast[AREA_COUNT][5] = {
    { 0x40003c09, 0x3c07, 0x40003a01, 0x40004e1f, 0x40003c09 },
    { 0x40004c15, 0x3c07, 0x40003a01, 0x40004e1f, 0x40004c15 },
    { 0x40004c15, 0x3c07, 0x40003a01, 0x40004e1f, 0x40004c15 },
    { 0x40003c09, 0x3c07, 0x40003703, 0x40004e1f, 0x40003c09 },
    { 0x40003c09, 0x3c07, 0x40003703, 0x40004e1f, 0x40003c09 },
    { 0x40003c09, 0x3c07, 0x40003703, 0x40004e1f, 0x40003c09 },
    { 0x40003c09, 0x3c07, 0x40003a01, 0x40004e1f, 0x40003c09 },
    { 0x40003c09, 0x3c07, 0x40003a01, 0x40004e1f, 0x40003c09 },
    { 0x40003c09, 0x3c07, 0x40003a01, 0x40004e1f, 0x40003c09 },
    { 0x40003c09, 0x3c07, 0x40003a01, 0x40004e1f, 0x40003c09 },
    { 0x40003c09, 0x3c07, 0x40003a01, 0x40004e1f, 0x40003c09 },
    { 0x40004c15, 0x3c07, 0x40003a01, 0x40004e1f, 0x40004c15 },
    { 0x40003c09, 0x3c07, 0x40003a01, 0x40004e1f, 0x40003c09 },
    { 0x40003c09, 0x3c07, 0x40003a01, 0x40004e1f, 0x40003c09 },
    { 0x40003c09, 0x3c07, 0x40003a01, 0x40004e1f, 0x40003c09 },
    { 0x40003c09, 0x3c07, 0x40003a01, 0x40004e1f, 0x40003c09 },
    { 0x40003c09, 0x3c07, 0x40003a01, 0x40004e1f, 0x40003c09 },
    { 0x40004c15, 0x3c07, 0x40003a01, 0x40004e1f, 0x40004c15 },
    { 0x40003c09, 0x3c07, 0x40003a01, 0x40004e1f, 0x40003c09 },
    { 0x40004c15, 0x3c07, 0x40003a01, 0x40004e1f, 0x40003c09 },
    { 0x40004c15, 0x3c07, 0x40003a01, 0x40004e1f, 0x40003c09 },
    { 0x40003c09, 0x3c07, 0x40003a01, 0x40004e1f, 0x40003c09 },
    { 0x40003c09, 0x3c07, 0x40003a01, 0x40004e1f, 0x40003c09 },
    { 0x40003c09, 0x3c07, 0x40004419, 0x40004e1f, 0x40003c09 },
    { 0x40004c15, 0x3c07, 0x40004419, 0x40004e1f, 0x5018 },
    { 0x40004c15, 0x3c07, 0x40004419, 0x40004e1f, 0x5018 },
    { 0x40004c15, 0x3c07, 0x40004419, 0x40004e1f, 0x5018 },
    { 0x40004c15, 0x3c07, 0x40004419, 0x40004e1f, 0x5018 },
    { 0x40003c09, 0x4000451d, 0x40003a01, 0x40004e1f, 0x4000411b },
    { 0x40003c09, 0x4000451d, 0x40003a01, 0x40004e1f, 0x4000411b },
    { 0x40004c15, 0x3c07, 0x40003a01, 0x40004e1f, 0x40004c15 },
    { 0x40003c09, 0x3c07, 0x40003a01, 0x40004e1f, 0x40003c09 },
    { 0x40003c09, 0x3c07, 0x40003a01, 0x40004e1f, 0x40003c09 },
    { 0x40003c09, 0x3c07, 0x40003a01, 0x40004e1f, 0x40003c09 },
    { 0x40004c15, 0x3c07, 0x40004419, 0x40004e1f, 0x5018 },
    { 0x40003c09, 0x3c07, 0x40003a01, 0x40004e1f, 0x40003c09 },
};
extern const s32 footstep_floor_table_racast[AREA_COUNT][5] = {
    { 0x40003b08, 0x3c07, 0x40003a01, 0x40004e1f, 0x40003b08 },
    { 0x40003b08, 0x3c07, 0x40003a01, 0x40004e1f, 0x40003b08 },
    { 0x40003b08, 0x3c07, 0x40003a01, 0x40004e1f, 0x40003b08 },
    { 0x40003b08, 0x3c07, 0x40003703, 0x40004e1f, 0x40003b08 },
    { 0x40003b08, 0x3c07, 0x40003703, 0x40004e1f, 0x40003b08 },
    { 0x40003b08, 0x3c07, 0x40003703, 0x40004e1f, 0x40003b08 },
    { 0x40003b08, 0x3c07, 0x40003a01, 0x40004e1f, 0x40003b08 },
    { 0x40003b08, 0x3c07, 0x40003a01, 0x40004e1f, 0x40003b08 },
    { 0x40003b08, 0x3c07, 0x40003a01, 0x40004e1f, 0x40003b08 },
    { 0x40003b08, 0x3c07, 0x40003a01, 0x40004e1f, 0x40003b08 },
    { 0x40003b08, 0x3c07, 0x40003a01, 0x40004e1f, 0x40003b08 },
    { 0x40003b08, 0x3c07, 0x40003a01, 0x40004e1f, 0x40003b08 },
    { 0x40003b08, 0x3c07, 0x40003a01, 0x40004e1f, 0x40003b08 },
    { 0x40003b08, 0x3c07, 0x40003a01, 0x40004e1f, 0x40003b08 },
    { 0x40003b08, 0x3c07, 0x40003a01, 0x40004e1f, 0x40003b08 },
    { 0x40003b08, 0x3c07, 0x40003a01, 0x40004e1f, 0x40003b08 },
    { 0x40003b08, 0x3c07, 0x40003a01, 0x40004e1f, 0x40003b08 },
    { 0x40003b08, 0x3c07, 0x40003a01, 0x40004e1f, 0x40003b08 },
    { 0x40003b08, 0x3c07, 0x40003a01, 0x40004e1f, 0x40003b08 },
    { 0x40003b08, 0x3c07, 0x40003a01, 0x40004e1f, 0x40003b08 },
    { 0x40003b08, 0x3c07, 0x40003a01, 0x40004e1f, 0x40003b08 },
    { 0x40003b08, 0x3c07, 0x40003a01, 0x40004e1f, 0x40003b08 },
    { 0x40003b08, 0x3c07, 0x40003a01, 0x40004e1f, 0x40003b08 },
    { 0x40003b08, 0x3c07, 0x40004419, 0x40004e1f, 0x40003b08 },
    { 0x40003b08, 0x3c07, 0x40004419, 0x40004e1f, 0x40003b08 },
    { 0x40003b08, 0x3c07, 0x40004419, 0x40004e1f, 0x40003b08 },
    { 0x40003b08, 0x3c07, 0x40004419, 0x40004e1f, 0x40003b08 },
    { 0x40003b08, 0x3c07, 0x40004419, 0x40004e1f, 0x40003b08 },
    { 0x40003b08, 0x4000431e, 0x40003a01, 0x40004e1f, 0x40003b08 },
    { 0x40003b08, 0x4000431e, 0x40003a01, 0x40004e1f, 0x40003b08 },
    { 0x40003b08, 0x3c07, 0x40003a01, 0x40004e1f, 0x40003b08 },
    { 0x40003b08, 0x3c07, 0x40003a01, 0x40004e1f, 0x40003b08 },
    { 0x40003b08, 0x3c07, 0x40003a01, 0x40004e1f, 0x40003b08 },
    { 0x40003b08, 0x3c07, 0x40003a01, 0x40004e1f, 0x40003b08 },
    { 0x40003b08, 0x3c07, 0x40004419, 0x40004e1f, 0x40003b08 },
    { 0x40003b08, 0x3c07, 0x40004419, 0x40004e1f, 0x40003b08 },
};
extern const TObjMotionAction player_clamped_motion_actions_0[12] = {
    { MOTION_MODE_LOOP, 0, 0, 0.0001f, ACTION_INTERPOLATE }, { MOTION_MODE_LOOP, 0, 0, 0.0001f, ACTION_INTERPOLATE },
    { MOTION_MODE_LOOP, 0, 1, 0.0001f, ACTION_INTERPOLATE }, { MOTION_MODE_LOOP, 0, 2, 0.0001f, ACTION_INTERPOLATE },
    { MOTION_MODE_LOOP, 0, 0, 0.0001f, ACTION_INTERPOLATE }, { MOTION_MODE_LOOP, 0, 3, 0.0001f, ACTION_INTERPOLATE },
    { MOTION_MODE_LOOP, 0, 4, 0.0001f, ACTION_INTERPOLATE }, { MOTION_MODE_LOOP, 0, 5, 0.0001f, ACTION_INTERPOLATE },
    { MOTION_MODE_LOOP, 0, 0, 0.0001f, ACTION_INTERPOLATE }, { MOTION_MODE_LOOP, 0, 0, 0.0001f, ACTION_INTERPOLATE },
    { MOTION_MODE_LOOP, 0, 6, 0.0001f, ACTION_INTERPOLATE }, { MOTION_MODE_LOOP, 0, 7, 0.0001f, ACTION_INTERPOLATE },
};
extern const TObjMotionAction player_clamped_motion_actions_1[12] = {
    { MOTION_MODE_LOOP, 0, 8, 0.0001f, ACTION_INTERPOLATE },  { MOTION_MODE_LOOP, 0, 0, 0.0001f, ACTION_INTERPOLATE },
    { MOTION_MODE_LOOP, 0, 9, 0.0001f, ACTION_INTERPOLATE },  { MOTION_MODE_LOOP, 0, 10, 0.0001f, ACTION_INTERPOLATE },
    { MOTION_MODE_LOOP, 0, 0, 0.0001f, ACTION_INTERPOLATE },  { MOTION_MODE_LOOP, 0, 11, 0.0001f, ACTION_INTERPOLATE },
    { MOTION_MODE_LOOP, 0, 12, 0.0001f, ACTION_INTERPOLATE }, { MOTION_MODE_LOOP, 0, 13, 0.0001f, ACTION_INTERPOLATE },
    { MOTION_MODE_LOOP, 0, 0, 0.0001f, ACTION_INTERPOLATE },  { MOTION_MODE_LOOP, 0, 0, 0.0001f, ACTION_INTERPOLATE },
    { MOTION_MODE_LOOP, 0, 14, 0.0001f, ACTION_INTERPOLATE }, { MOTION_MODE_LOOP, 0, 15, 0.0001f, ACTION_INTERPOLATE },
};
extern const TObjMotionAction player_clamped_motion_actions_2[12] = {
    { MOTION_MODE_LOOP, 0, 16, 0.0001f, ACTION_INTERPOLATE }, { MOTION_MODE_LOOP, 0, 0, 0.0001f, ACTION_INTERPOLATE },
    { MOTION_MODE_LOOP, 0, 17, 0.0001f, ACTION_INTERPOLATE }, { MOTION_MODE_LOOP, 0, 18, 0.0001f, ACTION_INTERPOLATE },
    { MOTION_MODE_LOOP, 0, 0, 0.0001f, ACTION_INTERPOLATE },  { MOTION_MODE_LOOP, 0, 19, 0.0001f, ACTION_INTERPOLATE },
    { MOTION_MODE_LOOP, 0, 20, 0.0001f, ACTION_INTERPOLATE }, { MOTION_MODE_LOOP, 0, 21, 0.0001f, ACTION_INTERPOLATE },
    { MOTION_MODE_LOOP, 0, 0, 0.0001f, ACTION_INTERPOLATE },  { MOTION_MODE_LOOP, 0, 0, 0.0001f, ACTION_INTERPOLATE },
    { MOTION_MODE_LOOP, 0, 22, 0.0001f, ACTION_INTERPOLATE }, { MOTION_MODE_LOOP, 0, 23, 0.0001f, ACTION_INTERPOLATE },
};
extern const PlayerAnimTableEntry player_anim_table_0[12] = {
    { 1, 0 }, { 14, 0 }, { 1, 0 },  { 3, 0 },  { 14, 0 }, { 3, 1 },
    { 1, 2 }, { 1, 2 },  { 14, 0 }, { 14, 0 }, { 2, 3 },  { 2, 4 },
};
extern const PlayerAnimTableEntry player_anim_table_1[12] = {
    { 6, 0 }, { 20, 0 }, { 6, 0 },  { 7, 0 },  { 20, 0 }, { 7, 1 },
    { 6, 2 }, { 6, 2 },  { 20, 0 }, { 20, 0 }, { 8, 3 },  { 8, 4 },
};
extern const PlayerAnimTableEntry player_anim_table_2[12] = {
    { 12, 0 }, { 12, 0 }, { 12, 0 }, { 10, 0 }, { 17, 0 }, { 10, 1 },
    { 12, 2 }, { 12, 2 }, { 17, 0 }, { 17, 0 }, { 11, 3 }, { 11, 4 },
};
extern const PlayerCastMotionRecord player_cast_motion_records_0[19] = {
    { 18.0f, 30.0f, 32.0f, 8.0f, 48 },  { 18.0f, 30.0f, 32.0f, 13.0f, 35 }, { 18.0f, 30.0f, 32.0f, 13.0f, 35 },
    { 18.0f, 30.0f, 32.0f, 13.0f, 35 }, { 18.0f, 30.0f, 32.0f, 13.0f, 35 }, { 18.0f, 30.0f, 32.0f, 13.0f, 35 },
    { 18.0f, 30.0f, 32.0f, 13.0f, 35 }, { 18.0f, 30.0f, 32.0f, 13.0f, 35 }, { 18.0f, 30.0f, 32.0f, 13.0f, 8 },
    { 18.0f, 30.0f, 32.0f, 13.0f, 35 }, { 18.0f, 30.0f, 32.0f, 13.0f, 35 }, { 18.0f, 30.0f, 32.0f, 13.0f, 35 },
    { 18.0f, 30.0f, 32.0f, 13.0f, 35 }, { 18.0f, 30.0f, 32.0f, 13.0f, 48 }, { 18.0f, 30.0f, 32.0f, 13.0f, 35 },
    { 18.0f, 30.0f, 32.0f, 13.0f, 48 }, { 18.0f, 30.0f, 32.0f, 13.0f, 35 }, { 18.0f, 30.0f, 32.0f, 13.0f, 35 },
    { 18.0f, 30.0f, 32.0f, 13.0f, 35 },
};
extern const PlayerCastMotionRecord player_cast_motion_records_1[19] = {
    { 18.0f, 30.0f, 32.0f, 17.0f, 35 }, { 18.0f, 30.0f, 32.0f, 13.0f, 35 }, { 18.0f, 30.0f, 32.0f, 13.0f, 35 },
    { 18.0f, 30.0f, 32.0f, 13.0f, 35 }, { 18.0f, 30.0f, 32.0f, 13.0f, 35 }, { 18.0f, 30.0f, 32.0f, 13.0f, 35 },
    { 18.0f, 30.0f, 32.0f, 13.0f, 35 }, { 18.0f, 30.0f, 32.0f, 13.0f, 35 }, { 18.0f, 30.0f, 32.0f, 13.0f, 35 },
    { 18.0f, 30.0f, 32.0f, 13.0f, 35 }, { 18.0f, 30.0f, 32.0f, 13.0f, 35 }, { 18.0f, 30.0f, 32.0f, 13.0f, 48 },
    { 18.0f, 33.0f, 32.0f, 13.0f, 48 }, { 18.0f, 30.0f, 32.0f, 13.0f, 35 }, { 18.0f, 30.0f, 32.0f, 13.0f, 48 },
    { 18.0f, 30.0f, 32.0f, 13.0f, 35 }, { 18.0f, 30.0f, 32.0f, 13.0f, 35 }, { 18.0f, 30.0f, 32.0f, 13.0f, 35 },
    { 18.0f, 30.0f, 32.0f, 13.0f, 35 },
};
extern const PlayerCastMotionRecord player_cast_motion_records_2[19] = {
    { 18.0f, 30.0f, 32.0f, 13.0f, 48 }, { 18.0f, 30.0f, 32.0f, 13.0f, 35 }, { 18.0f, 30.0f, 32.0f, 13.0f, 35 },
    { 18.0f, 30.0f, 32.0f, 13.0f, 35 }, { 18.0f, 30.0f, 32.0f, 13.0f, 35 }, { 18.0f, 30.0f, 32.0f, 13.0f, 35 },
    { 18.0f, 30.0f, 32.0f, 13.0f, 35 }, { 18.0f, 30.0f, 32.0f, 13.0f, 35 }, { 18.0f, 30.0f, 32.0f, 13.0f, 24 },
    { 18.0f, 30.0f, 32.0f, 13.0f, 35 }, { 18.0f, 30.0f, 32.0f, 13.0f, 35 }, { 18.0f, 30.0f, 32.0f, 13.0f, 48 },
    { 18.0f, 33.0f, 32.0f, 13.0f, 48 }, { 18.0f, 30.0f, 32.0f, 13.0f, 48 }, { 18.0f, 30.0f, 32.0f, 13.0f, 48 },
    { 18.0f, 30.0f, 32.0f, 13.0f, 35 }, { 18.0f, 30.0f, 32.0f, 13.0f, 35 }, { 18.0f, 30.0f, 32.0f, 13.0f, 35 },
    { 18.0f, 30.0f, 32.0f, 13.0f, 35 },
};
extern const PlayerCastMotionRecord player_cast_motion_records_3[19] = {
    { 18.0f, 30.0f, 32.0f, 8.0f, 48 },  { 18.0f, 30.0f, 32.0f, 13.0f, 35 }, { 18.0f, 30.0f, 32.0f, 13.0f, 35 },
    { 18.0f, 30.0f, 32.0f, 13.0f, 48 }, { 18.0f, 30.0f, 32.0f, 13.0f, 35 }, { 18.0f, 30.0f, 32.0f, 13.0f, 35 },
    { 18.0f, 30.0f, 32.0f, 13.0f, 35 }, { 18.0f, 30.0f, 32.0f, 13.0f, 35 }, { 18.0f, 30.0f, 32.0f, 13.0f, 48 },
    { 18.0f, 30.0f, 32.0f, 13.0f, 35 }, { 18.0f, 30.0f, 32.0f, 13.0f, 35 }, { 18.0f, 30.0f, 32.0f, 13.0f, 48 },
    { 18.0f, 30.0f, 32.0f, 13.0f, 48 }, { 18.0f, 30.0f, 32.0f, 13.0f, 48 }, { 18.0f, 30.0f, 32.0f, 13.0f, 48 },
    { 18.0f, 30.0f, 32.0f, 13.0f, 48 }, { 18.0f, 30.0f, 32.0f, 13.0f, 35 }, { 18.0f, 30.0f, 32.0f, 13.0f, 35 },
    { 18.0f, 30.0f, 32.0f, 13.0f, 35 },
};
extern const TPlyInventoryItem humar_starting_inventory[5] = {
    { { 1, 0, 0, 0 }, 8, { { { 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 } }, 0xffffffff, { { 0, 0, 0, 0 } } } },
    { { 1, 0, 0, 0 }, 8, { { { 1, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 } }, 0xffffffff, { { 0, 0, 0, 0 } } } },
    { { 1, 0, 0, 0 }, 8, { { { 2, 0, 5, 0, 0xf4, 1, 0, 0, 0, 0, 0, 0 } }, 0xffffffff, { { 0x28, 0, 0, 0x12 } } } },
    { { 1, 0, 0, 0 }, 0, { { { 3, 0, 0, 0, 0, 4, 0, 0, 0, 0, 0, 0 } }, 0xffffffff, { { 0, 0, 0, 0 } } } },
    { { 1, 0, 0, 0 }, 0, { { { 3, 1, 0, 0, 0, 4, 0, 0, 0, 0, 0, 0 } }, 0xffffffff, { { 0, 0, 0, 0 } } } },
};
extern const TPlyInventoryItem hunewearl_starting_inventory[5] = {
    { { 1, 0, 0, 0 }, 8, { { { 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 } }, 0xffffffff, { { 0, 0, 0, 0 } } } },
    { { 1, 0, 0, 0 }, 8, { { { 1, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 } }, 0xffffffff, { { 0, 0, 0, 0 } } } },
    { { 1, 0, 0, 0 }, 8, { { { 2, 0, 5, 0, 0xf4, 1, 0, 0, 0, 0, 0, 0 } }, 0xffffffff, { { 0x28, 0, 0, 0x12 } } } },
    { { 1, 0, 0, 0 }, 0, { { { 3, 0, 0, 0, 0, 4, 0, 0, 0, 0, 0, 0 } }, 0xffffffff, { { 0, 0, 0, 0 } } } },
    { { 1, 0, 0, 0 }, 0, { { { 3, 1, 0, 0, 0, 4, 0, 0, 0, 0, 0, 0 } }, 0xffffffff, { { 0, 0, 0, 0 } } } },
};
extern const TPlyInventoryItem hucast_starting_inventory[5] = {
    { { 1, 0, 0, 0 }, 8, { { { 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 } }, 0xffffffff, { { 0, 0, 0, 0 } } } },
    { { 1, 0, 0, 0 }, 8, { { { 1, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 } }, 0xffffffff, { { 0, 0, 0, 0 } } } },
    { { 1, 0, 0, 0 }, 8, { { { 2, 0, 5, 0, 0xf4, 1, 0, 0, 0, 0, 0, 0 } }, 0xffffffff, { { 0x28, 0, 0, 0x12 } } } },
    { { 1, 0, 0, 0 }, 0, { { { 3, 0, 0, 0, 0, 4, 0, 0, 0, 0, 0, 0 } }, 0xffffffff, { { 0, 0, 0, 0 } } } },
    { { 1, 0, 0, 0 }, 0, { { { 3, 1, 0, 0, 0, 4, 0, 0, 0, 0, 0, 0 } }, 0xffffffff, { { 0, 0, 0, 0 } } } },
};
extern const TPlyInventoryItem ramar_starting_inventory[5] = {
    { { 1, 0, 0, 0 }, 8, { { { 0, 6, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 } }, 0xffffffff, { { 0, 0, 0, 0 } } } },
    { { 1, 0, 0, 0 }, 8, { { { 1, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 } }, 0xffffffff, { { 0, 0, 0, 0 } } } },
    { { 1, 0, 0, 0 }, 8, { { { 2, 0, 5, 0, 0xf4, 1, 0, 0, 0, 0, 0, 0 } }, 0xffffffff, { { 0x28, 0, 0, 0x12 } } } },
    { { 1, 0, 0, 0 }, 0, { { { 3, 0, 0, 0, 0, 4, 0, 0, 0, 0, 0, 0 } }, 0xffffffff, { { 0, 0, 0, 0 } } } },
    { { 1, 0, 0, 0 }, 0, { { { 3, 1, 0, 0, 0, 4, 0, 0, 0, 0, 0, 0 } }, 0xffffffff, { { 0, 0, 0, 0 } } } },
};
extern const TPlyInventoryItem racast_starting_inventory[5] = {
    { { 1, 0, 0, 0 }, 8, { { { 0, 6, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 } }, 0xffffffff, { { 0, 0, 0, 0 } } } },
    { { 1, 0, 0, 0 }, 8, { { { 1, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 } }, 0xffffffff, { { 0, 0, 0, 0 } } } },
    { { 1, 0, 0, 0 }, 8, { { { 2, 0, 5, 0, 0xf4, 1, 0, 0, 0, 0, 0, 0 } }, 0xffffffff, { { 0x28, 0, 0, 0x12 } } } },
    { { 1, 0, 0, 0 }, 0, { { { 3, 0, 0, 0, 0, 4, 0, 0, 0, 0, 0, 0 } }, 0xffffffff, { { 0, 0, 0, 0 } } } },
    { { 1, 0, 0, 0 }, 0, { { { 3, 1, 0, 0, 0, 4, 0, 0, 0, 0, 0, 0 } }, 0xffffffff, { { 0, 0, 0, 0 } } } },
};
extern const TPlyInventoryItem racaseal_starting_inventory[5] = {
    { { 1, 0, 0, 0 }, 8, { { { 0, 6, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 } }, 0xffffffff, { { 0, 0, 0, 0 } } } },
    { { 1, 0, 0, 0 }, 8, { { { 1, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 } }, 0xffffffff, { { 0, 0, 0, 0 } } } },
    { { 1, 0, 0, 0 }, 8, { { { 2, 0, 5, 0, 0xf4, 1, 0, 0, 0, 0, 0, 0 } }, 0xffffffff, { { 0x28, 0, 0, 0x12 } } } },
    { { 1, 0, 0, 0 }, 0, { { { 3, 0, 0, 0, 0, 4, 0, 0, 0, 0, 0, 0 } }, 0xffffffff, { { 0, 0, 0, 0 } } } },
    { { 1, 0, 0, 0 }, 0, { { { 3, 1, 0, 0, 0, 4, 0, 0, 0, 0, 0, 0 } }, 0xffffffff, { { 0, 0, 0, 0 } } } },
};
extern const TPlyInventoryItem fomarl_starting_inventory[5] = {
    { { 1, 0, 0, 0 }, 8, { { { 0, 0xa, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 } }, 0xffffffff, { { 0, 0, 0, 0 } } } },
    { { 1, 0, 0, 0 }, 8, { { { 1, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 } }, 0xffffffff, { { 0, 0, 0, 0 } } } },
    { { 1, 0, 0, 0 }, 8, { { { 2, 0, 5, 0, 0xf4, 1, 0, 0, 0, 0, 0, 0 } }, 0xffffffff, { { 0x28, 0, 0, 0x12 } } } },
    { { 1, 0, 0, 0 }, 0, { { { 3, 0, 0, 0, 0, 4, 0, 0, 0, 0, 0, 0 } }, 0xffffffff, { { 0, 0, 0, 0 } } } },
    { { 1, 0, 0, 0 }, 0, { { { 3, 1, 0, 0, 0, 4, 0, 0, 0, 0, 0, 0 } }, 0xffffffff, { { 0, 0, 0, 0 } } } },
};
extern const TPlyInventoryItem fonewm_starting_inventory[5] = {
    { { 1, 0, 0, 0 }, 8, { { { 0, 0xa, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 } }, 0xffffffff, { { 0, 0, 0, 0 } } } },
    { { 1, 0, 0, 0 }, 8, { { { 1, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 } }, 0xffffffff, { { 0, 0, 0, 0 } } } },
    { { 1, 0, 0, 0 }, 8, { { { 2, 0, 5, 0, 0xf4, 1, 0, 0, 0, 0, 0, 0 } }, 0xffffffff, { { 0x28, 0, 0, 0x12 } } } },
    { { 1, 0, 0, 0 }, 0, { { { 3, 0, 0, 0, 0, 4, 0, 0, 0, 0, 0, 0 } }, 0xffffffff, { { 0, 0, 0, 0 } } } },
    { { 1, 0, 0, 0 }, 0, { { { 3, 1, 0, 0, 0, 4, 0, 0, 0, 0, 0, 0 } }, 0xffffffff, { { 0, 0, 0, 0 } } } },
};
extern const TPlyInventoryItem fonewearl_starting_inventory[5] = {
    { { 1, 0, 0, 0 }, 8, { { { 0, 0xa, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 } }, 0xffffffff, { { 0, 0, 0, 0 } } } },
    { { 1, 0, 0, 0 }, 8, { { { 1, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 } }, 0xffffffff, { { 0, 0, 0, 0 } } } },
    { { 1, 0, 0, 0 }, 8, { { { 2, 0, 5, 0, 0xf4, 1, 0, 0, 0, 0, 0, 0 } }, 0xffffffff, { { 0x28, 0, 0, 0x12 } } } },
    { { 1, 0, 0, 0 }, 0, { { { 3, 0, 0, 0, 0, 4, 0, 0, 0, 0, 0, 0 } }, 0xffffffff, { { 0, 0, 0, 0 } } } },
    { { 1, 0, 0, 0 }, 0, { { { 3, 1, 0, 0, 0, 4, 0, 0, 0, 0, 0, 0 } }, 0xffffffff, { { 0, 0, 0, 0 } } } },
};
extern const TPlyInventoryItem hucaseal_starting_inventory[5] = {
    { { 1, 0, 0, 0 }, 8, { { { 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 } }, 0xffffffff, { { 0, 0, 0, 0 } } } },
    { { 1, 0, 0, 0 }, 8, { { { 1, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 } }, 0xffffffff, { { 0, 0, 0, 0 } } } },
    { { 1, 0, 0, 0 }, 8, { { { 2, 0, 5, 0, 0xf4, 1, 0, 0, 0, 0, 0, 0 } }, 0xffffffff, { { 0x28, 0, 0, 0x12 } } } },
    { { 1, 0, 0, 0 }, 0, { { { 3, 0, 0, 0, 0, 4, 0, 0, 0, 0, 0, 0 } }, 0xffffffff, { { 0, 0, 0, 0 } } } },
    { { 1, 0, 0, 0 }, 0, { { { 3, 1, 0, 0, 0, 4, 0, 0, 0, 0, 0, 0 } }, 0xffffffff, { { 0, 0, 0, 0 } } } },
};
extern const TPlyInventoryItem fomar_starting_inventory[5] = {
    { { 1, 0, 0, 0 }, 8, { { { 0, 0xa, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 } }, 0xffffffff, { { 0, 0, 0, 0 } } } },
    { { 1, 0, 0, 0 }, 8, { { { 1, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 } }, 0xffffffff, { { 0, 0, 0, 0 } } } },
    { { 1, 0, 0, 0 }, 8, { { { 2, 0, 5, 0, 0xf4, 1, 0, 0, 0, 0, 0, 0 } }, 0xffffffff, { { 0x28, 0, 0, 0x12 } } } },
    { { 1, 0, 0, 0 }, 0, { { { 3, 0, 0, 0, 0, 4, 0, 0, 0, 0, 0, 0 } }, 0xffffffff, { { 0, 0, 0, 0 } } } },
    { { 1, 0, 0, 0 }, 0, { { { 3, 1, 0, 0, 0, 4, 0, 0, 0, 0, 0, 0 } }, 0xffffffff, { { 0, 0, 0, 0 } } } },
};
extern const TPlyInventoryItem ramarl_starting_inventory[5] = {
    { { 1, 0, 0, 0 }, 8, { { { 0, 6, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 } }, 0xffffffff, { { 0, 0, 0, 0 } } } },
    { { 1, 0, 0, 0 }, 8, { { { 1, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 } }, 0xffffffff, { { 0, 0, 0, 0 } } } },
    { { 1, 0, 0, 0 }, 8, { { { 2, 0, 5, 0, 0xf4, 1, 0, 0, 0, 0, 0, 0 } }, 0xffffffff, { { 0x28, 0, 0, 0x12 } } } },
    { { 1, 0, 0, 0 }, 0, { { { 3, 0, 0, 0, 0, 4, 0, 0, 0, 0, 0, 0 } }, 0xffffffff, { { 0, 0, 0, 0 } } } },
    { { 1, 0, 0, 0 }, 0, { { { 3, 1, 0, 0, 0, 4, 0, 0, 0, 0, 0, 0 } }, 0xffffffff, { { 0, 0, 0, 0 } } } },
};
extern const Vec hospital_positions_ep1[4] = {
    { 213.0f, 3.0f, -280.0f },
    { 207.0f, 3.0f, -280.0f },
    { 219.0f, 3.0f, -280.0f },
    { 225.0f, 3.0f, -280.0f },
};
extern const Vec hospital_positions_ep2[4] = {
    { 7.0f, 0.0f, -200.0f },
    { 5.0f, 0.0f, -185.0f },
    { 20.0f, 0.0f, -211.0f },
    { 23.0f, 0.0f, -197.0f },
};
extern const s32 hospital_yaw_by_episode[EPISODE_COUNT] = {
    ANGLE_DEGREES(180), 0xB000, // 0xB000 = 247.5 degrees
};
extern const Vec guild_return_positions_ep1[4] = {
    { 190.0f, 0.0f, 330.0f },
    { 184.0f, 0.0f, 324.0f },
    { 196.0f, 0.0f, 336.0f },
    { 178.0f, 0.0f, 318.0f },
};
extern const Vec guild_return_positions_ep2[4] = {
    { 10.0f, 0.0f, 205.0f },
    { 7.0f, 0.0f, 194.0f },
    { 0.0f, 0.0f, 185.0f },
    { 10.0f, 0.0f, 218.0f },
};
extern const s32 guild_return_yaw_by_episode[EPISODE_COUNT] = {
    0xE400, ANGLE_DEGREES(270), // 0xE400 = 320.625 degrees
};
extern const Vec offline_city_arrival_positions[EPISODE_COUNT] = {
    { 0.0f, 0.0f, -2015.0f },
    { -9998.0f, 30.0f, -198.0f },
};
extern const s32 offline_city_arrival_yaws[EPISODE_COUNT] = {
    ANGLE_DEGREES(180),
    ANGLE_DEGREES(180),
};
extern const s32 hurt_protection_ticks_offline[DIFFICULTY_COUNT] = {
    60,
    60,
    60,
    60,
};
extern const s32 hurt_protection_ticks_offline_local_npc[DIFFICULTY_COUNT] = {
    120,
    150,
    180,
    210,
};
extern const s32 hurt_protection_ticks_online[DIFFICULTY_COUNT] = {
    60,
    60,
    30,
    1,
};
extern const s32 hurt_protection_ticks_online_local_npc[DIFFICULTY_COUNT] = {
    120,
    150,
    180,
    210,
};
extern const s32 getup_protection_ticks_offline[DIFFICULTY_COUNT] = {
    60,
    60,
    60,
    60,
};
extern const s32 getup_protection_ticks_offline_local_npc[DIFFICULTY_COUNT] = {
    120,
    150,
    180,
    210,
};
extern const s32 getup_protection_ticks_online[DIFFICULTY_COUNT] = {
    60,
    60,
    60,
    30,
};
extern const s32 getup_protection_ticks_online_local_npc[DIFFICULTY_COUNT] = {
    120,
    150,
    180,
    210,
};

// The PlyLevelTbl.cpt archive: its first word points to the per-class level rows.
PlayerLevelTableRow ***ply_level_table;
f32 lookup_attack_marker(s32 handle, s16 falz_phase, s16 strike_count, s32 class_flags);
extern PhotonBlastMotionTiming *photon_blast_motion_timing_tables[6];
extern const s32 (*player_footstep_floor_table[3])[5];
extern const TObjMotionAction *player_clamped_index_table_pointers[3];
extern const PlayerAnimTableEntry *player_anim_table_pointers[3];
extern const PlayerCastMotionRecord *player_cast_motion_record_table[6];
extern const TPlyInventoryItem *class_starting_inventory_table[CHAR_CLASS_COUNT];
// Defined after their users, which keeps these 8-byte tables out of .sdata.
extern const Vec *hospital_position_table_by_episode[];
extern const Vec *guild_return_position_table_by_episode[];

s32 TObjPlayer::get_getup_protection_ticks() {
    if (get_main_phase() == MAIN_PHASE_ONLINE) {
        if (is_local_npc()) {
            return getup_protection_ticks_online_local_npc[game_difficulty_selection];
        }
        return getup_protection_ticks_online[game_difficulty_selection];
    }
    if (is_local_npc()) {
        return getup_protection_ticks_offline_local_npc[game_difficulty_selection];
    }
    return getup_protection_ticks_offline[game_difficulty_selection];
}

s32 TObjPlayer::get_hurt_protection_ticks() {
    if (get_main_phase() == MAIN_PHASE_ONLINE) {
        if (is_local_npc()) {
            return hurt_protection_ticks_online_local_npc[game_difficulty_selection];
        }
        return hurt_protection_ticks_online[game_difficulty_selection];
    }
    if (is_local_npc()) {
        return hurt_protection_ticks_offline_local_npc[game_difficulty_selection];
    }
    return hurt_protection_ticks_offline[game_difficulty_selection];
}

s32 TObjPlayer::get_offline_city_arrival_yaw() {
    return offline_city_arrival_yaws[get_episode()];
}

const Vec *TObjPlayer::get_offline_city_arrival_position() {
    return &offline_city_arrival_positions[get_episode()];
}

s32 TObjPlayer::get_guild_return_yaw() {
    return guild_return_yaw_by_episode[get_episode()];
}

const Vec *TObjPlayer::get_guild_return_position() {
    return guild_return_position_table_by_episode[get_episode()] + this->get_entity_id();
}

s32 TObjPlayer::get_hospital_yaw() {
    return hospital_yaw_by_episode[get_episode()];
}

u8 *TObjPlayer::get_hospital_position() {
    return (u8 *)hospital_position_table_by_episode[get_episode()] + (this->get_entity_id() * 0xC);
}

TPlyInventoryItem *get_class_starting_inventory(s8 cls) {
    clamp_class_index(cls);
    return const_cast<TPlyInventoryItem *>(class_starting_inventory_table[cls]);
}

const PlayerCastMotionRecord *TObjPlayer::get_cast_motion_record() {
    return &player_cast_motion_record_table[this->has_valid_handle()][this->get_handle_value()];
}

const PlayerAnimTableEntry *TObjPlayer::get_anim_table_entry(s32 picture) {
    return &player_anim_table_pointers[get_clamped_index()][picture];
}

const TObjMotionAction *TObjPlayer::get_table_entry_by_clamped_index() {
    return player_clamped_index_table_pointers[this->get_clamped_index()];
}

s32 TObjPlayer::get_footstep_floor_index() {
    s32 area;
    const s32(*table)[5];
    area = get_current_floor_area();
    table = player_footstep_floor_table[classify_action_state()];
    if (area == AREA_DARK_FALZ && TBoss4DarkFalz::get_instance_count() == 0) {
        area = AREA_FOREST1;
    }
    {
        s32 surf = get_floor_surface_type();
        return table[area][surf];
    }
}

f32 TObjPlayer::get_photon_blast_complete_threshold() {
    return photon_blast_motion_timing_tables[has_valid_handle()][get_handle_value()].complete_threshold;
}

f32 TObjPlayer::get_photon_blast_upper_bound() {
    return photon_blast_motion_timing_tables[has_valid_handle()][get_handle_value()].upper_bound;
}

f32 TObjPlayer::get_photon_blast_hold_frame() {
    s32 offset = get_handle_value() * sizeof(PhotonBlastMotionTiming);
    const u8 *table = (const u8 *)photon_blast_motion_timing_tables[has_valid_handle()];
    return ((const PhotonBlastMotionTiming *)(table + offset))->hold_frame;
}

f32 TObjPlayer::get_attack_recovery_count() {
    s32 falz_phase = get_falz_phase();
    return (f32)(s8)attack_recovery_count_table[get_handle_value()][falz_phase];
}

f32 TObjPlayer::select_normal_attack_marker() {
    return lookup_attack_marker((s32)get_handle_value(), this->get_falz_phase(), attack_state.get_hit_count(),
                                get_class_flags());
}

f32 lookup_attack_marker(s32 handle, s16 falz_phase, s16 strike_count, s32 class_flags) {
    switch (handle) {
    case 3:
        return attack_marker_table_dagger[strike_count][falz_phase];
    case 14:
        return attack_marker_table_double_saber[strike_count][falz_phase];
    case 15:
        if (class_flags & CLASS_FLAG_MALE) {
            return twin_sword_male_marker_table[strike_count][falz_phase];
        }
        return twin_sword_female_marker_table[strike_count][falz_phase];
    default:
        return attack_marker_table[handle][falz_phase];
    }
}

// .data
PhotonBlastMotionTiming photon_blast_motion_timing_0[19] = {
    { 20.0f, 22.0f, 42.0f }, { 28.0f, 30.0f, 42.0f }, { 28.0f, 30.0f, 42.0f }, { 28.0f, 30.0f, 42.0f },
    { 28.0f, 30.0f, 42.0f }, { 28.0f, 30.0f, 42.0f }, { 28.0f, 30.0f, 42.0f }, { 28.0f, 30.0f, 42.0f },
    { 28.0f, 30.0f, 42.0f }, { 28.0f, 30.0f, 42.0f }, { 28.0f, 30.0f, 42.0f }, { 30.0f, 32.0f, 42.0f },
    { 28.0f, 30.0f, 42.0f }, { 16.0f, 18.0f, 42.0f }, { 28.0f, 30.0f, 42.0f }, { 31.0f, 33.0f, 46.0f },
    { 28.0f, 30.0f, 42.0f }, { 28.0f, 30.0f, 42.0f }, { 30.0f, 32.0f, 46.0f },
};
PhotonBlastMotionTiming photon_blast_motion_timing_1[19] = {
    { 24.0f, 26.0f, 40.0f }, { 24.0f, 26.0f, 46.0f }, { 16.0f, 18.0f, 44.0f }, { 28.0f, 30.0f, 45.0f },
    { 30.0f, 32.0f, 44.0f }, { 24.0f, 26.0f, 46.0f }, { 30.0f, 32.0f, 43.0f }, { 28.0f, 30.0f, 46.0f },
    { 28.0f, 30.0f, 44.0f }, { 20.0f, 22.0f, 44.0f }, { 24.0f, 26.0f, 45.0f }, { 28.0f, 30.0f, 42.0f },
    { 22.0f, 24.0f, 44.0f }, { 24.0f, 26.0f, 40.0f }, { 22.0f, 24.0f, 44.0f }, { 28.0f, 30.0f, 45.0f },
    { 24.0f, 26.0f, 46.0f }, { 26.0f, 28.0f, 44.0f }, { 28.0f, 30.0f, 42.0f },
};
PhotonBlastMotionTiming photon_blast_motion_timing_2[19] = {
    { 28.0f, 30.0f, 42.0f }, { 28.0f, 30.0f, 42.0f }, { 28.0f, 30.0f, 42.0f }, { 28.0f, 30.0f, 42.0f },
    { 28.0f, 30.0f, 42.0f }, { 28.0f, 30.0f, 42.0f }, { 28.0f, 30.0f, 42.0f }, { 28.0f, 30.0f, 42.0f },
    { 28.0f, 30.0f, 42.0f }, { 28.0f, 30.0f, 42.0f }, { 28.0f, 30.0f, 42.0f }, { 28.0f, 30.0f, 42.0f },
    { 22.0f, 24.0f, 39.0f }, { 28.0f, 30.0f, 42.0f }, { 22.0f, 24.0f, 39.0f }, { 24.0f, 26.0f, 42.0f },
    { 26.0f, 28.0f, 42.0f }, { 26.0f, 28.0f, 42.0f }, { 28.0f, 30.0f, 42.0f },
};
PhotonBlastMotionTiming *photon_blast_motion_timing_tables[6] = {
    photon_blast_motion_timing_0, photon_blast_motion_timing_1, photon_blast_motion_timing_2,
    photon_blast_motion_timing_0, photon_blast_motion_timing_1, photon_blast_motion_timing_1,
};
const s32 (*player_footstep_floor_table[3])[5] = {
    footstep_floor_table_default,
    footstep_floor_table_cast,
    footstep_floor_table_racast,
};
const TObjMotionAction *player_clamped_index_table_pointers[3] = {
    player_clamped_motion_actions_0,
    player_clamped_motion_actions_1,
    player_clamped_motion_actions_2,
};
const PlayerAnimTableEntry *player_anim_table_pointers[3] = {
    player_anim_table_0,
    player_anim_table_1,
    player_anim_table_2,
};
const PlayerCastMotionRecord *player_cast_motion_record_table[6] = {
    player_cast_motion_records_0, player_cast_motion_records_1, player_cast_motion_records_2,
    player_cast_motion_records_3, player_cast_motion_records_1, player_cast_motion_records_1,
};
const TPlyInventoryItem *class_starting_inventory_table[CHAR_CLASS_COUNT] = {
    humar_starting_inventory,     hunewearl_starting_inventory, hucast_starting_inventory, ramar_starting_inventory,
    racast_starting_inventory,    racaseal_starting_inventory,  fomarl_starting_inventory, fonewm_starting_inventory,
    fonewearl_starting_inventory, hucaseal_starting_inventory,  fomar_starting_inventory,  ramarl_starting_inventory,
};

s32 get_class_max_exp(TObjPlayer *player) {
    return TObjPlayer::get_current_state_field(player->get_class_index(), TObjPlayer::get_max_level());
}

s32 TObjPlayer::get_current_state_field(s8 cls, s32 lvl) {
    return get_ply_level_table_row(cls, lvl)->experience;
}

s32 TObjPlayer::get_class_state_field(s32 lvl) {
    return get_current_state_field(get_class_index(), lvl);
}

PlayerLevelTableRow *get_ply_level_table_row(s8 cls, s32 level) {
    PlayerLevelTableRow **table = *ply_level_table;
    return &table[clamp_class_index(cls)][TObjPlayer::clamp_index_to_max(level)];
}

void free_ply_level_tbl() {
    free_resource_files_with_root(ply_level_table);
}

void load_ply_level_tbl(void) {
    ply_level_table = (PlayerLevelTableRow ***)load_encrypted_archive_data("PlyLevelTbl.cpt");
}

AttackParams *get_class_attack_template(TObjPlayer *player) {
    return &((AttackParams *)class_attack_template_table)[static_cast<s8>(player->get_class_index())];
}

ActorParamBlock *get_class_defense_template(TObjPlayer *player) {
    return &((ActorParamBlock *)class_defense_template_table)[static_cast<s8>(player->get_class_index())];
}

const stats *get_class_base_stats(s8 cls) {
    return player_class_base_stat_tables[clamp_class_index(cls)];
}

const player_stats *get_class_stat_caps(s8 cls) {
    return &player_class_stat_caps[clamp_class_index(cls)];
}

player_stats *TObjPlayer::get_class_stat_entry() {
    return (player_stats *)&player_class_stat_caps[get_class_index()];
}

f32 TObjPlayer::get_tp_class_factor() {
    if (this->appearance.classFlags & CLASS_FLAG_ANDROID) {
        return 0.0f;
    }
    return player_profession_stat_factors[this->get_clamped_index()].tp;
}

f32 TObjPlayer::get_class_hp_factor() {
    return player_profession_stat_factors[get_clamped_index()].hp;
}

int TObjPlayer::get_floor_surface_type() {
    return contact_surface.get_contact_surface_type();
}

s32 TObjPlayer::get_falz_phase() {
    return attack_state.get_begun_stage();
}

int TBoss4DarkFalz::get_instance_count() {
    return dark_falz_form_index;
}

s32 PlayerAttackController::get_begun_stage() {
    return begun_stage;
}

const Vec *hospital_position_table_by_episode[EPISODE_COUNT] = {
    hospital_positions_ep1,
    hospital_positions_ep2,
};
const Vec *guild_return_position_table_by_episode[EPISODE_COUNT] = {
    guild_return_positions_ep1,
    guild_return_positions_ep2,
};

// Highest technique level per class (12 classes x 19 techniques, 0xFF = not learnable), read by
// get_class_technique_cap.
static const u8 humar_technique_caps[20] = { 14,   14, 14, 14,   14, 14, 14, 14,   14,   0xFF,
                                             0xFF, 14, 14, 0xFF, 14, 14, 4,  0xFF, 0xFF, 0 };
static const u8 hunewearl_technique_caps[20] = { 19, 19, 19, 19, 19, 19, 19, 19,   19,   0xFF,
                                                 19, 19, 19, 19, 19, 19, 6,  0xFF, 0xFF, 0 };
static const u8 hucast_technique_caps[20] = { 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF,
                                              0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0 };
static const u8 ramar_technique_caps[20] = { 14, 14,   14,   14, 14, 14, 14, 14,   14,   0xFF,
                                             14, 0xFF, 0xFF, 14, 14, 14, 4,  0xFF, 0xFF, 0 };
static const u8 racast_technique_caps[20] = { 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF,
                                              0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0 };
static const u8 racaseal_technique_caps[20] = { 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF,
                                                0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0 };
static const u8 fomarl_technique_caps[20] = { 29, 29, 29, 29, 29, 29, 29, 29, 29, 29,
                                              29, 29, 29, 29, 29, 29, 6,  29, 29, 0 };
static const u8 fonewm_technique_caps[20] = { 29, 29, 29, 29, 29, 29, 29, 29, 29, 29,
                                              29, 29, 29, 29, 29, 29, 6,  29, 29, 0 };
static const u8 fonewearl_technique_caps[20] = { 29, 29, 29, 29, 29, 29, 29, 29, 29, 29,
                                                 29, 29, 29, 29, 29, 29, 6,  29, 29, 0 };
static const u8 hucaseal_technique_caps[20] = { 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF,
                                                0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0 };
static const u8 fomar_technique_caps[20] = { 29, 29, 29, 29, 29, 29, 29, 29, 29, 29,
                                             29, 29, 29, 29, 29, 29, 6,  29, 29, 0 };
static const u8 ramarl_technique_caps[20] = { 19, 19, 19, 19, 19, 19, 19, 19,   19,   0xFF,
                                              19, 19, 19, 19, 19, 19, 6,  0xFF, 0xFF, 0 };
const u8 *class_technique_cap_table[CHAR_CLASS_COUNT] = {
    humar_technique_caps,     hunewearl_technique_caps, hucast_technique_caps, ramar_technique_caps,
    racast_technique_caps,    racaseal_technique_caps,  fomarl_technique_caps, fonewm_technique_caps,
    fonewearl_technique_caps, hucaseal_technique_caps,  fomar_technique_caps,  ramarl_technique_caps,
};
