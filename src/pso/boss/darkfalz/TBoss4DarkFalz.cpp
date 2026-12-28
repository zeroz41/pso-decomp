#include "types.h"
#include "pso/boss/darkfalz/TBoss4Type2.h"
#include "pso/boss/darkfalz/TBoss4DarkFalz.h"
#include "pso/boss/darkfalz/ModelNodeTables.h"
#include "pso/render/StripBufferPair.h"
#include "pso/system/BmlAccessors.h"
#include "pso/render/NinjaUtil.h"
#include "pso/boss/volopt/TBoss3Volopt.h"
#include "pso/boss/darkfalz/TBoss4Uro.h"
#include "pso/ui/frontend/TAdSinglePlyChrSelectGC.h"
#include "pso/boss/darkfalz/TOBoss4Rock.h"
#include "pso/network/TLobby.h"
#define TOBJECT_OUT_OF_LINE_HELPERS
#include "pso/boss/darkfalz/TBoss4Fade.h"
#include "pso/player/TObjPlayerActions.h"
#include "pso/effect/particle/TParticleCtrl.h"
#include "pso/effect/particle/ParticleFactory.h"
#include "types.h"
#include "pso/boss/darkfalz/TBoss4DarkFalz.h"
#include "pso/object/ending/TObjOnlineEnding.h"
#include "pso/system/vector.h"
#include <ginja/GinjaDrawUtil.h>
#include "pso/system/BmlResource.h"
#include "pso/system/BmlResourceDescriptor.h"
#include "pso/object/base/TObjMotion.h"
#include "pso/player/TObjPlayer.h"
#include "pso/boss/darkfalz/TBoss4Type3.h"
#include "pso/boss/darkfalz/TObjDFHorming.h"
#include "pso/enemy/TObjEnemy.h"
#include <stddef.h>
#include "pso/enemy/BattleParameters.h"
#include "pso/network/TLobby.h"
#include "pso/ui/window/TWindowCtrl.h"
#include "pso/boss/darkfalz/TBoss4Type1.h"
#include "pso/boss/darkfalz/TBoss4Type2.h"
#include "pso/boss/darkfalz/TBoss4Uro.h"
#include "pso/ui/frontend/TAdSinglePlyChrSelectGC.h"
#include "pso/system/SoundEffect.h"
#include "pso/object/base/ActorCollision.h"
#include "pso/player/PlayerSlots.h"
#include <ginja/AngleLookup.h>
#include <stdlib.h>

#include "pso/system/task/TObject.h"
#include "pso/system/task/TMainTask.h"
#include "pso/boss/darkfalz/TBoss4Thanks.h"
#include "pso/enemy/dd/TObjEneDD.h"
#include <ginja/MatrixStack.h>
#include "pso/ui/TLevelSelect.h"
#include "pso/object/TObjControl.h"
#include "pso/camera/TCameraCtrl.h"
#include "pso/boss/darkfalz/TBoss4ZakoDraw.h"
#include "pso/network/protocol/subcmd_6x.h"
#include <ginja/MatrixOps.h>
#include <ginja/MatrixTransforms.h>
#include <ginja/MatrixVector.h>
#include "pso/network/client_id.h"
#include "pso/camera/CameraHelpers.h"
#include "pso/object/base/TObjAction.h"
#include "pso/boss/darkfalz/DarkFalzUtil.h"
#include "pso/object/base/TObjBase.h"
#include "pso/audio/SoundRequests.h"
#include "pso/enemy/TObjEnemyCustom.h"
#include "pso/ui/keyboard/SystemBootInit.h"
#include "pso/enemy/BattleParamTables.h"
#include "pso/audio/MusicControl.h"
#include "AngleUnits.h"
#include "pso/map/FloorArea.h"
#include "ArrayCount.h"
#include "pso/system/Difficulty.h"

const char *darkfalz_dat_model_names[] = {
    "df_event_tower.nj",
    "df_rikomiraju_body.nj",
    "df1_anzen.nj",
    "df1_s_body.nj",
    "df1_s_da_heada.nj",
    "df1_s_db_heada.nj",
    "df1_s_dc_heada.nj",
    "df1_s_dodai.nj",
    "df1_s_simobe.nj",
    "df1_s_waist.nj",
    "df2_s_body.nj",
    "df2_s_dodai1.nj",
    "df3_s_body.nj",
    "df3_s_wing.nj",
    "df3_sl_body.nj",
    "df3_sl_wing.nj",
    "fd_obj813_face.nj",
    "fd_obj813_flower01.nj",
    "rico_ring3_rico_ring.nj",
    NULL,
};

const char *darkfalz_dat_motion_names[] = {
    "beaml_df1_s_body.njm",
    "beaml_df1_s_root.njm",
    "beaml_df2_s_body.njm",
    "beaml_df2_s_dodai1.njm",
    "beamr_df1_s_body.njm",
    "beamr_df1_s_root.njm",
    "beamr_df2_s_body.njm",
    "beamr_df2_s_dodai1.njm",
    "damage_df1_s_body.njm",
    "damage_df1_s_da_heada.njm",
    "damage_df1_s_dodai.njm",
    "damage_df1_s_root.njm",
    "damage_df2_s_body.njm",
    "damage_df2_s_dodai1.njm",
    "damage_df3_s_body.njm",
    "damage_df3_s_wing.njm",
    "damage_df3_s1_wing.njm",
    "dead_df2_s_body.njm",
    "dead_df2_s_dodai1.njm",
    "dead_df3_s_body.njm",
    "dead1_df1_s_body.njm",
    "dead1_df1_s_da_heada.njm",
    "dead1_df1_s_root.njm",
    "df_rikomiraju_body.njm",
    "df1op_df1_s_body.njm",
    "df1op_df1_s_da_heada.njm",
    "df2op_df1_s_body.njm",
    "df2op_df1_s_da_heada.njm",
    "df2op_df2_s_body.njm",
    "df2op_df2_s_dodai1.njm",
    "df3_op_df2_s_body.njm",
    "df3_op_df2_s_dodai1.njm",
    "df3_op_df3_s_body.njm",
    "df3_op_df3_s_wing.njm",
    "df3_op_df3_s1_wing.njm",
    "df3dead_df_rikomiraju_body.njm",
    "df3dead_df3_s_body.njm",
    "dwntec_df3_s_body.njm",
    "fd_obj813_face.njm",
    "fd_obj813_flower01.njm",
    "haki_df1_s_da_heada.njm",
    "haki_df1_s_root.njm",
    "hakiin_df1_s_da_heada.njm",
    "hakiin_df1_s_root.njm",
    "hakiout_df1_s_da_heada.njm",
    "hakiout_df1_s_root.njm",
    "hoe_df1_s_body.njm",
    "hoe_df1_s_da_heada.njm",
    "hoe_df2_s_body.njm",
    "hoe_df2_s_dodai1.njm",
    "jisin_df2_s_body.njm",
    "jisin_df2_s_dodai1.njm",
    "jyousyou_df3_s_body.njm",
    "jyousyou_df3_s_wing.njm",
    "jyousyou_df3_s1_wing.njm",
    "kakou_df3_s_body.njm",
    "kakou_df3_s_wing.njm",
    "kakou_df3_s1_wing.njm",
    "laser_df3_s_body.njm",
    "laser_df3_s_wing.njm",
    "laser_df3_s1_wing.njm",
    "lhassya_df1_s_body.njm",
    "lhassya_df2_s_body.njm",
    "lhassya_df2_s_dodai1.njm",
    "lkiri_df3_s_body.njm",
    "lkiri_df3_s_wing.njm",
    "lkiri_df3_s1_wing.njm",
    "ltame_df1_s_body.njm",
    "ltame_df2_s_body.njm",
    "rico_ring3_rico_ring.njm",
    "ricoult1_df_rikomiraju_body.njm",
    "ricoult2_df_rikomiraju_body.njm",
    "rkiri_df3_s_body.njm",
    "rkiri_df3_s_wing.njm",
    "rkiri_df3_s1_wing.njm",
    "uptec_df3_s_body.njm",
    "wait_df1_s_body.njm",
    "wait_df1_s_da_heada.njm",
    "wait_df1_s_dodai.njm",
    "wait_df1_s_root.njm",
    "wait_df1_s_waist.njm",
    "wait_df2_s_body.njm",
    "wait_df2_s_dodai1.njm",
    "wait_df3_s_body.njm",
    "wait_df3_s_wing.njm",
    "wait_df3_s1_wing.njm",
    "wing_df2_s_body.njm",
    "wing_df2_s_dodai1.njm",
    "wing_wing_root.njm",
    "yubi_df3_s_body.njm",
    NULL,
};

BmlResourceDescriptor darkfalz_dat_resource_descriptor = {
    "darkfalz_dat.bml", darkfalz_dat_model_names, darkfalz_dat_motion_names, 19, 90,
};

const char *TBoss4DarkFalz::name = "TBoss4DarkFalz";

// Read-only start positions (.rodata) of the two functions that copy them. Declared const, the visible
// definition lets CodeWarrior hoist the copy above the stmw in both users, so they are placed explicitly.
__declspec(section ".rodata") Vec dark_falz_player_ring_center_origin = { 0.0f, 10.0f, 0.0f };
__declspec(section ".rodata") Vec dark_falz_player_ring_center = { 10000.0f, 10.0f, 0.0f };

Vec dark_falz_zako_ring_origin_vec = { 0.0f, -13.0f, 0.0f };

DarkFalzPushZone dark_falz_push_zone_table[3] = {
    { { -10000.0f, 0.0f, 0.0f }, 750.0f, { -10000.0f, 0.0f, 200.0f }, 50.0f },
    { { 0.0f, 0.0f, 0.0f }, 750.0f, { 0.0f, 0.0f, 0.0f }, 50.0f },
    { { 10000.0f, 0.0f, 0.0f }, 750.0f, { 10000.0f, 0.0f, 0.0f }, 200.0f },
};

EnemyPlacement dark_falz_set_entry;

BmlResource *darkfalz_dat_resource;
TBoss4Type1 *TBoss4DarkFalz::type1_instance;
TBoss4Type2 *TBoss4DarkFalz::type2_instance;
TBoss4Type3 *TBoss4DarkFalz::type3_instance;
s32 dark_falz_form_index;
s32 boss4_type2_rafoie_level;
s32 boss4_type2_rabarta_level;
TBoss4DarkFalz *dark_falz_controller_instance;

BmlResource *TBoss4DarkFalz::get_dat_resource() {
    return darkfalz_dat_resource;
}

s32 TBoss4DarkFalz::get_phase() {
    return state_index;
}

TObjEnemy *TBoss4DarkFalz::create(EnemyPlacement *set_data) {
    return new TBoss4DarkFalz(new TObjControl(tl_04), set_data);
}

void TBoss4DarkFalz::load_resources() {
    BmlResource *resource = new BmlResource(5, &darkfalz_dat_resource_descriptor, 0, 0, NULL);
    darkfalz_dat_resource = resource;
    if (resource != NULL) {
        init_uro_link();
        load_online_ending_resource();
    }
}

void TBoss4DarkFalz::cleanup_global() {
    free_global_instance();
    release_uro_link();
    delete darkfalz_dat_resource;
    darkfalz_dat_resource = NULL;
}

void handle_6x19_dark_falz_actions(game_subcommand *subcommand) {
    G_DarkFalzActions_6x19 *cmd = static_cast<G_DarkFalzActions_6x19 *>(subcommand);
    TBoss4DarkFalz *boss;
    s32 arg;
    cmd->bswap();
    boss = (TBoss4DarkFalz *)get_enemy_entity(cmd->entity_id);
    if (boss == NULL) {
        return;
    }
    if (cmd->state != -1 && cmd->state >= 0 && cmd->state < TBoss4DarkFalz::STATE_COUNT &&
        cmd->state != boss->get_phase()) {
        boss->change_state(cmd->state);
    }
    arg = cmd->form_action;
    if (arg == -1) {
        return;
    }
    switch (boss->get_phase()) {
    case TBoss4DarkFalz::STATE_APP_TYPE1:
    case TBoss4DarkFalz::STATE_TYPE1:
        if (TBoss4DarkFalz::type1_instance != NULL) {
            TBoss4DarkFalz::type1_instance->apply_packed_state(arg);
        }
        break;
    case TBoss4DarkFalz::STATE_APP_TYPE2:
    case TBoss4DarkFalz::STATE_TYPE2:
    case TBoss4DarkFalz::STATE_DIE_TYPE2:
        if (TBoss4DarkFalz::type2_instance != NULL) {
            TBoss4DarkFalz::type2_instance->apply_packed_state(arg);
        }
        break;
    case TBoss4DarkFalz::STATE_DEMO_WARP3:
    case TBoss4DarkFalz::STATE_TYPE3:
    case TBoss4DarkFalz::STATE_DIE_TYPE3:
        if (TBoss4DarkFalz::type3_instance != NULL) {
            TBoss4DarkFalz::type3_instance->apply_packed_state(arg);
        }
        break;
    }
}

TBoss4DarkFalz::TBoss4DarkFalz(TObject *parent, EnemyPlacement *set_data) : TObjEnemy(parent) {
    m_name = name;
    reset_child_ids();
    if (set_data->child_count != 512) {
        return;
    }
    dark_falz_controller_instance = this;
    apply_set_data(set_data);
    dark_falz_set_entry = *set_data;
    dark_falz_set_entry.child_count = 0;
    clear_lobby_object_state();
    VecCopy(&prev_position, VecCopy(&home_position, VecCopy(&center, &position)));
    VecCopy(&body_center, &position);
    velocity.x = velocity.y = velocity.z = 0.0f;
    target = 0;
    if (game_difficulty_selection == DIFFICULTY_NORMAL) {
        bind_enemy_combat_stats(get_battle_stats_params(55), get_battle_attack_params(55),
                                get_battle_resistance_params(55));
    } else {
        bind_enemy_combat_stats(get_battle_stats_params(56), get_battle_attack_params(56),
                                get_battle_resistance_params(56));
    }
    register_entity_by_id();
    actorFlags |= ACTOR_FLAG_HIDDEN;
    update_visible_flag();
    active_player_count = count_active_players();
    type1_instance = 0;
    type2_instance = 0;
    type3_instance = 0;
    intro_tower = NULL;
    fade = create_boss4_fade();
    minions_spawned = 0;
    minions_lost = 0;
    create_boss4_zako_draw(this);
    init_music_sequencer(MUSIC_PROGRAM_DARK);
    dark_falz_form_index = 0;
    roar_timer = 0;
    boss4_type2_rafoie_level = ((TBoss4Type2Params *)get_battle_movement_params(54))->rafoie_level;
    if (boss4_type2_rafoie_level < 0 || boss4_type2_rafoie_level > 14) {
        boss4_type2_rafoie_level = 0;
    }
    boss4_type2_rabarta_level = ((TBoss4Type2Params *)get_battle_movement_params(54))->rabarta_level;
    if (boss4_type2_rabarta_level < 0 || boss4_type2_rabarta_level > 14) {
        boss4_type2_rabarta_level = 0;
    }
    push_players_out_of_zone(0);
    state_index = -1;
    change_state(STATE_WAIT_CASKET);
}

TBoss4DarkFalz::~TBoss4DarkFalz() {
    TBoss4Fade *object;
    switch (state_index) {
    case STATE_GET_RING:
    case STATE_DIE_TYPE3:
    case STATE_OL_ENDING:
        this->send_entity_set_flags();
        break;
    }
    end_player_camera_pans();
    restore_player_cameras();
    if (!is_online_or_split_screen()) {
        stop_audio_streams();
    }
    object = fade;
    if (object != NULL) {
        object->queue_destruction();
        fade = NULL;
    }
    if (type1_instance != NULL) {
        type1_instance->queue_destruction();
        type1_instance = NULL;
    }
    if (type2_instance != NULL) {
        type2_instance->queue_destruction();
        type2_instance = NULL;
    }
    if (type3_instance != NULL) {
        type3_instance->queue_destruction();
        type3_instance = NULL;
    }
    dark_falz_controller_instance = 0;
}

void TBoss4DarkFalz::run_death_reaction() {}

void TBoss4DarkFalz::run_task() {
    if ((state_index != STATE_EDITOR) && check_demo_mode()) {
        change_state(STATE_EDITOR);
    }
    if (TObjEneDD::query_teammate_state() == 0) {
        update_visible_flag();
        if (not_floor_leader == 0) {
            run_state_leader_update();
        }
        run_state_update();
        update_roar_sound_timer();
    }
}

void TBoss4DarkFalz::render() {}

void TBoss4DarkFalz::update_roar_sound_timer() {
    s32 state = this->state_index;
    s32 timer;
    if (state >= STATE_DIE_TYPE2 || state < STATE_ZAKO) {
        return;
    }
    {
        timer = this->roar_timer - 1;
        this->roar_timer = timer;
        if (timer < 0) {
            if (((1.0f / 32768.0f) * (f32)rand()) < 0.5f) {
                play_sound_effect(0x3A300, 0, 0, 0);
            } else {
                play_sound_effect(0x3A801, 0, 0, 0);
            }
            {
                f32 r = (1.0f / 32768.0f) * (f32)rand();
                this->roar_timer = (s32)__fmadds(300.0f, r, 300.0f);
            }
        }
    }
}

void TBoss4DarkFalz::freeze_all_players() {
    s32 i;
    TObjPlayer *p;
    TWindowCtrl::suppress_all_slots();
    for (i = 0; i < registered_player_count; i++) {
        p = TObjPlayer::get_player_data(i);
        if (p != 0) {
            p->start_freeze();
        }
    }
}

void TBoss4DarkFalz::end_player_camera_pans() {
    s32 i;
    TObjPlayer *p;
    TWindowCtrl::unsuppress_all_slots();
    for (i = 0; i < registered_player_count; i++) {
        p = TObjPlayer::get_player_data(i);
        if (p != 0) {
            p->end_camera_pan();
        }
    }
    release_all_players_control_lock();
}

void TBoss4DarkFalz::place_players_for_demo() {
    Vec base = dark_falz_player_ring_center_origin;
    s32 rate = calc_rate_from_field();
    s32 ang = rate / 2;
    s32 i;
    TObjPlayer *p;
    for (i = 0; i < registered_player_count; i++) {
        p = TObjPlayer::get_player_data(i);
        if (p != NULL && p->get_area() == AREA_DARK_FALZ) {
            Vec v = base;
            v.x = __fmadds(12.5f, sin_table_lookup(ang), v.x);
            v.z = __fmadds(12.5f, cos_table_lookup(ang), v.z);
            p->set_position_from(&v);
            p->save_previous_position();
            p->get_rotation()->y = ANGLE_DEGREES(180);
            p->refresh_equipment_slot();
            if (p->is_locally_controlled()) {
                reset_cameras_to_actor(p, 0);
            }
            ang += rate;
        }
    }
}

void TBoss4DarkFalz::place_players_on_ring() {
    Vec base = dark_falz_player_ring_center;
    s32 rate = calc_rate_from_field();
    s32 ang = 0;
    s32 i;
    TObjPlayer *p;
    for (i = 0; i < registered_player_count; i++) {
        p = TObjPlayer::get_player_data(i);
        if (p != NULL && p->get_area() == AREA_DARK_FALZ) {
            Vec v = base;
            v.x = __fmadds(250.0f, sin_table_lookup(ang), v.x);
            v.z = __fmadds(250.0f, cos_table_lookup(ang), v.z);
            p->set_position_from(&v);
            p->save_previous_position();
            p->get_rotation()->y = ang + ANGLE_DEGREES(180);
            p->refresh_equipment_slot();
            if (p->is_locally_controlled()) {
                reset_cameras_to_actor(p, 0);
            }
            ang += rate;
        }
    }
}

void TBoss4DarkFalz::refresh_player_equipment() {
    s32 i;
    TObjPlayer *p;
    for (i = 0; i < registered_player_count; i++) {
        p = TObjPlayer::get_player_data(i);
        if (p != 0) {
            if (p->get_area() == AREA_DARK_FALZ) {
                p->refresh_equipment_slot();
            }
        }
    }
}

void TBoss4DarkFalz::set_fade(s32 color, f32 alpha) {
    if (fade != NULL && !(alpha <= 0.0f)) {
        if (alpha > 1.0f) {
            alpha = 1.0f;
        }
        fade->set_fade(color, alpha);
    }
}

void TBoss4DarkFalz::handle_defeat() {
    TObjPlayer *p;

    spawn_defeat_effects();
    if (is_split_screen()) {
        distribute_experience();
    } else {
        p = get_player_by_client_id((u16)local_client_id);
        if (p != 0) {
            Vec save = body_center;
            VecCopy(&body_center, &p->body_center);
            distribute_experience();
            VecCopy(&body_center, &save);
        }
    }
    {
        EnemyStateRecord record;
        record.flags = 0x800;
        send_6x0A_enemy_state(&record);
        exchange_object_state(&record, 0);
        apply_enemy_state(&record);
    }
    send_entity_set_flags();
    queue_destruction();
}

void TBoss4DarkFalz::spawn_defeat_effects() {
    Vec v;
    TObjPlayer *p;
    s32 i;
    f32 k;
    if (is_boss4_thanks_ready()) {
        play_sound_effect(0x40033231, 0, 0, 0);
        k = 12.5f;
        for (i = 0; i < registered_player_count; i++) {
            p = TObjPlayer::get_player_data(i);
            if (p != 0 && p->get_area() == AREA_DARK_FALZ) {
                VecCopy(&v, &p->position);
                v.y += k;
                spawn_particle_effect(&v, 40);
            }
        }
    }
}

void TBoss4DarkFalz::spawn_zako_rings() {
    TBoss4ZakoSetData p;
    f32 r;
    f32 dr;
    s32 j;
    s32 n;
    s32 ang;
    s32 step;
    s32 i;
    p.owner = this;
    r = 28.571428f;
    dr = 57.142857f;
    p.entry = dark_falz_set_entry;
    p.entry.room = 1;
    if (game_difficulty_selection == DIFFICULTY_ULTIMATE) {
        r *= 1.25f;
        dr *= 1.25f;
    }
    for (j = 0; j < 4; j++) {
        n = (j * 2 + 1) * 5;
        ang = 0;
        step = ANGLE_DEGREES(360) / n;
        for (i = 0; i < n; i++) {
            if (alloc_child_ids(&p.entry.enemy_index, &p.entry.id) == 0) {
                return;
            }
            VecCopy(&p.entry.position, &dark_falz_zako_ring_origin_vec);
            p.entry.position.x = __fmadds(r, sin_table_lookup(ang), p.entry.position.x);
            p.entry.position.z = __fmadds(r, cos_table_lookup(ang), p.entry.position.z);
            TBoss4Zako::create(&p);
            ang += step;
        }
        r += dr;
    }
}

s32 TBoss4DarkFalz::is_timer_expired() {
    s32 losses_per_player;

    losses_per_player = get_battle_movement_params(53)->values.integers[0];
    if ((losses_per_player < 1) || (losses_per_player > 19)) {
        losses_per_player = 2;
    }
    if (this->minions_lost >= (losses_per_player * this->active_player_count)) {
        return 1;
    }
    return 0;
}

s32 TBoss4DarkFalz::calc_rate_from_field() {
    s32 count = active_player_count;
    if (count > 0) {
        return ANGLE_DEGREES(360) / count;
    }
    return 0;
}

void TBoss4DarkFalz::update_visible_flag() {
    if (is_local_client_floor_leader()) {
        this->not_floor_leader = FALSE;
        return;
    }
    this->not_floor_leader = TRUE;
}

void TBoss4DarkFalz::change_state(s32 state) {
    if (state < 0 || state >= ARRAY_COUNT(dark_falz_state_table)) {
        return;
    }
    if (state_index != -1) {
        TBoss4DarkFalzHandler action = dark_falz_state_table[state_index].leave;
        if (action != 0) {
            (this->*action)();
        }
    }
    state_index = state;
    TBoss4DarkFalzHandler action = dark_falz_state_table[state_index].enter;
    if (action != 0) {
        (this->*action)();
    }
}

void TBoss4DarkFalz::send_action_packet(s32 arg) {
    G_DarkFalzActions_6x19 cmd;
    cmd.init();
    cmd.entity_id = entity_id;
    cmd.state = arg;
    cmd.form_action = -1;
    cmd.send();
}

void TBoss4DarkFalz::send_code_25_4(s32 arg) {
    G_DarkFalzActions_6x19 cmd;
    cmd.init();
    cmd.entity_id = entity_id;
    cmd.state = -1;
    cmd.form_action = arg;
    cmd.send();
}

void TBoss4DarkFalz::run_state_leader_update() {
    TBoss4DarkFalzHandler action = dark_falz_state_table[state_index].update_leader;
    if (action != 0) {
        (this->*action)();
    }
}

void TBoss4DarkFalz::run_state_update() {
    TBoss4DarkFalzHandler action = dark_falz_state_table[state_index].update;
    if (action != 0) {
        (this->*action)();
    }
}

s32 TBoss4DarkFalz::force_action_stub() {
    return 0;
}

int TBoss4DarkFalz::is_online_or_split_screen() {
    return (get_main_phase() == MAIN_PHASE_ONLINE) || is_split_screen();
}

s32 TBoss4DarkFalz::count_active_players() {
    s32 count = 0;
    s32 i;
    for (i = 0; i < registered_player_count; i++) {
        if (TObjPlayer::get_player_data(i) != 0) {
            count++;
        }
    }
    if (count == 0 || count > 4) {
        return 1;
    }
    return count;
}

void TBoss4DarkFalz::reset_child_ids() {
    this->next_child_index = 1;
}

s32 TBoss4DarkFalz::alloc_child_ids(s16 *set_index_out, u16 *entity_id_out) {
    s32 n = next_child_index;
    if ((n < 1) || (n > 510)) {
        return 0;
    }
    if (n > 509) {
        return 0;
    }
    *set_index_out = set_index + n;
    *entity_id_out = entity_id + next_child_index;
    next_child_index += 1;
    return 1;
}

u16 TBoss4Type3::pick_random_target_player() {
    u16 buf[4];
    s32 n = 0;
    s32 i;
    TObjPlayer *p;
    for (i = 0; i < registered_player_count; i++) {
        p = TObjPlayer::get_player_data(i);
        if (p != NULL && is_player_in_boss_area(p->get_entity_id())) {
            buf[n++] = p->get_entity_id();
            if (n >= 4) {
                break;
            }
        }
    }
    if (n == 0) {
        return 0xFFFF;
    }
    return buf[(s32)(((f32)n - 0.01f) * ((1.0f / 32768.0f) * (f32)rand()))];
}

s32 TBoss4DarkFalz::is_active() {
    int active;

    active = 0;
    if (get_instance() != NULL) {
        if (get_instance()->get_state() != TBoss4Type1::STATE_DEAD) {
            if (get_instance()->get_state() != TBoss4Type1::STATE_WAITKILL) {
                active = 1;
            }
        }
    }
    return (u8)active;
}

s32 TBoss4DarkFalz::is_state_ready() {
    int ready;

    ready = 0;
    if (get_type2_instance() != NULL) {
        if (get_type2_instance()->get_phase() != TBoss4Type2::ACTION_DEAD) {
            if (get_type2_instance()->get_phase() != TBoss4Type2::ACTION_WAITKILL) {
                ready = 1;
            }
        }
    }
    return (u8)ready;
}

s32 TObjDFHorming::is_boss_active() {
    int active;

    active = 0;
    if (TBoss4DarkFalz::get_type3_instance() != NULL) {
        if (TBoss4DarkFalz::get_type3_instance()->get_action_state() != TBoss4Type3::STATE_DEAD) {
            if (TBoss4DarkFalz::get_type3_instance()->get_action_state() != TBoss4Type3::STATE_WAITKILL) {
                active = 1;
            }
        }
    }
    return (u8)active;
}

void TBoss4DarkFalz::push_players_out_of_zone(s32 zone) {
    Vec v;
    DarkFalzPushZone *entered = &dark_falz_push_zone_table[zone];
    Vec *landing;
    s32 i;
    TObjPlayer *player;
    s32 j;
    CollisionBody *body;
    DarkFalzPushZone *other;
    f32 radius;
    f32 spread;
    f32 other_radius;
    radius = dark_falz_push_zone_table[zone].radius;
    spread = dark_falz_push_zone_table[zone].spread;
    landing = &dark_falz_push_zone_table[zone].landing;
    for (i = registered_player_count + registered_enemy_count; i < entity_table_count; i++) {
        player = TObjPlayer::get_player_data(i);
        if (player == NULL)
            continue;
        body = player->bodies;
        if (body == NULL || !(body->flags & COLLISION_BODY_INTERACT))
            continue;
        if (xyz_distance(&entered->center, &player->position) <= radius)
            continue;
        for (j = 0; j < ARRAY_COUNT(dark_falz_push_zone_table); j++) {
            other = &dark_falz_push_zone_table[j];
            other_radius = dark_falz_push_zone_table[j].radius;
            if (j != zone && !(xyz_distance(&player->position, &other->center) > other_radius)) {
                VecCopy(&v, &player->position);
                subtract_vector(&v, &other->center);
                v.y = 0.0f;
                if (vector_length(&v) <= 0.01f) {
                    v.x = 0.0f;
                    v.z = 1.0f;
                } else {
                    normalize_vector(&v);
                }
                break;
            }
        }
        if (j != ARRAY_COUNT(dark_falz_push_zone_table)) {
            v.x *= spread;
            v.z *= spread;
            v.y = 7.5f;
            vec3_add_to(&v, landing);
            VecCopy(&player->position, &v);
            refresh_collision_body_centers(player);
        }
    }
}

void ModelNodeTables::init(const ModelNodeSpec *specs, s32 spec_count) {
    BmlResource *h = TBoss4DarkFalz::get_dat_resource();
    s32 i;
    const ModelNodeSpec *r;
    NJS_OBJECT *t;
    s32 j;
    if (h == 0 || specs == NULL || spec_count < 1) {
        return;
    }
    count = spec_count;
    items = NULL;
    items = new StripBufferPair *[count];
    scroll_u = 0;
    scroll_v = 0;
    for (j = 0; j < count; j++) {
        items[j] = 0;
    }
    for (i = 0; i < count; i++) {
        r = &specs[i];
        t = find_model_node(get_bml_model(h, r->model), r->node);
        items[i] = new StripBufferPair(t, r->texture_filter);
    }
}

void ModelNodeTables::destroy() {
    s32 i;
    for (i = 0; i < count; i++) {
        if (items[i] != 0) {
            delete items[i];
            items[i] = 0;
        }
    }
    delete[] items;
    items = 0;
}

void ModelNodeTables::scroll_strips() {
    s32 i;
    scroll_u += 8;
    for (i = 0; i < count; i++) {
        if (items[i] != 0) {
            items[i]->scroll_uvs(scroll_u, scroll_v);
        }
    }
}

s32 TBoss4DarkFalz::has_instance() {
    return (u8)(dark_falz_controller_instance != 0);
}

int is_boss_phase_reached() {
    s32 phase;

    if (dark_falz_controller_instance == 0) {
        return 0;
    }
    phase = dark_falz_controller_instance->get_phase();
    if (game_difficulty_selection == DIFFICULTY_NORMAL) {
        return (phase >= TBoss4DarkFalz::STATE_DIE_TYPE2) ? 1 : 0;
    }
    return (phase >= TBoss4DarkFalz::STATE_DIE_TYPE3) ? 1 : 0;
}
