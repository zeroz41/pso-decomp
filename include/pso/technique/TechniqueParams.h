#ifndef PSO_TECHNIQUE_TECHNIQUEPARAMS_H
#define PSO_TECHNIQUE_TECHNIQUEPARAMS_H

#include "types.h"

// One technique's parameters (0x2C bytes): a row of technique_param_table and
// the block calc_technique_parameters scales by the caster's level.
struct TechniqueParams {
    f32 power;
    f32 speed; // a shot's speed per frame (more above level 4 for Foie)
    f32 range; // a shot's range, an area's radius; raised by range_step
    // How far the lock-on cone's apex sits from the caster; TMainCursor::setup_action_channel
    // adds it to range for the cursor's lock range.
    f32 cone_apex_offset;
    s16 tp_cost;      // the TP the cast takes (callers subtract it from the player's TP)
    s16 charge_speed; // "CH_SPD" in TTecShoot's readout; lowered per level above 4, at least 0
    s16 mental;       // "MENTAL" in TTecShoot's readout; raised by mental_per_level per level
    // an attack_kind_id: the technique's kind, except ATTACK_KIND_ICE for Barta (its hit is ICE_NO_FREEZE) and
    // ATTACK_KIND_THUNDER for Grants (its hit is LIGHT)
    s16 effect_kind;
    // The lock-on cone's horizontal angle (TMainCursor::setup_action_channel). Angle units in the
    // table; Foie, Rafoie, Barta, Gibarta and Megid still multiply it by DEGREES_TO_ANGLE.
    s32 angle;
    s32 vertical_angle; // the lock-on cone's vertical angle (40 or 90 degrees in the table)
    s16 duration;       // frames an area lasts (RaBarta); lowered every 5 or 10 levels, at least 10
    // TMainCursor::setup_action_channel's set_max_targets; 0 below level 2 for the support techniques.
    // Signed: setup_action_channel sign-extends it (extsb) before the call.
    s8 max_targets;
    u8 tp_cost_percent;  // percent of a level added to tp_cost
    s16 power_per_level; // added to power once per level
    s16 range_step;      // added to range per level above 4 or per 5 levels
    s16 mental_per_level;
    s16 angle_step; // added to angle per 5 levels, before the DEGREES_TO_ANGLE scaling

    void copy(TechniqueParams *src);
};

// Per technique: the factors applied to a cast's power and to tp_cost while
// is_technique_ready().
struct TechniqueCostScale {
    f32 power;
    f32 tp_cost;
};

// Per technique: the power of a cast at level 15 and up while not
// is_technique_ready(), base + per_level * level.
struct TechniqueLinearPower {
    s16 base;
    s16 per_level;
};

extern TechniqueParams technique_param_table[];
extern TechniqueLinearPower tech_high_level_linear_power_table[];
// The block calc_technique_parameters fills and returns.
extern TechniqueParams calculated_technique_params;
extern TechniqueCostScale technique_scale_table[];

TechniqueParams *calc_technique_parameters(int technique, s32 level, u16 client);

s32 clamp_nonnegative_int(s32 x);

#endif
