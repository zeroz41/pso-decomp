#include "types.h"
#include <ginja/GinjaMaterialState.h>
#include "pso/enemy/sorcerer/TObjEneRe4Bit.h"
#include "pso/enemy/sorcerer/TObjEneRe4Sorcerer.h"
#include "pso/enemy/TObjEnemy.h"
#include "pso/enemy/dd/TObjEneDD.h"
#include "pso/system/GameModeQueries.h"
#include "pso/object/base/TObjMotion.h"
#include <ginja/TextureState.h>
#include "pso/player/TObjPlayer.h"
#include "pso/object/base/ActorCollision.h"
#include "pso/object/base/TObjCharaHelpers.h"
#include "pso/effect/particle/TParticleCtrl.h"
#include "pso/boss/derolle/TObjBoss2Tunnel.h"
#include "pso/system/BmlResource.h"
#include "pso/system/NinjaTypes.h"
#include "pso/system/SoundEffect.h"
#include <ginja/MatrixOps.h>
#include <ginja/MatrixStack.h>
#include "pso/system/vector.h"
#include "pso/system/task/TMainTask.h"
#include <ginja/MatrixTransforms.h>
#include "pso/network/TLobby.h"
#include <ginja/MatrixReflect.h>
#include <ginja/MatrixStack.h>
#include <ginja/ChunkModelDraw.h>
#include "pso/render/model_render_state.h"
#include "pso/enemy/sorcerer/Re4BitData.h"
#include "pso/object/base/TObjBase.h"
#include "pso/enemy/BattleParamTables.h"
#include "pso/enemy/EnemyStateEvent.h"
#include "pso/enemy/EnemyRtIndex.h"

NJS_OBJECT *re4_bit_model;
NJS_TEXLIST *re4_bit_texture_list;
const char *re4_bit_name = re4_bit_class_name_string;

EnemyMoveParams re4_bit_init_params = { 225.0f, 0.0f, 0x600 };
CollisionBody re4_bit_model_node_desc = { { 0.0f, 0.0f, 0.0f },
                                          2.0f,
                                          0.0f,
                                          COLLISION_SHAPE_SPHERE,
                                          COLLISION_BODY_ENABLED | COLLISION_BODY_LOW | COLLISION_BODY_ENEMY };

__declspec(section ".data") player_stats *TObjEneRe4Bit_boss_handles[2];
__declspec(section ".data") AttackParams *TObjEneRe4Bit_attack_handles[2];
__declspec(section ".data") ActorParamBlock *TObjEneRe4Bit_resistance_handles[2];
__declspec(section ".data") void *TObjEneRe4Bit_behavior_params[2];

void TObjEneRe4Bit::apply_defense_stat_status(StatStatusReceipt *) {}

void TObjEneRe4Bit::apply_attack_stat_status(StatStatusReceipt *) {}

void TObjEneRe4Bit::clear_harmful_statuses() {}

void TObjEneRe4Bit::apply_shock_status() {}

void TObjEneRe4Bit::apply_movement_ailment(CollisionBody *) {}

void TObjEneRe4Bit::apply_confusion_status() {}

void TObjEneRe4Bit::apply_slow_status() {}

void TObjEneRe4Bit::apply_paralysis() {}

void TObjEneRe4Bit::apply_poison_status() {}

void TObjEneRe4Bit::load_resources() {
    s32 i;
    re4_bit_model = sorcerer_bml_resource->models[1].model;
    re4_bit_texture_list = sorcerer_bml_resource->models[0].texlist;
    for (i = 0; i < 2; i++) {
        TObjEneRe4Bit_boss_handles[i] = register_boss(re4_bit_base_param_ids[i]);
        TObjEneRe4Bit_attack_handles[i] = dispatch_shared_handler_b(re4_bit_attack_param_ids[i]);
        TObjEneRe4Bit_resistance_handles[i] = register_object(re4_bit_resistance_param_ids[i]);
        TObjEneRe4Bit_behavior_params[i] = dispatch_shared_handler_a(re4_bit_behavior_param_ids[i]);
    }
}

void TObjEneRe4Bit::free_resources() {}

TObjEneRe4Bit *TObjEneRe4Bit::create(TObjEneRe4Sorcerer *owner, Vec *anchor, s32 enabled, u16 id, s32 set_index) {
    return new TObjEneRe4Bit(tl_04, owner, anchor, enabled, id, set_index);
}

void TObjEneRe4Sorcerer::create_disabled(Vec *anchor, u16 id, s32 set_index) {
    TObjEneRe4Bit::create(this, anchor, 0, id, set_index);
}

void TObjEneRe4Sorcerer::create_enabled(Vec *anchor, u16 id, s32 set_index) {
    TObjEneRe4Bit::create(this, anchor, 1, id, set_index);
}

TObjEneRe4Bit::TObjEneRe4Bit(TObject *parent, TObjEneRe4Sorcerer *owner, Vec *anchor, s32 enabled, u16 id,
                             s32 set_index)
    : TObjEneDD_ST(parent) {
    m_name = re4_bit_name;
    init_common_from(owner);
    owner_id = ((TObjBase *)owner)->get_entity_id();
    entity_id = id;
    this->set_index = set_index;
    this->anchor = anchor;
    this->enabled = enabled;
    VecCopy(&position, anchor);
    init();
}

void TObjEneRe4Bit::init() {
    s32 i;

    init_position_vectors();
    model = re4_bit_model;
    texlist = re4_bit_texture_list;
    init_model(&re4_bit_model_node_desc, 1);
    i = enabled == 1 ? 0 : 1;
    reset_hp(TObjEneRe4Bit_boss_handles[i], TObjEneRe4Bit_attack_handles[i], TObjEneRe4Bit_resistance_handles[i]);
    add_dark_attribute();
    movementParameters = &re4_bit_init_params;
    if (enabled == 1) {
        initialize_enemy_state(RT_INDEX_BEE_R);
    } else {
        initialize_enemy_state(RT_INDEX_BEE_L);
    }
    wall_reach = 3.0f;
    behavior_flags = 0;
    texture_index = 3;
    technique_texture = 3;
    lift_height = 0.0f;
    fade.reset_obstruction_fade();
    homing_velocity.x = 0.0f;
    homing_velocity.y = 0.0f;
    homing_velocity.z = 0.0f;
    cast_state = 0;
    state_step = 0;
    pad_40c = 0;
    hide();
    call_vt_90_91();
    mode = RE4_BIT_MODE_INIT;
    dispatch_action(mode, ENEMY_STATE_ENTER);
}

TObjEneRe4Bit::~TObjEneRe4Bit() {
    free_collision_body_parts(this);
}

void TObjEneRe4Bit::run_task() {
    if (check_demo_mode()) {
        run_demo_task();
        return;
    }
    if (update_status_effects() == 1 || (behavior_flags & 0x2000) == 0) {
        update_action_state();
        clear_state_flags_when_done();
    } else {
        behavior_flags &= ~0x2000;
    }
    copy_pos();
    update_body_colliders();
    submit_default_cursor_candidate();
}

void TObjEneRe4Bit::refresh_target() {}

void TObjEneRe4Bit::run_death_reaction() {
    s16 m = mode;
    if (m != RE4_BIT_MODE_DEATH) {
        if (m == RE4_BIT_MODE_RAISE) {
            transition_enemy_state(RE4_BIT_MODE_DEATH);
            cast_state = 3;
            return;
        }
        transition_enemy_state(RE4_BIT_MODE_DEATH);
    }
}

void TObjEneRe4Bit::run_hit_reaction() {
    if (mode != RE4_BIT_MODE_DAMAGE) {
        if (behavior_flags & 0x1000) {
            clear_attack_receipts();
            return;
        }
        transition_enemy_state(RE4_BIT_MODE_DAMAGE);
    }
}

void TObjEneRe4Bit::run_miss_reaction() {}

void TObjEneRe4Bit::copy_pos() {
    VecCopy(&center, &body_center);
}

void TObjEneRe4Bit::update_body_colliders() {
    bodies->offset.y = body_center.y - position.y;
}

void TObjEneRe4Bit::update_position_flag() {
    Vec pos;

    VecCopy(&pos, &body_center);
    if (move_xz_on_ground(&pos) == 0) {
        behavior_flags &= ~0x800;
        return;
    }
    behavior_flags |= 0x800;
}

void TObjEneRe4Bit::update_homing_velocity() {
    Vec dir;
    f32 s;
    VecCopy(&dir, anchor);
    dir.y = dir.y + lift_height;
    subtract_vector(&dir, &body_center);
    s = 0.01f * normalize_vector_safe(&dir);
    homing_velocity.x = 0.9f * __fmadds(dir.x, s, homing_velocity.x);
    homing_velocity.y = 0.9f * __fmadds(dir.y, s, homing_velocity.y);
    homing_velocity.z = 0.9f * __fmadds(dir.z, s, homing_velocity.z);
    vec3_add_to(&body_center, &homing_velocity);
    position.x = body_center.x;
    position.z = body_center.z;
}

s32 TObjEneRe4Bit::can_cast() {
    s16 m;
    u8 result;
    m = mode;
    result = 0;
    if ((m != RE4_BIT_MODE_DAMAGE) && (m != RE4_BIT_MODE_DEATH)) {
        result = 1;
    }
    return result;
}

s32 TObjEneRe4Bit::get_state() {
    return cast_state;
}

Vec *TObjEneRe4Bit::get_spell_data() {
    return &body_center;
}

void TObjEneRe4Bit::reset_texture() {
    texture_index = 3;
}

void TObjEneRe4Bit::set_state_flag_and_mode(s32 kind) {
    behavior_flags |= 0x1;
    switch (kind) {
    case 0:
        technique_texture = 4;
        return;
    case 1:
        technique_texture = 5;
        return;
    case 2:
        technique_texture = 6;
        return;
    }
}

void TObjEneRe4Bit::set_attack_flag() {
    behavior_flags |= 0x2;
}

void TObjEneRe4Bit::hide() {
    behavior_flags &= ~0x100;
}

void TObjEneRe4Bit::vanish_with_sorcerer() {
    behavior_flags |= 0x10;
    if (!(behavior_flags & 0x4)) {
        set_hold_flags();
    }
}

void TObjEneRe4Bit::set_hold_flags() {
    behavior_flags |= 0x204;
    behavior_flags &= ~0x8;
    fade.reset_color();
}

void TObjEneRe4Bit::reappear_with_sorcerer() {
    behavior_flags &= ~0x10;
    if (!(behavior_flags & 0x408)) {
        set_state_flags();
    }
}

void TObjEneRe4Bit::set_state_flags() {
    behavior_flags &= ~0x4;
    behavior_flags |= 0x308;
    fade.reset_obstruction_fade();
}

void TObjEneRe4Bit::invoke_state_callbacks() {
    set_invulnerable();
    disable_body_collision();
}

void TObjEneRe4Bit::call_vt_90_91() {
    clear_invulnerable();
    enable_body_collision();
}

void TObjEneRe4Bit::set_flag3cc_bit2000() {
    behavior_flags |= 0x2000;
}

void TObjEneRe4Bit::reset_transform() {
    VecCopy(&body_center, anchor);
    homing_velocity.x = 0.0f;
    homing_velocity.y = 0.0f;
    homing_velocity.z = 0.0f;
    update_position_flag();
    transform_part_positions();
}

void TObjEneRe4Bit::clear_state_flags_when_done() {
    u32 flags = behavior_flags;
    if (flags & 0x4) {
        if (fade.decay_value_toward_floor() != 0) {
            behavior_flags &= ~0x4;
            behavior_flags &= ~0x200;
            behavior_flags &= ~0x100;
        }
    } else if ((flags & 0x8) && fade.advance_toward_max() != 0) {
        behavior_flags &= ~0x8;
        behavior_flags &= ~0x200;
    }
}

void TObjEneRe4Bit::dispatch_action(u32 state, s32 reason) {
    switch (state) {
    case RE4_BIT_MODE_INIT:
        handle_state_message(reason);
        return;
    case RE4_BIT_MODE_WAIT:
        handle_event(reason);
        return;
    case RE4_BIT_MODE_RAISE:
        update_raise_state(reason);
        return;
    case RE4_BIT_MODE_LOWER:
        update_lower_state(reason);
        return;
    case RE4_BIT_MODE_DAMAGE:
        update_damage_state(reason);
        return;
    case RE4_BIT_MODE_DEATH:
        update_death_state(reason);
    default:
        return;
    }
}

void TObjEneRe4Bit::handle_state_message(s32 msg) {
    switch (msg) {
    case ENEMY_STATE_UPDATE:
        return;
    case ENEMY_STATE_DECIDE:
        transition_enemy_state(RE4_BIT_MODE_WAIT);
        return;
    }
}

void TObjEneRe4Bit::handle_event(s32 mode) {
    u32 flags;

    switch (mode) {
    case ENEMY_STATE_ENTER:
        set_next_mode(RE4_BIT_MODE_WAIT);
        behavior_flags &= ~0x1000;
        break;
    case ENEMY_STATE_DECIDE:
        flags = behavior_flags;
        if (flags & 0x1) {
            behavior_flags = flags & ~0x1;
            transition_enemy_state(RE4_BIT_MODE_RAISE);
            break;
        }
        if (flags & 0x2) {
            behavior_flags = flags & ~0x2;
            transition_enemy_state(RE4_BIT_MODE_LOWER);
        }
        break;
    case ENEMY_STATE_LEAVE:
        break;
    case ENEMY_STATE_UPDATE:
        update_homing_velocity();
        update_position_flag();
        break;
    }
}

#pragma push
#pragma opt_common_subs off
#pragma opt_propagation off

void TObjEneRe4Bit::update_raise_state(s32 reason) {
    u32 flags;
    switch (reason) {
    case ENEMY_STATE_ENTER:
        this->set_next_mode(RE4_BIT_MODE_LOWER);
        this->behavior_flags |= 0x1000;
        this->state_step = RE4_BIT_RAISE_STEP_RISE;
        this->cast_state = 1;
        this->texture_index = this->technique_texture;
        return;
    case ENEMY_STATE_DECIDE:
        flags = this->behavior_flags;
        if (flags & 0x2) {
            this->behavior_flags = flags & ~0x2;
            this->transition_enemy_state(RE4_BIT_MODE_LOWER);
        }
        return;
    case ENEMY_STATE_UPDATE:
        switch (this->state_step) {
        case RE4_BIT_RAISE_STEP_HOLD:
            break;
        case RE4_BIT_RAISE_STEP_RISE:
            this->lift_height += 0.8f;
            if (this->lift_height > 20.0f) {
                this->lift_height = 20.0f;
                this->state_step = RE4_BIT_RAISE_STEP_HOLD;
                this->cast_state = 2;
            }
            this->rotation.y = this->rotation.y + 0x1800;
            break;
        }
        this->update_homing_velocity();
        this->update_position_flag();
        return;
    case ENEMY_STATE_LEAVE:
        this->cast_state = 0;
        break;
    }
}

#pragma pop

#pragma push
#pragma opt_common_subs off

void TObjEneRe4Bit::update_lower_state(s32 reason) {
    switch (reason) {
    case ENEMY_STATE_ENTER:
        this->set_next_mode(RE4_BIT_MODE_LOWER);
        this->behavior_flags &= ~0x1000;
        this->texture_index = 3;
        break;
    case ENEMY_STATE_DECIDE:
        if (this->lift_height <= 0.0f) {
            this->transition_enemy_state(RE4_BIT_MODE_WAIT);
            break;
        }
    case ENEMY_STATE_LEAVE:
        break;
    case ENEMY_STATE_UPDATE:
        this->lift_height -= 0.8f;
        if (this->lift_height < 0.0f) {
            this->lift_height = 0.0f;
        }
        this->rotation.y = this->rotation.y - 0x1800;
        this->update_homing_velocity();
        this->update_position_flag();
        break;
    }
}

#pragma pop

void TObjEneRe4Bit::update_damage_state(s32 reason) {
    switch (reason) {
    case ENEMY_STATE_ENTER:
        this->state_step = 0;
        return;
    case ENEMY_STATE_DECIDE:
        if (this->state_step > 15) {
            this->transition_enemy_state(RE4_BIT_MODE_WAIT);
        }
        return;
    case ENEMY_STATE_UPDATE:
        this->state_step = this->state_step + 1;
        VecCopy(&this->body_center, this->anchor);
        this->body_center.y = this->body_center.y + this->lift_height;
        this->body_center.x = this->body_center.x + calc_elapsed_scaled();
        this->body_center.z = this->body_center.z + calc_elapsed_scaled();
        this->update_ground_contact();
        return;
    case ENEMY_STATE_LEAVE:
        this->clear_attack_receipts();
        return;
    }
}

void TObjEneRe4Bit::update_death_state(s32 reason) {
    u32 flags;
    switch (reason) {
    case ENEMY_STATE_ENTER:
        this->state_step = 0;
        this->set_hold_flags();
        this->behavior_flags |= 0x400;
        play_sound_effect(this->remap_sound_for_area(0x4003A815), &this->position, 0, 0);
        break;
    case ENEMY_STATE_DECIDE:
        if (this->behavior_flags & 0x8) {
            play_sound_effect(this->remap_sound_for_area(0x4003AD16), &this->position, 0, 0);
            this->transition_enemy_state(RE4_BIT_MODE_WAIT);
        }
        break;
    case ENEMY_STATE_UPDATE:
        this->state_step = this->state_step + 1;
        if (this->state_step >= 900) {
            flags = this->behavior_flags;
            if (!(flags & 0x10)) {
                this->behavior_flags = flags & ~0x400;
                this->set_state_flags();
                return;
            }
        }
        break;
    case ENEMY_STATE_LEAVE:
        this->actorFlags &= ~ACTOR_FLAG_DEAD;
        this->hp = this->hpmax;
        this->reset_texture();
        this->lift_height = 0.0f;
        break;
    }
}

void TObjEneRe4Bit::render() {
    f32 range;
    GinjaTextureState *saved;
    s32 draw;
    NJS_TEXNAME *textures;
    if (check_demo_mode()) {
        render_demo();
        return;
    }
    if (is_online()) {
        range = view_detail_far_depth;
    } else {
        range = 400.0f;
    }
    if (!(behavior_flags & 0x100)) {
        return;
    }
    if (update_object_view_visibility(range, 20.0f) == 0) {
        return;
    }
    if (behavior_flags & 0x800) {
        Vec v = re4_bit_render_vec.scale;
        TObjEnemy::draw_ground_shadow(&v, 0);
    }
    update_secondary_light();
    textures = texlist->textures;
    saved = textures[3].texture;
    textures[3].texture = textures[texture_index].texture;
    set_texture_list(texlist);
    saved_model_render_flags = model_render_flags;
    TObjEneDD::enable_model_depth_write();
    toggle_particle_effect();
    draw = 1;
    if (behavior_flags & 0x200) {
        fade.set_flags_and_apply_damage_color();
        if (defer_render() != 0) {
            draw = 0;
        }
    }
    if (draw != 0) {
        push_matrix();
        post_translate_matrix(&position.x);
        translate_matrix(0, 0.0f, body_center.y - position.y, 0.0f);
        rotate_matrix_y(0, rotation.y);
        scale_matrix(0, 2.0f, 2.0f, 2.0f);
        draw_chunk_object(model);
        pop_matrix();
    }
    fade.clear_flag_and_notify();
    model_render_flags = saved_model_render_flags;
    end_effect_render();
    update_primary_light();
    texlist->textures[3].texture = saved;
}
