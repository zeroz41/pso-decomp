#include "types.h"
#include "pso/enemy/dd/TObjEneDD_ST.h"
#include "pso/enemy/TObjEnemy.h"
#include <ginja/ChunkModelNodeCallback.h>
#include "pso/object/base/TObjMotion.h"
#include "pso/system/BmlResource.h"
#include "pso/system/NinjaTypes.h"
#include "pso/object/base/TMotionModel.h"
#include <ginja/ChunkModelDraw.h>
#include "pso/render/render_util.h"
#include <ginja/ModelDrawContext.h>
#include <ginja/ProjectedStripDraw.h>
#include <ginja/DebugFont.h>
#include <ginja/AngleLookup.h>
#include "pso/system/memory.h"
#include "pso/enemy/berura/TObjEneRe7Berura.h"
#include "pso/player/TObjPlayer.h"
#include "pso/render/ScreenSpriteDraw.h"
#include "pso/system/data/pso_date.h"
#include "pso/render/GinjaMotionDraw.h"

Mtx34 *anim_model_matrix_array;
Mtx34 *player_joint_matrix_write_ptr;
void *motion_blend_buffer;
NodeFlagEntry *node_flag_cursor;
const char *TObjMotion::class_name = "TObjMotion";

TObjMotionAction *TObjMotion::get_anim_entry(int action) {
    return action_table + action;
}

int TObjMotion::test_motion_flags(s32 flags) {
    return (motion_flags & flags) != 0;
}

void TObjMotion::set_motion_interpolation_flag() {
    current_motion->inp_fn |= 0x80;
}

void TMotionModel::stop() {
    state = MOTION_MODEL_STATE_STOPPED;
}

NJS_OBJECT *TDrawableModel::get_model() {
    return model;
}

NJS_MOTION *TMotionModel::get_motion() {
    return motion;
}

f32 TMotionModel::get_frame() {
    return frame;
}

// Inline: the weak copy follows its first caller here; the vtable it brings is the one TPlyPhotonChair uses.
inline TDrawableModel::~TDrawableModel() {}

TMotionModel::~TMotionModel() {}

TObjMotion::TObjMotion(TObject *parent) : TObjCollidable(parent) {
    m_name = class_name;
    reset_motion_fields();
    action_table = NULL;
    current_motion = NULL;
    motion_list = NULL;
    joint_matrices = NULL;
    extra = 0;
}

TObjMotion::~TObjMotion() {}

void TObjMotion::reset_motion_fields() {
    motion_flags = 0;
    action_flags = 0;
    current_action = 0;
    requested_action = 0;
    previous_action = 0;
    frame_count = 0.0f;
    play_speed = 0.0f;
    frame = 0.0f;
    blend_speed = 0.2f;
    override_speed = 0.0f;
    override_blend_speed = 0.0f;
    blend.motion[0] = NULL;
    blend.motion[1] = NULL;
    blend.frame[0] = 0.0f;
    blend.frame[1] = 0.0f;
    next_play_mode = 0;
    play_mode = 0;
}

void TObjMotion::advance_animation() {
    f32 last;
    if (motion_flags & MOTION_PAUSED) {
        return;
    }
    frame += play_speed;
    last = frame_count - 1.0f;
    motion_flags &= ~(MOTION_CHAINED | MOTION_ENDED | MOTION_BLEND_DONE | MOTION_STARTED_BLEND);
    if (requested_action != current_action) {
        if (frame >= frame_count) {
            frame -= play_speed;
        }
        change_action(requested_action);
    }
    switch (play_mode) {
    case MOTION_MODE_LOOP:
        if (frame >= frame_count) {
            frame -= frame_count;
            if (test_motion_flags(MOTION_OVERRIDE_SPEED)) {
                play_speed = override_speed;
            }
        }
        break;
    case MOTION_MODE_CHAIN:
        if (frame >= last) {
            if (get_action_motion(action_table[requested_action].next) == NULL) {
                frame -= frame_count;
            } else {
                requested_action = action_table[requested_action].next;
                change_action(requested_action);
                motion_flags |= MOTION_CHAINED;
            }
        }
        break;
    case MOTION_MODE_ONCE:
        if (frame >= last) {
            play_mode = MOTION_MODE_STOPPED;
            frame -= play_speed;
            play_speed = 0.0f;
            motion_flags |= MOTION_HELD | MOTION_ENDED;
        }
        break;
    case MOTION_MODE_BLEND:
        if (frame >= 1.0f) {
            frame = 0.0f;
            if (test_motion_flags(MOTION_OVERRIDE_SPEED)) {
                clear_motion_flags(MOTION_OVERRIDE_SPEED);
                play_speed = override_speed;
            } else {
                play_speed = action_table[requested_action].speed;
            }
            play_mode = next_play_mode;
            motion_flags &= ~MOTION_BLENDING;
            motion_flags |= MOTION_BLEND_DONE;
        }
        break;
    case MOTION_MODE_STOPPED:
        frame -= play_speed;
        break;
    }
}

void TObjMotion::set_animation(s16 action) {
    TObjMotionAction *entry;

    requested_action = action;
    current_action = requested_action;
    set_action_motion(requested_action);
    entry = get_anim_entry(requested_action);
    play_speed = entry->speed;
    play_mode = entry->mode;
    frame_count = current_motion->nbFrame;
    frame = 0.0f;
    motion_flags = motion_flags & ~MOTION_BLENDING;
    action_flags = entry->flags;
    blend.motion[0] = current_motion;
    blend.frame[0] = 0.0f;
    blend.motion[1] = current_motion;
    blend.frame[1] = 0.0f;
    previous_action = requested_action;
    if (action_flags & ACTION_INTERPOLATE) {
        set_motion_interpolation_flag();
    }
}

void TObjMotion::init_motion(TObjMotionAction *actions, BmlMotionEntry *motions, s16 action) {
    set_action_table(actions);
    set_motion_list(motions);
    set_animation(action);
}

void TObjMotion::change_action(s16 action) {
    TObjMotionAction *entry = action_table + action;

    motion_flags &= ~MOTION_HELD;
    action_flags = entry->flags;
    if ((motion_flags & MOTION_NO_BLEND) || (motion_flags & MOTION_KEEP_FRAME) || (action_flags & ACTION_NO_BLEND_IN) ||
        (action_table[current_action].flags & ACTION_NO_BLEND_OUT)) {
        motion_flags &= ~MOTION_BLENDING;
        set_action_motion(action);
        if (test_motion_flags(MOTION_OVERRIDE_SPEED)) {
            clear_motion_flags(MOTION_OVERRIDE_SPEED);
            play_speed = override_speed;
        } else {
            play_speed = entry->speed;
        }
        play_mode = entry->mode;
        frame_count = current_motion->nbFrame;
        if (action_flags & ACTION_INTERPOLATE) {
            set_motion_interpolation_flag();
        }
        if (motion_flags & MOTION_KEEP_FRAME) {
            motion_flags &= ~MOTION_KEEP_FRAME;
            frame = blend.frame[0];
            {
                f32 fr = frame;
                f32 n = frame_count;
                if (1.0f + fr >= n) {
                    frame = fr - n;
                }
            }
        } else {
            frame = 0.0f;
        }
    } else {
        if (frame >= frame_count - 1.0f) {
            frame = frame - 1.0f;
        }
        play_mode = MOTION_MODE_BLEND;
        motion_flags |= MOTION_BLENDING | MOTION_STARTED_BLEND;
        blend.motion[0] = current_motion;
        blend.frame[0] = frame;
        previous_action = current_action;
        set_action_motion(action);
        blend.motion[1] = current_motion;
        blend.frame[1] = 0.0f;
        next_play_mode = entry->mode;
        frame = 0.0f;
        frame_count = current_motion->nbFrame;
        if (test_motion_flags(MOTION_OVERRIDE_BLEND_SPEED)) {
            clear_motion_flags(MOTION_OVERRIDE_BLEND_SPEED);
            play_speed = override_blend_speed;
        } else {
            play_speed = blend_speed;
        }
        if (action_flags & ACTION_INTERPOLATE) {
            set_motion_interpolation_flag();
        }
    }
    current_action = action;
}

void TObjMotion::draw_ginja_motion_model() {
    set_motion_packed_rotation();
    setup_actor_draw_lighting();
    if (motion_flags & MOTION_BLENDING) {
        draw_ginja_motion_link(model, &blend, frame);
    } else {
        set_model_node_callback(model_node_callback);
        draw_ginja_motion(model, current_motion, frame);
        set_model_node_callback(0);
    }
    set_default_alpha_blend();
    restore_actor_draw_lighting(m_name);
    clear_motion_packed_rotation();
}

void TObjMotion::draw() {
    set_motion_packed_rotation();
    setup_actor_draw_lighting();
    if (motion_flags & MOTION_BLENDING) {
        draw_model_blend_motion(model, &blend, frame);
    } else {
        set_chunk_model_node_callback(chunk_model_node_callback);
        draw_model_motion(model, current_motion, frame);
        set_chunk_model_node_callback(0);
    }
    set_default_alpha_blend();
    restore_actor_draw_lighting(m_name);
    clear_motion_packed_rotation();
}

void TObjEnemy::draw_motion_model() {
    set_motion_packed_rotation();
    if (motion_flags & MOTION_BLENDING) {
        draw_model_blend_motion(model, &blend, frame);
    } else {
        set_chunk_model_node_callback(chunk_model_node_callback);
        draw_model_motion(model, current_motion, frame);
        set_chunk_model_node_callback(0);
    }
    set_default_alpha_blend();
    clear_motion_packed_rotation();
}

void TObjMotion::draw_saving_joints_checked() {
    u32 flags;
    Mtx34 *matrices;

    matrices = joint_matrices;
    if (matrices != NULL) {
        player_joint_matrix_write_ptr = matrices;
        set_chunk_model_node_callback(save_joint_matrix_callback);
        flags = motion_flags;
        if ((flags & MOTION_BLENDING) && !(flags & MOTION_DRAW_UNBLENDED)) {
            draw_model_blend_motion(model, &blend, frame);
        } else {
            draw_model_motion(model, current_motion, frame);
        }
        set_chunk_model_node_callback(0);
        set_default_alpha_blend();
    }
}

void TObjMotion::draw_saving_joints() {
    u32 flags;
    player_joint_matrix_write_ptr = joint_matrices;
    set_chunk_model_node_callback(save_joint_matrix_callback);
    flags = motion_flags;
    if ((flags & MOTION_BLENDING) && !(flags & MOTION_DRAW_UNBLENDED)) {
        draw_model_blend_motion(model, &blend, frame);
    } else {
        draw_model_motion(model, current_motion, frame);
    }
    set_chunk_model_node_callback(0);
    set_default_alpha_blend();
}

void save_joint_matrix_callback(NJS_OBJECT *) {
    get_current_matrix(player_joint_matrix_write_ptr);
    player_joint_matrix_write_ptr++;
}

int TObjMotion::is_passing_frame(f32 at_frame) {
    u32 flags = motion_flags;
    if (!((flags & MOTION_BLENDING) && !(flags & MOTION_NO_BLEND)) && requested_action == current_action &&
        at_frame < frame && frame <= at_frame + play_speed)
        return 1;
    return 0;
}

f32 TObjEneDD_ST::get_motion_frame() {
    if (motion_flags & MOTION_BLENDING) {
        return 0.0f;
    }
    return get_frame();
}

s32 TObjEnemy::calc_joint_matrices(f32 at_frame) {
    if (current_motion == NULL || model == NULL) {
        return 0;
    }
    set_motion_packed_rotation();
    player_joint_matrix_write_ptr = anim_model_matrix_array;
    set_chunk_model_node_callback(save_joint_matrix_callback);
    draw_motion(model, current_motion, at_frame);
    set_chunk_model_node_callback(0);
    clear_motion_packed_rotation();
    return 1;
}

s32 TObjPlayer::calc_joint_matrices(NJS_MOTION *with, f32 at_frame, Mtx34 *matrices) {
    if (with == NULL || model == NULL) {
        return 0;
    }
    set_motion_packed_rotation();
    player_joint_matrix_write_ptr = matrices;
    set_chunk_model_node_callback(save_joint_matrix_callback);
    draw_motion(model, with, at_frame);
    set_chunk_model_node_callback(0);
    clear_motion_packed_rotation();
    return 1;
}

void make_node_flag_table(NJS_OBJECT *object, NodeFlagEntry *table) {
    node_flag_cursor = table;
    write_node_flags(object);
    node_flag_cursor++;
    node_flag_cursor->object = NULL;
}

void write_node_flags(NJS_OBJECT *object) {
    NJS_CNK_MODEL *model;
    NJS_OBJECT *child;
    NJS_OBJECT *sibling;

    node_flag_cursor->object = object;
    node_flag_cursor->flags = 0;
    if (!(object->evalflags & NJD_EVAL_UNIT_POS)) {
        node_flag_cursor->flags |= NODE_HAS_POS;
    }
    if (!(object->evalflags & NJD_EVAL_UNIT_ANG)) {
        node_flag_cursor->flags |= NODE_HAS_ANG;
    }
    if (!(object->evalflags & NJD_EVAL_UNIT_SCL)) {
        node_flag_cursor->flags |= NODE_HAS_SCL;
    }
    model = object->chunk_model;
    if (model != NULL) {
        node_flag_cursor->flags |= NODE_HAS_MODEL;
        if (model->vertex_list != NULL) {
            node_flag_cursor->flags |= NODE_HAS_VERTICES;
        }
        if (model->polygon_list != NULL) {
            node_flag_cursor->flags |= NODE_HAS_POLYGONS;
        }
    }
    child = object->child;
    if (child != NULL) {
        node_flag_cursor->flags |= NODE_HAS_CHILD;
        node_flag_cursor++;
        write_node_flags(child);
    }
    sibling = object->sibling;
    if (sibling != NULL) {
        node_flag_cursor->flags |= NODE_HAS_SIBLING;
        node_flag_cursor++;
        write_node_flags(sibling);
    }
}

NJS_MOTION *TObjMotion::get_action_motion(s16 action) {
    return (NJS_MOTION *)motion_list[action_table[action].motion].motion;
}

void TObjMotion::set_action_motion(s32 action) {
    current_motion = (NJS_MOTION *)motion_list[action_table[action].motion].motion;
}

f32 TObjMotion::get_action_frame_count(s16 action) {
    return (f32)motion_list[action_table[action].motion].motion->nbFrame;
}

s32 TObjMotion::is_anim_finished() {
    u32 flags = motion_flags;
    if ((!(flags & MOTION_BLENDING) || (flags & MOTION_NO_BLEND)) && requested_action == current_action) {
        return 1;
    }
    return 0;
}

f32 TObjMotion::get_root_motion_step(f32 *dx, f32 *dz) {
    f32 t;
    f32 dv;
    f32 t2;
    f32 span;
    f32 d;
    f32 end;
    f32 start;
    NJS_MDATA2 *root;
    NJS_MKEY_F *k;
    s32 n;
    s32 i;
    root = (NJS_MDATA2 *)current_motion->mdata;
    t = frame;
    i = 0;
    k = (NJS_MKEY_F *)root->p[0];
    n = root->nb[0] - 1;
    for (; i < n; i++) {
        if (k[1].keyframe > (s32)t) {
            break;
        }
        k++;
    }
    if (i >= n) {
        *dx = 0.0f;
        *dz = 0.0f;
        return 0.0f;
    }
    t2 = t + play_speed;
    span = (f32)(k[1].keyframe - k->keyframe);
    dv = k[1].key[2] - k->key[2];
    t = frame;
    start = k->key[2] + (dv * (t - (f32)k->keyframe)) / span;
    for (; i < n; i++) {
        if (k[1].keyframe >= (s32)t2) {
            break;
        }
        k++;
    }
    if (i >= n) {
        end = k->key[2];
    } else {
        span = (f32)(k[1].keyframe - k->keyframe);
        dv = k[1].key[2] - k->key[2];
        end = k->key[2] + (dv * (t2 - (f32)k->keyframe)) / span;
    }
    d = end - start;
    *dx = d * sin_table_lookup(rotation.y);
    *dz = d * cos_table_lookup(rotation.y);
    return d;
}

int TObjMotion::is_motion_held() {
    return (motion_flags >> 4) & 1;
}

void TDrawableModel::draw_model() {
    draw_chunk_object(get_model());
}

void TMotionModel::play_forward() {
    f32 count;
    f32 last;
    f32 next;
    s32 cur_state;
    cur_state = state;
    next = frame + speed;
    switch (cur_state) {
    case MOTION_MODEL_STATE_LOOP:
        count = frame_count;
        if (next >= count) {
            next -= count;
        }
        frame = next;
        return;
    case MOTION_MODEL_STATE_PLAY_TO_END:
        last = frame_count - 1.0f;
        if (next >= last) {
            next = last;
            stop();
        }
        frame = next;
    case MOTION_MODEL_STATE_STOPPED:
        return;
    }
}

void TMotionModel::play_backward() {
    f32 next;
    s32 cur_state;
    cur_state = state;
    next = frame - speed;
    switch (cur_state) {
    case MOTION_MODEL_STATE_LOOP:
        if (next < 0.0f) {
            next += frame_count;
        }
        frame = next;
        return;
    case MOTION_MODEL_STATE_PLAY_TO_END:
        if (next <= 0.0f) {
            next = 0.0f;
            stop();
        }
        frame = next;
    case MOTION_MODEL_STATE_STOPPED:
        return;
    }
}

void TMotionModel::draw_model() {
    draw_model_motion(get_model(), get_motion(), get_frame());
}

void setup_actor_draw_lighting() {}

void restore_actor_draw_lighting(const char *) {}
