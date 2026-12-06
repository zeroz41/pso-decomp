#include "pso/enemy/EnemyStateRecord.h"
#include "pso/object/base/ActorFlags.h"
#include "pso/system/SoundEffect.h"
#include "pso/system/memory.h"
#include "pso/system/BmlAccessors.h"
#include "pso/system/BmlResource.h"
#include "types.h"
#include "pso/system/ModelNodePositionCapture.h"
#include <ginja/ChunkModelDraw.h>
#include "pso/render/NinjaUtil.h"
#include "pso/system/vector.h"
#include "pso/object/base/TObjChara.h"
#include "pso/boss/olgaflow/Boss6MotionMode.h"
#include "pso/boss/olgaflow/TBoss6Mag.h"
#include "pso/boss/olgaflow/TBoss6Type2.h"
#include "pso/boss/olgaflow/Boss6PlayerSnapshots.h"
#include "pso/boss/olgaflow/OlgaFlowActions.h"
#include "pso/boss/olgaflow/TBoss6Type2BattleAction.h"
#include <stddef.h>
#include "pso/boss/olgaflow/TBoss6EffHyoui.h"
#include "pso/boss/volopt/TBoss3Volopt.h"
#include "pso/boss/darkfalz/TBoss4Type2.h"
#include "pso/boss/olgaflow/TBoss6PlotFalz.h"
#include "pso/boss/olgaflow/TBoss6Rock.h"
#include "pso/boss/olgaflow/TBoss6RockChase.h"
#include "pso/boss/olgaflow/TBoss6Type1.h"
#include "pso/enemy/lappy/TObjEneLappy.h"
#include "pso/enemy/TObjEnemy.h"
#include "pso/network/TLobby.h"
#include "pso/enemy/BattleParameters.h"
#include "pso/ui/hud/TNowLoading.h"
#include <ginja/TextureState.h>
#include "pso/boss/darkfalz/TObjDFDemo5.h"
#include "pso/boss/olgaflow/Boss6Type2Data.h"
#include "pso/player/TObjPlayer.h"
#include "pso/boss/olgaflow/TBoss6SwordWave.h"
#include "pso/enemy/dd/TObjEneDD.h"
#include "pso/effect/particle/TParticleCtrl.h"
#include <ginja/MatrixStack.h>
#include <ginja/MatrixReflect.h>
#include "pso/boss/darkfalz/TObjDFJisin.h"
#include <stdlib.h>
#include "pso/render/render_util.h"
#include "pso/boss/darkfalz/TOBoss4Rock.h"

#include "pso/object/TObjControl.h"
#include "pso/system/task/TMainTask.h"
#include "pso/ui/hud/TRaderMapCore.h"
#include <ginja/MatrixStack.h>
#include "pso/render/GinjaUvScroll.h"
#include "pso/boss/darkfalz/TObjDFHorming.h"
#include "pso/boss/olgaflow/Boss6SubordinateActions.h"
#include "pso/ui/TLevelSelect.h"
#include "pso/object/base/ActorCollision.h"
#include <ginja/GinjaDrawUtil.h>
#include "pso/system/NinjaTypes.h"
#include "pso/player/PlayerSlots.h"
#include "pso/player/PlayerCommands.h"
#include "pso/object/base/TObjCharaHelpers.h"
#include <ginja/AngleLookup.h>
#include <ginja/MatrixVector.h>
#include <ginja/MatrixTransforms.h>
#include <ginja/MatrixOps.h>
#include "pso/camera/TCameraFollow.h"
#include "pso/network/client_id.h"
#include <ginja/DebugFont.h>
#include "pso/object/base/TObjBase.h"
#include "pso/enemy/BattleParamTables.h"
#include "pso/system/ByteBlocks.h"
#include "AngleUnits.h"
#include "pso/object/base/EntityId.h"
#include "ArrayCount.h"
#include "pso/enemy/EnemyRtIndex.h"
#include "pso/object/base/AttackKind.h"

const char *TBoss6Type2::name = "TBoss6Type2";
// Inferred name: distance checks (> 390), sound sources and the start position all use it.
const Vec boss6_arena_center = { -10000.0f, 0.0f, 0.0f };
// Inferred names: the constructor copies these into position and rotation_x..z.
const Vec TBoss6Type2::initial_position = { -10000.0f, 0.0f, 0.0f };
const s32 TBoss6Type2::initial_rotation[3] = { ANGLE_DEGREES(180), 0, 0 };
const TBoss6Type2DefaultParams TBoss6Type2::default_battle_parameters = {
    { 20, 20, 200, 200, 200, 60, 25, 10, 60 },
    { 1.0f, 1.0f, 1.0f, 1.0f, 1.0f },
    120,
};
const s32 TBoss6Type2::initial_actor_flag_masks[4] = {
    0x40 | TARGET_ATTRIBUTE_NATIVE,
    0x40 | TARGET_ATTRIBUTE_A_BEAST,
    0x40 | TARGET_ATTRIBUTE_MACHINE,
    0x40 | TARGET_ATTRIBUTE_DARK,
};
const ParticleAttachment TBoss6Type2::particle_attachment_table[14] = {
    { 557, 8 },  { 557, 9 },  { 557, 10 }, { 557, 3 },  { 557, 4 },  { 557, 5 },  { 552, -1 },
    { 554, -1 }, { 311, 16 }, { 312, 16 }, { 313, 16 }, { 314, 16 }, { 315, 16 }, { 556, 13 },
};
const ModelNodePositionEntry boss6_type2_effect_desc_table[20] = {
    { 1 },
    { 19 },
    { 20 },
    { 22 },
    { 23, { 0.0f, -5.0f, 0.0f } },
    { 24 },
    { 27 },
    { 28 },
    { 30 },
    { 31, { 0.0f, -5.0f, 0.0f } },
    { 32 },
    { 36 },
    { 48 },
    { 58 },
    { 72 },
    { 75 },
    { 80 },
    { 81 },
    { 81, { 0.0f, 1.0f, 0.0f } },
    { -1 },
};
const s32 boss6_type2_variant_id_table[4] = { ATTACK_KIND_FIRE, ATTACK_KIND_ICE, ATTACK_KIND_THUNDER,
                                              ATTACK_KIND_LIGHT };
const s32 boss6_type2_body_model_indices[2] = { 4, 5 };
const Boss6StripDesc boss6_type2_plot_falz_entry_table[2] = { { 4, 0x69, 0 }, { 5, 0x69, 0 } };
const s32 boss6_type2_zero_vec[4] = { 0, 0, 0, 0 };
const MotionIndexBlock boss6_type2_zero_motion_block = { 0 };
const TBoss6Type2MotionTrack boss6_type2_motion_entry_transform = { NULL, 0.0f, 0.0f, 0.0f, 1.0f / 15.0f, NULL, 0.0f };
const s32 TBoss6Type2::no_target_sound_ids[4] = { 0x68528, 0x68529, 0x6852A, 0x6852B };
const CollisionBodyNode boss6_type2_collision_body_nodes[3] = { { 0, 4 }, { 0, 9 }, { 0, 11 } };
const s32 TBoss6Type2::player_hit_rock_indices[6] = { 3, 4, 5, 8, 9, 10 };
const s32 boss6_type2_mag_spawn_offsets[2] = { 0x1FE, 0x1FD };
const Vec boss6_type2_player_aim_offset = { 0.0f, 19.8f, -5.0f };

// clang-format off
CollisionBody boss6_type2_collision_parts[3] = {
    { { 0.0f, 0.0f, 0.0f }, 15.0f, 0.0f, COLLISION_SHAPE_SPHERE, COLLISION_BODY_ENABLED | COLLISION_BODY_LOW | COLLISION_BODY_IGNORE_PLAYER | COLLISION_BODY_IGNORE_NPC | COLLISION_BODY_ENEMY },
    { { 0.0f, 0.0f, 0.0f }, 15.0f, 0.0f, COLLISION_SHAPE_SPHERE, COLLISION_BODY_ENABLED | COLLISION_BODY_LOW | COLLISION_BODY_IGNORE_PLAYER | COLLISION_BODY_IGNORE_NPC | COLLISION_BODY_ENEMY },
    { { 0.0f, 0.0f, 0.0f }, 15.0f, 0.0f, COLLISION_SHAPE_SPHERE, COLLISION_BODY_ENABLED | COLLISION_BODY_LOW | COLLISION_BODY_IGNORE_PLAYER | COLLISION_BODY_IGNORE_NPC | COLLISION_BODY_ENEMY },
};
// clang-format on

TBoss6Type2Motion TBoss6Type2::motion_table[15] = {
    { BOSS6_MOTION_MODE_LOOP, 0, { 0x37 }, 0.6f },    { BOSS6_MOTION_MODE_CHAIN, 0, { 0x27 }, 0.2f },
    { BOSS6_MOTION_MODE_LOOP, 2, { 0x3A }, 0.28f },   { BOSS6_MOTION_MODE_LOOP, 3, { 0x3B }, 0.25f },
    { BOSS6_MOTION_MODE_CHAIN, 5, { 0x18 }, 0.48f },  { BOSS6_MOTION_MODE_LOOP, 5, { 0x19 }, 0.6f },
    { BOSS6_MOTION_MODE_CHAIN, 0, { 0x10 }, 0.35f },  { BOSS6_MOTION_MODE_CHAIN, 0, { 0x06 }, 0.3f },
    { BOSS6_MOTION_MODE_CHAIN, 0, { 0x1B }, 0.42f },  { BOSS6_MOTION_MODE_CHAIN, 0, { 0x1A }, 0.42f },
    { BOSS6_MOTION_MODE_CHAIN, 0, { 0x1C }, 0.45f },  { BOSS6_MOTION_MODE_CHAIN, 0xD, { 0x02 }, 0.5f },
    { BOSS6_MOTION_MODE_CHAIN, 0, { 0x01 }, 0.6f },   { BOSS6_MOTION_MODE_LOOP, 0xD, { 0x39 }, 0.6f },
    { BOSS6_MOTION_MODE_LOOP, 0xE, { 0x3C }, 0.32f },
};

// The two offsets request_default_follow_camera hands to request_follow_camera_offsets.
Vec boss6_type2_follow_camera_position = { 0.0f, 34.8f, -5.0f };
Vec boss6_type2_follow_camera_target = { 0.0f, 10.43f, 70.42f };

extern "C" {
void copy_move_target(s32 *dest, s32 *boss6_type2_zero_vec);

// Read by the TBoss6Type2Actions unit and TBoss6Rock; emitted ahead of the literal pool.
extern const f32 boss6_arena_radius = 400.0f;
extern const f32 boss6_type2_search_speed = 0.2f;
extern const f32 boss6_type2_bkjump_speed = 0.35f;
extern const f32 boss6_type2_iai_speed = 0.42f;
extern const f32 boss6_type2_bsk_speed = 0.5f;
extern const f32 boss6_type2_chg_to_cmn_speed = 0.6f;
extern const f32 boss6_type2_b_wait_speed = 0.6f;

extern const s32 boss6_type2_hit_check_value_table[] = { BOSS6_TYPE2_ACTION_INFO_STAT, BOSS6_TYPE2_ACTION_BKJUMP,
                                                         BOSS6_TYPE2_ACTION_CHG_TO_BSK, BOSS6_TYPE2_ACTION_CHG_TO_CMN };
extern const Boss6Type2LegEffect boss6_type2_leg_effect_table[] = {
    { 3, 3, 11.0f }, { 4, 4, 9.0f }, { 5, 5, 5.0f }, { 8, 0, 11.0f }, { 9, 1, 9.0f }, { 10, 2, 5.0f },
};
extern const s32 boss6_type2_hit_effect_node_table[] = { 4, 9, 11, 0 };

struct MotionIndexBlock;

// The body runs one motion track (trk[], TBoss6Type2Motion::motion[]); track 0 follows
// the motion table rows. The code loads both from .sdata2, and CW puts them inside the
// literal pool at their first user, so they are file constants read through references.
static const s32 motion_track_count = 1;
static const s32 main_motion_track = 0;
}

inline const s32 &get_motion_track_count() {
    return motion_track_count;
}

inline const s32 &get_main_motion_track() {
    return main_motion_track;
}

void TBoss6Type2::clear_harmful_statuses() {}

void TBoss6Type2::apply_shock_status() {}

void TBoss6Type2::apply_movement_ailment(CollisionBody *) {}

void TBoss6Type2::apply_confusion_status() {}

void TBoss6Type2::apply_slow_status() {}

void TBoss6Type2::apply_paralysis() {}

void TBoss6Type2::apply_poison_status() {}

TBoss6Type2 *TBoss6Type2::create(Boss6BodySpawnParams *params) {
    return new TBoss6Type2(new TObjControl(tl_04), params);
}

void copy_move_target(s32 *dest, s32 *boss6_type2_zero_vec) {
    *dest = *boss6_type2_zero_vec;
    *(ByteBlock_C *)((saddr)dest + 4) = *(const ByteBlock_C *)((saddr)boss6_type2_zero_vec + 4);
}

#pragma push
#pragma opt_common_subs off
// The original reaches each table here by its own symbol, not off the unit's pooled .rodata base.
#pragma push
#pragma pool_data off

TBoss6Type2::TBoss6Type2(TObject *parent, Boss6BodySpawnParams *params) : TObjEnemy(parent) {
    EnemyStateRecord record;
    s32 i;
    s32 id;
    m_name = TBoss6Type2::name;
    plot_falz = params->owner;
    apply_set_data(&params->set_entry);
    if (exchange_object_state(&record, 1) != 0) {
        record.flags = 0;
        record.damage = 0;
        exchange_object_state(&record, 0);
    }
    archive = TBoss6PlotFalz::get_scene_archive();
    texlist = 0;
    model = 0;
    VecCopy(&position, &TBoss6Type2::initial_position);
    copy_xyz(&rotation, (void *)TBoss6Type2::initial_rotation);
    VecCopy(&prev_position, VecCopy(&home_position, VecCopy(&center, &position)));
    init_collision_body_parts(this, boss6_type2_collision_parts, ARRAY_COUNT(boss6_type2_collision_parts));
    advance_position();
    velocity.z = 0.0f;
    velocity.y = 0.0f;
    velocity.x = 0.0f;
    target = 0;
    bind_enemy_combat_stats(register_boss(44), dispatch_shared_handler_b(44), register_object(44));
    referenceHp = prev_hp = hp;
    register_by_id();
    set_param(RT_INDEX_OLGA_FLOW);
    id = static_cast<s8>(params->variant) % 4;
    add_target_attributes(TBoss6Type2::initial_actor_flag_masks[id]);
    target_mode = id;
    variant = target_state = boss6_type2_variant_id_table[(static_cast<s8>(params->variant) >> 2) % 4];
    init_segment_range();
    {
        s32 k;
        for (k = 0; k < 2; k++) {
            TBoss6Type2Model *e = &body_models[k];
            id = boss6_type2_body_model_indices[k];
            e->texlist = get_bml_texlist(archive, id);
            e->model = get_bml_model(archive, id);
        }
    }
    init_motion_entries();
    node_capture[0] = ModelNodePositionCapture::create(boss6_type2_effect_desc_table, node_positions);
    scroll_strips.build_tables(boss6_type2_plot_falz_entry_table, ARRAY_COUNT(boss6_type2_plot_falz_entry_table));
    trail_effect = TBoss6Zanzo::create(this, 7, 15);
    random_factor = 0;
    next_motion = BOSS6_TYPE2_ACTION_IAI_F;
    copy_move_target((s32 *)&move_target, (s32 *)boss6_type2_zero_vec);
    move_target.heading = rotation.y;
    VecCopy(&move_target.position, &position);
    action_flags = 0;
    for (i = 0; i < ARRAY_COUNT(action_history); i++) {
        action_history[i] = 0;
    }
    berserk = 0;
    state_progress = 0.0f;
    berserk_wait_count = 0;
    low_hp = 0;
    possess_target = NO_ENTITY_ID;
    target_client = pick_target_client();
    first_action_client = NO_ENTITY_ID;
    second_action_client = NO_ENTITY_ID;
    last_walk_def = -1;
    iai_count = 0;
    load_battle_params();
    set_screen_pos();
    copy_anim_state();
    reset_attack_counter();
    reset_indices();
    hit_flash = 0.0f;
    hp_ratio = 1.0f;
    turn_sound_played = 0;
    create_mags(0.0f);
    call_mags_to_shoulders();
    TBoss6Rock::create_rock_pool(this);
    reset_lower_contact();
    capture_boss6_player_snapshots();
    cache_fish_params();
    init_collected_entries();
    set_feet_grounded();
    clear_particle_emitters();
    spawn_particle_slot(0);
    spawn_particle_slot(1);
    spawn_particle_slot(2);
    spawn_particle_slot(3);
    spawn_particle_slot(4);
    spawn_particle_slot(5);
    set_action_state(BOSS6_TYPE2_ACTION_WAIT);
}

#pragma pop
#pragma pop

TBoss6Type2::~TBoss6Type2() {
    s32 i;
    init_parts();
    reset_counters();
    TBoss6Rock::clear_owner();
    for (i = 0; i < 2; i++) {
        TBoss6Type2Model *e = &body_models[i];
        e->texlist = 0;
        e->model = 0;
    }
    scroll_strips.free_buffer_pairs();
    for (i = 0; i < 1; i++) {
        if (node_capture[i] != 0) {
            ModelNodePositionCapture::destroy(node_capture[i]);
            node_capture[i] = 0;
        }
    }
    free_collision_body_parts(this);
}

void TBoss6Type2::build_state_packet(OlgaFlowType2ActionMsg *message) {
    u16 first;
    u16 second;
    message->header.client_id = entity_id;
    message->random_factor = static_cast<u8>(127.0f * ((1.0f / 32768.0f) * static_cast<f32>(rand())));
    message->next_motion = choose_random_motion();
    message->target_mode = static_cast<s8>(target_mode);
    message->target_state = static_cast<s8>(target_state);
    message->first_client = static_cast<s8>(possess_target);
    message->second_client = static_cast<s8>(target_client);
    pick_action_clients(&first, &second);
    message->first_action_client = static_cast<s8>(first);
    message->second_action_client = static_cast<s8>(second);
}

void TBoss6Type2::parse_action_packet(OlgaFlowType2ActionMsg *packet) {
    random_factor = packet->random_factor;
    next_motion = packet->next_motion;
    set_target_state(packet->target_mode, packet->target_state);
    possess_target = packet->first_client;
    target_client = packet->second_client;
    first_action_client = packet->first_action_client;
    second_action_client = packet->second_action_client;
    if (possess_target >= 4) {
        possess_target = NO_ENTITY_ID;
    }
    if (target_client >= 4) {
        target_client = NO_ENTITY_ID;
    }
    if (first_action_client >= 4) {
        first_action_client = NO_ENTITY_ID;
    }
    if (second_action_client >= 4) {
        second_action_client = NO_ENTITY_ID;
    }
    mags[0]->set_chase_target_client(first_action_client);
    mags[1]->set_chase_target_client(second_action_client);
}

void TBoss6Type2::send_action_packet(s32 action) {
    OlgaFlowType2ActionMsg message;
    if (plot_falz->is_idle()) {
        message.initialize();
        build_state_packet(&message);
        message.flow.action = action;
        message.send();
    }
}

void TBoss6Type2::send_action_packet_if_idle(s32 action, Boss6GridBytes *grid) {
    OlgaFlowType2ActionMsg message;
    const s8 *bytes;
    s32 i;
    if (plot_falz->is_idle()) {
        message.initialize();
        build_state_packet(&message);
        bytes = &grid->grid_x;
        message.flow.action = action;
        for (i = 1; i < 4; i++) {
            (&message.flow.action)[i] = *bytes++;
        }
        message.send();
    }
}

void TBoss6Type2::update_action_state() {
    Boss6GridBytes grid;
    s32 action;

    pick_walk_target(&grid);
    action = BOSS6_TYPE2_ACTION_WALK_CMN;
    if (last_walk_def == 0) {
        action = BOSS6_TYPE2_ACTION_WALK_DEF;
    }
    send_action_packet_if_idle(action, &grid);
}

void TBoss6Type2::send_state_action_packet() {
    Boss6GridBytes grid;
    s32 action;
    if (low_hp != 0) {
        action = BOSS6_TYPE2_ACTION_WALK_CMN_X2;
        if (last_walk_def == 0) {
            action = BOSS6_TYPE2_ACTION_WALK_DEF_X2;
        }
    } else {
        action = BOSS6_TYPE2_ACTION_WALK_CMN_X3;
        if (last_walk_def == 0) {
            action = BOSS6_TYPE2_ACTION_WALK_DEF_X3;
        }
    }
    switch (action_state) {
    case BOSS6_TYPE2_ACTION_WALK_CMN_X1:
    case BOSS6_TYPE2_ACTION_WALK_DEF_X1:
        return;
    case BOSS6_TYPE2_ACTION_WALK_CMN_X2:
    case BOSS6_TYPE2_ACTION_WALK_CMN_X3:
    case BOSS6_TYPE2_ACTION_WALK_DEF_X2:
    case BOSS6_TYPE2_ACTION_WALK_DEF_X3:
        target_client = pick_target_client();
        action = action_state - 1;
    default:
        pick_walk_target(&grid);
        send_action_packet_if_idle(action, &grid);
        break;
    }
}

void TBoss6Type2::update_attack_target() {
    Boss6GridBytes grid;
    s32 action;
    u16 previous_target;
    u16 target;

    action = low_hp != 0 ? BOSS6_TYPE2_ACTION_B_WALK_X3 : BOSS6_TYPE2_ACTION_B_WALK_X5;
    switch (action_state) {
    case BOSS6_TYPE2_ACTION_B_WALK_X1:
        return;
    case BOSS6_TYPE2_ACTION_B_WALK_X2:
    case BOSS6_TYPE2_ACTION_B_WALK_X3:
    case BOSS6_TYPE2_ACTION_B_WALK_X4:
    case BOSS6_TYPE2_ACTION_B_WALK_X5:
        previous_target = target_client;
        target = pick_target_client();
        if (target == NO_ENTITY_ID) {
            if (TBoss6PlotFalz::is_active(get_player_by_client_id(previous_target))) {
                target = previous_target;
            }
        }
        target_client = target;
        if (TBoss6PlotFalz::get_phase() == 0 && (action_state & 1)) {
            target_client = NO_ENTITY_ID;
        }
        action = action_state - 1;
        break;
    }
    pick_walk_target(&grid);
    send_action_packet_if_idle(action, &grid);
}

#pragma push
#pragma opt_common_subs off

void TBoss6Type2::pick_walk_target(Boss6GridBytes *grid) {
    s8 grid_x;
    s8 grid_z;
    Vec target;
    Vec dir;
    f32 dist;
    s32 angle;
    s32 angle2;
    TObjPlayer *player;
    player = get_player_by_client_id(target_client);
    if (player != NULL) {
        VecCopy(&target, &player->position);
    } else {
        target_client = NO_ENTITY_ID;
        angle = (s32)__fmadds(6144.0f, __fnmsubs(1.0f / 32768.0f, (f32)rand(), 0.5f), (f32)(s32)rotation.y);
        VecCopy(&target, &position);
        target.x = __fmadds(150.0f, sin_table_lookup(angle), target.x);
        target.z = __fmadds(150.0f, cos_table_lookup(angle), target.z);
        if (xyz_distance(&position, &boss6_arena_center) > 390.0f) {
            angle2 = (s32)(65535.0f * ((1.0f / 32768.0f) * (f32)rand()));
            VecCopy(&target, &boss6_arena_center);
            target.x = __fmadds(150.0f, sin_table_lookup(angle2), target.x);
            target.z = __fmadds(150.0f, cos_table_lookup(angle2), target.z);
        }
    }
    target.y = 0.0f;
    VecCopy(&dir, &target);
    subtract_vector(&dir, &position);
    dir.y = 0.0f;
    dist = vector_length(&dir);
    if (dist < 7.874016f) {
        if (dist <= 1e-05f) {
            target.x = 1.0f;
        } else {
            normalize_vector(&dir);
        }
        dir.x *= 7.874016f;
        dir.z *= 7.874016f;
        VecCopy(&target, &dir);
        vec3_add_to(&target, &position);
    }
    world_to_grid_pos(&target, &grid_x, &grid_z);
    grid->grid_x = grid_x;
    grid->grid_z = grid_z;
}

#pragma pop

void handle_6xA5_olga_flow_boss_actions(game_command_header *command) {
    OlgaFlowType2ActionMsg *packet = reinterpret_cast<OlgaFlowType2ActionMsg *>(command);
    TBoss6Type2 *boss;
    s32 state;
    packet->swap_entity_id();
    boss = (TBoss6Type2 *)get_enemy_entity(packet->header.client_id);
    if (boss == NULL) {
        return;
    }
    packet->flow.decode_target(&boss->move_target);
    boss->parse_action_packet(packet);
    state = packet->flow.action;
    if (state < 0 || state >= BOSS6_TYPE2_ACTION_COUNT) {
        return;
    }
    boss->set_action_state(state);
}

int TBoss6Type2::get_table_entry(int a0) {
    return TBoss6Type2::initial_actor_flag_masks[a0];
}

s32 TBoss6Type2::find_index_in_table(u32 v) {
    s32 i;
    for (i = 0; i < 4; i++) {
        if (v == ((const u32 *)TBoss6Type2::initial_actor_flag_masks)[i])
            return i;
    }
    return 0;
}

s32 TBoss6Type2::pick_random_other_index() {
    s32 t = TBoss6Type2::find_index_in_table(this->target_attribute_mask);
    s32 r = t + (s32)(2.99f * ((1.0f / 32768.0f) * (f32)rand())) + 1;
    if (r >= 4) {
        r -= 4;
    }
    return r;
}

s32 TBoss6Type2::choose_next_index() {
    s32 k = (s32)(2.99f * ((1.0f / 32768.0f) * (f32)rand())) + 1;
    s32 r = variant + k;
    if (r > 4) {
        r -= 4;
    }
    return r;
}

void TBoss6Type2::set_target_state(s32 mode, s32 new_variant) {
    u32 old_mask;
    s32 old_variant;

    old_mask = target_attribute_mask;
    old_variant = variant;
    target_attribute_mask = get_table_entry(mode);
    variant = new_variant;
    update_segments();
    if (old_mask != target_attribute_mask || old_variant != variant) {
        start_attribute_switch();
    }
    if (mags[0] != 0) {
        mags[0]->set_target_nodes(target_attribute_mask, variant);
    }
    if (mags[1] != 0) {
        mags[1]->set_target_nodes(target_attribute_mask, variant);
    }
}

s32 TBoss6Type2::count_matching_values(s32 action, s32 depth) {
    s32 i;
    s32 cnt;
    if (depth > 32) {
        depth = 32;
    }
    cnt = 0;
    for (i = 0; i < depth; i++) {
        if (action_history[i] == action) {
            cnt++;
        }
    }
    return cnt;
}

void TBoss6Type2::run_hit_reaction() {
    actorFlags = (s32)(actorFlags & ~ACTOR_FLAG_HIT);
    hit_flash = 1.0f;
    {
        int diff = prev_hp - hp;
        if (diff > 0) {
            add_damage(diff);
        }
    }
    if ((s32)berserk != 0) {
        play_sound_effect(0x68A24, &position, 0, 1);
    }
}

void TBoss6Type2::run_death_reaction() {
    if ((s32)action_state != BOSS6_TYPE2_ACTION_DEAD) {
        set_action_state(BOSS6_TYPE2_ACTION_DEAD);
    }
}

f32 TBoss6Type2::receive_physical_attack(TObjChara *att, f32 scale) {
    s32 hurt;
    s32 attributes;
    s32 i;

    hurt = 1;
    if (berserk != 0 && att != 0) {
        // While berserk only a weapon attribute in target_attribute_mask gets through.
        attributes = 0;
        i = 0;
        do {
            switch (((TObjPlayer *)att)->get_attribute_entry(i)->area) {
            case WEAPON_ATTRIBUTE_NATIVE:
                attributes |= TARGET_ATTRIBUTE_NATIVE;
                break;
            case WEAPON_ATTRIBUTE_A_BEAST:
                attributes |= TARGET_ATTRIBUTE_A_BEAST;
                break;
            case WEAPON_ATTRIBUTE_MACHINE:
                attributes |= TARGET_ATTRIBUTE_MACHINE;
                break;
            case WEAPON_ATTRIBUTE_DARK:
                attributes |= TARGET_ATTRIBUTE_DARK;
                break;
            }
            i++;
        } while (i < 3);
        if (!(target_attribute_mask & attributes)) {
            hurt = 0;
        }
    }
    if (hurt != 0) {
        return TObjChara::receive_physical_attack(att, scale);
    }
    damage_possessed_player();
    spawn_hit_effects();
    return 0.0f;
}

f32 TBoss6Type2::receive_direct_attack(TObjBase *attacker, DirectAttackPayload msg, CollisionBody *collision, s32 tech,
                                       s32 flags) {
    while ((s32)berserk != 0) {
        if (msg.kind == ATTACK_KIND_ACTION_HOLD) {
            break;
        }
        if (TObjEneDD::query_teammate_state() != 0) {
            break;
        }
        if (msg.kind == (s32)variant) {
            break;
        }
        damage_possessed_player();
        spawn_hit_effects();
        return 0.0f;
    }
    return TObjChara::receive_direct_attack(attacker, msg, collision, tech, flags);
}

void TBoss6Type2::get_phase_values(u16 *a, u16 *b, u16 *out) {
    s32 i;
    *a = local_attacker_id;
    *b = attacker_id;
    for (i = 0; i < 4; i++) {
        out[i] = get_attack_credit_slot(i);
    }
}

s32 TBoss6Type2::get_rotation_timer() {
    return this->berserk;
}

void TBoss6Type2::get_shoulder_point(s32 index, Vec *pos, s32 *rotation_y) {
    VecCopy(pos, &node_positions[index + 14]);
    *rotation_y = rotation.y;
}

void TBoss6Type2::apply_damage(s32 diff) {
    if ((diff > 0) && ((s32)this->berserk == 0)) {
        add_damage(diff);
    }
}

void TBoss6Type2::on_mag_dead() {}

void TBoss6Type2::copy_pos_59c(Vec *out) {
    VecCopy(out, &node_positions[0]);
}

void TBoss6Type2::get_push_points(Vec *first, Vec *second) {
    VecCopy(first, &node_positions[8]);
    VecCopy(second, &node_positions[3]);
}

void TBoss6Type2::get_flow_soul_origin(Vec *out) {
    VecCopy(out, &node_positions[11]);
}

#pragma push
#pragma opt_common_subs off

void TBoss6Type2::run_task() {
    TBoss6Type2BattleHandler handler;
    update_lower_contact_delta();
    handler = boss6_type2_battle_actions[action_state].update;
    if (handler) {
        (this->*handler)();
    }
    if (((TBoss6PlotFalz *)plot_falz)->is_idle()) {
        handler = boss6_type2_battle_actions[action_state].idle;
        if (handler) {
            (this->*handler)();
        }
    }
    update_motion_tracks();
    advance_position();
    this->update_collision_bodies();
    update_parts_flags();
    update_collisions();
    submit_cursor_candidate(this, -1);
    add_radar_scaled_marker(&this->position, RADAR_ENEMY_COLOR, 1, 1, 4.0f);
    apply_rock_hits_to_players();
    update_camera();
    decay_glow_and_calc_hp_ratio();
    scroll_strips.scroll_strips_uv(8, 0);
    NJS_CNK_MODEL *scroll_model = find_model_node(get_bml_model(archive, 1), 1)->chunk_model;
    scroll_chunk_plist_uvs(scroll_model->polygon_list, 8, 0, 0);
    update_head_aim();
    copy_vec_array();
    if ((s32)this->berserk != 0) {
        play_persistent_sound(0x4006B00C, this, &position, 0, 0);
    }
    update_countdown();
    update_possess_target();
    update_footstep_effects();
    update_leg_ground_effects();
    update_part_positions();
    this->prev_hp = (s32)this->hp;
}

#pragma pop

void TBoss6Type2::set_action_state(s32 action) {
    s32 i;
    const TBoss6Type2BattleAction *entry;
    TBoss6Type2BattleHandler handler;
    action_state = action;
    for (i = ARRAY_COUNT(action_history) - 1; i > 0; i--) {
        action_history[i] = action_history[i - 1];
    }
    action_history[0] = action_state;
    entry = &boss6_type2_battle_actions[action_state];
    change_motion(entry->motion);
    action_flags = entry->flags;
    handler = entry->enter;
    if (handler) {
        (this->*handler)();
    }
}

MotionIndexBlock *TBoss6Type2::copy_block(MotionIndexBlock *d, const MotionIndexBlock *s) {
    *d = *s;
    return d;
}

void TBoss6Type2MotionTrack::copy_from(TBoss6Type2MotionTrack *src) {
    *this = *src;
}

void TBoss6Type2::init_motion_entries() {
    s32 i;
    TBoss6Type2::copy_block((MotionIndexBlock *)&motion_index, &boss6_type2_zero_motion_block);
    for (i = 0; i < get_motion_track_count(); i++) {
        TBoss6Type2MotionTrack *e = &motion_tracks[i];
        NJS_MOTION *motion;
        e->copy_from((TBoss6Type2MotionTrack *)&boss6_type2_motion_entry_transform);
        motion = get_bml_motion(archive, TBoss6Type2::motion_table[0].motion[i]);
        e->prev_motion = motion;
        e->motion = motion;
        e->speed = TBoss6Type2::motion_table[0].speed;
    }
}

void TBoss6Type2::update_motion_tracks() {
    s32 i;
    TBoss6Type2MotionTrack *e;
    f32 n;
    f32 lim;

    for (i = 0; i < get_motion_track_count(); i++) {
        if (i != get_main_motion_track()) {
            e = &motion_tracks[i];
            n = (f32)e->motion->nbFrame;
            e->frame += e->speed;
            if (e->frame >= n) {
                e->frame -= n;
            }
            if (0.0f != e->blend) {
                if ((e->blend += e->blend_step) >= 1.0f) {
                    e->blend = 0.0f;
                }
            }
        }
    }
    e = &motion_tracks[get_main_motion_track()];
    n = (f32)e->motion->nbFrame;
    e->frame += e->speed;
    switch (motion_mode) {
    case BOSS6_MOTION_MODE_LOOP:
        if (e->frame >= n) {
            e->frame -= n;
        }
        break;
    case 1:
        break;
    case BOSS6_MOTION_MODE_CHAIN:
        lim = n - 1.0f;
        if (e->frame >= lim) {
            e->frame = lim;
            change_motion(TBoss6Type2::motion_table[motion_index].next);
        }
        break;
    }
    if (0.0f != e->blend) {
        if ((e->blend += e->blend_step) >= 1.0f) {
            e->blend = 0.0f;
        }
    }
}

void TBoss6Type2::change_motion(s32 motion) {
    if (motion != -1 && motion != motion_index) {
        TBoss6Type2Motion *ent;
        s32 i;
        motion_index = motion;
        ent = &TBoss6Type2::motion_table[motion];
        motion_mode = ent->mode;
        for (i = 0; i < get_motion_track_count(); i++) {
            TBoss6Type2MotionTrack *e = &motion_tracks[i];
            NJS_MOTION *next = get_bml_motion(archive, ent->motion[i]);
            e->blend = e->blend_step;
            e->prev_motion = e->motion;
            e->prev_frame = e->frame;
            e->speed = TBoss6Type2::motion_table[motion].speed;
            e->motion = next;
            e->frame = 0.0f;
        }
    }
}

void TBoss6Type2::draw_body_models() {
    NJS_MOTION_LINK link;
    f32 zero;
    f32 a;
    ModelNodePositionCapture *capture;
    s32 done;
    s32 i;
    TBoss6Type2Model *e;
    NJS_TEXLIST *texlist;
    NJS_OBJECT *model;
    set_motion_packed_rotation();
    capture = node_capture[0];
    done = 0;
    if (capture != NULL) {
        zero = 0.0f;
        for (i = 0; i < 2; i++) {
            e = &body_models[i];
            texlist = e->texlist;
            model = e->model;
            switch (i) {
            case 0:
                a = 1.0f - this->state_progress;
                break;
            case 1:
            default:
                a = this->state_progress;
                break;
            }
            if (zero != a) {
                if (a < 1.0f) {
                    TBoss6PlotFalz::set_fade_material_color(a);
                }
                set_texture_list(texlist);
                if (0.0f == motion_tracks[0].blend) {
                    if (done != 0) {
                        draw_model_motion(model, motion_tracks[0].motion, motion_tracks[0].frame);
                    } else {
                        capture->install();
                        draw_model_motion(model, motion_tracks[0].motion, motion_tracks[0].frame);
                        capture->clear();
                        done = 1;
                    }
                } else {
                    link.motion[0] = (NJS_MOTION *)motion_tracks[0].prev_motion;
                    link.frame[0] = motion_tracks[0].prev_frame;
                    link.motion[1] = (NJS_MOTION *)motion_tracks[0].motion;
                    link.frame[1] = motion_tracks[0].frame;
                    if (done != 0) {
                        draw_model_blend_motion(model, &link, motion_tracks[0].blend);
                    } else {
                        capture->install();
                        draw_model_blend_motion(model, &link, motion_tracks[0].blend);
                        capture->clear();
                        done = 1;
                    }
                }
                if (a < 1.0f) {
                    TBoss6PlotFalz::restore_fade_material_color();
                }
            }
        }
    }
    clear_motion_packed_rotation();
}

void TBoss6Type2::load_battle_params() {
    const BattleMovementParams *rec;
    s32 first;
    s32 second;
    rec = dispatch_shared_handler_a(44);
    rock_damage = (s32)rec->values.floats[1];
    if ((f32)rock_damage <= 0.0f) {
        rock_damage = TBoss6Type2::default_battle_parameters.int_params[0];
    }
    possessed_damage = (s32)rec->values.floats[4];
    if ((f32)possessed_damage <= 0.0f) {
        possessed_damage = TBoss6Type2::default_battle_parameters.int_params[1];
    }
    bj_wait_duration = (s32)rec->values.floats[5];
    if ((f32)bj_wait_duration <= 0.0f) {
        bj_wait_duration = TBoss6Type2::default_battle_parameters.int_params[8];
    }
    dpb_damage_threshold = rec->values.integers[0];
    if (dpb_damage_threshold <= 0) {
        dpb_damage_threshold = TBoss6Type2::default_battle_parameters.int_params[2];
    }
    berserk_damage = rec->values.integers[1];
    if (berserk_damage <= 0) {
        berserk_damage = TBoss6Type2::default_battle_parameters.int_params[3];
    }
    release_damage = rec->values.integers[2];
    if (release_damage <= 0) {
        release_damage = TBoss6Type2::default_battle_parameters.int_params[4];
    }
    kamae_duration = rec->values.integers[3];
    if (kamae_duration <= 0) {
        kamae_duration = TBoss6Type2::default_battle_parameters.int_params[5];
    }
    iai_x2_percent = rec->values.integers[4];
    iai_x3_percent = rec->values.integers[5];
    first = iai_x2_percent;
    if ((first < 0) || (first > 100) || ((second = iai_x3_percent) < 0) || (second > 100) || (first + second > 100)) {
        iai_x2_percent = TBoss6Type2::default_battle_parameters.int_params[6];
        iai_x3_percent = TBoss6Type2::default_battle_parameters.int_params[7];
    }
    rec = dispatch_shared_handler_a(47);
    base_walk_speed = rec->values.floats[0];
    if (base_walk_speed <= 0.0f) {
        base_walk_speed = TBoss6Type2::default_battle_parameters.float_params[0];
    }
    base_turn_speed = rec->values.floats[1];
    if (base_turn_speed <= 0.0f) {
        base_turn_speed = TBoss6Type2::default_battle_parameters.float_params[1];
    }
    berserk_damage_scale = rec->values.floats[2];
    if (berserk_damage_scale <= 0.0f) {
        berserk_damage_scale = TBoss6Type2::default_battle_parameters.float_params[4];
    }
    info_stat_duration = (s32)rec->values.floats[3];
    if ((f32)info_stat_duration <= 0.0f) {
        info_stat_duration = TBoss6Type2::default_battle_parameters.last_param;
    }
    rec = dispatch_shared_handler_a(46);
    low_hp_walk_speed = rec->values.floats[2];
    if (low_hp_walk_speed <= 0.0f) {
        low_hp_walk_speed = TBoss6Type2::default_battle_parameters.float_params[2];
    }
    low_hp_turn_speed = rec->values.floats[3];
    if (low_hp_turn_speed <= 0.0f) {
        low_hp_turn_speed = TBoss6Type2::default_battle_parameters.float_params[3];
    }
}

void TBoss6Type2::set_screen_pos() {
    f32 walk_speed;
    f32 turn_speed;

    if ((s32)this->low_hp != 0) {
        walk_speed = 0.28f * this->low_hp_walk_speed;
        turn_speed = 0.28f * this->low_hp_turn_speed;
    } else {
        walk_speed = 0.28f * this->base_walk_speed;
        turn_speed = 0.28f * this->base_turn_speed;
    }
    TBoss6Type2::motion_table[2].speed = walk_speed;
    TBoss6Type2::motion_table[3].speed = walk_speed;
    TBoss6Type2::motion_table[14].speed = turn_speed;
}

void TBoss6Type2::copy_anim_state() {
    latched_hp = hp;
}

s32 TBoss6Type2::calc_field4f0_delta() {
    return this->latched_hp - this->hp;
}

void TBoss6Type2::reset_attack_counter() {
    damage_total = 0;
}

void TBoss6Type2::add_damage(s32 diff) {
    switch (action_state) {
    case BOSS6_TYPE2_ACTION_WALK_DEF:
    case BOSS6_TYPE2_ACTION_WALK_DEF_X1:
    case BOSS6_TYPE2_ACTION_WALK_DEF_X2:
    case BOSS6_TYPE2_ACTION_WALK_DEF_X3:
        diff *= 2;
        break;
    }
    damage_total += diff;
}

s32 TBoss6Type2::get_hit_count() {
    return damage_total;
}

void TBoss6Type2::reset_indices() {
    switch_timer = -1;
    switch_pending = 0;
}

void TBoss6Type2::start_countdown_sound_state() {
    switch_timer = 52;
    switch_pending = 0;
    play_sound_if_no_target();
}

void TBoss6Type2::start_attribute_switch() {
    switch_timer = 52;
    switch_pending = 1;
    play_sound_if_no_target();
}

s32 TBoss6Type2::is_active() {
    u8 active;

    active = 0;
    if ((switch_pending != 0 && switch_timer >= 0) || action_state == BOSS6_TYPE2_ACTION_INFO_STAT) {
        active = 1;
    }
    return active;
}

void TBoss6Type2::update_countdown() {
    TObjPlayer *player;

    if (is_active()) {
        update_attack_switch();
    }
    if (switch_timer < 0) {
        switch_pending = 0;
        switch_timer--;
        if (switch_timer < -300) {
            switch_timer = -300;
        }
        if (berserk != 0 && switch_timer == -300) {
            player = get_player_by_client_id(possessed_client);
            if (TBoss6PlotFalz::is_active(player) && (player->mode == PLAYER_ACTION_IDLE)) {
                start_countdown_sound_state();
            }
        }
    } else {
        if (switch_timer == 0) {
            play_phase_sound();
        }
        switch_timer--;
    }
}

void TBoss6Type2::play_sound_if_no_target() {
    if (!is_target_valid()) {
        play_sound_effect(
            TBoss6Type2::no_target_sound_ids[TBoss6Type2::find_index_in_table(this->target_attribute_mask)], &position,
            0, 1);
    }
}

void TBoss6Type2::play_phase_sound() {
    s32 sound;

    if (!is_target_valid()) {
        switch (variant) {
        case ATTACK_KIND_FIRE:
            sound = 0x6852C;
            break;
        case ATTACK_KIND_ICE:
            sound = 0x6852D;
            break;
        case ATTACK_KIND_THUNDER:
            sound = 0x6852E;
            break;
        case ATTACK_KIND_LIGHT:
            sound = 0x6852F;
            break;
        case ATTACK_KIND_DARK:
        default:
            sound = 0x6852B;
            break;
        }
        play_sound_effect(sound, &position, 0, 1);
    }
}

void TBoss6Type2::update_attack_switch() {
    if ((switch_timer % 24) == 0) {
        spawn_particle_effect_with_flags(&position, 548, PARTICLE_FLAG_REFRACTION | PARTICLE_FLAG_ANY_DISTANCE);
    }
}

s32 TBoss6Type2::is_target_valid() {
    if ((s32)this->berserk == 0) {
        return 0;
    }
    if (possessed_client == NO_ENTITY_ID) {
        return 1;
    }
    if (is_split_screen()) {
        return 0;
    }
    return (local_client_id - (s32)possessed_client) != 0 ? 1 : 0;
}

s32 TBoss6Type2::choose_random_motion() {
    s32 m;
    f32 r;
    f32 a;
    f32 b;

    m = choose_turn_motion();
    r = (1.0f / 32768.0f) * (f32)rand();
    if (berserk == 0) {
        if (r < 0.2f) {
            return BOSS6_TYPE2_ACTION_IAI_F;
        }
        return m;
    }
    if (r < 0.6f) {
        m = BOSS6_TYPE2_ACTION_IAI_F;
    }
    r = (1.0f / 32768.0f) * (f32)rand();
    a = (f32)iai_x3_percent / 100.0f;
    b = (f32)iai_x2_percent / 100.0f + a;
    if (r <= a) {
        m += 6;
    } else if (r <= b) {
        m += 3;
    }
    return m;
}

s32 TBoss6Type2::choose_turn_motion() {
    s32 motion;
    TObjPlayer *player;
    s32 heading;

    motion = BOSS6_TYPE2_ACTION_IAI_L;
    player = get_player_by_client_id(target_client);
    if (random_factor & 1) {
        motion = BOSS6_TYPE2_ACTION_IAI_R;
    }
    if (player == NULL) {
        return motion;
    }
    heading = (s32)(RADIANS_TO_ANGLE * atan2_float(player->position.x - position.x, player->position.z - position.z));
    motion = BOSS6_TYPE2_ACTION_IAI_L;
    if (angle_diff_s16(rotation.y, heading) < 0) {
        motion = BOSS6_TYPE2_ACTION_IAI_R;
    }
    return motion;
}

void TBoss6Type2::decay_glow_and_calc_hp_ratio() {
    this->hit_flash += -0.06666667f;
    if (this->hit_flash < 0.0f) {
        this->hit_flash = 0.0f;
    }
    this->hp_ratio = (f32)((f32)this->hp / (f32)this->referenceHp);
}

void TBoss6Type2::init_segment_range() {
    ActorParamBlock *e = this->param_block;
    s32 min;
    s32 max;
    max = e->values[1];
    min = max;
    if (min > e->values[2]) {
        min = e->values[2];
    } else if (max < e->values[2]) {
        max = e->values[2];
    }
    if (min > e->values[3]) {
        min = e->values[3];
    } else if (max < e->values[3]) {
        max = e->values[3];
    }
    if (min > e->values[4]) {
        min = e->values[4];
    } else if (max < e->values[4]) {
        max = e->values[4];
    }
    if (min > e->values[5]) {
        min = e->values[5];
    } else if (max < e->values[5]) {
        max = e->values[5];
    }
    segment_min = min;
    segment_max = max;
    this->params_copy = *this->param_block;
    this->param_block = &this->params_copy;
    update_segments();
}

void TBoss6Type2::update_segments() {
    s16 max;

    max = segment_max;
    params_copy.values[5] = max;
    params_copy.values[4] = max;
    params_copy.values[3] = max;
    params_copy.values[2] = max;
    params_copy.values[1] = max;
    switch ((s32)variant) {
    case ATTACK_KIND_FIRE:
        params_copy.values[1] = segment_min;
        break;
    case ATTACK_KIND_ICE:
        params_copy.values[2] = segment_min;
        break;
    case ATTACK_KIND_THUNDER:
        params_copy.values[3] = segment_min;
        break;
    case ATTACK_KIND_LIGHT:
        params_copy.values[4] = segment_min;
        break;
    case ATTACK_KIND_DARK:
        params_copy.values[5] = segment_min;
        break;
    }
    element_resist[ELEMENT_FIRE] = params_copy.values[1];
    element_resist[ELEMENT_THUNDER] = params_copy.values[3];
    element_resist[ELEMENT_ICE] = params_copy.values[2];
    element_resist[ELEMENT_DARK] = params_copy.values[5];
    element_resist[ELEMENT_LIGHT] = params_copy.values[4];
}

void TBoss6Type2::copy_vec_array() {
    Vec *src;
    Vec *end;
    Vec *dst;
    src = node_positions;
    dst = prev_node_positions;
    end = src + 19;
    for (; src < end; src++, dst++) {
        VecCopy(dst, src);
    }
}

void TBoss6Type2::advance_position() {
    VecCopy(&body_center, &position);
    body_center.y += 30.0f;
}

void TBoss6Type2::update_collision_bodies() {
    Vec v;
    s32 i;
    Vec *base;
    CollisionBody *e;
    if (this->bodies != NULL) {
        for (i = 0; i < ARRAY_COUNT(boss6_type2_collision_body_nodes); i++) {
            const CollisionBodyNode *t;
            e = &this->bodies[i];
            t = &boss6_type2_collision_body_nodes[i];
            base = NULL;
            switch (t->kind) {
            case 0:
                base = this->node_positions;
                break;
            }
            if (base == NULL) {
                return;
            }
            VecCopy(&v, &base[t->idx]);
            subtract_vector(&v, &this->position);
            push_matrix();
            set_matrix_identity(0);
            rotate_matrix_y(0, -this->rotation.y);
            matrix_mult_vec(0, &v, &e->offset);
            pop_matrix();
            VecCopy(&e->center, &e->offset);
            vec3_add_to(&e->center, &this->position);
        }
    }
}

void TBoss6Type2::update_parts_flags() {
    clear_part_flags();
    if (this->action_flags & 1) {
        set_child_flags();
    }
    if (this->action_flags & 2) {
        set_owner_flag_bit0();
    }
}

void TBoss6Type2::clear_part_flags() {
    CollisionBody *p = this->bodies;
    if (p != NULL) {
        CollisionBody *end = p + ARRAY_COUNT(boss6_type2_collision_parts);
        for (; p < end; p++) {
            p->flags &= ~COLLISION_BODY_ENABLED;
        }
    }
}

void TBoss6Type2::set_child_flags() {
    if (this->bodies != NULL) {
        this->bodies[0].flags |= COLLISION_BODY_ENABLED;
        this->bodies[1].flags |= COLLISION_BODY_ENABLED;
    }
}

void TBoss6Type2::set_owner_flag_bit0() {
    CollisionBody *bodies = this->bodies;
    if (bodies != NULL) {
        bodies[2].flags |= COLLISION_BODY_ENABLED;
    }
}

void TBoss6Type2::spawn_sword_wave() {
    s32 end_angle = 0xFFFF;
    f32 radius = 150.0f;
    s32 start_angle = 0;
    s32 sound = 0x40069E08;
    switch (action_state) {
    case BOSS6_TYPE2_ACTION_IAI_L:
    case BOSS6_TYPE2_ACTION_IAI_L2:
    case BOSS6_TYPE2_ACTION_IAI_L3:
        radius = 839.99994f;
        start_angle = (rotation.y - 0x1500) & 0xFFFF;
        sound = 0x40069E09;
        end_angle = start_angle + 0x8500;
        break;
    case BOSS6_TYPE2_ACTION_IAI_R:
    case BOSS6_TYPE2_ACTION_IAI_R2:
    case BOSS6_TYPE2_ACTION_IAI_R3:
        radius = 839.99994f;
        start_angle = (rotation.y - 0x7000) & 0xFFFF;
        sound = 0x40069E09;
        end_angle = start_angle + 0x8500;
        break;
    case BOSS6_TYPE2_ACTION_IAI_F:
    case BOSS6_TYPE2_ACTION_IAI_F2:
    case BOSS6_TYPE2_ACTION_IAI_F3:
        break;
    }
    TBoss6SwordWave::create(this, &position, start_angle, end_angle, radius);
    play_sound_effect(sound, &position, 0, 1);
}

void TBoss6Type2::apply_rock_hits_to_players() {
    DirectAttackPayload a;
    f32 range;
    s32 r;
    s32 i;
    s32 mask;
    s32 j;
    Vec *rock;
    s32 hit;
    TObjChara *p;
    s32 v;
    range = 10.0f;
    for (i = 0; i < ARRAY_COUNT(TBoss6Type2::player_hit_rock_indices); i++) {
        rock = &this->node_positions[TBoss6Type2::player_hit_rock_indices[i]];
        TBoss6Rock::break_rocks_in_radius(rock, 10.0f);
        if (!(rock->y - this->position.y > range)) {
            hit = 0;
            if (xyz_distance(rock, &this->prev_node_positions[TBoss6Type2::player_hit_rock_indices[i]]) >= 1.0f) {
                hit = 1;
            }
            r = this->push_players_away(rock, 10.0f);
            if (hit != 0 && r != 0) {
                for (mask = 1, j = 0; j < 4; j++, mask <<= 1) {
                    if (mask & r) {
                        p = get_player_by_client_id(j);
                        if (TBoss6PlotFalz::is_active((TObjPlayer *)p)) {
                            v = this->rock_damage;
                            if (this->berserk != 0) {
                                v = (s32)((f32)v * this->berserk_damage_scale);
                            }
                            s32 rr = TBoss6PlotFalz::rand_vary_count(v, 0.1f);
                            a.kind = ATTACK_KIND_PHYSICAL;
                            a.power = rr;
                            p->receive_direct_attack(this, a, 0, -1, -1);
                        }
                    }
                }
            }
        }
    }
}

s32 TBoss6Type2::push_players_away(const Vec *target, f32 range) {
    Vec dir;
    Vec pos;
    Vec off;
    s32 mask;
    s32 i;
    s32 n;
    TObjPlayer *pl;
    f32 t;
    f32 dist;
    mask = 0;
    n = TLobby::get_game_mode();
    for (i = 0; i < n; i++) {
        pl = TObjPlayer::get_player_data(i);
        if (!TBoss6PlotFalz::is_in_olga_flow_area(pl)) {
            continue;
        }
        VecCopy(&dir, &pl->position);
        subtract_vector(&dir, target);
        dir.y = 0.0f;
        dist = vector_length(&dir);
        if (dist >= range) {
            continue;
        }
        if (dist <= 1e-05f) {
            dir.x = 1.0f;
        }
        normalize_vector(&dir);
        for (t = range; t > 5.0f; t -= 5.0f) {
            off.x = dir.x * t;
            off.y = 10.0f;
            off.z = dir.z * t;
            VecCopy(&pos, target);
            vec3_add_to(&pos, &off);
            if (project_actor_to_ground(this, &pos, 0) != 0) {
                TBoss6PlotFalz::move_player_to(pl, &pos);
                break;
            }
        }
        mask |= 1 << pl->get_entity_id();
    }
    return mask;
}

void TBoss6Type2::create_mags(f32) {
    TBoss6MagSpawnParams params;
    s16 x;
    u16 z;
    s32 i;
    params.owner = this;
    VecCopy(&params.origin, &position);
    params.origin.y += 150.0f;
    params.rotation_y = rotation.y;
    copy_set_entry(&params.placement, plot_falz->get_set_entry());
    params.placement.room = 1;
    VecCopy(&params.placement.position, &params.origin);
    params.flags = target_attribute_mask;
    x = params.placement.enemy_index;
    z = params.placement.id;
    params.variant = variant;
    for (i = 0; i < 2; i++) {
        params.index = i;
        params.placement.enemy_index = x + boss6_type2_mag_spawn_offsets[i];
        params.placement.id = z + boss6_type2_mag_spawn_offsets[i];
        mags[i] = TBoss6Type2::create_mag(&params);
    }
    if (mags[0] == 0 || mags[1] == 0) {
        return;
    }
    mags[0]->set_anim_frame(mags[1]);
    mags[1]->set_anim_frame(mags[0]);
}

void TBoss6Type2::release_mags() {
    if (mags[0] == 0 || mags[1] == 0) {
        return;
    }
    mags[0]->set_on_shoulder(0);
    mags[1]->set_on_shoulder(0);
}

void TBoss6Type2::call_mags_to_shoulders() {
    if (mags[0] == 0 || mags[1] == 0) {
        return;
    }
    mags[0]->set_on_shoulder(1);
    mags[1]->set_on_shoulder(1);
}

#pragma push
#pragma optimization_level 2

u16 TBoss6Type2::pick_target_client() {
    s32 count = TBoss6PlotFalz::sort_active_players();
    u16 id = NO_ENTITY_ID;
    s32 i;
    if (count < 1) {
        return id;
    }
    if ((s32)berserk == 0) {
        for (i = 0; i < count; i++) {
            id = TBoss6PlotFalz::get_sorted_player(i);
            if (!TBoss6Type2::is_player_in_rock_area(id)) {
                break;
            }
        }
        if (i == count) {
            id = NO_ENTITY_ID;
        }
    } else {
        for (i = count - 1; i >= 0; i--) {
            id = TBoss6PlotFalz::get_sorted_player(i);
            if (!TBoss6Type2::is_player_in_rock_area(id)) {
                break;
            }
        }
        if (i < 0) {
            id = NO_ENTITY_ID;
        }
    }
    return id;
}

#pragma pop

void TBoss6Type2::pick_action_clients(u16 *first, u16 *second) {
    s32 count = TBoss6PlotFalz::sort_active_players();
    *first = NO_ENTITY_ID;
    *second = NO_ENTITY_ID;
    if (count < 1) {
        return;
    }
    if ((s32)berserk == 0) {
        u16 id0 = TBoss6PlotFalz::get_sorted_player(0);
        u16 id1 = TBoss6PlotFalz::get_sorted_player(1);
        if (random_factor & 1) {
            *first = id0;
            *second = id1;
        } else {
            *first = id1;
            *second = id0;
        }
        if (TBoss6PlotFalz::get_phase() == 0) {
            s8 flags = random_factor;
            if (flags & 2) {
                if (flags & 4) {
                    *first = NO_ENTITY_ID;
                } else {
                    *second = NO_ENTITY_ID;
                }
            }
        }
    } else {
        *first = *second = TBoss6PlotFalz::get_sorted_player(count - 1);
    }
}

void TBoss6Type2::update_head_aim() {
    switch ((s32)action_state) {
    case BOSS6_TYPE2_ACTION_NIRAMU:
    case BOSS6_TYPE2_ACTION_WALK_CMN_X1:
    case BOSS6_TYPE2_ACTION_WALK_CMN_X2:
    case BOSS6_TYPE2_ACTION_WALK_CMN_X3:
    case BOSS6_TYPE2_ACTION_WALK_DEF_X1:
    case BOSS6_TYPE2_ACTION_WALK_DEF_X2:
    case BOSS6_TYPE2_ACTION_WALK_DEF_X3:
    case BOSS6_TYPE2_ACTION_B_WAIT:
    case BOSS6_TYPE2_ACTION_B_BJ_WAIT:
    case BOSS6_TYPE2_ACTION_B_WALK_X1:
    case BOSS6_TYPE2_ACTION_B_WALK_X2:
    case BOSS6_TYPE2_ACTION_B_WALK_X3:
    case BOSS6_TYPE2_ACTION_B_WALK_X4:
    case BOSS6_TYPE2_ACTION_B_WALK_X5:
        this->update_target();
        break;
    default:
        clear_head_aim();
        break;
    }
}

void TBoss6Type2::update_target() {
    TObjPlayer *player = get_player_by_client_id(this->target_client);
    if (player != NULL) {
        this->aim_toward_point(&player->position);
        return;
    }
    this->aim_toward_point(NULL);
}

void TBoss6Type2::clear_head_aim() {
    aim_toward_point(NULL);
}

void TBoss6Type2::update_camera() {
    switch ((s32)action_state) {
    case BOSS6_TYPE2_ACTION_DPB:
    case BOSS6_TYPE2_ACTION_B_BJ_WAIT:
        TBoss6Type2::request_default_follow_camera();
        break;
    default:
        init_range();
        break;
    }
}

void TBoss6Type2::request_player_camera_offsets(f32 a, f32 b) {
    Vec pp;
    Vec me;
    Vec off;
    Vec d;
    Vec cam;
    s32 n;
    s32 i;
    TObjPlayer *p;
    s32 flag;
    f32 step;
    f32 t;
    f32 dy;
    f32 k;
    f32 dist;
    f32 sum;
    f32 adj;
    f32 lim;

    n = TLobby::get_game_mode();
    step = 0.125f * b;
    for (i = 0; i < n; i++) {
        lim = fabs_float(b);
        p = TObjPlayer::get_player_data(i);
        if (p == NULL) {
            continue;
        }
        t = 0.0f;
        while (fabs_float(t) <= lim) {
            flag = 0;
            VecCopy(&off, &boss6_type2_player_aim_offset);
            VecCopy(&pp, &p->position);
            pp.y += off.y;
            VecCopy(&me, &this->position);
            me.y += a + t;
            VecCopy(&d, &me);
            subtract_vector(&d, &pp);
            dy = d.y;
            d.y = 0.0f;
            dist = off.z + vector_length(&d);
            if (dist <= 15.0f) {
                dist = 15.0f;
            }
            cam.x = 0.0f;
            cam.z = 55.42f;
            cam.y = 25.43f - dy * cam.z / dist;
            if (cam.y < 10.0f) {
                cam.y = 10.0f;
                if (dy > 1e-05f) {
                    k = 9.799999f * dist;
                    cam.z = k / dy;
                    if (cam.z < 47.92f) {
                        sum = 47.92f + dist;
                        cam.z = 47.92f;
                        dy = __fmsubs(47.92f, dy, k);
                        if (fabs_float(sum) > 1e-05f) {
                            adj = dy / sum;
                            if (adj > 2.5f) {
                                adj = 2.5f;
                                flag = 1;
                            }
                            off.y += adj;
                        }
                    }
                }
            }
            request_follow_camera_offsets(&off, &cam, p->get_entity_id());
            if (flag == 0) {
                break;
            }
            t += step;
        }
    }
}

void TBoss6Type2::init_range() {
    request_player_camera_offsets(100.0f, -125.0f);
}

void TBoss6Type2::request_default_follow_camera() {
    request_follow_camera_offsets(&boss6_type2_follow_camera_position, &boss6_type2_follow_camera_target,
                                  CAMERA_ALL_VIEWS);
}

void TBoss6Type2::drop_random_rocks(s32 force) {
    s32 avail_tbl[32];
    s32 cnt;
    s32 mult;
    s32 avail;
    s32 i;
    s32 *buf;
    s32 step;
    s32 j;
    s32 k;

    mult = 1;
    cnt = game_difficulty_selection;
    if (TBoss6PlotFalz::get_phase() == 1) {
        mult = 4;
    }
    cnt = (4 - cnt) + mult;
    if (force != 0) {
        cnt *= 2;
    }
    if (cnt < 1) {
        return;
    }
    avail = 0;
    for (i = 0; i < ARRAY_COUNT(avail_tbl); i++) {
        avail_tbl[i] = 0;
        if (!TBoss6Rock::is_rock_state_2(i)) {
            avail_tbl[i] = 1;
            avail++;
        }
    }
    if (avail < 1) {
        return;
    }
    if (cnt > avail) {
        cnt = avail;
    }
    buf = new s32[cnt];
    step = (s32)(31.0f * ((1.0f / 32768.0f) * (f32)rand()));
    j = 0;
    for (k = 0; k < cnt; k++) {
        j += step;
        if (j >= ARRAY_COUNT(avail_tbl)) {
            j = 0;
        }
        while (avail_tbl[j] == 0) {
            j++;
            if (j >= ARRAY_COUNT(avail_tbl)) {
                j = 0;
            }
        }
        buf[k] = j;
        avail_tbl[j] = 0;
    }
    send_subordinate_actions_group0(buf, cnt, force);
    delete[] buf;
    play_sound_effect(0x4006AB1D, &boss6_arena_center, 0, 1);
}

void TBoss6Type2::spawn_rocks_around_players() {
    Vec p;
    Vec q;
    s32 n;
    s32 cnt;
    s32 i;
    TObjPlayer *pl;
    n = 0;
    cnt = TLobby::get_game_mode();
    for (i = 0; i < cnt; i++) {
        pl = TObjPlayer::get_player_data(i);
        if (TBoss6PlotFalz::is_active(pl)) {
            f32 r = __fmadds(40.0f, (1.0f / 32768.0f) * (f32)rand(), 10.0f);
            s32 ang = (s32)(65535.0f * ((1.0f / 32768.0f) * (f32)rand()));
            VecCopy(&p, &pl->position);
            p.x = __fmadds(r, sin_table_lookup(ang), p.x);
            p.y = 0.0f;
            p.z = __fmadds(r, cos_table_lookup(ang), p.z);
            TBoss6RockChase::spawn(this, &p);
            n++;
        }
    }
    while (n < 10) {
        f32 dx = 283.68796f * __fmsubs(2.0f, (1.0f / 32768.0f) * (f32)rand(), 1.0f);
        f32 dz = 283.68796f * __fmsubs(2.0f, (1.0f / 32768.0f) * (f32)rand(), 1.0f);
        VecCopy(&q, &boss6_arena_center);
        q.x += dx;
        q.z += dz;
        TBoss6RockChase::spawn(this, &q);
        n++;
    }
    play_sound_effect(0x4006AB1D, &boss6_arena_center, 0, 1);
}

void TBoss6Type2::create_dpbs() {
    create_dpb(this, &position, 150.0f);
    if (mags[0] != NULL && mags[0]->is_phase_active()) {
        create_dpb(this, &mags[0]->position, 100.0f);
    }
    if (mags[1] != NULL && mags[1]->is_phase_active()) {
        create_dpb(this, &mags[1]->position, 100.0f);
    }
}

s32 TBoss6Type2::snap_to_ground() {
    Vec p;
    f32 t;
    VecCopy(&p, &this->position);
    p.y += 10.0f;
    if (project_actor_to_ground(this, &p, 0) != 0) {
        VecCopy(&this->position, &p);
        this->position.y = 0.0f;
        return 0;
    }
    VecCopy(&p, &this->position);
    p.x -= -10000.0f;
    p.y = 0.0f;
    t = 398.0f;
    {
        Vec d = p;
        normalize_vector(&d);
        for (; t > 0.0f; t += -2.0f) {
            p.x = __fmadds(t, d.x, -10000.0f);
            p.y = 10.0f + this->position.y;
            p.z = t * d.z;
            if (project_actor_to_ground(this, &p, 0) != 0) {
                break;
            }
        }
    }
    VecCopy(&this->position, &p);
    this->position.y = 0.0f;
    return 1;
}

s32 TBoss6Type2::turn_toward_target_position() {
    s32 turn_step;
    f32 dist;
    s32 old_rotation;
    Vec to_target;
    VecCopy(&to_target, &move_target.position);
    subtract_vector(&to_target, &position);
    to_target.y = 0.0f;
    dist = vector_length(&to_target);
    if (dist < 10.0f) {
        return 0;
    }
    if (dist > 25.0f) {
        turn_step = 436;
        if (berserk != 0) {
            turn_step = 873;
        }
        old_rotation = rotation.y;
        rotation.y = approach_angle_limited(rotation.y, (s32)(RADIANS_TO_ANGLE * atan2_float(to_target.x, to_target.z)),
                                            turn_step);
        if (turn_step == angle_difference_abs(old_rotation, rotation.y)) {
            if (turn_sound_played == 0) {
                play_sound_effect(0x4006A602, &position, 0, 0);
                turn_sound_played = 1;
            }
        } else {
            turn_sound_played = 0;
        }
    }
    return 1;
}

void TBoss6Type2::trigger_screen_pos() {
    if (low_hp == 0 && hp_ratio < 0.33333334f) {
        low_hp = 1;
        set_screen_pos();
    }
}

s32 TBoss6Type2::should_back_jump() {
    if (iai_count >= 3) {
        return 1;
    }
    return TBoss6PlotFalz::arena_center_distance(&position) >= 350.0f;
}

s32 TBoss6Type2::should_use_dpb() {
    s32 i;
    if (count_matching_values(BOSS6_TYPE2_ACTION_DPB, 3) != 0) {
        return 0;
    }
    i = 0;
    do {
        if (count_matching_values(boss6_type2_hit_check_value_table[i], 2) != 0) {
            return 0;
        }
        i++;
    } while (i < ARRAY_COUNT(boss6_type2_hit_check_value_table));
    return dpb_damage_threshold <= get_hit_count() ? 1 : 0;
}

s32 TBoss6Type2::is_phase_complete() {
    if ((s32)this->berserk == 0) {
        return 0;
    }
    if (calc_field4f0_delta() >= release_damage) {
        return 1;
    }
    if ((TBoss6PlotFalz::get_phase() == 0) && ((s32)this->berserk_wait_count >= 8)) {
        return 1;
    }
    return 0;
}

s32 TBoss6Type2::is_ready_to_attack() {
    s32 temp;
    if ((s32)this->berserk != 0) {
        return 0;
    }
    if (is_normal_difficulty()) {
        return 0;
    }
    temp = calc_field4f0_delta();
    return berserk_damage <= temp ? 1 : 0;
}

void TBoss6Type2::update_leg_ground_effects() {
    f32 band = 20.0f;
    s32 i = 0;
    do {
        const Boss6Type2LegEffect *e = &boss6_type2_leg_effect_table[i];
        f32 ground = e->ground_height;
        f32 height = node_positions[e->node].y;
        if (height < ground || height > band + ground) {
            destroy_part(e->particle_slot);
        } else {
            spawn_particle_slot(e->particle_slot);
        }
        i++;
    } while (i < ARRAY_COUNT(boss6_type2_leg_effect_table));
}

void TBoss6Type2::reset_lower_contact() {
    lower_contact_index = -1;
}

void TBoss6Type2::update_lower_contact_delta() {
    Vec lower;
    Vec node8;
    Vec node3;
    s32 index;
    lower_contact_delta.z = 0.0f;
    lower_contact_delta.y = 0.0f;
    lower_contact_delta.x = 0.0f;
    VecCopy(&node8, &node_positions[8]);
    subtract_vector(&node8, &position);
    VecCopy(&node3, &node_positions[3]);
    subtract_vector(&node3, &position);
    index = 0;
    VecCopy(&lower, &node8);
    if (node8.y > node3.y) {
        index = 1;
        VecCopy(&lower, &node3);
    }
    if (lower_contact_index == index) {
        VecCopy(&lower_contact_delta, &previous_lower_contact);
        subtract_vector(&lower_contact_delta, &lower);
        lower_contact_delta.y = 0.0f;
    }
    lower_contact_index = index;
    VecCopy(&previous_lower_contact, &lower);
}

void TBoss6Type2::update_zako() {
    vec3_add_to(&position, &lower_contact_delta);
    snap_to_ground();
}

void TBoss6Type2::move_to_arena_center(s32 timer, s32 duration) {
    f32 t = 1.0f - (f32)timer / (f32)duration;
    f32 u;
    f32 k;
    if (t <= 0.1f) {
        u = 0.0f;
    } else if (t >= 0.7f) {
        u = 1.0f;
    } else {
        u = (t - 0.1f) / (0.7f - 0.1f);
    }
    k = TBoss6PlotFalz::cosine_ease(u);
    VecCopy(&position, &boss6_arena_center);
    subtract_vector(&position, &move_origin);
    position.x *= k;
    position.y *= k;
    position.z *= k;
    vec3_add_to(&position, &move_origin);
}

void TBoss6Type2::cache_fish_params() {
    reset_fish_fields();
    grab_texlists[0] = get_bml_texlist(archive, 11);
    grab_texlists[1] = get_bml_texlist(archive, 10);
    grab_models[0] = get_bml_model(archive, 11);
    grab_models[1] = get_bml_model(archive, 10);
}

void TBoss6Type2::reset_counters() {
    if (possessed_client != NO_ENTITY_ID) {
        restore_target_player_state();
    }
    reset_fish_fields();
    grab_texlists[0] = 0;
    grab_texlists[1] = 0;
    grab_models[0] = 0;
    grab_models[1] = 0;
}

void TBoss6Type2::update_possess_target() {
    Vec v;
    TObjPlayer *pl;
    s32 done;
    u16 id;
    id = possessed_client;
    if (id != NO_ENTITY_ID) {
        done = 0;
        pl = get_player_by_client_id(id);
        if (pl == NULL) {
            done = 1;
        } else if (!TBoss6PlotFalz::is_active(pl)) {
            VecCopy(&v, &pl->position);
            v.y += 10.0f;
            spawn_flow_soul(this, &v, 30);
            TBoss6EffHyoui::create(possessed_client, 1, 30);
            if (!this->is_target_valid()) {
                play_sound_effect(0x40069E13, &position, 0, 1);
            }
            spawn_particle_effect(&pl->position, 54);
            done = 1;
        }
        if (done != 0) {
            restore_target_player_state();
            this->possess_target = NO_ENTITY_ID;
            this->target_mode = this->pick_random_other_index();
            this->target_state = this->choose_next_index();
        }
        switch (this->action_state) {
        case BOSS6_TYPE2_ACTION_CHG_TO_CMN:
            restore_target_player_state();
            this->possess_target = NO_ENTITY_ID;
            break;
        }
    }
}

u16 TBoss6Type2::is_falz_ready() {
    return TBoss6PlotFalz::pick_random_active_player();
}

s32 TBoss6Type2::check_target() {
    if (this->possess_target == NO_ENTITY_ID) {
        return 0;
    }
    if (possessed_client != NO_ENTITY_ID) {
        restore_target_player_state();
    }
    if (grab_player(this->possess_target) == 0) {
        this->possess_target = NO_ENTITY_ID;
        return 0;
    }
    return 1;
}

s32 TBoss6Type2::grab_player(u16 client_id) {
    TObjPlayer *player;
    if ((client_id == NO_ENTITY_ID) || (possessed_client != NO_ENTITY_ID)) {
        return 0;
    }
    player = get_player_by_client_id(client_id);
    if (player == NULL) {
        return 0;
    }
    if (player->actorFlags & ACTOR_FLAG_DEAD) {
        return 0;
    }
    possessed_client = client_id;
    grab_appearance = &player->appearance;
    copy_texlist(&saved_look.body_textures, &player->body_textures.list);
    copy_texlist(&saved_look.head_textures, &player->head_textures.list);
    copy_texlist(&saved_look.attachment_textures, &player->attachment_textures.list);
    saved_look.model = player->model;
    saved_look.head_model = player->head_model;
    saved_look.hair_model = player->hair_model;
    saved_look.attachment_model = player->attachment_model;
    copy_texlist(&player->body_textures.list, grab_texlists[0]);
    copy_texlist(&player->attachment_textures.list, grab_texlists[1]);
    player->model = grab_models[0];
    player->head_model = NULL;
    player->hair_model = NULL;
    player->attachment_model = grab_models[1];
    return 1;
}

void copy_texlist(NJS_TEXLIST *dst, NJS_TEXLIST *src) {
    *dst = *src;
}

void TBoss6Type2::restore_target_player_state() {
    TObjPlayer *player;
    u32 id = possessed_client;
    if (id != NO_ENTITY_ID) {
        player = get_player_by_client_id(id);
        if (player == NULL) {
            reset_fish_fields();
            return;
        }
        copy_texlist(&player->body_textures.list, &saved_look.body_textures);
        copy_texlist(&player->attachment_textures.list, &saved_look.attachment_textures);
        player->model = (NJS_OBJECT *)saved_look.model;
        player->head_model = saved_look.head_model;
        player->hair_model = saved_look.hair_model;
        player->attachment_model = saved_look.attachment_model;
        reset_fish_fields();
    }
}

void TBoss6Type2::reset_fish_fields() {
    possessed_client = NO_ENTITY_ID;
    grab_appearance = NULL;
    saved_look.model = NULL;
    saved_look.head_model = NULL;
    saved_look.hair_model = NULL;
    saved_look.attachment_model = NULL;
}

#pragma push
#pragma opt_common_subs off

void TBoss6Type2::damage_possessed_player() {
    TObjPlayer *p;
    if (possessed_client != NO_ENTITY_ID) {
        p = get_player_by_client_id(possessed_client);
        if (TBoss6PlotFalz::is_active(p)) {
            s32 r = TBoss6PlotFalz::rand_vary_count(possessed_damage, 0.1f);
            TBoss6PlotFalz::damage_player_hp(possessed_client, r);
            p->actorFlags |= ACTOR_FLAG_HIT;
            spawn_particle_effect_with_flags(&p->position, 530, PARTICLE_FLAG_ANY_DISTANCE);
            {
                Vec v = p->position;
                v.y += 10.0f;
                spawn_particle_effect_with_flags(&v, 547, PARTICLE_FLAG_ANY_DISTANCE);
            }
            if (!this->is_target_valid()) {
                play_sound_effect(0x4000AD13, 0, 0, 0);
            }
        }
    }
}

#pragma pop

void TBoss6Type2::init_collected_entries() {
    s32 i;
    for (i = 0; i < 2; i++) {
        this->aim_joints[i].node_angle = &find_model_node(this->body_models[i].model, 40)->ang[1];
        this->aim_joints[i].rest_angle = *this->aim_joints[i].node_angle;
        this->aim_joints[i].aim_angle = 0;
    }
}

void TBoss6Type2::aim_toward_point(const Vec *point) {
    Vec v;
    s32 ang;
    s32 i;
    if (point == NULL) {
        ang = 0;
    } else {
        VecCopy(&v, point);
        subtract_vector(&v, &position);
        ang = (s16)((s32)(RADIANS_TO_ANGLE * atan2_float(v.x, v.z)) - rotation.y);
    }
    if (ang < -0x2800 || ang > 0x2800) {
        ang = 0;
    }
    for (i = 0; i < 2; i++) {
        aim_joints[i].aim_angle = approach_angle_limited(aim_joints[i].aim_angle, ang, 0x2AA);
    }
}

void TBoss6Type2::sum_offsets() {
    s32 i;
    for (i = 0; i < 2; i++) {
        *this->aim_joints[i].node_angle = this->aim_joints[i].rest_angle + this->aim_joints[i].aim_angle;
    }
}

void TBoss6Type2::restore_effect_values() {
    s32 i;
    for (i = 0; i < 2; i++) {
        *this->aim_joints[i].node_angle = this->aim_joints[i].rest_angle;
    }
}

void TBoss6Type2::set_feet_grounded() {
    foot_grounded[0] = 1;
    foot_grounded[1] = 1;
}

#pragma push
#pragma opt_common_subs off

void TBoss6Type2::update_footstep_effects() {
    Vec *feet[2];
    Vec *foot;
    s32 i;
    static f32 foot_lift_height = 7.5f;
    static f32 footstep_height_threshold = 5.0f;
    feet[0] = &node_positions[10];
    i = 0;
    feet[1] = &node_positions[5];
    do {
        if (foot_grounded[i] != 0) {
            if (feet[i]->y > foot_lift_height) {
                foot_grounded[i] = 0;
            }
        } else {
            foot = feet[i];
            if (foot->y < footstep_height_threshold) {
                foot_grounded[i] = 1;
                play_sound_effect(0x4006A300, foot, 0, 0);
                spawn_particle_effect_with_flags(foot, 544, PARTICLE_FLAG_ANY_DISTANCE);
                if ((s32)berserk == 0) {
                    spawn_particle_effect(foot, 546);
                } else {
                    spawn_particle_effect_with_flags(foot, 553, PARTICLE_FLAG_REFRACTION);
                }
                TBoss6PlotFalz::apply_radial_effect_to_players(foot, (s16)0xC0, (s16)0xF, 200.0f);
            }
        }
        i++;
    } while (i < 2);
}

#pragma pop

void TBoss6Type2::clear_particle_emitters() {
    s32 i;
    for (i = 0; i < ARRAY_COUNT(particle_emitters); i++)
        particle_emitters[i] = 0;
}

void TBoss6Type2::init_parts() {
    s32 i = 0;
    do {
        destroy_part(i);
        i++;
    } while (i < ARRAY_COUNT(particle_emitters));
}

void TBoss6Type2::update_part_positions() {
    s32 i = 0;
    do {
        Vec v = position;
        const ParticleAttachment *e = &TBoss6Type2::particle_attachment_table[i];
        if (particle_emitters[i] != 0) {
            s32 idx = e->node;
            if (idx >= 0) {
                VecCopy(&v, &node_positions[idx]);
            }
            particle_emitters[i]->set_position(&v);
        }
        i++;
    } while (i < ARRAY_COUNT(TBoss6Type2::particle_attachment_table));
}

void TBoss6Type2::spawn_particle_slot(s32 slot) {
    if (particle_emitters[slot] == 0) {
        Vec v = position;
        particle_emitters[slot] = create_particle_emitter(&v, TBoss6Type2::particle_attachment_table[slot].effect_id);
        if (particle_emitters[slot] != 0) {
            particle_emitters[slot]->set_flags(PARTICLE_FLAG_ANY_DISTANCE);
        }
    }
}

void TBoss6Type2::destroy_part(s32 slot) {
    if (particle_emitters[slot] != 0) {
        TParticleCtrl::release(particle_emitters[slot]);
        particle_emitters[slot] = 0;
    }
}

void TBoss6Type2::spawn_hit_effects() {
    s32 found = 0;
    CollisionBody *e;
    s32 i;
    CollisionBody *t = this->bodies;
    if (t != NULL) {
        e = t;
        for (i = 0; i < ARRAY_COUNT(boss6_type2_collision_parts); i++, e++) {
            if (e->flags & COLLISION_BODY_HIT) {
                spawn_particle_effect(&this->node_positions[boss6_type2_hit_effect_node_table[i]], 547);
                found = 1;
            }
        }
    }
    if (found == 0) {
        spawn_particle_effect(&body_center, 547);
    }
}

s32 TBoss6Type2::is_player_in_rock_area(u16 client_id) {
    Vec a;
    Vec b;
    f32 r;
    TObjPlayer *p;
    s32 i;
    f32 k;
    p = get_player_by_client_id(client_id);
    if (p == NULL) {
        return 0;
    }
    i = 0;
    k = 0.0f;
    do {
        if (TBoss6Rock::get_push_target(i, &a, &r) != 0) {
            VecCopy(&b, &p->position);
            subtract_vector(&b, &a);
            b.y = k;
            if (vector_length(&b) <= r) {
                return 1;
            }
        }
        i++;
    } while (i < 32);
    return 0;
}

void Boss6GridBytes::decode_grid_position(Boss6Type2MoveTarget *target) {
    target->heading = (s16)(heading << 8);
    TBoss6Type2::grid_to_world_pos(grid_x, grid_z, &target->position);
}

void Boss6Type2FlowAction::decode_target(Boss6Type2MoveTarget *target) {
    position.decode_grid_position(target);
}

void TBoss6Type2::grid_to_world_pos(s8 grid_x, s8 grid_z, Vec *pos) {
    pos->x = (f32)__fmadds(7.874016f, (f32)grid_x, -10500.0f);
    pos->y = 0.0f;
    pos->z = (f32)__fmadds(7.874016f, (f32)grid_z, -500.0f);
}

void TBoss6Type2::world_to_grid_pos(Vec *pos, s8 *grid_x, s8 *grid_z) {
    f32 fa = 0.5f + ((pos->x - -10500.0f) / 7.874016f);
    f32 fb = 0.5f + ((pos->z - -500.0f) / 7.874016f);
    *grid_x = (s8)fa;
    *grid_z = (s8)fb;
}

s32 TBoss6Type2::get_phase() {
    return action_history[1];
}

void TBoss6Type2::render() {
    render_body_effects();
    draw();
}

void TBoss6Type2::render_body_effects() {
    s32 settled;

    sum_offsets();
    toggle_particle_effect();
    push_matrix();
    post_translate_matrix((const f32 *)&position);
    rotate_matrix_y(NULL, rotation.y);
    settled = 0;
    if ((0.0f == state_progress) || (1.0f == state_progress)) {
        settled = 1;
    }
    if (settled != 0) {
        apply_boss6_hit_flash_color(hit_flash, hp_ratio);
    }
    draw_body_models();
    if (settled != 0) {
        TBoss6PlotFalz::update_camera_target();
    }
    pop_matrix();
    end_effect_render();
    restore_effect_values();
}

void TBoss6Type2::draw() {
    if (this->possessed_client != NO_ENTITY_ID) {
        push_matrix();
        post_translate_matrix((const f32 *)&this->node_positions[11]);
        rotate_matrix_y(NULL, this->rotation.y);
        boss6type2_draw_models(&saved_look.body_textures, &saved_look.head_textures, &saved_look.attachment_textures,
                               saved_look.model, saved_look.head_model, saved_look.hair_model,
                               saved_look.attachment_model, grab_appearance, 1.0f);
        pop_matrix();
    }
}
