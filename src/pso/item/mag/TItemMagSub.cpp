#include "pso/system/NinjaTypes.h"
#include <ginja/ChunkModelNodeCallback.h>
#define TOBJECT_OUT_OF_LINE_HELPERS
#include "pso/item/mag/TItemMagSub.h"
#include <string.h>
#include "pso/system/task/TObject.h"
#include "pso/effect/particle/TParticleCtrl.h"
#include "pso/enemy/berura/TObjEneRe7Berura.h"
#include "pso/item/TItem.h"
#include "pso/item/mag/TItemMag.h"
#include "pso/item/PhotonBlast.h"
#include "pso/player/PhotonBlastGauge.h"
#include "pso/item/mag/TItemMagGrowEff.h"
#include <ginja/AngleLookup.h>
#include "pso/object/base/TObjAction.h"
#include "pso/player/TObjPlayer.h"
#include "pso/render/render_util.h"
#include "pso/player/PrsTextureLoad.h"
#include <ginja/ChunkModelDraw.h>
#include "pso/render/model_render_state.h"
#include <ginja/ChunkMaterialState.h>
#include <ginja/GinjaMaterial.h>
#include <ginja/MatrixOps.h>
#include <ginja/MatrixStack.h>
#include "pso/system/vector.h"

#include <ginja/DebugFont.h>
#include <ginja/MatrixReflect.h>
#include <ginja/MatrixStack.h>
#include "AngleUnits.h"
#include "ArrayCount.h"
#include "fused.h"
// The mag data files TItemMag::load_data_files reads.
extern const char item_mag_motion_path[20] = "itemmagmotion.dat";
extern const char item_mag_edit_path[20] = "ItemMagEdit.prs";
// MagStats::photon_blasts holds slot 0 in bits 0-2, slot 1 in bits 3-5 and
// slot 2's rank in bits 6-7; photon_blast_flags has one bit per slot.
extern const u8 photon_blast_masks[3] = { 0x07, 0x38, 0xC0 };
extern const u8 photon_blast_slots[3] = { 1, 2, 4 };
f32 mag_sub_transition_frames = 10.0f;
f32 item_mag_follow_scale = 0.6f;
const char *TItemMagSub_name = "TItemMagSub";
static const Vec mag_sub_special_pose_offset = { 0.0f, 0.0f, 5.0f };
static const Vec mag_sub_local_origin = { 0.0f, 0.0f, 0.0f };
const char *TItemMagGrowEff_name = "TItemMagGrowEff";
// The sub being drawn, and the index of the model node its draw callback
// is at.
TItemMagSub *TItemMagSub::drawing;
s32 TItemMagSub::drawn_node;
// The follow motion's steps (update_follow).
void accumulate_mag_axis_oscillation(f32 *out, s32 *phase, MagAxisOscillationParameters *axis);
void lerp_follow_anchor(Vec *target, Vec *anchor, f32 *t);
void mag_accumulate_drift(f32 *out, s32 *phase, f32 *amplitude, s32 *velocity, s8 *offset);

// Inline in the original: the one kept copy follows its first caller,
// ~TItemMagSub, and the class vtable comes out with it.

u32 TItemMag::is_inactive() {
    return state & MAG_INACTIVE;
}

int MagNodeOscillationState::node_index() {
    return flags & 7;
}

int MagNodeOscillationState::uses_x() {
    return ((u8)flags >> 5) & 1;
}

s32 MagNodeOscillationState::get_angle() {
    return DEGREES_TO_ANGLE * (f32)value;
}

int MagNodeOscillationState::uses_y() {
    return ((u8)flags >> 6) & 1;
}

int MagNodeOscillationState::uses_z() {
    return ((u8)flags >> 7) & 1;
}

void TItemMagSub::set_growth_flag() {
    set_flags(0x40);
}

void TItemMagSub::clear_flags(u32 mask) {
    flags &= ~mask;
}

void TItemMagSub::clear_growth_flag() {
    clear_flags(0x40);
}

void TObject::disallow_rendering_shadows() {
    m_flags |= DISALLOW_RENDER_SHADOWS;
}

#pragma fp_contract on

TItemMagSub::TItemMagSub(TObjPlayer *player, TItemMag *mag) : TItemHeapObject(mag) {
    s32 i;
    m_name = TItemMagSub_name;
    owner = player;
    model = NULL;
    textures = 0;
    animation = NULL;
    reset();
    flags = 0;
    item = mag;
    animation_frame = 0.0f;
    transition_frame = 0.0f;
    for (i = 0; i < ARRAY_COUNT(node_ids); i++) {
        node_ids[i] = -1;
    }
    if (0.5 < player->appearance.height) {
        owner_height_scale = FUSED_SUB_MUL(1.1f, 0.2f, player->appearance.height);
    } else {
        owner_height_scale = 1.0f;
    }
    disallow_rendering();
    disallow_rendering_shadows();
}

#pragma fp_contract reset

void TItemMagSub::reset() {
    VecCopy((Vec *)translation_offset, &owner->body_center);
    rotation_phase[0] = rotation_phase[1] = rotation_phase[2] = 0;
    drift_phase[0] = drift_phase[1] = drift_phase[2] = 0;
    translation_phase[0] = translation_phase[1] = translation_phase[2] = 0;
    drift_offset[0] = drift_offset[1] = drift_offset[2] = 0.0f;
    rotation_delta[0] = rotation_delta[1] = rotation_delta[2] = 0;
    motion = NULL;
}

inline TItemHeapObject::~TItemHeapObject() {}

TItemMagSub::~TItemMagSub() {}

void TItemMagSub::run_task() {
    if (test_flags(0x80)) {
        queue_destruction();
        return;
    }
    if (item->is_owner_frozen() || item->is_inactive()) {
        return;
    }
    if (owner->is_in_fixed_pose()) {
        update_special_pose();
        return;
    }
    material_parameters[0] = owner->render_material_state.get_alpha();
    if (test_flags(8)) {
        update_transition();
    } else {
        update_follow();
    }
    if (animation != NULL) {
        animation_frame += 1.0f;
        if (animation_length <= animation_frame) {
            animation_frame = 0.0f;
        }
    }
}

void TItemMagSub::update_follow() {
    Vec target;
    s32 i;

    if (motion != NULL) {
        if (motion->joint_index == -1) {
            VecCopy(&target, &owner->body_center);
        } else {
            owner->get_anim_node_position(motion->joint_index, &target);
        }
        if (test_flags(2)) {
            VecCopy(&follow_anchor, &target);
        } else if (test_flags(0x10)) {
            lerp_follow_anchor(&target, &follow_anchor, &item_mag_follow_scale);
        } else {
            lerp_follow_anchor(&target, &follow_anchor, &motion->follow_scale);
        }
        accumulate_mag_axis_oscillation(&translation_offset[0], &translation_phase[0], &motion->translation[0]);
        accumulate_mag_axis_oscillation(&translation_offset[1], &translation_phase[1], &motion->translation[1]);
        accumulate_mag_axis_oscillation(&translation_offset[2], &translation_phase[2], &motion->translation[2]);
        mag_accumulate_drift(&drift_offset[0], &drift_phase[0], &motion->drift_amplitude[0], &motion->drift_velocity[0],
                             &motion->drift_angle_offset[0]);
        mag_accumulate_drift(&drift_offset[1], &drift_phase[1], &motion->drift_amplitude[1], &motion->drift_velocity[1],
                             &motion->drift_angle_offset[1]);
        mag_accumulate_drift(&drift_offset[2], &drift_phase[2], &motion->drift_amplitude[2], &motion->drift_velocity[2],
                             &motion->drift_angle_offset[2]);
        vec3_add_to((Vec *)translation_offset, (Vec *)drift_offset);
        if (item->is_owner_acting()) {
            rotation_delta[0] = DEGREES_TO_ANGLE * (f32)motion->moving_pitch;
        } else {
            rotation_delta[0] = 0;
        }
        rotation_delta[0] += (s32)(DEGREES_TO_ANGLE * (f32)motion->rotation_offset[0]);
        rotation_delta[1] += (s32)(DEGREES_TO_ANGLE * (f32)motion->rotation_offset[1]);
        rotation_delta[2] += (s32)(DEGREES_TO_ANGLE * (f32)motion->rotation_offset[2]);
    }
    for (i = 0; i != 2; i++) {
        oscillations[i].update();
    }
}

void TItemMagSub::update_transition() {
    transition_frame += 1.0f;
    if (mag_sub_transition_frames == transition_frame) {
        clear_flags(0x18);
        memset(rotation_delta, 0, sizeof(rotation_delta));
        memset(drift_phase, 0, sizeof(drift_phase));
        drift_offset[0] = drift_offset[1] = drift_offset[2] = 0.0f;
    }
    update_follow();
}

void TItemMagSub::update_special_pose() {
    if (motion != NULL) {
        if (motion->joint_index == -1) {
            VecCopy(&follow_anchor, &owner->body_center);
        } else {
            owner->get_anim_node_position(motion->joint_index, &follow_anchor);
        }
    }
    push_matrix_from(&identity_matrix);
    rotate_matrix_y(NULL, resolve_owner_heading() + ANGLE_DEGREES(180));
    Vec in = mag_sub_special_pose_offset;
    Vec out;
    transform_point_by_current_matrix(&in.x, &out);
    vec3_add_to(&follow_anchor, &out);
    pop_matrix();
}

s32 TItemMagSub::resolve_owner_heading() {
    TObjPlayer *player;
    MagOwnerPose **pose;
    s32 heading;
    MagOwnerPose *current;
    MagOwnerPoseNode *node;

    player = owner;
    pose = (MagOwnerPose **)player->current_motion;
    heading = player->rotation.y;
    if (pose != NULL) {
        current = *pose;
        if (current != NULL) {
            node = current->node;
            if (node != NULL) {
                return heading + node->heading;
            }
        }
    }
    return heading;
}

void TItemMagSub::render() {
    if (is_point_on_screen(&owner->body_center, 400.0f, 20.0f) && model != NULL) {
        drawing = this;
        set_texlist(textures);
        push_matrix();
        apply_placement_matrix();
        drawn_node = 0;
        selected_node = 0;
        if (animation != NULL) {
            set_chunk_model_node_callback(update_node_oscillation);
            set_motion_packed_rotation();
            draw_model_motion(model, animation, animation_frame);
            clear_motion_packed_rotation();
            set_chunk_model_node_callback(0);
        } else {
            draw_node_tree_with_callback(model, update_node_oscillation);
        }
        drawn_node = 0;
        pop_matrix();
        drawing = NULL;
        if (test_flags(0x20)) {
            end_effect_render();
            model_material_color = saved_model_draw_color;
            model_render_flags = saved_model_render_flags;
            clear_flags(0x20);
        }
    }
}

void TItemMagSub::render_shadows() {
    set_default_alpha_blend();
    saved_model_render_flags = model_render_flags;
    saved_chunk_polygon_flags_and_mask = chunk_polygon_flags_and_mask;
    saved_chunk_polygon_flags_or_mask = chunk_polygon_flags_or_mask;
    saved_model_draw_color = model_material_color;
    if (model != NULL) {
        drawing = this;
        set_texlist(textures);
        push_matrix();
        apply_placement_matrix();
        drawn_node = 0;
        selected_node = 0;
        if (animation != NULL) {
            set_chunk_model_node_callback(update_node_oscillation);
            set_motion_packed_rotation();
            draw_model_motion(model, animation, animation_frame);
            clear_motion_packed_rotation();
            set_chunk_model_node_callback(0);
        } else {
            model_render_flags |= 0x8011;
            set_color_blend_mode(1, 4, 5, 0);
            set_shadow_material_state();
            draw_ginja_object(model);
            model_render_flags &= ~0x8011;
        }
        drawn_node = 0;
        pop_matrix();
        drawing = NULL;
        if (test_flags(0x20)) {
            end_effect_render();
            model_material_color = saved_model_draw_color;
            model_render_flags = saved_model_render_flags;
            clear_flags(0x20);
        }
    }
    set_default_alpha_blend();
    model_material_color = saved_model_draw_color;
    chunk_polygon_flags_and_mask = saved_chunk_polygon_flags_and_mask;
    chunk_polygon_flags_or_mask = saved_chunk_polygon_flags_or_mask;
    model_render_flags = saved_model_render_flags;
}

void TItemMagSub::apply_placement_matrix() {
    MagFollowParameters *follow;
    s32 heading;

    post_translate_matrix(&follow_anchor.x);
    if (owner->is_in_fixed_pose()) {
        heading = resolve_owner_heading();
        rotate_matrix_y(NULL, heading);
    } else {
        rotate_matrix_y(NULL, owner->rotation.y);
    }
    post_translate_matrix(translation_offset);
    follow = motion;
    if (follow != NULL) {
        rotate_matrix_zyx(NULL, follow->base_rotation[0] + rotation_delta[0],
                          follow->base_rotation[1] + rotation_delta[1], follow->base_rotation[2] + rotation_delta[2]);
    }
    scale_matrix(NULL, owner_height_scale, owner_height_scale, owner_height_scale);
}

s32 TItemMagSub::get_world_position(Vec *output) {
    if (!item->is_owner_frozen() && output != NULL) {
        push_matrix_from(&identity_matrix);
        apply_placement_matrix();
        Vec origin = mag_sub_local_origin;
        transform_point_by_current_matrix(&origin.x, output);
        pop_matrix();
        return 1;
    }
    return 0;
}

void mag_accumulate_drift(f32 *out, s32 *phase, f32 *amplitude, s32 *velocity, s8 *offset) {
    *phase += *velocity;
    *out = __fmadds(*amplitude, sin_table_lookup(*phase + (s32)(DEGREES_TO_ANGLE * (f32)*offset)), *out);
}

#pragma fp_contract on

void lerp_follow_anchor(Vec *target, Vec *anchor, f32 *t) {
    FUSED_ADD_TO(anchor->x, *t, (target->x - anchor->x));
    FUSED_ADD_TO(anchor->y, *t, (target->y - anchor->y));
    FUSED_ADD_TO(anchor->z, *t, (target->z - anchor->z));
}

#pragma fp_contract reset

void accumulate_mag_axis_oscillation(f32 *out, s32 *phase, MagAxisOscillationParameters *axis) {
    *phase = *phase + axis->phase_velocity;
    *out = axis->amplitude * sin_table_lookup(*phase + axis->phase_offset);
}

void TItemMagSub::update_node_oscillation(NJS_OBJECT *node) {
    if (drawing != NULL) {
        drawing->apply_node_oscillation(node);
        drawn_node++;
    }
}

void TItemMagSub::apply_node_oscillation(void *node) {
    s32 i;
    MagNodeOscillationState *state;

    for (i = 0; i != 2; i++) {
        state = &oscillations[i];
        if (!state->is_disabled() && drawn_node == state->node_index()) {
            if (state->uses_x() != 0) {
                rotate_matrix_x(NULL, state->get_angle());
            } else if (state->uses_y() != 0) {
                rotate_matrix_y(NULL, state->get_angle());
            } else if (state->uses_z() != 0) {
                rotate_matrix_z(NULL, state->get_angle());
            }
        }
    }
    if (drawn_node == node_ids[selected_node]) {
        if (!test_flags(0x20)) {
            model_render_flags |= 0x10;
            set_constant_material((const NJS_ARGB *)material_parameters);
            begin_effect_render();
            set_flags(0x20);
        }
        if (selected_node != 2) {
            selected_node++;
        }
    } else if (test_flags(0x20)) {
        end_effect_render();
        model_material_color = saved_model_draw_color;
        model_render_flags = saved_model_render_flags;
        clear_flags(0x20);
    }
}

void TItemMagSub::reset_oscillation(s32 from, s32 to) {
    memset(rotation_delta, 0, sizeof(rotation_delta));
    memset(drift_phase, 0, sizeof(drift_phase));
    drift_offset[0] = drift_offset[1] = drift_offset[2] = 0.0f;
}

void TItemMagSub::clear_optional_oscillation_flag(TObject *sub) {
    if (sub != 0) {
        static_cast<TItemMagSub *>(sub)->clear_flags(2);
    }
}

void TItemMagSub::transition_motion_type(s32 type) {
    set_flags(0x18);
    reset_oscillation(motion_type, type);
    motion_type = type;
    motion = &item_mag_motions[type];
}

void TItemMagSub::set_motion_type(s32 type) {
    TObjPlayer *player;

    reset();
    motion_type = type;
    motion = &item_mag_motions[type];
    player = owner;
    if (player != NULL) {
        s32 joint = motion->joint_index;
        if (joint == -1) {
            VecCopy(&follow_anchor, &player->body_center);
            return;
        }
        player->get_anim_node_position(joint, &follow_anchor);
    }
}

void TItemMagSub::release_model_and_destroy() {
    model = NULL;
    animation = NULL;
    textures = 0;
    set_flags(0x80);
}

TItemMagGrowEff::TItemMagGrowEff(TObject *parent, TItemMagSub *sub) : TObject(parent) {
    m_name = TItemMagGrowEff_name;
    if (sub != NULL) {
        mag = sub;
        progress_ticks = 0;
        effect = create_particle_emitter(&mag->cached_position, 157);
        mag->set_growth_flag();
    } else {
        mag = NULL;
        effect = NULL;
        queue_destruction();
    }
}

TItemMagGrowEff::~TItemMagGrowEff() {
    TParticleCtrl::release(effect);
    if (mag != NULL) {
        mag->clear_growth_flag();
    }
}

void TItemMagGrowEff::run_task() {
    Vec position;
    s32 ticks;
    TParticleCtrl *particle;
    TItemMagSub *sub;
    TItemMagSub *active;

    particle = effect;
    if (particle != NULL && !particle->all_parents_unqueued_for_destruction()) {
        effect = NULL;
    }
    sub = mag;
    if (sub != NULL && !sub->all_parents_unqueued_for_destruction()) {
        mag = NULL;
    }
    if (effect != NULL && (active = mag) != NULL) {
        if (active->get_world_position(&position) != 0) {
            if (progress_ticks == 10) {
                TParticleCtrl::release(effect);
                effect = create_particle_emitter(&position, 158);
            }
            effect->set_position(&position);
            ticks = progress_ticks;
            if (ticks == 20) {
                queue_destruction();
                return;
            }
            progress_ticks = ticks + 1;
        }
    } else {
        queue_destruction();
    }
}

s32 MagNodeOscillationState::is_disabled() {
    return (flags & 0xE0) - 0xE0 == 0;
}

s16 MagStats::get_def_progress() {
    return def % 100;
}

s16 MagStats::get_pow_progress() {
    return pow % 100;
}

s16 MagStats::get_dex_progress() {
    return dex % 100;
}

s16 MagStats::get_mind_progress() {
    return mind % 100;
}

void MagNodeOscillationState::update() {
    s32 next;
    s16 limit;

    if (!is_disabled()) {
        if (flags & 0x10) {
            next = value + maximum;
            value = next;
            if ((s16)next != 0 && maximum < value) {
                value = minimum;
            }
        } else if (flags & 8) {
            value += speed;
            limit = maximum;
            if (limit < value) {
                value = limit;
                flags &= ~8;
            }
        } else {
            value -= speed;
            if (value < (limit = minimum)) {
                value = limit;
                flags |= 8;
            }
        }
    }
}

s16 MagStats::get_level() const {
    return get_def_level() + get_pow_level() + get_mind_level() + get_dex_level();
}

void MagStats::clear() {
    def = 500;
    mind = 0;
    dex = 0;
    pow = 0;
    photon_blasts = 0;
    photon_blast_flags = 0;
    iq = 0;
    synchro = 40;
    color = 18;
}

s32 MagStats::get_photon_blast(s32 slot) {
    int packed;
    u8 used[PHOTON_BLAST_COUNT];
    s32 i;
    u8 rank;

    switch (slot) {
    case 0:
        if (photon_blast_flags & photon_blast_slots[0]) {
            return photon_blasts & photon_blast_masks[0];
        }
        break;
    case 1:
        if (photon_blast_flags & photon_blast_slots[1]) {
            return (photon_blasts & photon_blast_masks[1]) >> 3;
        }
        break;
    case 2:
        if (photon_blast_flags & photon_blast_slots[2]) {
            memset(used, 0, sizeof(used));
            packed = photon_blasts;
            u8 blasts = packed;
            used[(u8)(blasts & photon_blast_masks[0])] = 1;
            used[(u8)((blasts & photon_blast_masks[1]) >> 3)] = 1;
            rank = (blasts & photon_blast_masks[2]) >> 6;
            for (i = 0; i < ARRAY_COUNT(used); i++) {
                if (used[i] != 1) {
                    if (rank == 0) {
                        return i;
                    }
                    rank--;
                }
            }
        }
        break;
    }
    return -1;
}

s32 MagStats::has_photon_blast(u8 blast) {
    s32 slot;

    if (blast < PHOTON_BLAST_COUNT) {
        for (slot = 0; slot != 3; slot++) {
            if (blast == get_photon_blast(slot)) {
                return 1;
            }
        }
    }
    return 0;
}

void MagStats::add_def(s16 amount) {
    s16 progress;
    s16 level;
    s16 room;

    progress = get_def_progress();
    if (amount > 0 || (amount < 0 && -amount < progress)) {
        level = get_level();
        if (level < 200) {
            def += amount;
            return;
        }
        if (level == 200) {
            room = 99 - progress;
            if (room < amount) {
                amount = room;
            }
            def += amount;
        }
    }
}

void MagStats::add_pow(s16 amount) {
    s16 progress;
    s16 level;
    s16 room;

    progress = get_pow_progress();
    if (amount > 0 || (amount < 0 && -amount < progress)) {
        level = get_level();
        if (level < 200) {
            pow += amount;
            return;
        }
        if (level == 200) {
            room = 99 - progress;
            if (room < amount) {
                amount = room;
            }
            pow += amount;
        }
    }
}

void MagStats::add_dex(s16 amount) {
    s16 progress;
    s16 level;
    s16 room;

    progress = get_dex_progress();
    if (amount > 0 || (amount < 0 && -amount < progress)) {
        level = get_level();
        if (level < 200) {
            dex += amount;
            return;
        }
        if (level == 200) {
            room = 99 - progress;
            if (room < amount) {
                amount = room;
            }
            dex += amount;
        }
    }
}

void MagStats::add_mind(s16 amount) {
    s16 progress;
    s16 level;
    s16 room;

    progress = get_mind_progress();
    if (amount > 0 || (amount < 0 && -amount < progress)) {
        level = get_level();
        if (level < 200) {
            mind += amount;
            return;
        }
        if (level == 200) {
            room = 99 - progress;
            if (room < amount) {
                amount = room;
            }
            mind += amount;
        }
    }
}

void MagStats::add_iq(s32 amount) {
    iq += amount;
    if (iq < 0) {
        iq = 0;
    }
    if (iq > 200) {
        iq = 200;
    }
}

void MagStats::add_synchro(s32 amount) {
    synchro += amount;
    if (synchro < 0) {
        synchro = 0;
    }
    if (synchro > 120) {
        synchro = 120;
    }
}

void MagStats::add_photon_blast(u8 blast) {
    u8 rank;

    if (blast >= PHOTON_BLAST_COUNT) {
        return;
    }
    if (has_photon_blast(blast)) {
        return;
    }
    if (!(photon_blast_flags & photon_blast_slots[0])) {
        photon_blasts |= blast;
        photon_blast_flags |= photon_blast_slots[0];
    } else if (!(photon_blast_flags & 2)) {
        photon_blasts |= blast << 3;
        photon_blast_flags |= photon_blast_slots[1];
    } else if (!(photon_blast_flags & 4)) {
        rank = blast;
        if ((photon_blasts & photon_blast_masks[0]) < blast) {
            rank--;
        }
        if (((photon_blasts & photon_blast_masks[1]) >> 3) < blast) {
            rank--;
        }
        if (rank < 4) {
            photon_blasts |= rank << 6;
        }
        photon_blast_flags |= photon_blast_slots[2];
    }
}

u32 MagOwnerWatch::test_flags(u32 mask) {
    return flags & mask;
}

void MagOwnerWatch::set_flags(u32 mask) {
    flags |= mask;
}

void MagOwnerWatch::clear_flags(u32 mask) {
    flags &= ~mask;
}
