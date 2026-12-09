#include "pso/system/BmlAccessors.h"
#include "types.h"
#include "pso/npc/TObjNpcBringer.h"
#include "pso/enemy/TObjEnemy.h"
#include "pso/npc/TObjNpcBase.h"
#include "pso/npc/TObjNpcFemaleBase.h"
#include "pso/object/TObjControl.h"
#include "pso/object/base/TObjMotion.h"
#include "pso/player/TObjPlayer.h"
#include "pso/object/base/TObjAction.h"
#include "pso/boss/volopt/TBoss3VoloptHiraisin.h"
#include "pso/system/task/TObject.h"
#include "pso/system/task/TMainTask.h"
#include "pso/system/BmlResource.h"
#include "pso/enemy/bringer/TObjEneDf2Bringer.h"
#include "pso/object/base/ActorCollision.h"

const char *TObjNpcBringer::name = "TObjNpcBringer";
TObjMotionAction npc_bringer_animation_table[2] = {
    { MOTION_MODE_LOOP, 0, 9, 0.8f, 0x1 },
    { MOTION_MODE_LOOP, 0, 10, 1.0f, 0x1 },
};
CollisionBody TObjNpcBringer::collision_body_parts[2] = {
    { { 0.0f, 20.0f, 5.0f }, 7.0f, 0.0f, 0, 0x30203, { 0.0f, 0.0f, 0.0f }, 0.0f },
    { { 0.0f, 20.0f, -5.0f }, 7.0f, 0.0f, 0, 0x10003, { 0.0f, 0.0f, 0.0f }, 0.0f },
};

TObjNpcBringer::TObjNpcBringer(TObject *parent, EnemyPlacement *set_data) : TObjNpcBase(parent) {
    m_name = name;
    apply_set_data(set_data);
    init_position_vectors();
    apply_set_params(0, 1);
    model = get_bml_model(TObjEneDf2Bringer::resource_bundle, 0);
    texlist = get_bml_texlist(TObjEneDf2Bringer::resource_bundle, 0);
    init_motion(npc_bringer_animation_table, TObjEneDf2Bringer::resource_bundle->motions, requested_action);
    movementParameters = &npc_movement_parameters;
    set_motion_params(&npc_default_battle_stats);
    init_collision_body_parts(this, collision_body_parts, 2);
    register_object_by_id();
    update_prev_position();
    copy_position();
}

TObjNpcBringer::~TObjNpcBringer() {}

TObjEnemy *TObjNpcBringer::create(EnemyPlacement *set_data) {
    TObjControl *control = new TObjControl(tl_04);
    return new TObjNpcBringer(control, set_data);
}

void TObjNpcBringer::request_action(s32) {
    if (this->mode != MODE_WANDERING) {
        this->requested_action = MOTION_STAND;
        return;
    }
    this->requested_action = MOTION_WALK;
}
