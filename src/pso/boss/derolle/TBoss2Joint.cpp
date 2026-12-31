#include "types.h"
#include "pso/object/base/ActorFlags.h"
#include "pso/boss/derolle/TBoss2BreakParts_Base.h"
#include "pso/boss/derolle/TBoss2Joint.h"
#include "pso/boss/derolle/TBoss2DeRolLe.h"
#include "pso/boss/TBoss2LaserTracePtcl.h"
#include "pso/effect/particle/TParticleCtrl.h"
#include "pso/enemy/dd/TObjEneDD.h"
#include "pso/player/TObjPlayer.h"
#include "pso/object/base/ActorCollision.h"
#include "pso/system/NinjaTypes.h"
#include "pso/system/vector.h"
#include "pso/network/TLobby.h"
#include "pso/ui/hud/TRaderMapCore.h"
#include "pso/enemy/BattleParamTables.h"
#include "pso/enemy/EnemyStateEvent.h"
#include "pso/enemy/EnemyRtIndex.h"

// The colour a flash fades back to (update_flash_color reads r, g and b).
static const NJS_ARGB joint_base_color = { 1.0f, 1.0f, 1.0f, 1.0f };
// The colours start_flash fades from, by TBoss2Joint::flash_id.
static const NJS_ARGB joint_flash_colors[TBoss2Joint::FLASH_COUNT] = {
    { 1.0f, 0.0f, 1.0f, 1.0f },
    { 1.0f, 0.0f, 1.0f, 0.0f },
};
const char *TBoss2Joint::name = "TBoss2Joint";
static const u32 joint_white_rgb = 0x00FFFFFF;

s32 TBoss2Joint::stats_param_ids[2] = { 16, 16 };
s32 TBoss2Joint::attack_param_ids[2] = { 15, 15 };
s32 TBoss2Joint::resistance_param_ids[2] = { 16, 16 };
EnemyMoveParams TBoss2Joint::movement = { 225.0f, 0.0f, 0x600 };
CollisionBody TBoss2Joint::body = { { 0.0f, 0.0f, 0.0f }, 50.0f, 0.0f, 0, 0x8003 };

void TBoss2Joint::clear_harmful_statuses() {}

void TBoss2Joint::apply_shock_status() {}

void TBoss2Joint::apply_movement_ailment(CollisionBody *) {}

void TBoss2Joint::apply_confusion_status() {}

void TBoss2Joint::apply_slow_status() {}

void TBoss2Joint::apply_paralysis() {}

void TBoss2Joint::apply_poison_status() {}

TBoss2Joint::TBoss2Joint(TObject *parent, u16 entity_id, s32 set_index, const Vec *anchor, s16 *body_material,
                         ChunkColor *rim_material)
    : TObjEneDD(parent) {
    m_name = name;
    init_common_from(static_cast<TObjBase *>(parent));
    this->entity_id = entity_id;
    this->set_index = set_index;
    this->anchor = anchor;
    this->body_material = body_material;
    this->rim_material = rim_material;
    initialize_enemy_state(RT_INDEX_DE_ROL_LE);
    init_params();
}

void TBoss2Joint::init_params() {
    init_position_vectors();
    model = NULL;
    texlist = 0;
    init_model(&TBoss2Joint::body, 1);
    reset_hp(get_battle_stats_params(stats_param_ids[0]), get_battle_attack_params(attack_param_ids[0]),
             get_battle_resistance_params(resistance_param_ids[0]));
    hp = 20000;
    hpmax = 20000;
    add_altered_beast_attribute();
    movementParameters = &TBoss2Joint::movement;
    referenceHp = hpmax;
    wall_reach = 3.0f;
    clear_intangible();
    mode = 0;
    dispatch_action(mode, ENEMY_STATE_ENTER);
    joint_flags = 0;
    shell_hp = TBoss2DeRolLe::get_shell_max_hp();
    color = 0xFFFFFFFF;
    pad_3a4 = 1.0f;
    flash = 0.0f;
    flash_color = *(NJS_ARGB *)joint_flash_colors;
}

TBoss2Joint::~TBoss2Joint() {
    free_collision_body_parts();
}

void TBoss2Joint::run_task() {
    if (!check_demo_mode()) {
        VecCopy(&position, anchor);
        update_status_effects();
        if (!has_action_state_changed()) {
            dispatch_action(mode, ENEMY_STATE_DECIDE);
        }
        dispatch_action(mode, ENEMY_STATE_UPDATE);
        save_mode();
        update_flash_color();
        update_position_history();
        update_body_colliders();
        submit_default_cursor_candidate();
        add_radar_scaled_marker(&position, RADAR_ENEMY_COLOR, 1, 1, 1.2f);
    }
}

void TBoss2Joint::refresh_target() {}

void TBoss2Joint::run_death_reaction() {
    actorFlags &= ~ACTOR_FLAG_DEAD;
}

void TBoss2Joint::run_hit_reaction() {
    s32 damage = hpmax - hp;
    if (!(joint_flags & SHELL_BROKEN)) {
        start_flash(FLASH_HIT);
        shell_hp -= damage;
        if (shell_hp <= 0) {
            shell_hp = 0;
            break_shell();
        }
    } else {
        TBoss2DeRolLe::spawn_offset_particle(&position, 15.0f, 12.0f);
        ((TBoss2DeRolLe *)m_up)->apply_hp_damage_with_sound(damage, attacker_id);
    }
    hp = hpmax;
    clear_attack_receipts();
}

void TBoss2Joint::run_miss_reaction() {}

void TBoss2Joint::update_position_history() {
    VecCopy(&body_center, &position);
    VecCopy(&center, &body_center);
}

void TBoss2Joint::update_body_colliders() {
    if (position.y < boss2_water_level - 50.0f) {
        TObjEneDD::disable_body_collision();
        bodies->flags &= ~(COLLISION_BODY_LOW | COLLISION_BODY_HIGH);
    } else {
        TObjEneDD::enable_body_collision();
        if (position.y >= 30.0f) {
            set_colliders_contact_high();
        } else {
            set_colliders_contact_low();
        }
    }
    transform_part_positions();
}

void TBoss2Joint::enable_body_collision() {
    if (bodies->flags & (COLLISION_BODY_LOW | COLLISION_BODY_HIGH)) {
        TObjEneDD::enable_body_collision();
        return;
    }
    TObjEneDD::disable_body_collision();
}

// Breaks the shell: marks it broken, reloads the broken stats and throws the breakup pieces.
void TBoss2Joint::break_shell() {
    joint_flags |= SHELL_BROKEN;
    reload_stats_keep_hp_tp(get_battle_stats_params(stats_param_ids[1]), get_battle_attack_params(attack_param_ids[1]),
                            get_battle_resistance_params(resistance_param_ids[1]));
    hp = 20000;
    hpmax = 20000;
    new TBoss2BreakParts_Shell(this, &position);
}

void TBoss2Joint::start_flash(s32 kind) {
    flash = 1.0f;
    flash_color = joint_flash_colors[kind];
}

void TBoss2Joint::update_flash_color() {
    f32 t;
    if (joint_flags & SHELL_BROKEN) {
        pad_3a4 = 0.0f;
        color = 0;
        return;
    }
    color = 0xFF000000;
    t = flash;
    if (t > 0.0f) {
        f32 a = 255.0f * t;
        f32 b = 255.0f * (1.0f - t);
        color |= ((u32)__fmadds(joint_base_color.r, b, flash_color.r * a) << 16) & 0xFF0000;
        color |= ((u32)__fmadds(joint_base_color.g, b, flash_color.g * a) << 8) & 0xFF00;
        color |= (u8)(u32)__fmadds(joint_base_color.b, b, flash_color.b * a);
        flash -= 0.05f;
        if (flash < 0.0f) {
            flash = 0.0f;
        }
    } else {
        color |= joint_white_rgb;
    }
}

void TBoss2Joint::start_pad_flash() {
    start_flash(FLASH_PAD);
}

// Writes color into the segment's materials; a broken shell draws with its alpha.
void TBoss2Joint::apply_flash_color() {
    u32 c;
    s16 *mat;
    u32 low_mask = ~0xFF000000;
    if (joint_flags & SHELL_BROKEN) {
        c = color;
        mat = body_material;
        ((ChunkColor *)mat)->word = chunk_color_word(((((c >> 16) & low_mask) | ((c << 16) & 0xFF000000)) & ~0xFF0000) |
                                                     ((c << 16) & 0xFF0000));
        ((u16 *)mat)[BODY_STRIP_HEAD] |= NJD_FST_UA;
        mat[BODY_MATERIAL_HEAD] = NJD_FBS_SA | NJD_FBD_ISA | NJD_CM_DAS;
        rim_material->word =
            chunk_color_word((chunk_color_word(rim_material->word) & ~0xFF00) | ((color >> 16) & 0xFF00));
        return;
    }
    c = color;
    mat = body_material;
    ((ChunkColor *)mat)->word =
        chunk_color_word(((((c >> 16) & low_mask) | ((c << 16) & 0xFF000000)) & ~0xFF0000) | ((c << 16) & 0xFF0000));
    ((u16 *)mat)[BODY_STRIP_HEAD] &= ~NJD_FST_UA;
    mat[BODY_MATERIAL_HEAD] = NJD_FBS_SA | NJD_FBD_ISA | NJD_CM_DAS;
    rim_material->word |= chunk_color_word(0xFF00);
}

void TBoss2Joint::dispatch_action(u32 state, s32 reason) {
    switch (state) {
    case 0:
        handle_state_0(reason);
        break;
    }
}

void TBoss2Joint::handle_state_0(s32 reason) {}

void TBoss2Joint::render() {}
