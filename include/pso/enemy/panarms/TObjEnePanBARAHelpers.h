#ifndef PSO_ENEMY_PANARMS_TOBJENEPANBARAHELPERS_H
#define PSO_ENEMY_PANARMS_TOBJENEPANBARAHELPERS_H

#ifndef TOBJENEPANBARA_CPP
#error "TObjEnePanBARAHelpers.h holds definitions of TObjEnePanBARA.cpp; include it only there"
#endif

#include "pso/enemy/EnemyTargeting.h"
#include "pso/enemy/berura/ChunkModelNodeCallback.h"
#include "pso/enemy/panarms/TObjEnePanBARA.h"
#include "pso/object/base/TObjMotion.h"
#include "pso/system/ModelNodePositionCapture.h"

// Small queries and helpers of the Pan Arms halves, defined here and compiled only by TObjEnePanBARA.cpp, which
// includes this after TObjEnePanarms::create_bara. The unit is built -inline off,deferred, which emits functions
// last to first, so they are written here in reverse address order.

void ModelNodePositionCapture::clear() { set_chunk_model_node_callback(0); }

s32 TObjEnePanBARA::is_chasing_or_attacking() {
    return state == 9 || state == 11;
}

int TObjEnePanBARA::find_nearest_enemy_with_flag_alt_target(Vec *direction, f32 range) {
    s32 target_id;
    this->actorFlags = (s32) (this->actorFlags | 0x02000000);
    target_id = find_nearest_hittable_enemy(this, direction, range);
    this->actorFlags = (s32) (this->actorFlags & 0xFDFFFFFF);
    return static_cast<u16>(target_id);
}

#pragma push
#pragma fp_contract on
void TObjEnePanBARA::set_random_action_timer(int minimum, int range) {
    action_timer = (s32)((f32)range * random_ratio() + (f32)minimum);
}
#pragma pop

s32 TObjEnePanBARA::is_below_half_hp() {
    u8 result = 0;
    if (half_index == 0 && !partner->is_dying() && heal_called == 0 && hp <= split_hp / 2) {
        result = 1;
    }
    return result;
}

s32 TObjEnePanBARA::has_reached_partner() {
    return (u8)(state == 14);
}

s32 TObjEnePanBARA::is_moving_to_partner() {
    return (u8)(state == 13);
}

s32 TObjEnePanBARA::check_can_attack() {
    u8 result = 0;
    if (partner_death_seen == 0 && partner->is_dying()) {
        result = 1;
    }
    return result;
}

s32 TObjEnePanBARA::is_phase_12() {
    return (u8)(state == 12);
}

void TObjMotion::clear_motion_flags(s32 flags) {
    motion_flags &= ~flags;
}

#endif
