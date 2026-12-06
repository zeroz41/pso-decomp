#define TOBJECT_OUT_OF_LINE_HELPERS

#include "pso/enemy/EnemyPlacement.h"
#include "pso/object/base/CollisionActorLookup.h"
#include <ginja/FloatRound.h>
#include "pso/system/EnemyBmlResource.h"
#include "pso/effect/particle/ParticleFactory.h"
#include "types.h"
#include "pso/npc/TObjNpcEnemy.h"
#include "pso/npc/NpcAnimationBinding.h"
#include "pso/camera/TCameraCtrl.h"

#include "pso/object/base/TObjMotion.h"

#include <ginja/MatrixStack.h>

#include <ginja/ProjectedStripDraw.h>

#include "pso/system/vector.h"

#include "pso/enemy/TObjEnemy.h"
#include "pso/enemy/TObjEnemyCustom.h"

#include "pso/enemy/recon/TObjEneRecobox.h"

#include "pso/enemy/recon/TObjEneRecon.h"
#include "pso/render/reflection.h"

#include "pso/effect/particle/TParticleCtrl.h"

#include "pso/enemy/dd/TObjEneDD.h"
#include "pso/system/GameModeQueries.h"

#include "pso/enemy/berura/TObjEneRe7Berura.h"

#include "pso/render/RenderFadeState.h"

#include <ginja/TextureState.h>

#include "pso/player/TObjPlayer.h"

#include <ginja/MatrixReflect.h>

#include "pso/object/base/TObjCharaHelpers.h"

#include <ginja/MatrixOps.h>

#include <ginja/DebugFont.h>

#include "pso/system/task/TObject.h"

#include "pso/map/CsnQuery.h"

#include "pso/object/TObjChip.h"

#include "pso/system/BmlResource.h"
#include "pso/system/BmlResourceDescriptor.h"

#include "pso/system/task/TMainTask.h"

#include "pso/enemy/TObjEnemyColorFade.h"

#include "pso/enemy/dd/TObjEneDD_ST.h"

#include "pso/object/base/TObjChara.h"

#include "pso/map/FloorArea.h"

#include "pso/boss/goldragon/TBoss8Dragon.h"

#include "pso/enemy/sinowzoa/TObjEneMe3SinowZoa.h"

#include "pso/enemy/panarms/TObjEnePanarms.h"

#include "pso/network/TLobby.h"

#include "pso/system/SoundEffect.h"

#include <ginja/AngleLookup.h>

#include "pso/ui/window/TWindowSubComCard.h"

#include "pso/render/model_render_state.h"
#include <ginja/MatrixStack.h>
#include <ginja/ChunkModelDraw.h>
#include "pso/object/base/ActorCollision.h"
#include "pso/boss/derolle/TObjBoss2Tunnel.h"
#include "pso/enemy/BattleParamTables.h"
#include "AngleUnits.h"
#include "pso/object/base/EntityId.h"
#include "ArrayCount.h"
#include "pso/enemy/EnemyStateEvent.h"
#include "pso/enemy/EnemyRtIndex.h"

// TObjBoss2Tunnel_Snapshot.cpp's debug chunk model.

// TObjEneDD.cpp's view-detail distances.

player_stats *recobox_boss_register_id;
AttackParams *recobox_attack_params;
ActorParamBlock *recobox_shared_object_handle;

EnemyMoveParams TObjEneRecobox::movement = { 225.0f, 0.0f, 0x600 };

CollisionBody recobox_collision_body = {
    { 0.0f, 0.0f, 0.0f },
    10.0f,
    0.0f,
    COLLISION_SHAPE_SPHERE,
    COLLISION_BODY_ENABLED | COLLISION_BODY_LOW | COLLISION_BODY_ENEMY,
    { 0.0f, 0.0f, 0.0f },
    0.0f,
};

const char *recobox_model_names[7] = {
    "me7_all.nj",           "me7_box_all.nj",       "bomb_body.nj", "b_parts_b_parts01.gj",
    "b_parts_b_parts02.gj", "b_parts_b_parts03.gj", NULL,
};

const char *recobox_motion_name_table[11] = {
    "close_me7_box_all.njm",
    "close_only_me7_box_all.njm",
    "open_me7_box_all.njm",
    "open_only_me7_box_all.njm",
    "attack_me7_all.njm",
    "b_attack_me7_all.njm",
    "damage_me7_all.njm",
    "dethpose_me7_all.njm",
    "start_me7_all.njm",
    "wait_me7_all.njm",
    NULL,
};

BmlResourceDescriptor recobox_bml_descriptor = {
    "bm_ene_recobox.bml", recobox_model_names, recobox_motion_name_table, 6, 10,
};

const char *recobox_low_model_names[7] = {
    "lo_me7_all.nj",        "lo_me7_box_all.nj",    "bomb_body.nj", "b_parts_b_parts01.gj",
    "b_parts_b_parts02.gj", "b_parts_b_parts03.gj", NULL,
};

const char *recobox_resource_bundle[11] = {
    "close_me7_box_all.njm",
    "close_only_me7_box_all.njm",
    "open_me7_box_all.njm",
    "open_only_me7_box_all.njm",
    "attack_me7_all.njm",
    "b_attack_me7_all.njm",
    "damage_me7_all.njm",
    "dethpose_me7_all.njm",
    "start_me7_all.njm",
    "wait_me7_all.njm",
    NULL,
};

BmlResourceDescriptor recobox_low_bml_descriptor = {
    "bm_ene_recobox_low.bml", recobox_low_model_names, recobox_resource_bundle, 6, 10,
};

const char *TObjEneRecobox_name_ref = "TObjEneRecobox";

TObjMotionAction recobox_animation_entries[4] = {
    { MOTION_MODE_LOOP, 0, 1, 0.1f, 0 },
    { MOTION_MODE_ONCE, 0, 2, 0.6f, 0 },
    { MOTION_MODE_LOOP, 0, 3, 0.1f, 0 },
    { MOTION_MODE_ONCE, 0, 0, 0.6f, 0 },
};

Vec recobox_zero_vector; // zeroed by the resource loader, never read

BattleMovementParams *recobox_behavior_params;

BmlResource *recobox_static_instance;

const NpcAnimationBinding recobox_resource_binding_desc = { NULL, recobox_animation_entries, 0, 0, 4 };

#pragma dont_inline off
#pragma inline_depth(4)

Vec *TObjEneRecobox::get_position_ptr() {
    return &position;
}

void TObjEneRecobox::load_resources() {
    recobox_zero_vector.x = 0.0f;
    recobox_zero_vector.y = 0.0f;
    recobox_zero_vector.z = 0.0f;
    {
        BmlResource *res;
        if (is_split_screen()) {
            res = load_enemy_bml_resource(&recobox_low_bml_descriptor);
        } else {
            res = load_enemy_bml_resource(&recobox_bml_descriptor);
        }
        recobox_static_instance = res;
    }
    recobox_boss_register_id = register_boss(65);
    recobox_attack_params = dispatch_shared_handler_b(65);
    recobox_shared_object_handle = register_object(65);
    recobox_behavior_params = dispatch_shared_handler_a(65);
    TObjEneRecon::load_resources();
    {
        NpcAnimationBinding binding = recobox_resource_binding_desc;
        binding.motions = recobox_static_instance->motions;
        TObjNpcEnemy::register_animated_chunk(0xD, recobox_static_instance->models[1].model,
                                              recobox_static_instance->models[1].texlist, &binding,
                                              recobox_collision_body.radius, 0.0f);
    }
}

void *TObjEneRecobox::create(EnemyPlacement *set_data) {
    return new TObjEneRecobox(tl_04, set_data);
}

void TObjEneRecobox::release_static_instance() {
    TObjEneRecon::release_static_instance();
    if (recobox_static_instance != NULL) {
        delete recobox_static_instance;
        recobox_static_instance = NULL;
    }
}

BmlResource *TObjEneRecobox::get_bml_resource() {
    return recobox_static_instance;
}

u32 TObjEneRecobox::remap_area_sound_id(u32 id) {
    u32 ret;
    if (((s32)(id & 0xBFFF00FF) >> 16 << 16) != 0x30000) {
        return id;
    }
    ret = get_current_floor_area();
    switch (ret) {
    case 34:
        ret = id - 0x40010000 + 0x4E19;
        break;
    case 35:
        ret = id - 0x40010000 + 0x4E28;
        break;
    default:
        return id;
    }
    ret |= id & 0x8FFFFF00;
    return ret;
}

TObjEneRecobox::TObjEneRecobox(TObject *parent, EnemyPlacement *set_data) : TObjEneDD_ST(parent) {
    s32 i;
    s32 n;
    m_name = TObjEneRecobox_name_ref;
    invoke_initialization_hook(set_data);
    init_position_vectors();
    model = recobox_static_instance->models[1].model;
    texlist = recobox_static_instance->models[1].texlist;
    init_model(&recobox_collision_body, 1);
    body_center.y = 20.0f + position.y;
    update_body_colliders();
    set_action_table(recobox_animation_entries);
    set_motion_list(recobox_static_instance->motions);
    requested_action = 0;
    set_animation(requested_action);
    set_requested_action(requested_action);
    reset_hp(recobox_boss_register_id, recobox_attack_params, recobox_shared_object_handle);
    add_machine_attribute();
    movementParameters = &movement;
    initialize_enemy_state(RT_INDEX_RECOBOX);
    wall_reach = 10.0f;
    apply_set_parameters();
    n = set_data->child_count;
    if (n <= 1) {
        recon_total = 0;
    } else if (recon_total >= n) {
        recon_total = n - 1;
    }
    if (recon_max > recon_total) {
        recon_max = recon_total;
    }
    for (i = 0; i < ARRAY_COUNT(pad_3FC); i++) {
        pad_3FC[i] = 0;
    }
    status_flags = 0;
    status_flags |= 1;
    fade.start_fade_in();
    live_recons = 0;
    spawned_recons = 0;
    for (i = 0; i < ARRAY_COUNT(recon_id_slots); i++) {
        recon_id_slots[i] = NO_ENTITY_ID;
    }
    for (i = 0; i < ARRAY_COUNT(live_recon_ids); i++) {
        live_recon_ids[i] = NO_ENTITY_ID;
    }
    for (i = 0; i < ARRAY_COUNT(fades); i++) {
        fades[i].activate_and_dispatch();
    }
    spawn_timer = 0;
    spawn_interval = 0;
    floor_flags = 0;
    VecCopy(&floor_point, &position);
    pad_4E0[0] = 0;
    pad_4E0[1] = 0;
    pad_4E0[2] = 0;
    pad_4E0[3] = 0;
    pad_4f0 = 0.0f;
    mode = RECOBOX_MODE_IDLE;
    dispatch_action(mode, ENEMY_STATE_ENTER);
}

TObjEneRecobox::~TObjEneRecobox() {
    free_collision_body_parts(this);
}

void TObjEneRecobox::run_task() {
    if (check_demo_mode()) {
        this->update_demo_mode();
        return;
    }
    if (this->update_status_effects() != 4) {
        this->update_action_state();
    } else if ((s16)this->mode == RECOBOX_MODE_FADE_IN) {
        transition_enemy_state(RECOBOX_MODE_IDLE);
    }
    this->update_body_colliders();
    this->restore_position();
    this->submit_default_cursor_candidate();
    this->render_minimap_dot();
    this->update_floor_probe();
}

void TObjEneRecobox::dispatch_action(u32 state, s32 reason) {
    switch (state) {
    case RECOBOX_MODE_IDLE:
        state_idle(reason);
        return;
    case RECOBOX_MODE_FADE_IN:
        handle_state(reason);
        return;
    case RECOBOX_MODE_CLOSED:
        state_closed(reason);
        return;
    case RECOBOX_MODE_OPEN:
        update_state(reason);
        return;
    case RECOBOX_MODE_SPAWN_RECONS:
        handle_action_state(reason);
        return;
    case RECOBOX_MODE_CLOSE:
        state_close(reason);
        return;
    case RECOBOX_MODE_DEATH:
        handle_death_state(reason);
    default:
        return;
    }
}

void TObjEneRecobox::refresh_target() {}

void TObjEneRecobox::run_death_reaction() {
    if (this->mode != RECOBOX_MODE_DEATH) {
        transition_enemy_state(RECOBOX_MODE_DEATH);
    }
}

void TObjEneRecobox::run_hit_reaction() {
    clear_attack_receipts();
}

void TObjEneRecobox::run_miss_reaction() {}

void TObjEneRecobox::restore_position() {
    VecCopy(&center, &body_center);
}

void TObjEneRecobox::update_body_colliders() {
    Vec probe;
    CsnHit *hit;
    VecCopy(&probe, &body_center);
    if (mount_type == RECOBOX_MOUNT_TYPE_BOTTOM) {
        probe.y -= 5.0f;
    } else {
        probe.y += 5.0f;
    }
    hit = csnVectorUnder(&probe, ground_candidates.groups, 0x15);
    if (hit == NULL || body_center.y >= 40.0f + hit->contact->point.y) {
        set_colliders_contact_high();
    }
    set_part_local_pos(&body_center, 0);
}

s32 TObjEneRecobox::can_spawn_recons() {
    u8 r;
    s32 t;
    if (has_child_in_anim_5() == 1) {
        return 0;
    }
    t = (s32)trunc_float(recon_max / 2.0f);
    r = 0;
    if (live_recons <= t && spawned_recons < recon_total) {
        r = 1;
    }
    return r;
}

s32 TObjEneRecobox::is_out_of_range() {
    int full;

    if (has_child_in_anim_5() == 1) {
        return 1;
    }
    full = 0;
    if (live_recons >= recon_max || spawned_recons >= recon_total) {
        full = 1;
    }
    return (u8)full;
}

void TObjEneRecobox::update_child_spawn() {
    Vec dir = { 0.0f, 0.0f, 0.0f };
    Vec pos;
    s32 id;
    s32 set_index;
    s32 n;
    spawn_timer++;
    if (spawn_timer < spawn_interval) {
        return;
    }
    spawn_timer = 0;
    if (live_recons >= recon_max || spawned_recons >= recon_total) {
        return;
    }
    switch (mount_type) {
    case RECOBOX_MOUNT_TYPE_NORMAL:
        dir.y = 5.0f;
        break;
    case RECOBOX_MOUNT_TYPE_BOTTOM:
        dir.y = -5.0f;
        break;
    case RECOBOX_MOUNT_TYPE_SIDE:
        dir.x = 2.0f * sin_table_lookup(rotation.y);
        dir.z = 2.0f * cos_table_lookup(rotation.y);
        break;
    }
    id = alloc_child_id();
    set_index = this->set_index + (id - entity_id);
    VecCopy(&pos, get_position_ptr());
    if (id == NO_ENTITY_ID) {
        spawned_recons = recon_total;
        return;
    }
    if (TObjEneRecon::create(this, id, set_index, &pos, &dir) != NULL) {
        n = live_recons++;
        live_recon_ids[n] = id;
        spawned_recons++;
        play_sound_effect(remap_area_sound_id(0x4003A80F), &position, 0, 0);
    }
}

#pragma push
#pragma opt_common_subs off

void TObjEneRecobox::apply_set_parameters() {
    s32 n;
    mount_type = (TObjEneRecobox_mount_type)variant;
    if (mount_type <= RECOBOX_MOUNT_TYPE_NORMAL) {
        mount_type = RECOBOX_MOUNT_TYPE_NORMAL;
    } else if (variant >= RECOBOX_MOUNT_TYPE_SIDE) {
        mount_type = RECOBOX_MOUNT_TYPE_SIDE;
    }
    recon_offset_max = parameters[0];
    recon_rotate_rad = parameters[1];
    if (recon_rotate_rad <= -30.0f) {
        recon_rotate_rad = -30.0f;
    }
    recon_max = (s32)parameters[3];
    n = recon_max;
    if (n < 0) {
        recon_max = 0;
    } else if (n > 6) {
        recon_max = 6;
    }
    if (recon_max == 0) {
        recon_total = 0;
        return;
    }
    recon_total = 30;
}

#pragma pop

void TObjEneRecobox::handle_state(s32 reason) {
    switch (reason) {
    case ENEMY_STATE_ENTER:
        status_flags &= ~1;
        requested_action = 0;
        set_intangible();
        set_next_mode(RECOBOX_MODE_IDLE);
        fade.start_fade_in();
        return;
    case ENEMY_STATE_DECIDE:
        if (fade.advance_toward_max() != 0) {
            transition_enemy_state(RECOBOX_MODE_CLOSED);
        }
    case ENEMY_STATE_LEAVE:
        return;
    case ENEMY_STATE_UPDATE:
        advance_animation();
        break;
    }
}

void TObjEneRecobox::state_idle(s32 reason) {
    switch (reason) {
    case ENEMY_STATE_ENTER:
        status_flags |= 1;
        requested_action = 0;
        set_intangible();
        set_next_mode(RECOBOX_MODE_IDLE);
        return;
    case ENEMY_STATE_DECIDE:
        transition_enemy_state(RECOBOX_MODE_FADE_IN);
    case ENEMY_STATE_LEAVE:
    case ENEMY_STATE_UPDATE:
        return;
    }
}

void TObjEneRecobox::state_closed(s32 reason) {
    switch (reason) {
    case ENEMY_STATE_ENTER:
        status_flags &= ~1;
        requested_action = 0;
        clear_intangible();
        set_next_mode(RECOBOX_MODE_CLOSED);
        return;
    case ENEMY_STATE_DECIDE:
        if (acquire_target(500.0f) != 0 && can_spawn_recons()) {
            transition_enemy_state(RECOBOX_MODE_OPEN);
        }
        break;
    case ENEMY_STATE_LEAVE:
        break;
    case ENEMY_STATE_UPDATE:
        advance_animation();
        break;
    }
}

void TObjEneRecobox::update_state(s32 reason) {
    switch (reason) {
    case ENEMY_STATE_ENTER:
        status_flags &= ~1;
        requested_action = 1;
        clear_intangible();
        set_next_mode(RECOBOX_MODE_OPEN);
        return;
    case ENEMY_STATE_DECIDE:
        if (test_motion_held()) {
            spawn_timer = 0;
            spawn_interval = 30;
            transition_enemy_state(RECOBOX_MODE_SPAWN_RECONS);
        }
    case ENEMY_STATE_LEAVE:
        return;
    case ENEMY_STATE_UPDATE:
        advance_animation();
        break;
    }
}

void TObjEneRecobox::handle_action_state(s32 reason) {
    switch (reason) {
    case ENEMY_STATE_ENTER:
        status_flags &= ~1;
        requested_action = 2;
        clear_intangible();
        set_next_mode(RECOBOX_MODE_CLOSED);
        return;
    case ENEMY_STATE_DECIDE:
        if (is_out_of_range()) {
            transition_enemy_state(RECOBOX_MODE_CLOSE);
        }
    case ENEMY_STATE_LEAVE:
        return;
    case ENEMY_STATE_UPDATE:
        advance_animation();
        update_child_spawn();
        break;
    }
}

void TObjEneRecobox::state_close(s32 reason) {
    switch (reason) {
    case ENEMY_STATE_ENTER:
        status_flags &= ~1;
        requested_action = 3;
        clear_intangible();
        set_next_mode(RECOBOX_MODE_CLOSE);
        break;
    case ENEMY_STATE_DECIDE:
        if (test_motion_held()) {
            transition_enemy_state(RECOBOX_MODE_CLOSED);
        }
        break;
    case ENEMY_STATE_LEAVE:
        break;
    case ENEMY_STATE_UPDATE:
        advance_animation();
        break;
    }
}

void TObjEneRecobox::handle_death_state(s32 reason) {
    switch (reason) {
    case ENEMY_STATE_ENTER:
        refresh_lobby_state();
        status_flags |= 1;
        spawn_debris_chips();
        set_intangible();
        return;
    case ENEMY_STATE_DECIDE:
        if (live_recons == 0) {
            send_entity_set_flags();
            queue_destruction();
        }
    case ENEMY_STATE_LEAVE:
    case ENEMY_STATE_UPDATE:
        return;
    }
}

#pragma push
#pragma pool_data off

// Called from handle_death_state: breaks the box into three
// debris chips (models 3-5 of the Recobox archive, textures of model 3).
void TObjEneRecobox::spawn_debris_chips() {
    const TObjChipParams chip0 = {
        0.5f,
        0.07f,
        0.26f,
        { this->position.x, this->position.y, this->position.z },
        { 5.0f, 5.0f, 5.0f },
        { 0x400, 0x100, 0x400 },
        5,
        50,
        this->position.y,
        0.6f,
        recobox_static_instance->models[3].model,
        recobox_static_instance->models[3].texlist,
        0x14,
    };
    const TObjChipParams chip1 = {
        0.5f,
        0.07f,
        0.26f,
        { this->position.x, this->position.y, this->position.z },
        { 4.0f, 4.5f, 4.0f },
        { 0x200, 0x100, 0x200 },
        6,
        50,
        this->position.y,
        0.5f,
        recobox_static_instance->models[4].model,
        recobox_static_instance->models[3].texlist,
        0x14,
    };
    const TObjChipParams chip2 = {
        0.5f,
        0.07f,
        0.26f,
        { this->position.x, this->position.y, this->position.z },
        { 4.0f, 4.5f, 4.0f },
        { 0x200, 0x100, 0x200 },
        6,
        50,
        this->position.y,
        0.5f,
        recobox_static_instance->models[5].model,
        recobox_static_instance->models[3].texlist,
        0x14,
    };
    spawn_particle_effect_with_flags(&this->position, 69, PARTICLE_FLAG_ANY_DISTANCE);
    spawn_particle_effect_with_flags(&this->position, 70, PARTICLE_FLAG_ANY_DISTANCE);
    new TObjChip(tl_05, (TObjChipParams *)&chip0);
    new TObjChip(tl_05, (TObjChipParams *)&chip1);
    new TObjChip(tl_05, (TObjChipParams *)&chip2);
}

#pragma pop

s32 TObjEneRecobox::is_below_child_limit(u16 id) {
    s32 n = 0;
    s32 i;
    for (i = 0; i < live_recons; i++) {
        TObjEneRecon *child = (TObjEneRecon *)find_entity_by_id(live_recon_ids[i]);
        if (child != NULL && id == child->get_attack_target_id()) {
            n++;
        }
    }
    if (TObjEneDD::check_v2_mode()) {
        return n < 4;
    }
    return n < 2;
}

s32 TObjEneRecobox::has_child_in_anim_5() {
    s32 i;
    if (live_recons <= 0) {
        return 0;
    }
    for (i = 0; i < ARRAY_COUNT(live_recon_ids); i++) {
        TObjEneRecon *child = (TObjEneRecon *)find_entity_by_id(live_recon_ids[i]);
        if (child != NULL && child->is_anim_5() == 1) {
            return 1;
        }
    }
    return 0;
}

void TObjEneRecobox::remove_tracked_target(TObjEneRecon *child) {
    s32 i;
    for (i = 0; i < ARRAY_COUNT(live_recon_ids); i++) {
        if (find_entity_by_id(live_recon_ids[i]) == child) {
            remove_tracked_id(live_recon_ids[i]);
            live_recons--;
            live_recon_ids[i] = live_recon_ids[live_recons];
            live_recon_ids[live_recons] = NO_ENTITY_ID;
            spawned_recons--;
            if (spawned_recons < 0) {
                spawned_recons = 0;
            }
            return;
        }
    }
}

void TObjEneRecobox::remove_child_entity(TObjCollidable *child) {
    s32 i;
    for (i = 0; i < ARRAY_COUNT(live_recon_ids); i++) {
        if (find_entity_by_id(live_recon_ids[i]) == child) {
            live_recons--;
            live_recon_ids[i] = live_recon_ids[live_recons];
            live_recon_ids[live_recons] = NO_ENTITY_ID;
            return;
        }
    }
}

s32 TObjEneRecobox::is_anim_6() {
    return (u8)((u8)(this->mode == RECOBOX_MODE_DEATH));
}

void TObjEneRecobox::update_floor_probe() {
    Vec probe;
    CsnHit *hit;
    if ((actor_frame_tick % 5) == 0) {
        VecCopy(&probe, &position);
        probe.y += 15.0f;
        hit = csnVectorUnder(&probe, ground_candidates.groups, 0x4000);
        if (hit != NULL) {
            floor_flags = hit->contact->flags;
            VecCopy(&floor_point, &hit->contact->point);
        } else {
            VecCopy(&floor_point, &position);
        }
    }
    if (floor_flags & 0x4000) {
        request_reflection_render();
    }
}

#pragma push
#pragma opt_propagation off

s32 TObjEneRecobox::alloc_child_id() {
    s32 slot;
    s32 i;
    s32 v;
    for (i = 0; i < recon_total; i++) {
        if (recon_id_slots[i] == NO_ENTITY_ID) {
            v = (0, entity_id + i);
            slot = i;
            recon_id_slots[slot] = v + 1;
            return (u16)recon_id_slots[slot];
        }
    }
    return (u16)0xFFFF;
}

#pragma pop

void TObjEneRecobox::remove_tracked_id(s32 id) {
    s32 i;
    for (i = 0; i < ARRAY_COUNT(recon_id_slots); i++) {
        if (recon_id_slots[i] == id) {
            recon_id_slots[i] = NO_ENTITY_ID;
            return;
        }
    }
}

void TObjEneRecobox::update_demo_mode() {
    if (get_target_info() != 0) {
        apply_set_parameters();
    }
}

void TObjEneRecobox::render() {
    s32 camera_fading;
    RenderFadeState *camera_fade;
    s32 camera_mode;
    s32 view_detail;
    s32 fading_in;
    if (check_demo_mode()) {
        draw_with_debug_info();
        return;
    }
    camera_mode = 0;
    if (is_split_screen()) {
        camera_mode = TCameraCtrl::get_camera_mode();
    }
    if (!(status_flags & 1)) {
        if (is_online()) {
            view_detail =
                this->classify_actor_view_detail(25.0f + view_detail_near_depth, 50.0f + view_detail_far_depth, 120.0f);
        } else if (this->update_object_view_visibility(500.0f, 120.0f) != 0) {
            view_detail = 1;
        } else {
            view_detail = 0;
        }
        if (view_detail != 0) {
            fading_in = 0;
            if (render_trap_model_if_visible() != 0) {
                return;
            }
            saved_model_render_flags = model_render_flags;
            saved_chunk_polygon_flags_and_mask = chunk_polygon_flags_and_mask;
            saved_chunk_polygon_flags_or_mask = chunk_polygon_flags_or_mask;
            if ((s16)mode == RECOBOX_MODE_FADE_IN) {
                if (this->fade.has_visible_opacity()) {
                    if (defer_render() != 0) {
                        model_render_flags = saved_model_render_flags;
                        chunk_polygon_flags_and_mask = saved_chunk_polygon_flags_and_mask;
                        chunk_polygon_flags_or_mask = saved_chunk_polygon_flags_or_mask;
                        return;
                    }
                    fading_in = 1;
                    this->fade.set_flags_and_apply_damage_color();
                } else {
                    model_render_flags = saved_model_render_flags;
                    chunk_polygon_flags_and_mask = saved_chunk_polygon_flags_and_mask;
                    chunk_polygon_flags_or_mask = saved_chunk_polygon_flags_or_mask;
                    return;
                }
            }
            camera_fade = &this->fades[camera_mode];
            camera_fade->update();
            camera_fading = camera_fade->updateFromCamera(&body_center);
            if ((fading_in == 0) && (camera_fading != 0)) {
                if (defer_render() != 0) {
                    model_render_flags = saved_model_render_flags;
                    chunk_polygon_flags_and_mask = saved_chunk_polygon_flags_and_mask;
                    chunk_polygon_flags_or_mask = saved_chunk_polygon_flags_or_mask;
                    return;
                }
                camera_fade->set_flags_and_apply_damage_color();
            }
            update_secondary_light();
            set_texture_list(texlist);
            push_matrix();
            post_translate_matrix(&position.x);
            rotate_matrix_y(0, rotation.y);
            switch (mount_type) {
            case RECOBOX_MOUNT_TYPE_BOTTOM:
                rotate_matrix_x(0, ANGLE_DEGREES(180));
                break;
            case RECOBOX_MOUNT_TYPE_SIDE:
                rotate_matrix_x(0, ANGLE_DEGREES(90));
                break;
            }
            TObjEneDD::enable_model_depth_write();
            toggle_particle_effect();
            if (view_detail == 1) {
                draw();
            } else {
                draw_motion_model();
            }
            end_effect_render();
            pop_matrix();
            update_primary_light();
            if (fading_in != 0) {
                this->fade.clear_flag_and_notify();
            } else if (camera_fading != 0) {
                camera_fade->clear_flag_and_notify();
            }
            model_render_flags = saved_model_render_flags;
            chunk_polygon_flags_and_mask = saved_chunk_polygon_flags_and_mask;
            chunk_polygon_flags_or_mask = saved_chunk_polygon_flags_or_mask;
        }
    }
    VecCopy(&body_center, &position);
}

// pool_data off: each debug string is reached with its own lis/addi.
#pragma push
#pragma pool_data off

void TObjEneRecobox::draw_with_debug_info() {
    if (get_target_info() != 0) {
        switch (this->mount_type) {
        case RECOBOX_MOUNT_TYPE_NORMAL:
            debug_printf_at(pack_debug_text_position(0, 9), "TYPE : NORMAL");
            break;
        case RECOBOX_MOUNT_TYPE_BOTTOM:
            debug_printf_at(pack_debug_text_position(0, 9), "TYPE : BOTTOM");
            break;
        case RECOBOX_MOUNT_TYPE_SIDE:
            debug_printf_at(pack_debug_text_position(0, 9), "TYPE : SIDE");
            break;
        }
        debug_printf_at(pack_debug_text_position(0, 10), "RECON TOTAL + 1");
        debug_printf_at(pack_debug_text_position(0, 2), "RECON OFFSET MAX(+45.f)");
        debug_printf_at(pack_debug_text_position(0, 3), "RECON ROTATE RAD(+50.f)");
        debug_printf_at(pack_debug_text_position(0, 5), "RECON MAX(Min:0 Max:6)");
    }
    if (this->update_object_view_visibility(500.0f, 120.0f) != 0) {
        set_texture_list(this->texlist);
        push_matrix();
        post_translate_matrix(&position.x);
        rotate_matrix_y(0, this->rotation.y);
        switch (this->mount_type) {
        case RECOBOX_MOUNT_TYPE_BOTTOM:
            rotate_matrix_x(0, ANGLE_DEGREES(180));
            break;
        case RECOBOX_MOUNT_TYPE_SIDE:
            rotate_matrix_x(0, ANGLE_DEGREES(90));
            break;
        }
        TObjEneDD::enable_model_depth_write();
        toggle_particle_effect();
        draw_chunk_object(this->model);
        end_effect_render();
        pop_matrix();
    }
    push_matrix();
    post_translate_matrix(&position.x);
    rotate_matrix_y(0, this->rotation.y);
    draw_chunk_object(debug_chunk_object);
    pop_matrix();
}

#pragma pop

s32 TObjEneRecobox::render_trap_model_if_visible() {
    if ((s32)main_task.get_task_flags() & 0x20) {
        if (push_reflection_matrix(&floor_point) != 0) {
            set_texture_list(texlist);
            push_matrix();
            post_translate_matrix(&position.x);
            rotate_matrix_y(0, rotation.y);
            draw();
            pop_matrix();
            restore_render_scissor(1);
        }
        return 1;
    }
    return 0;
}
