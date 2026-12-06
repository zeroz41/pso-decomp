
#include "pso/effect/particle/ParticleFactory.h"
#include "pso/boss/volopt/TObjVoloptCage.h"
#include "pso/effect/particle/TParticleCtrl.h"
#include "pso/boss/volopt/TBoss3Volopt.h"
#include <ginja/AngleLookup.h>
#include "pso/effect/TBreakUpMdl.h"
#include "pso/network/TLobby.h"
#include <ginja/TextureState.h>
#include "pso/player/TObjPlayer.h"
#include "pso/system/BmlResource.h"
#include <ginja/GinjaTextureMatrices.h>
#include "pso/system/vector.h"
#include "pso/boss/volopt/TBoss3VoloptP02.h"
#include <ginja/MatrixStack.h>
#include <ginja/ProjectedStripDraw.h>
#include <ginja/MatrixReflect.h>
#include "pso/system/SoundEffect.h"
#include "pso/player/PlayerCommands.h"
#include "pso/object/base/TObjCharaHelpers.h"
#include "pso/object/base/ActorCollision.h"
#include <stdlib.h>
#include "pso/boss/volopt/EnemyEffectHelpers.h"
#include <ginja/MatrixStack.h>
#include "pso/object/base/TObjBase.h"
#include "pso/player/PlayerSlots.h"
#include "pso/enemy/BattleParamTables.h"
#include "AngleUnits.h"
#include "pso/enemy/EnemyRtIndex.h"
#include "pso/object/base/AttackKind.h"

static const char *TObjVoloptCage_name = "TObjVoloptCage";

// clang-format off
static CollisionBody volopt_cage_collision_body[1] = {
    { { 0.0f, 18.0f, 0.0f }, 20.0f, 0.0f, COLLISION_SHAPE_SPHERE, COLLISION_BODY_ENABLED | COLLISION_BODY_LOW | COLLISION_BODY_ENEMY },
};
// clang-format on

BreakUpParamRow volopt_cage_breakup_params = {
    20, 0.06f, 1.5f, 0.9f, 0.12f, 0.55f, 0.5f,
};

player_stats *volopt_cage_combat_stats;
VoloptCageParams *volopt_cage_params;
static TBreakUpMdlData *volopt_cage_breakup_model;
static NJS_OBJECT *volopt_cage_model;
static NJS_TEXLIST *volopt_cage_textures;

s32 TObjPlayer::check_flag(s32 flag) {
    return (state_flags & flag) != 0;
}

s32 TObjPlayer::check_player_flag1() {
    return check_flag(1);
}

void obj_clear_flag30_20000(TObjBase *actor) {
    actor->clear_actor_flags(ACTOR_FLAG_ACTIONS_DISABLED);
}

void obj_set_flag_20000(TObjBase *actor) {
    actor->set_actor_flags(ACTOR_FLAG_ACTIONS_DISABLED);
}

void set_volopt_cage_flag() {
    boss3_volopt_cage_flag = 1;
}

TObjVoloptCage::TObjVoloptCage(TObjEnemy *boss, u16 target, u16 id, s32 group) : TObjEnemyCustom(boss) {
    TObjPlayer *player;
    m_name = TObjVoloptCage_name;
    targetId = target;
    player = get_player_by_client_id(targetId);
    if (player != NULL) {
        VecCopy(&position, &player->position);
    } else {
        queue_destruction();
        return;
    }
    init_collision_body_parts(this, volopt_cage_collision_body, 1);
    entity_id = id;
    set_index = group;
    set_entry = 0;
    room = boss->room;
    set_group = boss->set_group;
    register_by_id();
    set_param(RT_INDEX_VOL_OPT);
    position.y = -25.0f;
    recalc_combat_stats(volopt_cage_combat_stats, NULL, NULL, 1.0f, 1.0f);
    actorFlags |= ACTOR_FLAG_UNTARGETABLE | 0x8000;
    actorFlags &= ~(ACTOR_FLAG_HIT | ACTOR_FLAG_DEAD);
    next_action = VOLOPT_CAGE_MODE_RISE;
    mode = VOLOPT_CAGE_MODE_RISE;
    volopt_cage_textures = volopt_p02_resources->models[18].texlist;
    status = 0;
}

TObjVoloptCage::~TObjVoloptCage() {
    TObjPlayer *player = get_player_by_client_id(targetId);
    if (player != NULL && player->is_locally_controlled()) {
        if (player->check_player_flag1()) {
            send_release_hold(player);
        }
        obj_clear_flag30_20000(player);
    }
    clear_volopt_cage_flag();
    free_collision_body_parts(this);
}

void TObjVoloptCage::run_task() {
    if (check_demo_mode() == 1) {
        run_demo_task();
        return;
    }
    if (mode != VOLOPT_CAGE_MODE_RISE) {
        if (is_actor_dead()) {
            run_death_reaction();
        } else if (was_hit()) {
            run_hit_reaction();
        }
    }
    if (mode != next_action) {
        if ((s32)state != ENEMY_CUSTOM_STATE_LEAVE) {
            state = ENEMY_CUSTOM_STATE_LEAVE;
            update_state();
        }
        mode = next_action;
        state = ENEMY_CUSTOM_STATE_ENTER;
    }
    update_state();
    update_prev_position();
    copy_position();
    submit_cursor_candidate(this, -1);
}

void TObjVoloptCage::update_state() {
    switch (mode) {
    case VOLOPT_CAGE_MODE_RISE:
        update_rise();
        return;
    case VOLOPT_CAGE_MODE_CAPTURE:
        update_capture();
        return;
    case VOLOPT_CAGE_MODE_HIT:
        update_collision_state();
        return;
    case VOLOPT_CAGE_MODE_BREAKUP:
        update_breakup();
        return;
    }
}

void TObjVoloptCage::render() {
    if (update_object_view_visibility(400.0f, 40.0f) != 0) {
        set_texture_list(volopt_cage_textures);
        push_matrix();
        model_render_flags &= ~0x400;
        post_translate_matrix(&position.x);
        rotate_matrix_y(0, rotation.y);
        draw_chunk_object(volopt_cage_model);
        pop_matrix();
    }
}

void TObjVoloptCage::init_break_model() {
    volopt_cage_model = boss3_volopt_resources->models[18].model;
    volopt_cage_breakup_model = new TBreakUpMdlData(volopt_cage_model);
    volopt_cage_combat_stats = register_boss(38);
    volopt_cage_params = (VoloptCageParams *)dispatch_shared_handler_a(38);
}

void TObjVoloptCage::destroy() {
    delete volopt_cage_breakup_model;
    volopt_cage_breakup_model = NULL;
}

void TObjVoloptCage::update_rise() {
    switch (state) {
    case ENEMY_CUSTOM_STATE_ENTER:
        actorFlags |= ACTOR_FLAG_UNTARGETABLE;
        state = ENEMY_CUSTOM_STATE_RUN;
        play_sound_effect(0x4003A80A, &position, 10, 0);
        break;
    case ENEMY_CUSTOM_STATE_RUN:
        position.y += 5.0f;
        if (position.y >= 0.0f) {
            position.y = 0.0f;
            countdown = TBoss3VoloptP02::get_int_param(4) + 450;
            behavior_flags &= ~1;
            run_move_action();
        }
        break;
    case ENEMY_CUSTOM_STATE_LEAVE:
        actorFlags &= ~ACTOR_FLAG_UNTARGETABLE;
        break;
    }
}

void TObjVoloptCage::update_capture() {
    TObjPlayer *player;
    switch (state) {
    case ENEMY_CUSTOM_STATE_LEAVE:
        break;
    case ENEMY_CUSTOM_STATE_ENTER:
        player = get_player_by_client_id(targetId);
        if (player != NULL) {
            if (player->is_locally_controlled()) {
                send_6x2C_impose_hold(player, &position, -1, 0, 10.0f);
                obj_set_flag_20000(player);
            }
            set_volopt_cage_flag();
        }
        state = ENEMY_CUSTOM_STATE_RUN;
    case ENEMY_CUSTOM_STATE_RUN:
        if (--countdown <= 0) {
            set_actor_flags(ACTOR_FLAG_DEAD);
            run_death_reaction();
        }
        break;
    }
}

void TObjVoloptCage::update_collision_state() {
    s32 count;
    switch (state) {
    case ENEMY_CUSTOM_STATE_LEAVE:
        break;
    case ENEMY_CUSTOM_STATE_ENTER:
        actorFlags &= ~0x200000;
        timer = 30;
        state = ENEMY_CUSTOM_STATE_RUN;
    case ENEMY_CUSTOM_STATE_RUN:
        count = countdown;
        countdown = count - 1;
        this->check_object_collisions();
        if ((timer -= 1) <= 0) {
            actorFlags &= ~ACTOR_FLAG_HIT;
            referenceHp = hp;
            behavior_flags &= ~1;
            run_move_action();
        }
        break;
    default:
        break;
    }
}

void TObjVoloptCage::update_breakup() {
    Vec pos;
    s32 angle;
    switch (state) {
    case ENEMY_CUSTOM_STATE_LEAVE:
        break;
    case ENEMY_CUSTOM_STATE_ENTER:
        play_sound_effect(0x4001C112, &position, 0, 0);
        create_breakup_mdl(volopt_cage_breakup_model, &volopt_cage_breakup_params, volopt_cage_textures, &body_center,
                           rotation.y);
        create_breakup_mdl(volopt_cage_breakup_model, &volopt_cage_breakup_params, volopt_cage_textures, &body_center,
                           rotation.y);
        trigger_dell_biter_events(&body_center);
        timer = 12;
        disallow_rendering();
        state = ENEMY_CUSTOM_STATE_RUN;
        break;
    case ENEMY_CUSTOM_STATE_RUN:
        if (timer & 1) {
            angle = (s32)(DEGREES_TO_ANGLE * (360.0f * ((1.0f / 32768.0f) * (f32)rand())));
            pos.x = __fmadds(20.0f, cos_table_lookup(angle), body_center.x);
            pos.y = __fmadds(20.0f, (1.0f / 32768.0f) * (f32)rand(), body_center.y);
            pos.z = __fmadds(20.0f, sin_table_lookup(angle), body_center.z);
            spawn_particle_effect(&pos, 251);
        }
        if ((timer -= 1) <= 0) {
            queue_destruction();
        }
        break;
    }
}

void TObjVoloptCage::damage_caged_player() {
    DirectAttackPayload attack = { ATTACK_KIND_PHYSICAL, 0.0f };
    TObjPlayer *player;
    attack.power = TBoss3VoloptP02::get_int_param(2);
    player = get_player_by_client_id(targetId);
    if (player != NULL) {
        player->receive_direct_attack((TObjBase *)m_up, attack, NULL, -1, -1);
    }
    status = 15;
    set_actor_flags(ACTOR_FLAG_DEAD);
    run_death_reaction();
}
