#ifndef PSO_PLAYER_LOCALCLIENTID_H
#define PSO_PLAYER_LOCALCLIENTID_H

#include "types.h"

// Frames run by the current main phase's update loop (main counts it up).
extern s32 actor_frame_tick;

// The control role create_player_object hands the local player(s) (name inferred).
extern s32 player_control_role_base;

// Nonzero when either packed float of a position (x, z) is not finite.
s32 is_xz_nonfinite(f32 *xz);
s32 has_nonfinite_position(f32 *xz);

class TObject;
// Nonzero when `target` is the stored target object (TObjEneDD::get_target_info asks).
s32 is_stored_target(TObject *target);

#endif
