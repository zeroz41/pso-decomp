#pragma defer_codegen off
#include "pso/enemy/flower/TObjEneRe2FlowerShared.h"
#include "pso/enemy/BattleParameters.h"
#include "pso/effect/particle/ParticleFactory.h"
#include <ginja/GinjaMaterialState.h>
#include "types.h"

struct NJS_OBJECT;
#include "pso/enemy/flower/TObjEneRe2Flower.h"
#include "pso/enemy/dd/TObjEneDD.h"
#include "pso/system/GameModeQueries.h"
#include "pso/player/TObjPlayer.h"
#include <ginja/TextureState.h>
#include "pso/effect/particle/TParticleCtrl.h"
#include "pso/render/NinjaUtil.h"
#include "pso/render/render_util.h"
#include "pso/render/model_render_state.h"
#include <ginja/MatrixStack.h>
#include <ginja/MatrixOps.h>
#include <ginja/MatrixTransforms.h>
#include <ginja/MatrixReflect.h>
#include <ginja/ChunkModelDraw.h>
#include <ginja/ChunkModelNodeCallback.h>
#include <ginja/MatrixStack.h>
#include "pso/system/vector.h"
#include "pso/system/SoundEffect.h"
#include <ginja/DebugFont.h>
#include "pso/boss/DragonAttackParams.h"
#include "pso/audio/SoundRequests.h"
#include "pso/enemy/EnemyStateEvent.h"

#pragma inline_depth(1)
#pragma auto_inline off
#pragma dont_inline off

// The Re2 flower's draw functions open the flower's translation unit: their
// literal pool (400.0, 25.0, 600.0) repeats values the Lappy
// pool before it already holds, so they are not part of the Lappy file.
extern const f32 re2_flower_node_point0_y;
extern const f32 re2_flower_node_point1_y;
extern const f32 re2_flower_draw_scale;
// The flower's movement parameters (TObjEneRe2Flower.cpp); its draw functions never reassign the pointer.
extern BattleMovementParams *const re2_flower_movement_params;

void TObjEneRe2Flower::render_demo() {
    GinjaTextureState *save8;
    GinjaTextureState *save14;
    if (update_object_view_visibility(400.0f, 25.0f) == 0) {
        return;
    }
    Vec v = re2_flower_demo_shadow_scale[0];
    draw_ground_shadow(&v, 0);
    if (!is_tower_variant() && is_rare_variant()) {
        save8 = texlist->textures[0].texture;
        save14 = texlist->textures[1].texture;
        texlist->textures[0].texture = texlist->textures[2].texture;
        texlist->textures[1].texture = texlist->textures[3].texture;
    }
    set_texture_list(texlist);
    push_matrix();
    post_translate_matrix(&position.x);
    rotate_matrix_y(0, rotation.y);
    TObjEneDD::enable_model_depth_write();
    toggle_particle_effect();
    set_alpha_ref_override(0);
    draw_chunk_object(model);
    restore_alpha_ref();
    end_effect_render();
    pop_matrix();
    if (!is_tower_variant() && is_rare_variant()) {
        texlist->textures[0].texture = save8;
        texlist->textures[1].texture = save14;
    }
}

void TObjEneRe2Flower::render() {
    s32 visible;
    GinjaTextureState *save8;
    GinjaTextureState *save14;
    if (check_demo_mode()) {
        render_demo();
        return;
    }
    if (mode == FLOWER_STATE_DESTROY) {
        return;
    }
    if (is_online()) {
        if (is_tower_variant()) {
            visible = classify_actor_view_detail(600.0f, 600.0f, 25.0f);
        } else {
            visible = classify_actor_view_detail(view_detail_near_depth, view_detail_far_depth, 25.0f);
        }
    } else if (update_object_view_visibility(400.0f, 25.0f) != 0) {
        visible = 1;
    } else {
        visible = 0;
    }
    if (visible != 0) {
        if (mode != FLOWER_STATE_DIE) {
            Vec v = re2_flower_shadow_scale[0];
            draw_ground_shadow(&v, 0);
        }
        update_secondary_light();
        if (!is_tower_variant() && is_rare_variant()) {
            save8 = texlist->textures[0].texture;
            save14 = texlist->textures[1].texture;
            texlist->textures[0].texture = texlist->textures[2].texture;
            texlist->textures[1].texture = texlist->textures[3].texture;
        }
        set_texture_list(texlist);
        push_matrix();
        post_translate_matrix(&position.x);
        rotate_matrix_y(0, base_yaw);
        saved_model_render_flags = model_render_flags;
        set_alpha_ref_override(0);
        TObjEneDD::enable_model_depth_write();
        translate_matrix(0, re2_flower_zero, draw_offset_y, re2_flower_zero);
        re2_flower_node_yaw = rotation.y - base_yaw;
        re2_flower_node_points = &node_points[0];
        node_points[0].x = re2_flower_zero;
        node_points[0].y = re2_flower_node_point0_y;
        node_points[0].z = re2_flower_zero;
        node_points[1].x = re2_flower_zero;
        node_points[1].y = re2_flower_node_point1_y;
        node_points[1].z = re2_flower_zero;
        scale_matrix(0, re2_flower_draw_scale, re2_flower_draw_scale, re2_flower_draw_scale);
        set_chunk_model_node_callback(update_effect_sequence);
        if (mode == FLOWER_STATE_SELF_DESTRUCT) {
            s32 c = (blink_level & 0xFF) << 16;
            re2_flower_node_index = -1;
            toggle_particle_effect();
            draw_with_alt_model(c);
            end_effect_render();
        } else {
            re2_flower_node_index = 0;
            toggle_particle_effect();
            if (flags & 8) {
                if (appear_fade.has_visible_opacity()) {
                    appear_fade.set_flags_and_apply_damage_color();
                    if (defer_render() == 0) {
                        draw();
                    }
                    appear_fade.clear_flag_and_notify();
                }
            } else if (visible == 1) {
                draw();
            } else {
                draw_motion_model();
            }
            end_effect_render();
        }
        set_chunk_model_node_callback(0);
        restore_alpha_ref();
        model_render_flags = saved_model_render_flags;
        pop_matrix();
        update_primary_light();
        if (!is_tower_variant() && is_rare_variant()) {
            texlist->textures[0].texture = save8;
            texlist->textures[1].texture = save14;
        }
        return;
    }
    node_points[0].x = position.x;
    node_points[0].y = re2_flower_node_point0_y + position.y;
    node_points[0].z = position.z;
    node_points[1].x = position.x;
    node_points[1].y = re2_flower_node_point1_y + position.y;
    node_points[1].z = position.z;
}

void update_effect_sequence(NJS_OBJECT *) {
    switch ((s32)re2_flower_node_index) {
    case 1:
        rotate_matrix_y(0, re2_flower_node_yaw);
        break;
    case 14:
        push_matrix();
        forward_split_screen_view_matrix();
        matrix_mult_vec_array(NULL, re2_flower_node_points, re2_flower_node_points, 2);
        pop_matrix();
        break;
    }
    re2_flower_node_index += 1;
}

void TObjEneRe2Flower::run_demo_task() {}

void TObjEneRe2Flower::notify_bomb_hit() {
    flags |= 0x2;
}

void TObjEneRe2Flower::state_self_destruct(s32 reason) {
    s32 step;
    Vec v;
    switch (reason) {
    case ENEMY_STATE_ENTER:
        requested_action = 1;
        clear_intangible();
        clear_child_flags();
        flags &= ~8;
        set_next_mode(FLOWER_STATE_SELF_DESTRUCT);
        if (!(flags & 4)) {
            flags |= 4;
            state_step = 0;
            target_angle = 0;
            state_timer = 1;
            blink_level = 0;
            hit_cooldown = 0;
        }
        break;
    case 1:
    case ENEMY_STATE_LEAVE:
        break;
    case ENEMY_STATE_DECIDE:
        if (state_step > 450) {
            actorFlags |= ACTOR_FLAG_DEAD;
            transition_enemy_state(FLOWER_STATE_DIE);
            VecCopy(&v, &position);
            v.y += re2_flower_five;
            spawn_particle_effect_with_flags(&v, 211, PARTICLE_FLAG_ANY_DISTANCE);
            {
                DragonAttackParams prm = re2_flower_tower_attack_params;
                prm.contact.recoil = prm.attack.power = re2_flower_movement_params->values.floats[0];
                if (is_tower_variant()) {
                    setup_attack_at_owner(this, &prm);
                } else {
                    setup_attack_at_owner(this, &enemy_dd_attack_param_block);
                }
            }
            play_sound_effect(remap_sound_for_variant(0x4003A311), &position, 0, 0);
        }
        break;
    case ENEMY_STATE_UPDATE:
        advance_animation();
        if (hit_cooldown > 0) {
            hit_cooldown--;
            if (hit_cooldown == 0) {
                clear_attack_receipts();
            }
        }
        if (TObjEneDD::check_v2_mode()) {
            state_step += 20;
        } else {
            state_step += 1;
        }
        if (state_step < 300) {
            step = 17;
            rotation.y += 0x400;
        } else if (state_step < 360) {
            step = 34;
            rotation.y += 0x800;
        } else if (state_step < 435) {
            step = 68;
            rotation.y += 0x1000;
        } else {
            step = 68;
        }
        if (state_step < 435) {
            if (state_timer == 0) {
                blink_level += step;
                if (blink_level > 0xFF) {
                    blink_level = 0xFF - (blink_level - 0xFF);
                    state_timer = 1;
                    play_sound_effect(remap_sound_for_variant(0x4003AD10), &position, 0, 0);
                }
            } else {
                blink_level -= step;
                if (blink_level < 0) {
                    blink_level = -blink_level;
                    state_timer = 0;
                }
            }
        } else {
            blink_level = 0xFF;
        }
        update_ground_contact();
        update_body_colliders();
        noop();
        break;
    }
}

void TObjEneRe2Flower::state_laugh(s32 reason) {
    switch (reason) {
    case ENEMY_STATE_ENTER:
        requested_action = 6;
        clear_intangible();
        clear_child_flags();
        flags &= ~8;
        set_next_mode(FLOWER_STATE_CHASE_TARGET);
        state_step = 0;
        play_sound_effect(remap_sound_for_variant(0x4003A315), &position, 0, 0);
        play_effect_if_v2(-0x200);
        return;
    case ENEMY_STATE_DECIDE:
        if (is_passing_frame(frame_count - re2_flower_one)) {
            transition_enemy_state(FLOWER_STATE_CHASE_TARGET);
        }
        update_ground_contact();
        update_body_colliders();
        return;
    case ENEMY_STATE_UPDATE:
        advance_animation();
        state_step++;
        noop();
        return;
    case ENEMY_STATE_LEAVE:
        flags &= ~2;
    case 1:
        return;
    }
}

// Flower constants that TObjEneRe2FlowerStates.cpp and TObjEneRe2Flower.cpp read too; they follow this unit's
// own literals in .sdata2.
__declspec(section ".sdata2") extern const f32 re2_flower_zero = 0.0f;
__declspec(section ".sdata2") extern const f32 re2_flower_node_point0_y = 2.0f;
__declspec(section ".sdata2") extern const f32 re2_flower_node_point1_y = 7.0f;
__declspec(section ".sdata2") extern const f32 re2_flower_draw_scale = 1.3f;
__declspec(section ".sdata2") extern const f32 re2_flower_five = 5.0f;
__declspec(section ".sdata2") extern const f32 re2_flower_one = 1.0f;
__declspec(section ".sdata2") extern const f32 re2_flower_ten = 10.0f;
