#ifndef PSO_WEAPON_TITEMWEAPON_H
#define PSO_WEAPON_TITEMWEAPON_H
#include "types.h"
#include <stddef.h>
#include "pso/item/TItemEquipBase.h"
#include "pso/item/item_pmt.h"
#include "pso/weapon/WeaponEffectDescriptor.h"
#include <dolphin/mtx/GeoTypes.h>

struct TItem;
struct TItemData;
struct CsnHit;
class TItemEffectWeapon;
class TObjChara;
struct TObjPlayer;

struct WeaponMotionRecord {
    u32 unknown;
    u32 frame_count;
};

struct TItemWeapon;

// hit_callback: (task layer, weapon, target, extra).
typedef s32 (*WeaponHitCallback)(TObject *layer, void *weapon, u16 target, s32 extra);
// impact_callback: (task layer, weapon, shot start, wall hit point).
typedef void (*WeaponImpactCallback)(TObject *layer, TItemEquipBase *weapon, const Vec *start, Vec *end);
// shot_callback: draws a shot from origin to end over frames.
class TItemShoot;
typedef TItemShoot *(*WeaponShotCallback)(TItemWeapon *weapon, const Vec *origin, const Vec *end, f32 frames);

// TItemWeapon::weapon_flags.
enum weapon_flag {
    WEAPON_FLAG_NO_DEFAULT_MODEL_DRAW = 0x1, // update_trails and the shadow pass don't draw the model themselves
    WEAPON_FLAG_NO_DEFAULT_ATTACK = 0x2,     // perform_action leaves the attack to the class (no default shot or hit)
    WEAPON_FLAG_MODEL_LOADED = 0x4,          // on_model_loaded
    WEAPON_FLAG_EQUIP_DONE = 0x8,            // the equip effect is over (on_equip); drawn only with MODEL_LOADED
    WEAPON_FLAG_ATTACKING = 0x10,            // the owner is in an attack stage (update_equipped)
    WEAPON_FLAG_SPECIAL_AS_HEAVY = 0x20,     // remap_extra_attack_type makes a special attack a heavy one
    WEAPON_FLAG_HIDDEN = 0x80,               // not drawn (nothing sets it)
    WEAPON_FLAG_NO_MODEL = 0x100,            // equipped without a model (on_equip); update_equipped does nothing
    WEAPON_FLAG_BOTH_HANDS = 0x200,          // on_equip plays the equip effect at both hands
    WEAPON_FLAG_MODEL_IN_BOTH_HANDS = 0x400, // the model is drawn, with a trail, at both hands
    WEAPON_FLAG_DEFERRED_DRAW = 0x800,       // drawn by TEquippedWeaponDrawTask
    WEAPON_FLAG_NO_SHADOW = 0x1000,          // (nothing sets it)
    WEAPON_FLAG_INDIRECT_EFFECT = 0x4000,    // update_equipped requests the particle indirect effect (nothing sets it)
    WEAPON_FLAG_SHOT_MODEL = 0x8000,         // perform_action fires second_model at the target
    WEAPON_FLAG_RANGED = 0x10000,            // set_weapon_category_flags: without WEAPON_ATTACK_MELEE
    WEAPON_FLAG_MELEE = 0x20000,  // set_weapon_category_flags: WEAPON_ATTACK_MELEE; perform_action hits, not shoots
    WEAPON_FLAG_RUMBLE = 0x40000, // WEAPON_PARAM_RUMBLE: perform_action rumbles the pad
    WEAPON_FLAG_SPECIAL_RUMBLE = 0x80000,     // WEAPON_PARAM_SPECIAL_RUMBLE: rumbles on an identified special attack
    WEAPON_FLAG_SPECIAL_AS_NORMAL = 0x100000, // with SPECIAL_AS_HEAVY: a normal attack instead
    WEAPON_FLAG_STATUS_SPECIAL_ATTACK = 0x400000, // the Jellen and Zalure S-rank weapons' special attack
    WEAPON_FLAG_WHOLE_MODEL = 0x800000,           // drawn with draw_chunk_object, not node by node
    WEAPON_FLAG_ACTION_DONE = 0x1000000,          // perform_action ran in this attack stage
    WEAPON_FLAG_PHOTON_FADING = 0x2000000,        // photon_phase is falling (advance_weapon_photon_phase)
    WEAPON_FLAG_ATTACK_KIND_REMAPPED = 0x4000000, // remap_extra_attack_type changed the attack kind
};

// What TItemWeapon::get_attack_flags returns: whether the weapon hits (update_active_game_effect) or shoots
// (launch_shot), and whether it locks on to more than one target.
enum weapon_attack_flag {
    WEAPON_ATTACK_MELEE = 0x1,
    WEAPON_ATTACK_RANGED = 0x2,
    WEAPON_ATTACK_MULTI_TARGET = 0x4, // nothing reads it
};

// The base of every weapon: the equipped weapon's attacks, its trails and
// the technique it rolls.
struct TItemWeapon : public TItemEquipBase {
    TItemWeapon(TObject *parent, u8 *item);
    virtual ~TItemWeapon();
    s32 get_tp();
    void update_active_game_effect();
    void launch_rare_weapon_special(Vec *origin, s32 enable, f32 scale);
    void fill_status_info(AttackColParams *params);
    void drain_owner_hp_fraction(f32);
    virtual Vec *get_center();
    virtual void update_owned();
    virtual void update_equipped();
    // A technique roll (send_activate_effect from roll_technique).
    virtual void activate_effect(s32 effect);
    virtual void write_item_data(TItemData *data);
    virtual void render_equipped();
    virtual void render_equipped_shadow();
    virtual void render_equipped_deferred();
    virtual void perform_action();
    virtual u32 get_attack_flags();
    virtual void refresh_special();
    virtual s32 is_identified();
    virtual u8 get_motion_type();
    virtual void on_equip();
    virtual void on_unequip();
    virtual void request_equipped_model();
    virtual void release_model();
    virtual void apply_owner_bonuses();
    virtual void remove_owner_bonuses();
    virtual void on_model_loaded();
    // The virtuals every weapon adds.
    virtual s32 launch_shot(Vec *origin, s32 target, s32 angle, s32 apply);
    virtual void emit_marker_effects();
    virtual void update_attack();
    virtual void update_idle();
    // Every equipped render pass (render_equipped, _shadow, _deferred) runs it
    // before the trails: weapons with their own hand models draw them here.
    virtual void draw_held_model();
    virtual void update_weapon();
    // Run last by on_equip and on_unequip; subclasses reset their own state.
    virtual void on_equipped();
    virtual void on_unequipped();
    virtual void init_weapon_effect_descriptor(WeaponEffectDescriptor *desc);
    // Run for each node of the weapon model as draw_weapon_model draws it
    // (apply_weapon_node_material), to move or turn that node.
    virtual void transform_model_node();
    // attack_kind 0 physical, 1 physical with knockback, 2 the weapon
    // special; body indexes the target's collision bodies.
    virtual void deliver_hit(TObjPlayer *attacker, TObjChara *target, s32 attack_kind, f32 scale, s32 body);

    // Copies what an item of this class keeps when it is replaced by a new
    // item code (replace_item_with_new_code) into the new item's data.
    static void carry_over_stats(TItemData *data, TItem *item);
    void fire_shot_at_target(Vec *origin, NJS_OBJECT *model, s32 angle);
    // csnVector from the owner's centre at point's height to point: the
    // wall in between, or NULL.
    CsnHit *trace_from_owner(Vec *point);
    void remap_extra_attack_type();
    void draw_weapon_model();
    // Draws the weapon model attached to the owner's `joint`, then restores the attach joint.
    void draw_weapon_at_joint(s8 joint);
    void create_weapon_trail_effects();
    // The weapon row of item_class_load_unload_table.
    static void load_data();
    static void free();
    void apply_model_params();
    void spawn_light_task();
    void set_weapon_category_flags();
    // weapon_flags
    u32 test_weapon_flags(u32 mask);
    void set_weapon_flags(u32 mask);
    void clear_weapon_flags(u32 mask);
    void set_flag_8();
    // Timer callback of on_equip: sets WEAPON_FLAG_EQUIP_DONE on the weapon unless it is on the ground.
    static void set_flag_8_unless_on_ground(TObject *object);
    // Calls impact_callback (if set) with the task layer, this, and both arguments.
    void call_impact_callback(const Vec *start, Vec *end);
    void set_model_node_callback(void (*callback)(NJS_OBJECT *));
    void advance_weapon_photon_phase();
    // The photon colour (blended by photon_phase), white when the weapon has none.
    NJS_ARGB get_weapon_color();
    s32 is_active_in_game();
    void roll_technique();
    // The owner makes a special attack and the weapon is identified.
    s32 is_mode_two_and_ready();
    u8 get_special_selector();
    void restore_action_type();
    s32 get_attack_stage();
    void update_trails();
    // Extends trail slot from its start to its end joint (draw_icon).
    void update_trail_slot(s32 slot);
    // Where a joint of the owner's model is on screen (-1, -2: the owner's
    // own points), stored as a Vec at out; 0 without an owner.
    s32 get_joint_position(s32 joint, Vec *out);
    void set_technique_roll_range(s32 range);
    void set_color_node(s16 node);
    // get_joint_position of gun_point_joint, where shots start.
    void get_gun_point(Vec *out);
    void sample_dual_muzzles(Vec *primary, Vec *secondary);

    TItemEffectWeapon *trails[4];
    s8 trail_start_joints[4]; // set_weapon_trail_joints
    s8 trail_end_joints[4];
    u8 attributes[6]; // the item's three attribute pairs
    u8 pad_1aa[0x1AC - 0x1AA];
    Vec held_position; // the owner's joint 0x30, where get_center puts it
    u32 weapon_flags;  // weapon_flag bits
    s32 technique_roll;
    s32 previous_technique_roll;
    s32 technique_roll_range;
    f32 photon_phase;    // 0..1, advance_weapon_photon_phase
    s16 color_node;      // WeaponParams::color_node, -1 without a photon colour
    s16 gun_point_joint; // get_gun_point
    u8 pad_1d0[0x1D1 - 0x1D0];
    u8 grind;
    u8 special_selector;
    u8 motion_type; // get_motion_type
    s32 stage;
    f32 motion_frame;
    WeaponParams *parameters; // the weapon's item parameter record
    // The technique boosts it gives (register_technique_boosts).
    const TechniqueBoostParam *technique_boosts;
    f32 shot_speed;      // distance a shot covers per frame
    s16 photon_color_id; // get_photon_color_record, -1 for none
    u8 pad_1ea[0x1EC - 0x1EA];
    WeaponImpactCallback impact_callback; // when a shot hits a wall (spawn_land_hit_effect)
    WeaponShotCallback shot_callback;     // draws the shot (create_gun_shot)
    WeaponHitCallback hit_callback;       // deliver_hit, on the target hit
};

LAYOUT_ASSERT(WeaponTrailsOffset, offsetof(TItemWeapon, trails) == 0x18C);
LAYOUT_ASSERT(WeaponTechniqueRollOffset, offsetof(TItemWeapon, technique_roll) == 0x1BC);
LAYOUT_ASSERT(WeaponPreviousTechniqueRollOffset, offsetof(TItemWeapon, previous_technique_roll) == 0x1C0);
LAYOUT_ASSERT(WeaponTechniqueRollRangeOffset, offsetof(TItemWeapon, technique_roll_range) == 0x1C4);
LAYOUT_ASSERT(WeaponSpecialSelectorOffset, offsetof(TItemWeapon, special_selector) == 0x1D2);
LAYOUT_ASSERT(WeaponAttributesOffset, offsetof(TItemWeapon, attributes) == 0x1A4);
LAYOUT_ASSERT(WeaponGrindOffset, offsetof(TItemWeapon, grind) == 0x1D1);
LAYOUT_ASSERT(WeaponStageOffset, offsetof(TItemWeapon, stage) == 0x1D4);
LAYOUT_ASSERT(WeaponFrameOffset, offsetof(TItemWeapon, motion_frame) == 0x1D8);
LAYOUT_ASSERT(WeaponTechniqueBoostsOffset, offsetof(TItemWeapon, technique_boosts) == 0x1E0);
LAYOUT_ASSERT(WeaponPhotonPhaseOffset, offsetof(TItemWeapon, photon_phase) == 0x1C8);
LAYOUT_ASSERT(WeaponPhotonColorOffset, offsetof(TItemWeapon, photon_color_id) == 0x1E8);
LAYOUT_ASSERT(WeaponParamsSpecialOffset, offsetof(WeaponParams, special) == 0x18);
LAYOUT_ASSERT(WeaponFlagsOffset, offsetof(TItemWeapon, weapon_flags) == 0x1B8);
LAYOUT_ASSERT(WeaponShotSpeedOffset, offsetof(TItemWeapon, shot_speed) == 0x1E4);
LAYOUT_ASSERT(WeaponShotCallbackOffset, offsetof(TItemWeapon, shot_callback) == 0x1F0);
LAYOUT_ASSERT(WeaponGunPointOffset, offsetof(TItemWeapon, gun_point_joint) == 0x1CE);
LAYOUT_ASSERT(WeaponHitCallbackOffset, offsetof(TItemWeapon, hit_callback) == 0x1F4);
LAYOUT_ASSERT(WeaponBaseSize, sizeof(TItemWeapon) == 0x1F8);
// CodeWarrior: get_weapon_color with its result buffer, for the callers that pass its temporary to copy_argb.
#ifdef __MWERKS__
extern "C" void get_weapon_color__11TItemWeaponFv(NJS_ARGB *color, TItemWeapon *weapon);
#endif
void set_weapon_trail_joints(TItemWeapon *weapon, s32 trail, s32 start_joint, s32 end_joint);
void increment_model_node_counter(void);
// weapon_factory_table's entry for weapons without a class of their own.
TItem *create_common_weapon(u8 *item);
// A grinder use: raises grind by amount, capped at the weapon's max_grind.
s32 add_weapon_grind(TItemWeapon *weapon, u8 amount);
MtxP get_model_joint_matrix(TObjPlayer *player, int joint);
void reset_model_node_counter(void);
// The model node the weapon draw callback is at (counted by increment_model_node_counter).
int get_model_node_counter(void);

// An S-rank weapon's model id for each of its motion types.
struct SRankModelIds {
    u8 models[15];
};

extern const SRankModelIds srank_weapon_model_ids;
// The direction and colour of the light a weapon casts.
extern Vec weapon_light_direction;
extern NJS_ARGB weapon_light_color;

#endif
