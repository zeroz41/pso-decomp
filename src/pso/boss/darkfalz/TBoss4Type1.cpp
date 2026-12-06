#include "pso/effect/particle/ParticleFactory.h"
#include "pso/system/BmlAccessors.h"
#include "pso/system/BmlResource.h"
#include <stdlib.h>
#include "types.h"
#include "pso/system/ModelNodePositionCapture.h"
#include <ginja/ChunkModelDraw.h>
#include "pso/system/PadRumble.h"
#include "pso/player/TObjPlayer.h"
#include "pso/object/base/TObjChara.h"
#include "pso/object/base/TObjMotion.h"
#include "pso/enemy/TObjEnemy.h"
#include "pso/boss/darkfalz/TBoss4Type1.h"
#include "pso/boss/darkfalz/ModelNodeTables.h"
#include "pso/enemy/BattleParameters.h"
#include "pso/network/TLobby.h"
#include "pso/object/TObjControl.h"
#include "pso/system/task/TMainTask.h"
#include "pso/system/vector.h"
#include "pso/system/SoundEffect.h"
#include <ginja/AngleLookup.h>
#include "pso/render/render_util.h"
#include <ginja/MatrixStack.h>
#include <ginja/TextureState.h>

#include <stddef.h>
#include "pso/boss/darkfalz/TBoss4Type2.h"
#include "pso/player/PlayerCommands.h"
#include "pso/ui/hud/TRaderMapCore.h"
#include "pso/ui/chat/TWindowSubSymbolChatPartsSet.h"

#include "pso/boss/darkfalz/TObjDFTenchuFuru.h"
#include "pso/effect/particle/TParticleCtrl.h"
#include "pso/boss/volopt/TBoss3Volopt.h"
#include "pso/boss/darkfalz/TBoss4DarkFalz.h"
#include "pso/boss/darkfalz/TBoss4Uro.h"
#include "pso/boss/olgaflow/TBoss6PlotFalz.h"
#include "pso/enemy/lappy/TObjEneLappy.h"
#include "pso/camera/TCameraCtrl.h"
#include "pso/ui/hud/TNowLoading.h"
#include "pso/technique/TTecRaFoie.h"
#include "pso/technique/TTecRaBarta.h"
#include "pso/boss/darkfalz/DarkFalzUtil.h"
#include <ginja/GinjaDrawUtil.h>

#include "pso/object/base/ActorCollision.h"
#include "pso/object/base/TObjCharaHelpers.h"
#include "pso/player/PlayerSlots.h"
#include "pso/network/client_id.h"
#include <ginja/DebugFont.h>
#include <ginja/MatrixReflect.h>
#include <ginja/MatrixVector.h>
#include <ginja/MatrixStack.h>
#include <ginja/MatrixTransforms.h>
#include <ginja/MatrixOps.h>
#include "pso/camera/TCameraFollow.h"
#include "pso/boss/darkfalz/TObjDFJisin.h"
#include "pso/boss/darkfalz/TObjDFHorming.h"
#include "pso/object/base/TObjBase.h"
#include "pso/enemy/BattleParamTables.h"
#include "AngleUnits.h"
#include "pso/map/FloorArea.h"
#include "ArrayCount.h"
#include "fused.h"
#include "pso/enemy/EnemyRtIndex.h"
#include "pso/object/base/AttackKind.h"
#include "pso/object/base/ActorStatusFlags.h"

const char *TBoss4Type1::name = "TBoss4Type1";
f32 lbl_80485AE0[10] = { 0.0f, 0.0f, 0.0f, 25.0f, 2.0f, 25.0f, 0.5f, 0.5f, 0.5f, 0.5f };
s32 boss4_type1_tenchu_hit_effect_ids[2] = { 251, 252 };
// clang-format off
TBoss4Type1State boss4_type1_states[11] = {
    { "APPEAR", 0, &TBoss4Type1::init_appear_state, &TBoss4Type1::check_state_if_idle, &TBoss4Type1::update_appear },
    { "WAITNEXT", 0, 0, &TBoss4Type1::update_flag800_state, 0 },
    { "MOVESTNDPOS", 0, &TBoss4Type1::init_movestndpos_state, &TBoss4Type1::update_state_transition, &TBoss4Type1::update_move_stnd_pos },
    { "DEAD", 1, &TBoss4Type1::init_dead_state, &TBoss4Type1::update_dead_idle, &TBoss4Type1::tick_state_398_timer },
    { "WAITKILL", -1, 0, 0, 0 },
    { "HAKILOOP", 2, &TBoss4Type1::start_motion_for_index, 0, &TBoss4Type1::update_spawn_uro },
    { "PAKULOOP", 2, &TBoss4Type1::start_motion_for_index, 0, &TBoss4Type1::tick_countdown_set_state7 },
    { "HAKIEND", 4, &TBoss4Type1::set_motion_for_state, &TBoss4Type1::update_state, &TBoss4Type1::update_attack_countdown },
    { "BEAM_L", 11, &TBoss4Type1::init_child_and_set_timer, &TBoss4Type1::update_scale_state, &TBoss4Type1::update_tech_charge },
    { "BEAM_R", 12, &TBoss4Type1::init_child_and_set_timer, &TBoss4Type1::update_scale_state, &TBoss4Type1::update_tech_charge },
    { "TENCHU", 13, &TBoss4Type1::init_timer, &TBoss4Type1::advance_tenchu, &TBoss4Type1::update_tenchu },
};
// clang-format on
// clang-format off
CollisionBody boss4_type1_collision_body_desc[3] = {
    { { 135.0f, 25.0f, 0.0f }, 30.0f, 0.0f, COLLISION_SHAPE_SPHERE, COLLISION_BODY_ENABLED | COLLISION_BODY_LOW | COLLISION_BODY_IGNORE_PLAYER | COLLISION_BODY_IGNORE_NPC | COLLISION_BODY_ENEMY, { 0.0f, 0.0f, 0.0f }, 0.0f },
    { { 0.0f, 25.0f, 135.0f }, 30.0f, 0.0f, COLLISION_SHAPE_SPHERE, COLLISION_BODY_ENABLED | COLLISION_BODY_LOW | COLLISION_BODY_IGNORE_PLAYER | COLLISION_BODY_IGNORE_NPC | COLLISION_BODY_ENEMY, { 0.0f, 0.0f, 0.0f }, 0.0f },
    { { -135.0f, 25.0f, 0.0f }, 30.0f, 0.0f, COLLISION_SHAPE_SPHERE, COLLISION_BODY_ENABLED | COLLISION_BODY_LOW | COLLISION_BODY_IGNORE_PLAYER | COLLISION_BODY_IGNORE_NPC | COLLISION_BODY_ENEMY, { 0.0f, 0.0f, 0.0f }, 0.0f },
};
// clang-format on
s32 boss4_type1_model_ids[6] = { 9, 7, 5, 4, 6, 3 };
TBoss4Type1Motion boss4_type1_motion_states[15] = {
    { DARK_FALZ_MOTION_LOOP, 0, { 80, 78, 77, 77, 77, 76 } },
    { DARK_FALZ_MOTION_HOLD, 0, { 80, 78, 21, 21, 21, 20 } },
    { DARK_FALZ_MOTION_CHAIN, 3, { 80, 78, 42, 77, 77, 20 } },
    { DARK_FALZ_MOTION_LOOP, 4, { 80, 78, 40, 77, 77, 20 } },
    { DARK_FALZ_MOTION_CHAIN, 0, { 80, 78, 44, 77, 77, 20 } },
    { DARK_FALZ_MOTION_CHAIN, 6, { 80, 78, 77, 42, 77, 20 } },
    { DARK_FALZ_MOTION_LOOP, 7, { 80, 78, 77, 40, 77, 20 } },
    { DARK_FALZ_MOTION_CHAIN, 0, { 80, 78, 77, 44, 77, 20 } },
    { DARK_FALZ_MOTION_CHAIN, 9, { 80, 78, 77, 77, 42, 20 } },
    { DARK_FALZ_MOTION_LOOP, 10, { 80, 78, 77, 77, 40, 20 } },
    { DARK_FALZ_MOTION_CHAIN, 0, { 80, 78, 77, 77, 44, 20 } },
    { DARK_FALZ_MOTION_CHAIN, 0, { 80, 78, 77, 77, 77, 0 } },
    { DARK_FALZ_MOTION_CHAIN, 0, { 80, 78, 77, 77, 77, 4 } },
    { DARK_FALZ_MOTION_CHAIN, 14, { 80, 78, 77, 77, 77, 67 } },
    { DARK_FALZ_MOTION_CHAIN, 0, { 80, 78, 77, 77, 77, 61 } },
};
f32 player_collider_radius_table[6] = { 75.0f, 60.0f, 60.0f, 60.0f, 40.0f, 30.0f };
TBoss4Type1XZ boss4_type1_xz_offset_table[6] = {
    { 0.0f, 0.0f }, { 50.0f, 0.0f }, { 0.0f, 50.0f }, { -50.0f, 0.0f }, { 0.0f, -80.0f }, { 0.0f, 0.0f },
};
ModelNodePositionEntry boss4_type1_node_capture_entries[3] = {
    { 26, { -15.0f, 0.0f, 0.0f } },
    { 26, { 0.0f, 7.5f, 0.0f } },
    { -1, { 0.0f, 0.0f, 0.0f } },
};
ModelNodePositionEntry boss4_type1_core_capture_entries[3] = {
    { 14, { 0.0f, 0.0f, 0.0f } },
    { 84, { 0.0f, 0.0f, 0.0f } },
    { -1, { 0.0f, 0.0f, 0.0f } },
};
Vec boss4_type1_start_position = { 0.0f, 0.0f, -120.0f };
// Stand angle of each slot, then the weighted attack picks of choose_next_attack.
s32 boss4_type1_slot_angles[4] = { 0, ANGLE_DEGREES(270), ANGLE_DEGREES(180), ANGLE_DEGREES(90) };
f32 boss4_type1_low_hp_attack_weights[3] = { 0.25f, 0.25f, 0.5f };
s32 boss4_type1_low_hp_attacks[3] = { BOSS4_TYPE1_STATE_BEAM_L, BOSS4_TYPE1_STATE_BEAM_R, BOSS4_TYPE1_STATE_TENCHU };
f32 boss4_type1_attack_weights[2] = { 0.5f, 0.5f };
s32 boss4_type1_attacks[2] = { BOSS4_TYPE1_STATE_BEAM_L, BOSS4_TYPE1_STATE_BEAM_R };
Vec boss4_type1_vec_table[4] = {
    { 50.0f, 10.0f, 0.0f },
    { -50.0f, 10.0f, 0.0f },
    { 0.0f, 10.0f, 50.0f },
    { 0.0f, 10.0f, -50.0f },
};
Vec boss4_type2_motion_vec_table[4] = {
    { 0.0f, 0.0f, -175.0f },
    { 175.0f, 0.0f, 0.0f },
    { 0.0f, 0.0f, 175.0f },
    { -175.0f, 0.0f, 0.0f },
};
s32 boss4_type1_turn_motion_ids[3] = { 2, 5, 8 };
TBoss4Type1XZ boss4_type1_turn_xz_offsets[3] = { { 130.0f, 0.0f }, { 0.0f, 130.0f }, { -130.0f, 0.0f } };
s32 boss4_type2_state_motion_index_table[3] = { 4, 7, 10 };

extern const s32 boss4_type1_emitter_id_table[8] = { 324, 324, 324, 324, 325, 325, 325, 325 };
extern const ModelNodeSpec boss4_type1_model_node_table[7] = {
    { 9, 1, 0 }, { 7, 1, 0 }, { 5, 2, 0 }, { 4, 2, 0 }, { 6, 2, 0 }, { 3, 5, 0 }, { 3, 94, 0 },
};

Vec TBoss4Type2::tenchu_furu_array[64];

void pick_tenchu_furu_spots() {
    pick_tenchu_furu_spots_around(NULL, 0.0f);
}

void pick_tenchu_furu_spots_around(const Vec *center, f32 min_dist) {
    Vec *out;
    s32 total;
    s32 cnt;
    s32 i;
    s32 k;
    s32 ang;
    s32 j;
    TObjPlayer *players[4];
    s32 tries;
    f32 ring;
    Vec w;
    Vec v;
    out = TBoss4Type2::tenchu_furu_array;
    for (total = 0; total < ARRAY_COUNT(TBoss4Type2::tenchu_furu_array); total++, out++) {
        VecCopy(out, (const Vec *)lbl_80485AE0);
    }

    total = 0;
    out = TBoss4Type2::tenchu_furu_array;
    cnt = 0;
    if (is_split_screen()) {
        cnt = TLobby::get_game_mode();
        if (cnt > 4) {
            cnt = 4;
        }
        for (i = 0; i < cnt; i++) {
            players[i] = TObjPlayer::get_player_data(i);
            if (players[i] == 0) {
                break;
            }
        }

    } else {
        players[0] = get_player_by_client_id(local_client_id);
        if (players[0] != 0) {
            cnt = 1;
        }
    }
    ring = 40.0f;
    for (k = 0; k < cnt; k++) {
        total++;
        out->x = players[k]->position.x;
        out->z = players[k]->position.z;
        out++;
        for (ang = 0, j = 0; j < 8; j++, ang += ANGLE_DEGREES(45)) {
            out->x = __fmadds(ring, sin_table_lookup(ang), players[k]->position.x);
            out->z = __fmadds(ring, cos_table_lookup(ang), players[k]->position.z);
            out++;
            total++;
        }
    }

    tries = 0;
    while ((tries < 256) && (total < ARRAY_COUNT(TBoss4Type2::tenchu_furu_array))) {
        w.x = 460.0f * __fmsubs(1.0f / 32768.0f, (f32)rand(), 0.5f);
        w.z = 460.0f * __fmsubs(1.0f / 32768.0f, (f32)rand(), 0.5f);
        w.y = 0.0f;
        if (((w.x * w.x) + (w.z * w.z)) >= 52900.0f) {
            goto next;
        }
        if (center != 0) {
            VecCopy(&v, center);
            subtract_vector(&v, &w);
            v.y = 0.0f;
            if (vector_length(&v) <= min_dist) {
                goto next;
            }
        }
        Vec *p;
        s32 found;
        s32 m;
        found = 0;
        p = TBoss4Type2::tenchu_furu_array;
        for (m = 0; m < total; m++) {
            if (xyz_distance(&w, p) <= 12.5f) {
                found = 1;
                break;
            }
            p++;
        }

        if (found == 0) {
            out->x = w.x;
            out->z = w.z;
            out++;
            total++;
        }
    next:
        tries++;
    }
}

void spawn_tenchu_furu(TObject *parent) {
    Vec *spot = TBoss4Type2::tenchu_furu_array;
    s32 i = 0;
    do {
        TObjDFTenchuFuru::create(parent, spot);
        i += 1;
        spot++;
    } while (i < ARRAY_COUNT(TBoss4Type2::tenchu_furu_array));
}

void apply_tenchu_hits(TObject *source) {
    Vec *spot;
    s32 i;
    s32 n;
    TObjPlayer *player;
    s32 hit;
    s32 count;
    Vec *target;
    s32 j;
    f32 power;
    Vec pos;

    power = (f32)((TBoss4Type2Params *)dispatch_shared_handler_a(54))->power;
    spot = TBoss4Type2::tenchu_furu_array;
    for (i = 0; i < ARRAY_COUNT(TBoss4Type2::tenchu_furu_array); i++) {
        TParticleCtrl *effect = spawn_particle_effect(spot, boss4_type1_tenchu_hit_effect_ids[i & 1]);
        if (effect != NULL) {
            effect->set_flags(PARTICLE_FLAG_ANY_DISTANCE);
        }
        spot++;
    }
    count = TLobby::get_game_mode();
    for (n = 0; n < count; n++) {
        player = TObjPlayer::get_player_data(n);
        hit = 0;
        if (player == NULL) {
            continue;
        }
        if (!is_player_in_boss_area(player->get_entity_id())) {
            continue;
        }
        target = TBoss4Type2::tenchu_furu_array;
        VecCopy(&pos, player->get_position_ptr());
        pos.y = 0.0f;
        for (j = 0; j < ARRAY_COUNT(TBoss4Type2::tenchu_furu_array); j++) {
            if (xyz_distance(&pos, target) < 25.0f) {
                hit = 1;
                break;
            }
            target++;
        }
        if (hit != 0) {
            DirectAttackPayload h;
            h.kind = ATTACK_KIND_PHYSICAL;
            h.power = power;
            player->receive_direct_attack((TObjBase *)source, h, 0, -1, -1);
        }
    }
    play_sound_effect(0x4003A818, 0, 0, 0);
    start_pad_rumble_all(0xC0, 15);
}

TBoss4Type1 *TBoss4Type1::create(TBoss4FormSetData *set_data) {
    return new TBoss4Type1(new TObjControl(tl_04), set_data);
}

TBoss4Type1::TBoss4Type1(TObject *parent, TBoss4FormSetData *set_data) : TObjEnemy(parent) {
    s32 i;
    s32 j;

    m_name = TBoss4Type1::name;
    add_target_attributes(TARGET_ATTRIBUTE_DARK);
    owner = set_data->owner;
    apply_set_data(&set_data->entry);
    clear_lobby_object_state();
    archive = TBoss4DarkFalz::get_dat_resource();
    texlist = 0;
    model = 0;
    VecCopy(&position, &boss4_type1_start_position);
    rotation.y = 0;
    VecCopy(&prev_position, VecCopy(&home_position, VecCopy(&center, &position)));
    collision_body_parts = init_collision_body_parts(this, boss4_type1_collision_body_desc, 3);
    VecCopy(&body_center, &position);
    velocity.x = velocity.y = velocity.z = 0.0f;
    target = 0;
    bind_enemy_combat_stats(register_boss(54), dispatch_shared_handler_b(54), register_object(54));
    referenceHp = hp;
    register_by_id();
    set_param(RT_INDEX_DARK_FALZ);
    anim_speed = 0.4f;
    for (i = 0; i < ARRAY_COUNT(node_captures); i++) {
        node_captures[i] = ModelNodePositionCapture::create(boss4_type1_node_capture_entries, node_positions[i]);
    }
    core_capture = ModelNodePositionCapture::create(boss4_type1_core_capture_entries, core_positions);
    for (j = 0; j < ARRAY_COUNT(boss4_type1_emitter_id_table); j++) {
        parts[j] = create_particle_emitter(&position, boss4_type1_emitter_id_table[j]);
    }
    for (; j < ARRAY_COUNT(parts); j++) {
        parts[j] = 0;
    }
    model_nodes.init(boss4_type1_model_node_table, ARRAY_COUNT(boss4_type1_model_node_table));
    prev_slot = 0;
    slot = 0;
    prev_turn = 1;
    turn = 1;
    move_frames = ((TBoss4Type2Params *)dispatch_shared_handler_a(54))->move_seconds;
    if (move_frames < 1 || move_frames > 60) {
        move_frames = 25;
    }
    move_frames *= 30.0f;
    uro_limit = dispatch_shared_handler_a(57)->values.integers[0];
    if (uro_limit < 1) {
        uro_limit = 1;
    } else if (uro_limit > 6) {
        uro_limit = 6;
    }
    uro_count = 0;
    collider_count = 5;
    hit = 0;
    half_hp = hp / 2;
    hit_flash = 0.0f;
    hp_ratio = 1.0f;
    set_state(BOSS4_TYPE1_STATE_APPEAR);
}

TBoss4Type1::~TBoss4Type1() {
    s32 i;
    s32 j;
    model_nodes.destroy();
    for (i = 0; i < ARRAY_COUNT(parts); i++) {
        if (parts[i] != 0) {
            TParticleCtrl::release(parts[i]);
            parts[i] = 0;
        }
    }
    for (j = 0; j < ARRAY_COUNT(node_captures); j++) {
        ModelNodePositionCapture::destroy(node_captures[j]);
        node_captures[j] = 0;
    }
    ModelNodePositionCapture::destroy(core_capture);
    core_capture = 0;
    free_collision_body_parts(this);
    collision_body_parts = 0;
}

void TBoss4Type1::run_hit_reaction() {
    actorFlags &= ~ACTOR_FLAG_HIT;
    hit = 1;
    hit_flash = 1.0f;
    play_sound_effect(0x4003A822, &position, 0, 1);
}

void TBoss4Type1::run_death_reaction() {
    if (state != BOSS4_TYPE1_STATE_DEAD && state != BOSS4_TYPE1_STATE_WAITKILL) {
        set_state(BOSS4_TYPE1_STATE_DEAD);
    }
}

#pragma push
#pragma opt_common_subs off

void TBoss4Type1::run_task() {
    void (TBoss4Type1::*act)();
    if (owner->is_floor_leader()) {
        act = boss4_type1_states[state].update_idle;
        if (act) {
            (this->*act)();
        }
    }
    act = boss4_type1_states[state].update;
    if (act) {
        (this->*act)();
    }
    update_boss4_phase_timer();
    snapshot_position();
    update_collision_bodies();
    update_collisions();
    submit_cursor_candidate(this, -1);
    update_radar_markers();
    update_effect_positions();
    hit_flash += -0.06666667f;
    if (hit_flash < 0.0f) {
        hit_flash = 0.0f;
    }
    hp_ratio = (f32)hp / (f32)referenceHp;
}

#pragma pop

void TBoss4Type1::render() {
    push_players_out_of_colliders();
    render_effects();
    update_follow_camera_offsets();
}

void TBoss4Type1::snapshot_position() {
    VecCopy(&body_center, &position);
    body_center.y += 50.0f;
}

void TBoss4Type1::render_effects() {
    toggle_particle_effect();
    push_matrix();
    post_translate_matrix(&position.x);
    rotate_matrix_y(0, rotation.y);
    draw_parts();
    pop_matrix();
    end_effect_render();
}

#pragma push
#pragma opt_common_subs off

void TBoss4Type1::update_boss4_phase_timer() {
    f32 frame;
    anim_looped = 0;
    anim_frame = anim_frame + anim_speed;
    switch (anim_mode) {
    case DARK_FALZ_MOTION_LOOP:
        frame = anim_frame;
        if (frame >= 30.0f) {
            anim_frame = frame - 30.0f;
            anim_looped = 1;
        }
        break;
    case DARK_FALZ_MOTION_HOLD:
        if (anim_frame >= 29.0f) {
            anim_frame = 29.0f;
            anim_looped = 1;
        }
        break;
    case DARK_FALZ_MOTION_CHAIN:
        if (anim_frame >= 29.0f) {
            anim = boss4_type1_motion_states[anim].next;
            anim_mode = boss4_type1_motion_states[anim].kind;
            anim_frame = 0.0f;
            anim_looped = 1;
        }
        break;
    }
    frame = anim_frame;
    if ((frame < 0.0f) || (frame >= 30.0f)) {
        anim_frame = 0.0f;
    }
}

#pragma pop

void TBoss4Type1::set_motion_index(s32 index) {
    if (index != -1) {
        anim = index;
        anim_frame = 0.0f;
        anim_mode = boss4_type1_motion_states[index].kind;
    }
}

#pragma push
#pragma opt_propagation off

// Body parts 2..4 are the three heads (boss4_type1_model_ids models 5, 4, 6), each with a node capture.
void TBoss4Type1::draw_parts() {
    s32 i;
    s32 head;
    NJS_OBJECT *body_model;
    set_motion_packed_rotation();
    for (i = 0; i < ARRAY_COUNT(boss4_type1_model_ids); i++) {
        set_texture_list(get_bml_texlist(archive, boss4_type1_model_ids[i]));
        switch (i) {
        case 2:
        case 3:
        case 4:
            apply_boss6_hit_flash_color(hit_flash, hp_ratio);
            head = i - 2;
            node_captures[head]->install();
            body_model = get_bml_model(archive, boss4_type1_model_ids[i]);
            draw_model_motion(body_model, get_bml_motion(archive, boss4_type1_motion_states[anim].motions[i]),
                              anim_frame);
            node_captures[head]->clear();
            TBoss6PlotFalz::update_camera_target();
            break;
        case 5:
            core_capture->install();
            draw_model_motion(get_bml_model(archive, boss4_type1_model_ids[i]),
                              get_bml_motion(archive, boss4_type1_motion_states[anim].motions[i]), anim_frame);
            core_capture->clear();
            break;
        default:
            draw_model_motion(get_bml_model(archive, boss4_type1_model_ids[i]),
                              get_bml_motion(archive, boss4_type1_motion_states[anim].motions[i]), anim_frame);
            break;
        }
    }
    clear_motion_packed_rotation();
    hit = 0;
}

#pragma pop

s32 TBoss4Type1::calc_slot_angle(s32 slot, s32 turn) {
    return boss4_type1_slot_angles[slot] + (turn - 1) * ANGLE_DEGREES(90);
}

void TBoss4Type1::set_state(s32 next_state) {
    s32 i;
    TParticleCtrl **p;

    state = next_state;
    for (i = 8; i < ARRAY_COUNT(parts); i++) {
        p = &parts[i];
        if (*p != NULL) {
            TParticleCtrl::release(*p);
            *p = NULL;
        }
    }
    collider_count = 5;
    set_motion_index(boss4_type1_states[state].motion);
    void (TBoss4Type1::*f)() = boss4_type1_states[state].enter;
    if (f) {
        (this->*f)();
    }
}

void TBoss4Type1::set_pos_from_scaled_offset(Vec *from, Vec *to) {
    Vec v = *to;
    subtract_vector(&v, from);
    v.x *= move_ratio;
    v.y *= move_ratio;
    v.z *= move_ratio;
    VecCopy(&position, from);
    vec3_add_to(&position, &v);
}

void TBoss4Type1::calc_scaled_field(s32 from_angle, s32 to_angle) {
    rotation.y = from_angle + (s32)(move_ratio * (f32)angle_diff_s16(from_angle, to_angle));
}

f32 TBoss4Type1::calc_wave_offset(f32 t) {
    return 0.5f * (1.0f - cos_table_lookup((s32)(32768.0f * t)));
}

void TBoss4Type1::push_players_out_of_colliders() {
    TBoss4Type1XZ pts[7];
    Vec in;
    Vec out;
    s32 i;
    s32 p;
    TObjPlayer *pl;
    s32 j;

    push_matrix();
    set_matrix_identity(0);
    translate_matrix_vec3(0, (u8 *)&position);
    rotate_matrix_y(0, rotation.y);
    for (i = 0; i < collider_count; i++) {
        in.x = boss4_type1_xz_offset_table[i].x;
        in.y = 0.0f;
        in.z = boss4_type1_xz_offset_table[i].z;
        matrix_mult_vec(0, &in, &out);
        pts[i].x = out.x;
        pts[i].z = out.z;
    }
    pop_matrix();
    for (p = 0; p < registered_player_count; p++) {
        pl = TObjPlayer::get_player_data(p);
        if (pl != NULL && pl->get_area() == AREA_DARK_FALZ) {
            Vec pos = *pl->get_position_ptr();
            Vec d;
            Vec q;
            for (j = 0; j < collider_count; j++) {
                f32 r = player_collider_radius_table[j];
                f32 dist;
                VecCopy(&d, &pos);
                d.x = d.x - pts[j].x;
                d.y = 0.0f;
                d.z = d.z - pts[j].z;
                dist = vector_length(&d);
                if (!(dist > r)) {
                    if (0.0f == dist) {
                        VecCopy(&d, &pos);
                        d.y = 0.0f;
                        if (0.0f == vector_length(&d)) {
                            d.y = 0.0f;
                            d.x = 1.0f;
                            d.z = 0.0f;
                        }
                    }
                    normalize_vector(&d);
                    {
                        f32 s = 0.75f + r;
                        d.x *= s;
                        d.z *= s;
                    }
                    pos.x = d.x + pts[j].x;
                    pos.z = d.z + pts[j].z;
                    VecCopy(&q, &pos);
                    for (;;) {
                        f32 m;
                        q.y += 5.0f;
                        if (project_actor_to_ground(this, &q, 0) != 0) {
                            break;
                        }
                        q.y = 0.0f;
                        m = vector_length(&q) - 0.25f;
                        normalize_vector(&q);
                        q.x *= m;
                        q.z *= m;
                    }
                    VecCopy(&pos, &q);
                }
            }
            if (xyz_distance(pl->get_position_ptr(), &pos) > 0.0f) {
                pl->set_position_from(&pos);
                pl->save_previous_position();
                pl->set_indexed_flags(0, COLLISION_BODY_TOUCHES_ENEMY | COLLISION_BODY_BLOCKED_BY_ENEMY);
                pl->actorFlags &= ~ACTOR_STATUS_FREEZE;
            }
        }
    }
}

void TBoss4Type1::update_collision_bodies() {
    CollisionBody *body;
    s32 i;
    f32 s;
    f32 c;
    body = collision_body_parts;
    for (i = 0; i < ARRAY_COUNT(node_positions); i++, body++) {
        Vec v = node_positions[i][0];
        VecCopy(&body->center, &v);
        subtract_vector(&v, &position);
        s = sin_table_lookup(-rotation.y);
        c = cos_table_lookup(-rotation.y);
        Vec t = v;
        v.x = __fmadds(c, t.x, s * t.z);
        v.z = __fmadds(-s, t.x, c * t.z);
        VecCopy(&body->offset, &v);
    }
}

void TBoss4Type1::send_state_to_target(s32 next_state) {
    if (owner != 0) {
        owner->send_code_25_4((next_state & 0xF) | ((slot & 3) << 4) | ((slot & 3) << 6) | ((turn & 3) << 8) |
                              ((turn & 3) << 10) | ((grid_x & 0xF) << 12) | ((grid_z & 0xF) << 16));
    }
}

void TBoss4Type1::send_darkfalz_code(s32 next_state, s32 next_slot, s32 next_turn) {
    TBoss4DarkFalz *boss4_dark_falz;
    boss4_dark_falz = owner;
    if (boss4_dark_falz != NULL) {
        boss4_dark_falz->send_code_25_4(
            ((((((((((((slot * 0x10) & 0x30 & ~0xF) | (next_state & 0xF)) & ~0xC0) | ((next_slot << 6) & 0xC0)) &
                   ~0x300) |
                  ((turn << 8) & 0x300)) &
                 ~0xC00) |
                ((next_turn << 10) & 0xC00)) &
               ~0xF000) |
              ((grid_x << 12) & 0xF000)) &
             ~0xF0000) |
            ((grid_z << 16) & 0xF0000));
    }
}

void TBoss4Type1::apply_packed_state(u32 code) {
    s32 n;
    prev_slot = (code >> 4U) & 3;
    slot = (code >> 6U) & 3;
    prev_turn = (code >> 8U) & 3;
    turn = (code >> 10U) & 3;
    if (prev_turn > 2 || turn > 2) {
        return;
    }
    grid_x = (code >> 12U) & 0xF;
    grid_z = (code >> 16U) & 0xF;
    calc_target_position();
    n = code & 0xF;
    if (n < 0 || n >= ARRAY_COUNT(boss4_type1_states)) {
        return;
    }
    set_state(n);
}

void TBoss4Type1::calc_scale_slot_indices(s32 *next_slot, s32 *next_turn) {
    f32 s;
    s32 v;
    v = slot + (s32)(2.97f * random_ratio());
    v += 1;
    if (v >= 4) {
        v -= 4;
    }
    *next_slot = v;
    s = random_ratio();
    if (s <= 0.1f) {
        *next_turn = 0;
    } else if (s <= 0.90000004f) {
        *next_turn = 1;
    } else {
        *next_turn = 2;
    }
}

void TBoss4Type1::calc_target_position() {
    grid_target.x = __fmsubs(29.375f, 0.5f + (f32)grid_x, 235.0f);
    grid_target.y = 0.0f;
    grid_target.z = __fmsubs(29.375f, 0.5f + (f32)grid_z, 235.0f);
}

void TBoss4Type1::set_map_position(Vec *pos) {
    grid_x = (s32)((235.0f + pos->x) / 29.375f);
    grid_z = (s32)((235.0f + pos->z) / 29.375f);
}

#pragma push
#pragma opt_propagation off

void TBoss4Type1::pick_target_position(Vec *out) {
    s32 a1;
    TObjPlayer *found;
    s32 i;
    TObjPlayer *p;
    f32 best;
    f32 d;
    f32 s;
    s32 ang;
    s32 b;
    Vec res;
    best = 0.0f;
    found = NULL;
    for (i = 0; i < registered_player_count; i++) {
        p = TObjPlayer::get_player_data(i);
        if (p == NULL) {
            continue;
        }
        if (!is_player_in_boss_area(p->get_entity_id())) {
            continue;
        }
        {
            Vec v = p->position;
            v.y = 0.0f;
            d = xyz_distance(&v, &position);
            if (d <= 460.0f && d > best) {
                best = d;
                found = p;
                VecCopy(&res, &v);
            }
        }
    }
    if (found != NULL) {
        VecCopy(out, &res);
        return;
    }
    s = 200.625f * random_ratio();
    a1 = (s32)(RADIANS_TO_ANGLE * atan2_float(-position.x, -position.z));
    b = (s32)(49152.0f * random_ratio());
    ang = b + a1;
    ang -= ANGLE_DEGREES(135);
    out->x = s * sin_table_lookup(ang);
    out->y = 0.0f;
    out->z = s * cos_table_lookup(ang);
}

#pragma pop

void TBoss4Type1::update_radar_markers() {
    f32 s;
    f32 c;
    f32 step;
    s32 i;
    s32 dist;
    Vec pos;

    add_radar_scaled_marker(&position, RADAR_ENEMY_COLOR, 1, 1, 5.0f);
    add_radar_scaled_marker(&node_positions[0][0], RADAR_ENEMY_COLOR, 1, 1, 5.0f);
    add_radar_scaled_marker(&node_positions[1][0], RADAR_ENEMY_COLOR, 1, 1, 5.0f);
    add_radar_scaled_marker(&node_positions[2][0], RADAR_ENEMY_COLOR, 1, 1, 5.0f);
    s = sin_table_lookup(rotation.y);
    c = cos_table_lookup(rotation.y);
    step = 37.5f;
    i = 0;
    dist = 37;
    do {
        VecCopy(&pos, &position);
        pos.x += (f32)(-dist) * c;
        pos.z += (f32)dist * s;
        add_radar_scaled_marker(&pos, RADAR_ENEMY_COLOR, 1, 1, 5.0f);
        VecCopy(&pos, &position);
        pos.x += (f32)dist * s;
        pos.z += (f32)dist * c;
        add_radar_scaled_marker(&pos, RADAR_ENEMY_COLOR, 1, 1, 5.0f);
        VecCopy(&pos, &position);
        pos.x += (f32)dist * c;
        pos.z += (f32)(-dist) * s;
        add_radar_scaled_marker(&pos, RADAR_ENEMY_COLOR, 1, 1, 5.0f);
        if (i < 2) {
            VecCopy(&pos, &position);
            pos.x += (f32)(-dist) * s;
            pos.z += (f32)(-dist) * c;
            add_radar_scaled_marker(&pos, RADAR_ENEMY_COLOR, 1, 1, 5.0f);
        }
        i += 1;
        dist = (s32)((f32)dist + step);
    } while (i < 3);
}

void TBoss4Type1::choose_next_attack() {
    Vec target;
    s32 r;
    if (turn == 1) {
        if (hp <= half_hp) {
            r = TBoss4Type2::pick_weighted_random(3, boss4_type1_low_hp_attack_weights, boss4_type1_low_hp_attacks);
        } else {
            r = TBoss4Type2::pick_weighted_random(2, boss4_type1_attack_weights, boss4_type1_attacks);
        }
        switch (r) {
        case BOSS4_TYPE1_STATE_BEAM_L:
        case BOSS4_TYPE1_STATE_BEAM_R:
            pick_target_position(&target);
            set_map_position(&target);
            send_state_to_target(r);
            break;
        default:
            send_state_to_target(BOSS4_TYPE1_STATE_TENCHU);
            break;
        }
    } else {
        check_state_transition();
    }
}

void TBoss4Type1::check_state_transition() {
    if (owner->get_live_minion_count() <= (s32)(12 - uro_limit)) {
        send_state_to_target(BOSS4_TYPE1_STATE_HAKILOOP);
        return;
    }
    send_state_to_target(BOSS4_TYPE1_STATE_PAKULOOP);
}

void TBoss4Type1::send_move_stnd_pos() {
    s32 next_slot;
    s32 next_turn;
    calc_scale_slot_indices(&next_slot, &next_turn);
    send_darkfalz_code(BOSS4_TYPE1_STATE_MOVESTNDPOS, next_slot, next_turn);
}

void TBoss4Type1::update_effect_positions() {
    Vec v;
    s32 i;
    if (state == BOSS4_TYPE1_STATE_WAITKILL) {
        return;
    }
    for (i = 0; i < ARRAY_COUNT(boss4_type1_vec_table); i++) {
        VecCopy(&v, &position);
        vec3_add_to(&v, &boss4_type1_vec_table[i]);
        if (parts[i] != NULL) {
            parts[i]->set_position(&v);
        }
        if (parts[i + 4] != NULL) {
            parts[i + 4]->set_position(&v);
        }
    }
    model_nodes.scroll_strips();
    play_persistent_sound(0x4003BC0E, this, &position, 64, 2);
}

#pragma fp_contract on

void TBoss4Type1::update_follow_camera_offsets() {
    TBoss4Type1XZ pts[7];
    Vec in;
    Vec out;
    f32 best;
    s32 i;
    s32 j;
    f32 t;
    u16 cn;
    best = 0.0f;
    push_matrix();
    set_matrix_identity(0);
    translate_matrix_vec3(0, (u8 *)&position);
    rotate_matrix_y(0, rotation.y);
    for (i = 0; i < collider_count; i++) {
        in.x = boss4_type1_xz_offset_table[i].x;
        in.y = 0.0f;
        in.z = boss4_type1_xz_offset_table[i].z;
        matrix_mult_vec(0, &in, &out);
        pts[i].x = out.x;
        pts[i].z = out.z;
    }
    pop_matrix();
    {
        Vec cam = camera_ctrl_instance->pos;
        Vec d;
        for (j = 0; j < collider_count; j++) {
            f32 r = 50.0f + player_collider_radius_table[j];
            f32 len;
            d.x = cam.x - pts[j].x;
            d.y = 0.0f;
            d.z = cam.z - pts[j].z;
            len = vector_length(&d);
            if (!(len >= r)) {
                r -= len;
                if (best < r) {
                    best = r;
                }
            }
        }
    }
    {
        Vec a = { 0.0f, 19.8f, -5.0f };
        Vec b = { 0.0f, 12.93f, 55.42f };
        if (best > 40.42f) {
            best = 40.42f;
        }
        t = best / 40.42f;
        if (t > 0.0f) {
            a.y = FUSED_MUL_ADD(-6.869999f, t, 19.8f);
            a.z = -5.0f;
            b.y = 12.93f;
            b.z = FUSED_MUL_ADD(-40.42f, t, 55.42f);
        }
        cn = TCameraCtrl::get_nth_view_player_id(TCameraCtrl::get_camera_no());
        request_follow_camera_offsets(&a, &b, cn);
    }
}

#pragma fp_contract reset

void TBoss4Type1::init_appear_state() {
    state_timer = 75;
}

void TBoss4Type1::check_state_if_idle() {
    if (state_timer == 0) {
        check_state_transition();
    }
}

void TBoss4Type1::update_appear() {
    move_ratio = calc_wave_offset(1.0f - (f32)state_timer / 75.0f);
    Vec a = { 0.0f, 0.0f, -120.0f };
    Vec b = { 0.0f, 0.0f, -175.0f };
    set_pos_from_scaled_offset(&a, &b);
    if (--state_timer < 0) {
        set_state(BOSS4_TYPE1_STATE_WAITNEXT);
    }
}

void TBoss4Type1::update_flag800_state() {
    if (actorFlags & ACTOR_FLAG_DEAD) {
        send_state_to_target(BOSS4_TYPE1_STATE_WAITKILL);
        return;
    }
    send_move_stnd_pos();
}

void TBoss4Type1::init_movestndpos_state() {
    state_timer = move_frames;
}

void TBoss4Type1::update_state_transition() {
    if (state_timer == 0) {
        check_state_transition();
    }
}

void TBoss4Type1::update_move_stnd_pos() {
    move_ratio = calc_wave_offset(1.0f - (f32)state_timer / (f32)move_frames);
    {
        Vec a = boss4_type2_motion_vec_table[prev_slot];
        Vec b = boss4_type2_motion_vec_table[slot];
        set_pos_from_scaled_offset(&a, &b);
    }
    calc_scaled_field(calc_slot_angle(prev_slot, prev_turn), calc_slot_angle(slot, turn));
    play_persistent_sound(0x4003A80D, this, &position, 0, 0);
    if (--state_timer < 0) {
        prev_slot = slot;
        prev_turn = turn;
        set_state(BOSS4_TYPE1_STATE_WAITNEXT);
    }
}

void TBoss4Type1::init_dead_state() {
    state_timer = 75;
}

void TBoss4Type1::update_dead_idle() {}

void TBoss4Type1::tick_state_398_timer() {
    if (--state_timer < 0) {
        set_state(BOSS4_TYPE1_STATE_WAITKILL);
    }
}

void copy_vec2(void *dst, void *src) {
    f32 *src_f32 = (f32 *)src;
    f32 *dst_f32 = (f32 *)dst;
    dst_f32[0] = src_f32[0];
    dst_f32[1] = src_f32[1];
}

void TBoss4Type1::start_motion_for_index() {
    set_motion_index(boss4_type1_turn_motion_ids[turn]);
    uro_count = 0;
    copy_vec2(&boss4_type1_xz_offset_table[5], &boss4_type1_turn_xz_offsets[turn]);
    collider_count = 6;
    if (state == BOSS4_TYPE1_STATE_HAKILOOP) {
        state_timer = 300;
    } else {
        state_timer = 150;
    }
}

void TBoss4Type1::update_spawn_uro() {
    TBoss4ZakoSetData p;
    Vec *s;
    s32 t;
    s = &node_positions[turn][1];
    t = state_timer;
    if (t < 262 && (t & 0x1F) == 0 && uro_count < uro_limit) {
        copy_set_entry(&p.entry, &dark_falz_set_entry);
        if (owner->alloc_child_ids(&p.entry.enemy_index, &p.entry.id) != 0) {
            p.owner = owner;
            p.entry.room = 1;
            VecCopy(&p.entry.position, s);
            if (TBoss4Uro::create(&p) != NULL) {
                spawn_particle_effect(s, 125);
                play_sound_effect(0x4003A810, s, 0, 1);
                uro_count++;
            }
        }
    }
    owner->get_live_minion_count();
    if (state_timer == 262) {
        play_sound_effect(0x4003AD0F, s, 0, 1);
    }
    if (--state_timer < 0) {
        collider_count = 5;
        set_state(BOSS4_TYPE1_STATE_HAKIEND);
    }
}

void TBoss4Type1::tick_countdown_set_state7() {
    if (--state_timer < 0) {
        collider_count = 5;
        set_state(BOSS4_TYPE1_STATE_HAKIEND);
    }
}

void TBoss4Type1::set_motion_for_state() {
    set_motion_index(boss4_type2_state_motion_index_table[turn]);
    state_timer = 60;
}

void TBoss4Type1::update_state() {
    if (state_timer == 0) {
        if (turn == 1) {
            choose_next_attack();
            return;
        }
        send_move_stnd_pos();
    }
}

void TBoss4Type1::update_attack_countdown() {
    if (state_timer == 45) {
        play_sound_effect(0x4003AD11, &node_positions[turn][1], 0, 1);
    }
    if (--state_timer < 0) {
        set_state(BOSS4_TYPE1_STATE_WAITNEXT);
    }
}

void TBoss4Type1::init_child_and_set_timer() {
    TObjDFBeamCursor::create(this, &grid_target);
    state_timer = 75;
}

void TBoss4Type1::update_scale_state() {
    Vec target;
    s32 next_state;

    if (state_timer == 0) {
        if (random_ratio() < 0.5) {
            send_move_stnd_pos();
            return;
        }
        next_state = BOSS4_TYPE1_STATE_BEAM_L;
        if (state == BOSS4_TYPE1_STATE_BEAM_L) {
            next_state = BOSS4_TYPE1_STATE_BEAM_R;
        }
        pick_target_position(&target);
        set_map_position(&target);
        send_state_to_target(next_state);
    }
}

void TBoss4Type1::update_tech_charge() {
    s32 idx;
    Vec *ent;
    TParticleCtrl *particle;
    idx = state - BOSS4_TYPE1_STATE_BEAM_L;
    ent = &core_positions[idx];
    if (anim_frame > 17.0f) {
        if (parts[8] != 0) {
            TParticleCtrl::release(parts[8]);
            parts[8] = 0;
        }
    } else if (anim_frame >= 8.0f && parts[8] == 0) {
        if ((parts[8] = create_particle_emitter(ent, 247)) != 0) {
            parts[8]->set_flags(PARTICLE_FLAG_ANY_DISTANCE);
        }
    }
    if (anim_frame >= 8.0f && anim_frame <= 17.0f) {
        play_persistent_sound(0x4003B512, this, &position, 0, 1);
    }
    if (state_timer == 38) {
        if ((particle = spawn_particle_effect(ent, 253)) != 0) {
            particle->set_flags(PARTICLE_FLAG_ANY_DISTANCE);
        }
        play_sound_effect(0x4003A813, &position, 0, 1);
        if (idx == 0) {
            TBoss4Type2Params *params = (TBoss4Type2Params *)dispatch_shared_handler_a(54);
            TTecRaBarta::create(this, &grid_target, &grid_target, params->rabarta_level);
        } else {
            TBoss4Type2Params *params = (TBoss4Type2Params *)dispatch_shared_handler_a(54);
            TTecRaFoie::create(this, &grid_target, &grid_target, params->rafoie_level);
        }
        start_pad_rumble_all(0xC0, 15);
    }
    if (--state_timer < 0) {
        set_state(BOSS4_TYPE1_STATE_WAITNEXT);
    }
}

void TBoss4Type1::init_timer() {
    pick_tenchu_furu_spots_around(&position, 125.0f);
    state_timer = 150;
}

void TBoss4Type1::advance_tenchu() {
    if (state_timer == 0) {
        if (random_ratio() < 0.75f) {
            choose_next_attack();
            return;
        }
        send_move_stnd_pos();
    }
}

void TBoss4Type1::update_tenchu() {
    Vec *pos0;
    Vec *pos1;
    pos0 = &core_positions[0];
    pos1 = &core_positions[1];
    if (state_timer == 6) {
        spawn_tenchu_furu(this);
    } else if (state_timer == 1) {
        apply_tenchu_hits(this);
    }
    if (anim == 13) {
        f32 frame = anim_frame;
        if (frame > 28.0f) {
            if (parts[9] != 0) {
                TParticleCtrl::release(parts[9]);
                parts[9] = 0;
            }
            if (parts[11] != 0) {
                TParticleCtrl::release(parts[11]);
                parts[11] = 0;
            }
        } else if (frame >= 15.0f) {
            if (parts[9] == 0) {
                if ((parts[9] = create_particle_emitter(pos0, 322)) != 0) {
                    parts[9]->set_flags(PARTICLE_FLAG_ANY_DISTANCE);
                }
            }
            if (parts[11] == 0) {
                if ((parts[11] = create_particle_emitter(pos1, 322)) != 0) {
                    parts[11]->set_flags(PARTICLE_FLAG_ANY_DISTANCE);
                }
            }
        }
        if (parts[9] != 0) {
            parts[9]->set_position(pos0);
        }
        if (parts[11] != 0) {
            parts[11]->set_position(pos1);
        }
    }
    if (anim == 14) {
        f32 frame = anim_frame;
        if (frame > 10.0f) {
            if (parts[9] != 0) {
                TParticleCtrl::release(parts[9]);
                parts[9] = 0;
            }
            if (parts[10] != 0) {
                TParticleCtrl::release(parts[10]);
                parts[10] = 0;
            }
            if (parts[11] != 0) {
                TParticleCtrl::release(parts[11]);
                parts[11] = 0;
            }
            if (parts[12] != 0) {
                TParticleCtrl::release(parts[12]);
                parts[12] = 0;
            }
        } else if (frame >= 2.0f) {
            if (parts[9] == 0) {
                if ((parts[9] = create_particle_emitter(pos0, 314)) != 0) {
                    parts[9]->set_flags(PARTICLE_FLAG_ANY_DISTANCE);
                }
                play_sound_effect(0x40039717, &position, 0, 1);
            }
            if (parts[10] == 0) {
                if ((parts[10] = create_particle_emitter(pos0, 315)) != 0) {
                    parts[10]->set_flags(PARTICLE_FLAG_ANY_DISTANCE);
                }
            }
            if (parts[11] == 0) {
                if ((parts[11] = create_particle_emitter(pos1, 314)) != 0) {
                    parts[11]->set_flags(PARTICLE_FLAG_ANY_DISTANCE);
                }
            }
            if (parts[12] == 0) {
                if ((parts[12] = create_particle_emitter(pos1, 315)) != 0) {
                    parts[12]->set_flags(PARTICLE_FLAG_ANY_DISTANCE);
                }
            }
        }
        if (parts[9] != 0) {
            parts[9]->set_position(pos0);
        }
        if (parts[10] != 0) {
            parts[10]->set_position(pos0);
        }
        if (parts[11] != 0) {
            parts[11]->set_position(pos1);
        }
        if (parts[12] != 0) {
            parts[12]->set_position(pos1);
        }
    }
    if (--state_timer < 0) {
        set_state(BOSS4_TYPE1_STATE_WAITNEXT);
    }
}
