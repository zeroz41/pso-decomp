#include "pso/player/TEquippedWeaponDrawTask.h"
#include <ginja/MatrixStack.h>
#include "types.h"
#include "pso/object/TTecLight.h"
#include "pso/item/item_pmt.h"
#include "pso/item/ItemType.h"
#include "ArrayCount.h"
#include "pso/weapon/TItemWeapon.h"
#include "pso/weapon/WeaponSpecialSelection.h"
#include "pso/weapon/TItemWpnOriginalName.h"
#include "pso/player/TObjPlayer.h"
#include "pso/weapon/WeaponSpecialId.h"

// Data-only unit split off the weapon attack actions; TItemWeapon reads these.

const SRankModelIds srank_weapon_model_ids = {
    { 0xAA, 0xAB, 0xAC, 0xAD, 0xAE, 0xAF, 0xB0, 0xB1, 0xB2, 0xB3, 0xB4, 0xB5, 0xB6, 0xB7, 0xB8 },
};

__declspec(section ".rodata") Vec weapon_light_direction = { 0.0f, 0.0f, 1.0f };

__declspec(section ".rodata") NJS_ARGB weapon_light_color = { 1.0f, 0.8f, 0.8f, 1.0f };

struct NJS_OBJECT;
#include <string.h>
#include "pso/item/WeaponAttribute.h"
#include "pso/weapon/TItemWeapon.h"
#include "pso/weapon/TItemWeaponTsumikiri.h"
#include "pso/system/vector.h"
#include "pso/object/base/TObjMotion.h"
#include "pso/weapon/TItemWpnWindCane.h"
#include "pso/player/TObjPlayer.h"
#include "pso/item/TItem.h"
#include "pso/weapon/TItemAttackCol.h"
#include "pso/item/TItemData.h"
#include "pso/effect/item/TItemEffectWeapon.h"
#include "pso/effect/item/TItemEffPG.h"
#include "pso/weapon/WeaponAttackActions.h"
#include "pso/system/task/TMainTask.h"
#include "pso/effect/item/TItemEffLandHit.h"
#include "pso/weapon/TItemWpnPartisan.h"
#include "pso/system/PadRumble.h"
#include "pso/item/TItemEquipBase.h"
#include <stddef.h>
#include "pso/map/FloorArea.h"
#include "pso/boss/darkfalz/TBoss4Type3.h"
#include "pso/item/mag/TItemMag.h"
#include "pso/object/base/TObjAction.h"
#include "pso/system/NinjaTypes.h"
#include "pso/ui/hud/TRaderMapCore.h"
#include "pso/item/item_param.h"
#include "pso/boss/derolle/TBoss2DeRolLe.h"
#include "pso/weapon/TItemAttacker.h"
#include "pso/effect/item/TItemEffEquip.h"
#include <ginja/MatrixReflect.h>
#include "pso/camera/TCameraCtrl.h"
#include <stdlib.h>

#include "pso/system/task/TObject.h"
#include "pso/item/TItemHeapObject.h"
#include "pso/audio/SoundRequests.h"
#include "pso/system/SoundEffect.h"
#include "pso/object/base/CollisionActorLookup.h"
#include "pso/technique/TechniqueContact.h"
#include "pso/system/data/FlagWord.h"
#include "pso/object/base/TObjBase.h"
#include "pso/player/CapturedTargetList.h"
#include <ginja/MatrixTransforms.h>
#include <ginja/MatrixOps.h>
#include "pso/map/CsnQuery.h"
#include "pso/render/render_util.h"
#include <ginja/ChunkModelNodeCallback.h>
#include <ginja/ChunkModelDraw.h>
#include <ginja/GinjaMaterial.h>
#include "pso/item/ItemCreateFunction.h"
#include "pso/enemy/berura/TObjEneRe7Berura.h"
#include "pso/player/PrsTextureLoad.h"
#include "pso/weapon/shoot/TItemShoot.h"
#include <ginja/ProjectedStripDraw.h>
#include <ginja/GinjaTextureMatrices.h>
#include <ginja/GinjaDrawUtil.h>
#include "fused.h"
#include "pso/weapon/WeaponSpecialId.h"
#include "pso/object/base/ActorCollision.h"

static const u8 weapon_unidentified_flag = 0x80;

s32 CapturedTargetList::get_captured_target_count() {
    s32 n = count;
    if ((n < 0) || (n > 10)) {
        return 0;
    }
    return n;
}

CapturedTarget *CapturedTargetList::get_captured_target_entry(s32 i) {
    return &entries[i];
}

u16 CapturedTarget::get_uid() {
    return uid;
}

s16 CapturedTarget::get_captured_target_collider_index() {
    return collider_index;
}

void TItemEffectWeapon::set_flags(u32 mask) {
    flags |= mask;
}

int TObjPlayer::test_motion_blending() {
    return this->motion_flags & MOTION_BLENDING;
}

void reset_model_node_counter(void) {
    model_node_counter = 0;
}

void TItemWeapon::set_model_node_callback(void (*callback)(NJS_OBJECT *)) {
    model_node_callback = callback;
}

int get_model_node_counter() {
    return model_node_counter;
}

void increment_model_node_counter(void) {
    int count = model_node_counter;
    model_node_counter = count + 1;
}

f32 PlayerAttackController::get_attack_accuracy_scale() {
    return attack_type_accuracy_scales[attack_kind] * attack_combo_accuracy_multipliers[get_validated_attack_stage()];
}

f32 PlayerAttackController::get_attack_damage_scale() {
    return attack_damage_scale_table[attack_kind];
}

CapturedTargetList *PlayerAttackController::get_lockon_targets() {
    return &lockon_targets;
}

void PlayerAttackController::set_attack_kind(s16 kind) {
    attack_kind = kind;
}

MtxP get_model_joint_matrix(TObjPlayer *player, int joint) {
    return player->item_node_matrices[joint];
}

int TObjPlayer::is_target_near() {
    return test_actor_flags(ACTOR_FLAG_TARGET_NEAR);
}

f32 TObjPlayer::get_attack_damage_scale() {
    return attack_state.get_attack_damage_scale();
}

CapturedTargetList *TObjPlayer::get_lockon_targets() {
    return attack_state.get_lockon_targets();
}

s16 TObjPlayer::get_attack_kind() {
    return attack_state.get_validated_attack_kind();
}

void TObjAction::set_model_id(s16 v) {
    this->special_kind = v;
}

void TObjAction::set_model_param(s16 v) {
    this->special_power = v;
}

void TItemWeapon::set_weapon_trail_joints(s32 trail, s32 start_joint, s32 end_joint) {
    trail_start_joints[trail] = start_joint;
    trail_end_joints[trail] = end_joint;
}

void TItemWeapon::set_equip_done() {
    set_weapon_flags(WEAPON_FLAG_EQUIP_DONE);
}

void TItemWeapon::clear_weapon_flags(u32 mask) {
    weapon_flags &= ~mask;
}

void TItemWeapon::set_weapon_flags(u32 mask) {
    weapon_flags |= mask;
}

u8 TItemWeapon::get_motion_type() {
    return motion_type;
}

void TItemWeapon::load_data() {}

void TItemWeapon::free() {}

TItem *create_weapon_for_item(TItemData *item) {
    if (item != NULL) {
        ItemCreateFunction factory = get_weapon_factory_for_item(item);
        return factory(item);
    }
    return NULL;
}

// weapon_factory_table's entry for weapons without a class of their own.
TItem *create_common_weapon(TItemData *item) {
    return new TItemWeapon(tl_05, item);
}

TItemWeapon::TItemWeapon(TObject *parent, TItemData *item) : TItemEquipBase(parent, item) {
    s32 identified;
    u8 special;
    set_attach_slot(EQUIP_SLOT_WEAPON);
    parameters = (WeaponParams *)lookup_item_pmt_record(item->data1.data_u8);
    technique_boosts = get_shield_pmt_entry(parameters->technique_boost);
    photon_color_id = (s16)(s8)parameters->photon_color;
    grind = item->data1.data_u8[3];
    identified = item->check_item_flags();
    special = parameters->special;
    if (special == WEAPON_SPECIAL_ID_NONE) {
        special_selector = (u8)(item->data1.data_u8[4] & ~0x40);
    } else {
        special_selector = special;
    }
    if (identified == 0) {
        special_selector |= weapon_unidentified_flag;
    }
    memcpy(attributes, item->data1.weapon.attributes, sizeof(attributes));
    impact_callback = 0;
    hit_callback = 0;
    shot_callback = create_gun_shot;
    this->gun_point_joint = parameters->gun_point_joint;
    set_weapon_trail_joints(0, parameters->trail_joints[0], parameters->trail_joints[1]);
    set_weapon_trail_joints(1, parameters->trail_joints[2], parameters->trail_joints[3]);
    set_weapon_trail_joints(2, -1, -1);
    set_weapon_trail_joints(3, -1, -1);
    memset(trails, 0, sizeof(trails));
    weapon_flags = 0;
    shot_speed = 19.0f;
    technique_roll = 0;
    previous_technique_roll = 0;
    technique_roll_range = 0;
    u32 group = get_item_group();
    if (group < WEAPON_GROUP_COUNT) {
        motion_type = get_weapon_class_motion_type(group);
        if (photon_color_id != -1) {
            color_node = parameters->color_node;
        } else {
            color_node = -1;
        }
    } else {
        motion_type = 1;
        color_node = -1;
    }
    stage = -1;
    motion_frame = 0.0f;
    if (get_item_group() == WEAPON_GROUP_NONE) {
        photon_color_id = -1;
    } else {
        item_render_state.reset();
        photon_phase = 0.0f;
    }
    set_weapon_category_flags();
    if (parameters->flags & WEAPON_PARAM_ATTACK_ITEM_EFFECT) {
        effect_flags.set(EQUIP_EFFECT_ATTACK_ITEM_EFFECT);
    }
    if (parameters->flags & WEAPON_PARAM_RUMBLE) {
        this->set_weapon_flags(WEAPON_FLAG_RUMBLE);
    }
    if (parameters->flags & WEAPON_PARAM_SPECIAL_RUMBLE) {
        this->set_weapon_flags(WEAPON_FLAG_SPECIAL_RUMBLE);
    }
}

TItemWeapon::~TItemWeapon() {}

void TItemWeapon::request_equipped_model() {
    u8 v = this->get_item_group();
    if (v >= WEAPON_GROUP_COUNT) {
        SRankModelIds ids = srank_weapon_model_ids;
        v = ids.models[get_motion_type()];
    }
    this->request_model_load(v);
    this->create_weapon_trail_effects();
}

void TItemWeapon::release_model() {
    memset(trails, 0, sizeof(trails));
    clear_weapon_flags(WEAPON_FLAG_EQUIP_DONE | WEAPON_FLAG_MODEL_LOADED);
    TItemEquipBase::release_model();
}

void TItemWeapon::draw_weapon_at_joint(s8 joint) {
    s32 saved_joint = get_attach_joint();
    set_attach_joint(joint);
    draw_weapon_model();
    set_attach_joint(saved_joint);
}

void TItemWeapon::draw_weapon_model() {
    s32 visible;
    WeaponParams *parameters;
    if ((void *)this->owner == NULL || this->item_model == NULL) {
        return;
    }
    {
        reset_model_node_counter();
        if (this->has_no_defer_render()) {
            visible = 1;
        } else {
            visible = this->update_object_view_visibility(400.0f, 20.0f);
        }
        set_texlist(this->texlist);
        push_matrix_from(this->owner->get_joint_matrix(get_attach_joint()));
        if ((visible != 0) && !this->is_hidden()) {
            weapon_render_callback_object = this;
            weapon_node_material_index = color_node;
            parameters = this->parameters;
            weapon_node_ids[0] = parameters->effect_nodes[0];
            weapon_node_ids[1] = parameters->effect_nodes[1];
            weapon_node_ids[2] = parameters->effect_nodes[2];
            if (this->model_motion == NULL) {
                this->set_model_node_callback(apply_weapon_node_material);
            } else {
                set_chunk_model_node_callback(apply_weapon_node_material);
            }
            TEquippedWeaponDrawTask::save_model_render_state();
            model_render_flags &= ~0x10;
            TEquippedWeaponDrawTask::set_fade_alpha(this->get_owner_alpha());
            if (this->has_no_defer_render()) {
                model_render_flags |= 0x8011;
                set_color_blend_mode(1, 4, 5, 0);
                set_shadow_material_state();
                if (this->model_motion == NULL) {
                    if (this->test_weapon_flags(WEAPON_FLAG_WHOLE_MODEL) != 0) {
                        draw_chunk_object(this->item_model);
                    } else {
                        this->draw_model_nodes(NULL);
                    }
                } else {
                    set_motion_packed_rotation();
                    draw_model_motion(this->item_model, this->model_motion, this->motion_frame);
                    clear_motion_packed_rotation();
                }
                model_render_flags &= ~0x8011;
            } else if (this->model_motion == NULL) {
                if (this->test_weapon_flags(0x40) != 0) {
                    this->apply_sign_effect(this->owner->item_node_matrices);
                } else if (this->test_weapon_flags(WEAPON_FLAG_WHOLE_MODEL) != 0) {
                    draw_chunk_object(this->item_model);
                } else {
                    this->draw_model_nodes(this->owner->item_node_matrices);
                }
            } else {
                set_motion_packed_rotation();
                draw_model_motion(this->item_model, this->model_motion, this->motion_frame);
                clear_motion_packed_rotation();
            }
            end_material_color();
            end_effect_render();
            this->end_particle_tev();
            this->end_shield_tev();
            TEquippedWeaponDrawTask::end_fade();
            TEquippedWeaponDrawTask::restore_model_render_state();
            if (this->model_motion == NULL) {
                this->set_model_node_callback(NULL);
            } else {
                set_chunk_model_node_callback(NULL);
            }
            item_render_state.reset();
        } else {
            this->visit_model_nodes(this->owner->item_node_matrices);
        }
        pop_matrix();
        reset_model_node_counter();
    }
}

void TItemWeapon::get_gun_point(Vec *out) {
    get_joint_position(gun_point_joint, out);
}

s32 TItemWeapon::get_joint_position(s32 joint, Vec *out) {
    Vec joint_origin;
    TObjPlayer *player;

    player = owner;
    if (player == NULL) {
        return 0;
    }
    if (joint == -1) {
        player->get_anim_node_position(48, out);
    } else if (joint == -2) {
        player->get_anim_node_position(35, out);
    } else if (item_model != NULL) {
        joint_origin.z = 0.0f;
        joint_origin.y = 0.0f;
        joint_origin.x = 0.0f;
        push_matrix();
        ::copy_matrix(NULL, get_model_joint_matrix(owner, joint));
        premultiply_matrix(NULL, TCameraCtrl::get_view_matrix());
        transform_point_by_current_matrix(&joint_origin.x, out);
        pop_matrix();
    } else {
        player->get_anim_node_position(48, out);
    }
    return 1;
}

void TItemWeapon::on_equip() {
    if (effect_flags.test_flags_any(EQUIP_EFFECT_MODEL_REQUESTED)) {
        if (!(get_item_flags() & 0x20) && is_current_area_item_enabled()) {
            owner->set_action_provider_variant(get_motion_type());
        }
        clear_weapon_flags(WEAPON_FLAG_NO_MODEL);
        if (is_hidden() || owner->is_in_fixed_pose()) {
            set_weapon_flags(WEAPON_FLAG_EQUIP_DONE);
        } else {
            TItemAttacker::spawn_item_timer(this, set_equip_done_unless_on_ground, 20);
            TItemEffEquip::create(tl_05, owner->get_entity_id(), 48, 157, 158);
            if (test_weapon_flags(WEAPON_FLAG_BOTH_HANDS) != 0) {
                TItemEffEquip::create(tl_05, owner->get_entity_id(), 35, 157, 158);
            }
            set_sound_pitch_request(play_sound_effect(0x4000B20A, &owner->position, 0, 0), 0x300, 0);
        }
    } else {
        owner->set_action_provider_variant(0);
        set_weapon_flags(WEAPON_FLAG_NO_MODEL);
        set_weapon_flags(WEAPON_FLAG_EQUIP_DONE);
    }
    on_equipped();
    clear_weapon_flags(WEAPON_FLAG_PHOTON_FADING | WEAPON_FLAG_ACTION_DONE);
}

void TItemWeapon::apply_owner_bonuses() {
    s32 i;
    apply_model_params();
    if (!(this->parameters->flags & WEAPON_PARAM_NO_ATTRIBUTES)) {
        for (i = 0; i != 3; i++) {
            owner->set_attribute_entry(i, (WeaponAttribute *)&this->attributes[i * 2]);
        }
    }
}

void TItemWeapon::on_unequip() {
    if (owner->vfunc_66(get_attach_slot()) == 0) {
        owner->set_action_provider_variant(0);
    }
    on_unequipped();
    clear_technique_boosts();
    clear_weapon_flags(WEAPON_FLAG_PHOTON_FADING | WEAPON_FLAG_ACTION_DONE);
}

void TItemWeapon::remove_owner_bonuses() {
    s32 i;
    WeaponAttribute *attribute_entry;

    this->owner->set_model_id(0);
    this->owner->set_model_param(0);
    i = 0;
    do {
        attribute_entry = this->owner->get_attribute_entry(i);
        attribute_entry->area = WEAPON_ATTRIBUTE_NONE;
        i += 1;
        attribute_entry->percent = 0;
    } while (i != 3);
}

void TItemWeapon::write_item_data(TItemData *data) {
    s32 off;
    u32 i;
    u8 t;
    s32 ok;
    for (i = 0, off = 0; i != 3; i++, off += 2) {
        *((WeaponAttribute *)(data->data1.data_u8 + 6 + off)) = *(WeaponAttribute *)&attributes[off];
    }
    ok = 1;
    data->data1.data_u8[3] = grind;
    t = special_selector;
    if (t & 0x80) {
        ok = 0;
    }
    if (parameters->special == WEAPON_SPECIAL_ID_NONE) {
        data->data1.data_u8[4] = t;
    } else {
        data->data1.data_u8[4] = 0;
    }
    if (ok == 0) {
        data->data1.data_u8[4] |= weapon_unidentified_flag;
    }
}

#pragma fp_contract on

NJS_ARGB TItemWeapon::get_weapon_color() {
    NJS_ARGB first, second;
    WeaponColorDescriptor *descriptor;
    f32 override_alpha;
    if (photon_color_id != -1) {
        descriptor = get_photon_color_record(photon_color_id);
        if (descriptor->mode == 1) {
            first = descriptor->first;
            second = descriptor->second;
            first.a = FUSED_MUL_ADD(photon_phase, second.a - first.a, first.a);
            first.r = __fmadds(photon_phase, second.r - first.r, first.r);
            first.g = __fmadds(photon_phase, second.g - first.g, first.g);
            first.b = __fmadds(photon_phase, second.b - first.b, first.b);
            override_alpha = get_owner_alpha();
            if (override_alpha != 1.0f) {
                first.a = override_alpha;
            }
            return first;
        } else {
            return descriptor->first;
        }
    } else {
        NJS_ARGB fallback;
        fallback.a = 1.0f;
        fallback.b = fallback.g = fallback.r = 0.0f;
        return fallback;
    }
}

#pragma fp_contract reset

void TItemWeapon::advance_weapon_photon_phase() {
    if (test_weapon_flags(WEAPON_FLAG_PHOTON_FADING) == 0) {
        photon_phase += 0.03f;
    } else {
        photon_phase -= 0.03f;
    }
    if (1.0f <= photon_phase) {
        photon_phase = 1.0f;
        set_weapon_flags(WEAPON_FLAG_PHOTON_FADING);
    }
    if (photon_phase <= 0.0f) {
        photon_phase = 0.0f;
        clear_weapon_flags(WEAPON_FLAG_PHOTON_FADING);
    }
}

void apply_weapon_node_material(NJS_OBJECT *) {
    const s32 node = get_model_node_counter();
    TItem::end_material_color();
    TItem::end_effect_render();
    weapon_render_callback_object->end_particle_tev();
    weapon_render_callback_object->end_shield_tev();
    weapon_render_callback_object->transform_model_node();
    if (node == weapon_node_material_index) {
        NJS_ARGB color = weapon_render_callback_object->get_weapon_color();
        TItem::begin_constant_material_color(&color);
    }
    if (node == weapon_node_ids[0] || node == weapon_node_ids[1] || node == weapon_node_ids[2]) {
        TItem::begin_effect_render();
        if (item_render_state.test_flags_any(4)) {
            NJS_ARGB color = weapon_render_callback_object->get_weapon_color();
            TItem::begin_constant_material_color(&color);
        }
    }
    increment_model_node_counter();
}

void TItemWeapon::on_model_loaded() {
    set_weapon_flags(WEAPON_FLAG_MODEL_LOADED);
}

void TItemWeapon::update_owned() {
    s32 i;
    u8 *p;
    if (this->parameters->max_grind < this->grind) {
        this->grind = 0;
    }
    if (this->parameters->flags & WEAPON_PARAM_NO_ATTRIBUTES) {
        p = this->attributes;
        for (i = 0; i < 3; i++) {
            u8 a = p[0];
            s8 b = p[1];
            if (a <= 5 && b != 0) {
                p[0] = 0;
                p[1] = 0;
            }
            p += 2;
        }
    }
}

void TItemWeapon::update_equipped() {
    s32 stage;
    u32 frames;
    s32 count;
    s32 idle_count;
    if (!this->test_weapon_flags(WEAPON_FLAG_NO_MODEL)) {
        if (this->test_weapon_flags(WEAPON_FLAG_INDIRECT_EFFECT))
            this->request_particle_indirect_effect();
        bind_loaded_resources();
        stage = this->get_attack_stage();
        if (stage != this->stage) {
            this->clear_weapon_flags(WEAPON_FLAG_ACTION_DONE);
            this->stage = stage;
        }
        if (stage >= 0)
            this->set_weapon_flags(WEAPON_FLAG_ATTACKING);
        else
            clear_weapon_flags(WEAPON_FLAG_ATTACKING);
        if (stage >= 0 || this->owner->is_target_near())
            this->update_attack();
        else
            this->update_idle();
        if (this->model_motion) {
            this->motion_frame += 1.0f;
            frames = this->model_motion->nbFrame;
            if ((f32)frames <= this->motion_frame)
                this->motion_frame -= (f32)frames;
        }
        register_technique_boosts(technique_boosts);
        this->update_weapon();
        if (!((TObjAction *)this->owner)->is_in_fixed_pose())
            this->advance_weapon_photon_phase();
        if (this->is_hidden()) {
            count = 0;
            do {
                TItemEffectWeapon *trail = this->trails[count];
                if (trail)
                    trail->update_hidden();
                count++;
            } while (count != ARRAY_COUNT(this->trails));
            return;
        }
        idle_count = 0;
        do {
            TItemEffectWeapon *trail = this->trails[idle_count];
            if (trail)
                trail->update_shown();
            idle_count++;
        } while (idle_count != ARRAY_COUNT(this->trails));
    }
}

void TItemWeapon::render_equipped() {
    s32 count;
    if (this->owner == NULL) {
        return;
    }
    if (test_weapon_flags(WEAPON_FLAG_EQUIP_DONE | WEAPON_FLAG_MODEL_LOADED) !=
        (WEAPON_FLAG_EQUIP_DONE | WEAPON_FLAG_MODEL_LOADED)) {
        return;
    }
    if (test_weapon_flags(WEAPON_FLAG_HIDDEN) != 0) {
        return;
    }
    if (test_weapon_flags(WEAPON_FLAG_DEFERRED_DRAW) != 0) {
        TEquippedWeaponDrawTask::queue_weapon(get_item_id());
        return;
    }
    this->draw_held_model();
    this->update_trails();
    count = 0;
    do {
        TItemEffectWeapon *trail = this->trails[count];
        if (trail) {
            trail->render_trail();
        }
        count++;
    } while (count != ARRAY_COUNT(this->trails));
}

s16 weapon_node_material_index;
s16 weapon_node_ids[4];
TItemWeapon *weapon_render_callback_object;

void TItemWeapon::render_equipped_shadow() {
    if (this->owner == NULL) {
        return;
    }
    if (test_weapon_flags(WEAPON_FLAG_EQUIP_DONE | WEAPON_FLAG_MODEL_LOADED) !=
        (WEAPON_FLAG_EQUIP_DONE | WEAPON_FLAG_MODEL_LOADED)) {
        return;
    }
    if (test_weapon_flags(WEAPON_FLAG_HIDDEN) != 0) {
        return;
    }
    if (test_weapon_flags(WEAPON_FLAG_NO_SHADOW) != 0) {
        return;
    }
    this->draw_held_model();
    if (test_weapon_flags(WEAPON_FLAG_MODEL_IN_BOTH_HANDS) != 0) {
        draw_weapon_at_joint(48);
        draw_weapon_at_joint(35);
        return;
    }
    if (test_weapon_flags(WEAPON_FLAG_NO_DEFAULT_MODEL_DRAW) == 0) {
        draw_weapon_model();
    }
}

void TItemWeapon::render_equipped_deferred() {
    if (this->owner == NULL) {
        return;
    }
    if (test_weapon_flags(WEAPON_FLAG_EQUIP_DONE | WEAPON_FLAG_MODEL_LOADED) !=
        (WEAPON_FLAG_EQUIP_DONE | WEAPON_FLAG_MODEL_LOADED)) {
        return;
    }
    if (test_weapon_flags(WEAPON_FLAG_HIDDEN) != 0) {
        return;
    }
    this->draw_held_model();
    update_trails();
}

void TItemWeapon::update_trails() {
    if (test_weapon_flags(WEAPON_FLAG_MODEL_IN_BOTH_HANDS) != 0) {
        draw_weapon_at_joint(48);
        update_trail_slot(0);
        draw_weapon_at_joint(35);
        update_trail_slot(1);
        return;
    }
    if (test_weapon_flags(WEAPON_FLAG_NO_DEFAULT_MODEL_DRAW) == 0) {
        draw_weapon_model();
        update_trail_slot(0);
        update_trail_slot(1);
    }
}

void TItemWeapon::sample_dual_muzzles(Vec *primary, Vec *secondary) {
    draw_weapon_model();
    get_gun_point(primary);
    draw_weapon_at_joint(35);
    get_gun_point(secondary);
}

void TItemWeapon::perform_action() {
    ItemSoundRequest sound;
    Vec gun_point;
    Vec fallback_point;
    if (!is_active_in_game()) {
        return;
    }
    if (is_hidden()) {
        return;
    }
    if (!is_current_area_item_enabled()) {
        return;
    }
    rotation.y = owner->rotation.y;
    stage = get_attack_stage();
    sound.clear();
    sound.group = get_item_group();
    sound.index = get_item_index();
    sound.player = owner;
    play_weapon_owner_sounds(&sound);
    if (test_weapon_flags(WEAPON_FLAG_RUMBLE)) {
        start_pad_rumble_client(0x80, 5, (s16)owner->get_entity_id());
    } else if (test_weapon_flags(WEAPON_FLAG_SPECIAL_RUMBLE) && is_special_attack()) {
        start_pad_rumble_client(0x80, 5, (s16)owner->get_entity_id());
    }
    emit_marker_effects();
    set_weapon_flags(WEAPON_FLAG_ACTION_DONE);
    if (!test_weapon_flags(WEAPON_FLAG_NO_DEFAULT_ATTACK)) {
        if (test_weapon_flags(WEAPON_FLAG_SHOT_MODEL)) {
            get_gun_point(&gun_point);
            fire_shot_at_target(&gun_point, second_model, 0);
            return;
        }
        if (test_weapon_flags(WEAPON_FLAG_MELEE)) {
            update_active_game_effect();
            return;
        }
        get_gun_point(&fallback_point);
        launch_shot(&fallback_point, 0, 0, 1);
    }
}

void TItemWeapon::deliver_hit(TObjPlayer *attacker, TObjAction *target, player_attack_kind attack_kind, f32 scale,
                              s32 body) {
    ItemSoundRequest sound;
    f32 accuracy;
    f32 damage_dealt;
    s32 damage;
    TObjPlayer *player;
    if (get_mode() == ITEM_MODE_EQUIPPED) {
        player = owner;
        if ((player != NULL) && (target != NULL)) {
            accuracy = player->attack_state.get_attack_accuracy_scale();
            if ((attack_kind == PLAYER_ATTACK_KIND_SPECIAL) && !is_identified()) {
                accuracy *= 0.1f;
            }
            if (target->calc_distance_accuracy_penalty(owner, &target->bodies[body], NULL, accuracy) != 0) {
                damage_dealt = 0.0f;
                switch (attack_kind) {
                case PLAYER_ATTACK_KIND_NORMAL:
                    damage_dealt = target->receive_physical_attack(owner, scale);
                    break;
                case PLAYER_ATTACK_KIND_HEAVY:
                    damage_dealt = target->receive_physical_attack(owner, scale);
                    target->apply_knockback_from_attacker(owner, 0.1f * damage_dealt);
                    break;
                case PLAYER_ATTACK_KIND_SPECIAL:
                    target->receive_weapon_special_attack(owner, &target->bodies[body]);
                    break;
                }
                if (hit_callback != NULL) {
                    hit_callback(tl_05, this, target->get_entity_id(), body);
                }
                damage = (s32)damage_dealt;
                owner->gain_photon_blast_charge(owner->calc_photon_blast_charge(damage));
                owner->apply_camera_shake(target, damage);
                sound.clear();
                sound.group = get_item_group();
                sound.index = get_item_index();
                sound.player = owner;
                sound.target = target;
                sound.collider = body;
                play_weapon_hit_sound(&sound);
            }
        }
    }
}

u32 TItemWeapon::get_attack_flags() {
    u32 flags = 0;
    WeaponRangeRecord *range;
    if (this->get_icon_index() == 3) {
        flags |= WEAPON_ATTACK_RANGED;
    } else {
        flags |= WEAPON_ATTACK_MELEE;
    }
    range = get_weapon_range_record(this, PLAYER_ATTACK_KIND_NORMAL);
    if (range != 0 && range->max_targets > 1) {
        flags |= WEAPON_ATTACK_MULTI_TARGET;
    }
    return flags;
}

s32 TItemWeapon::add_weapon_grind(u8 amount) {
    if (parameters->max_grind - amount < grind) {
        grind = parameters->max_grind;
    } else {
        grind += amount;
    }
    refresh_owner_stats();
    return 1;
}

s32 TItemWeapon::is_active_in_game() {
    return owner != NULL && get_mode() == ITEM_MODE_EQUIPPED;
}

s32 TItemWeapon::get_attack_stage() {
    if (owner != NULL) {
        if (owner->test_action_mask(PLAYER_ACTION_MASK_ATTACK1)) {
            return 0;
        }
        if (owner->test_action_mask(PLAYER_ACTION_MASK_ATTACK2)) {
            return 1;
        }
        if (owner->test_action_mask(PLAYER_ACTION_MASK_ATTACK3)) {
            return 2;
        }
    }
    return -1;
}

void TItemWeapon::update_active_game_effect() {
    if (is_active_in_game()) {
        remap_extra_attack_type();
        owner->deliver_attack_hits(1.0f);
        restore_action_type();
    }
}

void TItemWpnPartisan::apply_scale_if_active(f32 damage_scale) {
    if (this->is_active_in_game()) {
        this->remap_extra_attack_type();
        owner->deliver_attack_hits(damage_scale);
        this->restore_action_type();
    }
}

void TItemWpnWindCane::for_each_target_in_range(f32 range) {
    TObjAction *target;
    u16 uid;
    CapturedTargetList *lockon_targets;
    s32 i;
    CapturedTarget *entry;
    s32 body;
    player_attack_kind attack_kind;
    if (is_active_in_game()) {
        remap_extra_attack_type();
        lockon_targets = owner->get_lockon_targets();
        if (lockon_targets != NULL) {
            for (i = 0; i != lockon_targets->get_captured_target_count(); i++) {
                entry = lockon_targets->get_captured_target_entry(i);
                uid = entry->get_uid();
                body = entry->get_captured_target_collider_index();
                target = resolve_hittable_target((u16)uid, body);
                if (target != NULL && horizontal_distance_squared(&owner->position, &target->position) < range) {
                    attack_kind = (player_attack_kind)owner->get_attack_kind();
                    deliver_hit(owner, target, attack_kind, owner->get_attack_damage_scale(), body);
                }
            }
        }
        restore_action_type();
    }
}

s32 TItemWeapon::launch_shot(Vec *origin, s32 target, s32 angle, s32 apply) {
    s32 launched;
    DelayedWeaponHit hit;
    WeaponRangeRecord *range_record;
    f32 distance_scale;
    f32 flight_frames;
    s32 has_aim_target;
    CapturedTarget *aim_entry;
    CapturedTarget *last_entry;
    CapturedTargetList *targets;
    CollisionBody *target_body;
    CsnHit *wall_hit;
    TObjAction *aim_target;
    launched = 0;
    if (is_active_in_game()) {
        targets = owner->get_lockon_targets();
        if (targets != 0) {
            has_aim_target = 0;
            aim_target = NULL;
            Vec endpoint = *origin;
            if (target < targets->get_captured_target_count()) {
                aim_entry = targets->get_captured_target_entry(target);
                aim_target =
                    resolve_hittable_target(aim_entry->get_uid(), aim_entry->get_captured_target_collider_index());
                if (aim_target != NULL) {
                    target_body = &aim_target->bodies[aim_entry->get_captured_target_collider_index()];
                    VecCopy(&endpoint, &target_body->center);
                    subtract_vector(&endpoint, origin);
                    distance_scale = normalize_vector(&endpoint) - target_body->radius;
                    endpoint.x *= distance_scale;
                    endpoint.y *= distance_scale;
                    endpoint.z *= distance_scale;
                    vec3_add_to(&endpoint, origin);
                    has_aim_target = 1;
                }
            }
            if (has_aim_target == 0) {
                Vec fallback;
                push_matrix_from(identity_matrix);
                range_record = get_weapon_range_record(this, owner->get_attack_kind());
                fallback.y = 0.0f;
                fallback.x = 0.0f;
                fallback.z = range_record->reach;
                rotate_matrix_y(0, owner->rotation.y + angle);
                transform_point_by_current_matrix(&fallback.x, &endpoint);
                pop_matrix();
                vec3_add_to(&endpoint, origin);
            }
            Vec rayOrigin = owner->body_center;
            rayOrigin.y = origin->y;
            wall_hit = csnVector(&rayOrigin, &endpoint, 0x8100);
            if (wall_hit == NULL) {
                if (aim_target != NULL) {
                    last_entry = targets->get_captured_target_entry(target);
                    target_body = &aim_target->bodies[last_entry->get_captured_target_collider_index()];
                    flight_frames = xyz_distance(origin, &target_body->center) / shot_speed;
                    if (apply != 0) {
                        remap_extra_attack_type();
                        hit.reserved = 0;
                        hit.kind = (player_attack_kind)owner->get_attack_kind();
                        hit.source = owner->get_entity_id();
                        hit.target = aim_target->get_entity_id();
                        hit.weapon = this->get_item_id();
                        hit.collider = last_entry->get_captured_target_collider_index();
                        hit.damage = owner->get_attack_damage_scale();
                        spawn_item_attacker(tl_05, origin, (s32)flight_frames, &hit);
                        launched = 1;
                        this->restore_action_type();
                    }
                } else {
                    flight_frames = xyz_distance(origin, &endpoint) / shot_speed;
                }
            } else {
                VecCopy(&endpoint, &wall_hit->contact->point);
                flight_frames = xyz_distance(origin, &endpoint) / shot_speed;
                if ((wall_hit->contact->flags & 0x100) && (impact_callback != NULL)) {
                    spawn_land_hit_effect(tl_05, this, origin, &endpoint, (s32)flight_frames);
                }
            }
            this->spawn_light_task();
            if ((shot_callback != NULL) && (is_model_shown() == 1)) {
                shot_callback(this, origin, &endpoint, flight_frames);
            }
        }
    }
    return launched;
}

void TItemWeapon::launch_rare_weapon_special(Vec *origin, s32 enable, f32 scale) {
    CapturedTargetList *lockon_targets;
    Vec pos;
    f32 dist;
    s32 found;

    if (!is_active_in_game()) {
        return;
    }
    lockon_targets = owner->get_lockon_targets();
    if (lockon_targets == NULL) {
        return;
    }
    if (origin == NULL) {
        origin = &owner->body_center;
    }
    found = 0;
    if (lockon_targets->get_captured_target_count() != 0) {
        CapturedTarget *e = lockon_targets->get_captured_target_entry(lockon_targets->get_captured_target_count() - 1);
        TObjAction *t = resolve_hittable_target(e->get_uid(), e->get_captured_target_collider_index());
        if (t != NULL) {
            CollisionBody *part = &t->bodies[e->get_captured_target_collider_index()];
            VecCopy(&pos, &part->center);
            found = 1;
        }
    }
    if (found == 0) {
        Vec v;
        WeaponRangeRecord *range;
        push_matrix_from(identity_matrix);
        range = get_weapon_range_record(this, PLAYER_ATTACK_KIND_SPECIAL);
        v.x = v.y = 0.0f;
        v.z = range->reach;
        rotate_matrix_y(0, owner->rotation.y);
        transform_point_by_current_matrix(&v.x, &pos);
        pop_matrix();
        vec3_add_to(&pos, origin);
    }
    {
        CsnHit *hit = csnVector(origin, &pos, 0x8100);
        if (hit != NULL) {
            dist = xyz_distance(origin, &hit->contact->point);
        } else {
            dist = xyz_distance(origin, &pos);
        }
    }
    if (enable != 0) {
        for (s32 i = 0; i != lockon_targets->get_captured_target_count(); i++) {
            CapturedTarget *e = lockon_targets->get_captured_target_entry(i);
            TObjAction *t = resolve_hittable_target(e->get_uid(), e->get_captured_target_collider_index());
            if (t != NULL) {
                CollisionBody *part = &t->bodies[e->get_captured_target_collider_index()];
                CapturedTarget *e2 = lockon_targets->get_captured_target_entry(i);
                DelayedWeaponHit sp;
                sp.reserved = 0;
                sp.kind = PLAYER_ATTACK_KIND_HEAVY;
                sp.source = owner->get_entity_id();
                sp.target = t->get_entity_id();
                sp.weapon = get_item_id();
                sp.collider = e2->get_captured_target_collider_index();
                sp.damage = scale * owner->get_attack_damage_scale();
                spawn_item_attacker(tl_05, &owner->position, (s32)(xyz_distance(origin, &part->center) / shot_speed),
                                    &sp);
            }
        }
    }
    s32 n = (s32)(dist / shot_speed);
    if (n < 0) {
        n = 0;
    }
    if (shot_callback != NULL && is_model_shown() == 1) {
        shot_callback(this, origin, &pos, (f32)n);
    }
}

void TItemWeapon::fill_status_info(AttackColParams *params) {
    remap_extra_attack_type();
    params->client_id = static_cast<s16>(owner->get_entity_id());
    params->room = owner->get_room();
    params->item_id = get_item_id();
    params->accuracy = owner->attack_state.get_attack_accuracy_scale();
    params->attack_kind = (player_attack_kind)owner->get_attack_kind();
    params->damage_scale = owner->get_attack_damage_scale();
    restore_action_type();
}

void TItemWeapon::fire_shot_at_target(Vec *origin, NJS_OBJECT *model, s32 angle) {
    Vec v;
    WeaponEffectDescriptor atk;
    WeaponRangeRecord *range;
    CapturedTargetList *lockon_targets;
    CapturedTarget *item;
    TObjColli *ph;
    CsnHit *hit;
    s32 off;
    if (is_active_in_game()) {
        range = get_weapon_range_record(this, owner->get_attack_kind());
        reset_weapon_effect_descriptor(&atk);
        fill_status_info(&atk);
        VecCopy(&atk.position, origin);
        atk.rotation_y = owner->rotation.y + angle;
        atk.range = range->reach;
        atk.speed = shot_speed;
        atk.model = model;
        atk.texlist = this->texlist;
        init_weapon_effect_descriptor(&atk);
        remap_extra_attack_type();
        hit = trace_from_owner(origin);
        if (hit != NULL) {
            VecCopy(&atk.position, &hit->contact->point);
            atk.flags |= ATTACK_COL_FLAG_INSTANT;
        } else if ((lockon_targets = owner->get_lockon_targets()) != 0 &&
                   lockon_targets->get_captured_target_count() > 0) {
            if ((item = lockon_targets->get_captured_target_entry(0)) != 0) {
                if ((ph = find_entity_by_id(item->get_uid())) != NULL && ph->bodies != NULL) {
                    VecCopy(&v, &ph->bodies[item->get_captured_target_collider_index()].center);
                    subtract_vector(&v, origin);
                    push_matrix_from(identity_matrix);
                    rotate_matrix_y(0, angle);
                    transform_point_by_current_matrix(&v.x, &atk.direction);
                    atk.flags |= ATTACK_COL_FLAG_AIMED;
                    pop_matrix();
                }
            }
        }
        if (atk.attack_kind == PLAYER_ATTACK_KIND_SPECIAL && !this->is_identified()) {
            atk.accuracy *= 0.1f;
        }
        TItemAttackCol::create(tl_05, &atk);
        this->restore_action_type();
    }
}

void TItemWeaponTsumikiri::spawn_pg_effect(const Vec *origin, s32 item, f32 radius) {
    ItemEffPGParams prm;
    if (item < 0 || item >= 200) {
        return;
    }
    if (!is_active_in_game()) {
        return;
    }
    remap_extra_attack_type();
    prm.init_params();
    fill_status_info(&prm);
    VecCopy(&prm.position, origin);
    prm.max_radius = radius;
    prm.model = this->second_model;
    prm.texture_list = this->texlist;
    if (owner->is_locally_controlled()) {
        TItemEffPG::create(tl_05, &prm);
    } else {
        TItemEffPG::create(tl_05, &prm, item);
    }
    this->restore_action_type();
}

u32 TItemWeapon::pack_weapon_trail_color() {
    NJS_ARGB w = get_weapon_color();
    return ((u32)(255.0f * w.a) << 24 | (u32)(255.0f * w.r) << 16 | (u32)(255.0f * w.g) << 8) | (u32)(255.0f * w.b);
}

void TItemWeapon::create_weapon_trail_effects() {
    u32 flags = pack_weapon_trail_color() & 0x8FFFFFFF;
    s32 i;
    if (effect_objects != NULL) {
        for (i = 0; i != ARRAY_COUNT(trail_start_joints); i++) {
            if (trail_start_joints[i] != -1) {
                trails[i] = new TItemEffectWeapon(effect_objects, flags);
            }
            if (trails[i] != NULL && test_actor_flags(0x2000)) {
                trails[i]->set_flags(1);
            }
        }
    }
}

void TItemWeapon::update_trail_slot(s32 slot) {
    Vec a;
    Vec b;
    if (!is_default_camera()) {
        return;
    }
    if (has_no_defer_render()) {
        return;
    }
    if (!owner->test_action_mask(PLAYER_ACTION_MASK_ATTACK)) {
        return;
    }
    if (owner->test_motion_blending()) {
        return;
    }
    if (main_task.get_task_flags() & 0x78) {
        return;
    }
    if (trails[slot] != NULL) {
        get_joint_position(trail_start_joints[slot], &a);
        get_joint_position(trail_end_joints[slot], &b);
        trails[slot]->push_trail_interpolated(&a.x, &b.x);
    }
}

void TItemWeapon::refresh_special() {
    if (!is_identified()) {
        special_selector &= 0x7F;
    }
    apply_model_params();
}

s32 TItemWeapon::is_identified() {
    TItemData data;

    data.init();
    copy_to_item_data(&data);
    return data.check_item_flags();
}

void TItemWeapon::apply_model_params() {
    s16 model_id;
    s16 model_param;

    get_weapon_special_type_amount(special_selector & 0x3F, &model_id, &model_param);
    owner->set_model_id(model_id);
    owner->set_model_param(model_param);
    owner->recalc_stats();
}

void TItemWeapon::call_impact_callback(const Vec *start, Vec *end) {
    if (impact_callback != NULL) {
        impact_callback(tl_05, this, start, end);
    }
}

Vec *TItemWeapon::get_center() {
    TObjPlayer *player = owner;
    if (player != NULL) {
        player->get_anim_node_position(48, &held_position);
    }
    return &held_position;
}

void TItemWeapon::set_equip_done_unless_on_ground(TObject *object) {
    if (object != NULL) {
        TItemWeapon *weapon = static_cast<TItemWeapon *>(object);
        if (weapon->get_mode() != ITEM_MODE_GROUND) {
            weapon->set_equip_done();
        }
    }
}

void TItemWeapon::roll_technique() {
    previous_technique_roll = technique_roll;
    send_activate_effect((s32)((f32)technique_roll_range * ((1.0f / 32768.0f) * (f32)rand())));
}

void TItemWeapon::activate_effect(s32 effect) {
    technique_roll = effect;
}

void TItemWeapon::carry_over_stats(TItemData *data, TItem *item) {
    TItemWeapon *weapon = static_cast<TItemWeapon *>(item);
    memcpy(data->data1.data_u8 + 6, weapon->attributes, sizeof(weapon->attributes));
}

void TItemWeapon::emit_marker_effects() {}

void TItemWeapon::update_attack() {}

void TItemWeapon::update_idle() {}

void TItemWeapon::draw_held_model() {}

void TItemWeapon::update_weapon() {}

void TItemWeapon::on_equipped() {}

void TItemWeapon::on_unequipped() {}

void TItemWeapon::init_weapon_effect_descriptor(WeaponEffectDescriptor *desc) {}

void TItemWeapon::transform_model_node() {}

CsnHit *TItemWeapon::trace_from_owner(Vec *point) {
    Vec from;
    VecCopy(&from, &owner->body_center);
    from.y = point->y;
    return csnVector(&from, point, 0x8100);
}

void TItemWeapon::remap_extra_attack_type() {
    if ((this->test_weapon_flags(WEAPON_FLAG_SPECIAL_AS_HEAVY) != 0) &&
        (owner->attack_state.get_validated_attack_kind() == PLAYER_ATTACK_KIND_SPECIAL)) {
        if (this->test_weapon_flags(WEAPON_FLAG_SPECIAL_AS_NORMAL) != 0) {
            owner->attack_state.set_attack_kind(PLAYER_ATTACK_KIND_NORMAL);
        } else {
            owner->attack_state.set_attack_kind(PLAYER_ATTACK_KIND_HEAVY);
        }
        set_weapon_flags(WEAPON_FLAG_ATTACK_KIND_REMAPPED);
    }
}

void TItemWeapon::restore_action_type() {
    if (test_weapon_flags(WEAPON_FLAG_ATTACK_KIND_REMAPPED) != 0) {
        owner->attack_state.set_attack_kind(PLAYER_ATTACK_KIND_SPECIAL);
        clear_weapon_flags(WEAPON_FLAG_ATTACK_KIND_REMAPPED);
    }
}

void TItemWeapon::spawn_light_task() {
    Vec direction = weapon_light_direction;
    NJS_ARGB color = weapon_light_color;
    new TTecLight(0.2f, &color, &direction, 1, owner, tl_07);
}

s32 TItemWeapon::is_special_attack() {
    if ((owner->get_attack_kind() == PLAYER_ATTACK_KIND_SPECIAL) && (is_identified() == 1)) {
        return 1;
    }
    return 0;
}

void TItemWeapon::drain_owner_hp_fraction(f32 fraction) {
    if (owner != NULL) {
        owner->subtract_actor_hp(fraction * (f32)((TObjAction *)owner)->get_hpmax());
    }
}

void TItemWeapon::set_weapon_category_flags() {
    s32 r = this->get_attack_flags();
    u32 flags = WEAPON_FLAG_RANGED;
    if (r & WEAPON_ATTACK_MELEE) {
        flags = WEAPON_FLAG_MELEE;
    }
    set_weapon_flags(flags);
}

void TItemWpnOriginalName::set_special_selector(u8 value) {
    special_selector = value;
}

u8 TItemWeapon::get_special_selector() {
    return special_selector;
}

s32 weapon_has_extra_attack(TItemWeapon *weapon) {
    if ((weapon->test_weapon_flags(WEAPON_FLAG_STATUS_SPECIAL_ATTACK | WEAPON_FLAG_SPECIAL_AS_HEAVY) != 0) ||
        (weapon->special_selector != WEAPON_SPECIAL_ID_NONE)) {
        return 1;
    }
    return 0;
}
