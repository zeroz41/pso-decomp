#include "pso/math/ClampedStep.h"
#include <ginja/TrailStrip.h>
#include "pso/network/protocol/protocol_types.h"
#include "types.h"
#include "pso/network/TGameProtocol.h"
#include "pso/render/render_util.h"

#include "pso/item/TItemAttackColBase.h"
#include "pso/effect/item/TItemEffOrgaFlowShot.h"
#include "pso/effect/particle/TParticleCtrl.h"
#include "pso/boss/olgaflow/TBoss6Rock.h"
#include "pso/boss/olgaflow/TBoss6Type2.h"
#include "pso/boss/olgaflow/TBoss6Mag.h"
#include "pso/boss/derolle/TObjBoss2Tunnel.h"
#include "pso/system/GameUtil.h"
#include "pso/weapon/TItemAttackCol.h"
#include "pso/player/TObjPlayer.h"
#include "pso/system/task/TObject.h"
#include <ginja/AngleLookup.h>
#include <ginja/MatrixStack.h>
#include "pso/network/protocol/subcmd_6x.h"
#include "pso/network/protocol/SubcommandHandlers.h"
#include <ginja/GinjaTextureMatrices.h>
#include "pso/render/model_render_state.h"
#include "ArrayCount.h"

const char *TItemEffOrgaFlowShot::class_name = "TItemEffOrgaFlowShot";

void TItemEffOrgaFlowShot::create(TObject *parent, OrgaFlowShotParams *params) {
    new TItemEffOrgaFlowShot(parent, params);
}

TItemEffOrgaFlowShot::TItemEffOrgaFlowShot(TObject *parent, OrgaFlowShotParams *params)
    : TItemAttackColBase(parent, params) {
    m_name = class_name;
    hits_objects = 0;
    body.shape = COLLISION_SHAPE_BOX;
    body.half_width = 10.0f;
    body_set.facing = params->rotation_y;
    angle = params->rotation_y;
    length = 0.0f;
    max_length = 200.0f;
    spread = 0.0f;
    linger_frames = 20;
    forward.x = sin_table_lookup(angle);
    forward.y = 0.0f;
    forward.z = cos_table_lookup(angle);
    head_dir.x = params->joints[0].x - params->joints[1].x;
    head_dir.y = params->joints[0].y - params->joints[1].y;
    head_dir.z = params->joints[0].z - params->joints[1].z;
    max_spread = 3.0f * normalize_vector(&head_dir);
    tail_dir.x = params->joints[4].x - params->joints[3].x;
    tail_dir.y = params->joints[4].y - params->joints[3].y;
    tail_dir.z = params->joints[4].z - params->joints[3].z;
    normalize_vector(&tail_dir);
    trail[3].x = params->joints[1].x;
    trail[3].y = params->joints[1].y;
    trail[3].z = params->joints[1].z;
    trail[3].color = 0x6040FF40;
    trail[5].x = params->joints[2].x;
    trail[5].y = params->joints[2].y;
    trail[5].z = params->joints[2].z;
    trail[5].color = 0x408840;
    trail[7].x = params->joints[3].x;
    trail[7].y = params->joints[3].y;
    trail[7].z = params->joints[3].z;
    trail[7].color = 0x6040FF40;
    trail[1].color = 0x408840;
    trail[9].color = 0x408840;
    update_segments();
    update_position_from_velocity();
}

TItemEffOrgaFlowShot::~TItemEffOrgaFlowShot() {}

void TItemEffOrgaFlowShot::run_task() {
    s32 i;
    if (has_game_join_id()) {
        check_hits();
    } else {
        queue_destruction();
        disallow_rendering();
    }
    ::approach_value(&length, 50.0f, max_length);
    if (length == max_length) {
        ::approach_value(&spread, 0.6f, max_spread);
    }
    for (i = 0; i != ARRAY_COUNT(trail); i++) {
        decrement_packed_timer(&trail[i].color, 2);
    }
    if (spread == max_spread) {
        if (linger_frames-- == 0) {
            queue_destruction();
        }
    }
    update_segments();
    update_position_from_velocity();
}

void TItemEffOrgaFlowShot::render() {
    begin_effect_render();
    saved_model_render_flags = model_render_flags;
    set_depth_buffer_settings_1();
    set_additive_blend();
    setup_world_color_draw(1);
    draw_untextured_trail_strip(trail, 10);
    reset_player_transform();
    set_default_alpha_blend();
    restore_saved_depth_alpha_state();
    model_render_flags = saved_model_render_flags;
    end_effect_render();
}

void TItemEffOrgaFlowShot::update_position_from_velocity() {
    f32 radius = 0.5f * length;
    body.radius = radius;
    body.half_width = 4.0f + spread;
    body_set.position.x = __fmadds(forward.x, radius, trail[5].x);
    body_set.position.y = trail[5].y;
    body_set.position.z = __fmadds(forward.z, radius, trail[5].z);
}

void TItemEffOrgaFlowShot::update_segments() {
    TrailStripVertex *dst = &trail[0];
    TrailStripVertex *src = &trail[1];
    f32 dx;
    f32 dz;
    s32 i;
    trail[1].x = __fmadds(head_dir.x, spread, trail[3].x);
    trail[1].y = __fmadds(head_dir.y, spread, trail[3].y);
    trail[1].z = __fmadds(head_dir.z, spread, trail[3].z);
    trail[9].x = __fmadds(tail_dir.x, spread, trail[7].x);
    trail[9].y = __fmadds(tail_dir.y, spread, trail[7].y);
    trail[9].z = __fmadds(tail_dir.z, spread, trail[7].z);
    dx = forward.x * length;
    dz = forward.z * length;
    for (i = 0; i < 5; i++) {
        dst->x = src->x + dx;
        dst->y = src->y;
        dst->z = src->z + dz;
        dst->color = src->color;
        dst += 2;
        src += 2;
    }
}
