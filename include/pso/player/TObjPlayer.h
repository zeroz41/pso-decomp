#ifndef PSO_PLAYER_TOBJPLAYER_H
#define PSO_PLAYER_TOBJPLAYER_H

#include "types.h"
#include "dolphin/mtx/GeoTypes.h"
#include "pso/object/base/EntityId.h"

struct NJS_OBJECT;
struct NJS_TEXLIST;
struct PhotonBlastRequest;
struct PhotonBlastRequestSlot;
struct PhotonBlastRegistry;
class TFontPlayerStatusHelp;
#include "pso/player/PhotonBlastGauge.h"
#include "pso/player/PlayerTechniqueState.h"
#include "pso/player/PlayerTechniqueStateLevels.h"
#include "pso/player/PlayerPadBinding.h"
#include "pso/player/TPlyDispConfig.h"
#include "pso/player/MaterialUsage.h"
#include "pso/player/PlayerFollowParticles.h"
#include "pso/player/PlayerClassFlags.h"
#include "pso/player/PlayerStats.h"
#include "pso/player/PlayerAttackParams.h"
#include "pso/object/base/TObjAction.h"
#include "pso/player/PlayerAttackController.h"
#include "pso/player/PlayerTelepipe.h"
#include "pso/player/PlayerGuildCardTag.h"
#include "pso/system/data/FlagWord.h"
#include "pso/player/PlayerTrapCounts.h"
#include "pso/player/MovementHold.h"
#include "pso/player/PlayerPkState.h"
#include "pso/player/PhotonChairSeat.h"
#include "pso/ui/window/ActionPaletteTag.h"
#include "pso/player/TPlyMotionCtrl.h"
#include "pso/player/PlayerBattleScore.h"
#include "pso/ui/charcreate/CharacterAppearance.h"
#include "pso/ui/charcreate/CharacterCreationTextureCache.h"
#include "pso/system/NinjaTypes.h"
#include <stddef.h>

// True for a player this console drives, and for no player at all.
#define IS_NOT_REMOTE_PLAYER(p) ((p) == NULL || !(p)->is_remotely_controlled())

// The player's action palette selection (TObjPlayer::action_palette_state):
// the tag's mode/slot pick the palette entry the player last used.
struct PlayerActionPaletteState {
    u32 disabled_slots; // bit n blocks palette slot n
    gc_tag tag;

    PlayerActionPaletteState();
    virtual ~PlayerActionPaletteState();
    void init_tag();
    u8 get_mode() const;
    u8 get_slot() const;
    void set_mode(u8 mode);
    void set_slot(u8 slot);
    s32 is_slot_enabled(s32 slot);
    void enable_all_slots();
    void enable_slot(s32 slot);
    void disable_slot(s32 slot);
};

LAYOUT_ASSERT(PlayerActionPaletteTagOffset, offsetof(PlayerActionPaletteState, tag) == 4);

// A player's action state (TObjAction::mode): set_action_state enters one and
// run_action_state_phase dispatches its phases to the state's handler. 0 and 17
// have none.
enum player_action_state {
    PLAYER_ACTION_IDLE = 1,
    PLAYER_ACTION_WALK = 2,
    PLAYER_ACTION_WALK_UNUSED = 3, // the walk animation; its phases do nothing
    PLAYER_ACTION_RUN = 4,
    PLAYER_ACTION_ATTACK1 = 5,
    PLAYER_ACTION_ATTACK2 = 6,
    PLAYER_ACTION_ATTACK3 = 7,
    PLAYER_ACTION_TECHNIQUE = 8,
    PLAYER_ACTION_PHOTON_BLAST = 9,
    PLAYER_ACTION_GUARD = 10,
    PLAYER_ACTION_SET_ANGLE = 11, // 6x51 set angle; keeps moving with the interact animation
    PLAYER_ACTION_SWITCH_INTERACTION = 12,
    PLAYER_ACTION_HURT = 13,
    PLAYER_ACTION_KNOCKED_DOWN = 14,
    PLAYER_ACTION_DEATH = 15,
    PLAYER_ACTION_SERVICE_HOLD = 16,
    PLAYER_ACTION_REVIVAL = 18,
    PLAYER_ACTION_FREEZE = 19,
    PLAYER_ACTION_WARP = 20,         // 6x55 intra-map warp
    PLAYER_ACTION_SET_POSITION = 21, // 6x56 set position and angle
    PLAYER_ACTION_OFF_FLOOR = 22,
    PLAYER_ACTION_LOBBY_ANIMATION = 23,
    PLAYER_ACTION_LOBBY_CHAIR = 24,
};

// Bits of TObjAction::mode_mask (1 << the action state), as test_action_mask
// takes them.
enum player_action_mask {
    PLAYER_ACTION_MASK_IDLE = 0x2,
    PLAYER_ACTION_MASK_WALK = 0x4,
    PLAYER_ACTION_MASK_RUN = 0x10,
    PLAYER_ACTION_MASK_ATTACK1 = 0x20,
    PLAYER_ACTION_MASK_ATTACK2 = 0x40,
    PLAYER_ACTION_MASK_ATTACK3 = 0x80,
    PLAYER_ACTION_MASK_ATTACK = 0xE0, // any of the three attack stages
    PLAYER_ACTION_MASK_TECHNIQUE = 0x100,
    PLAYER_ACTION_MASK_PHOTON_BLAST = 0x200,
    PLAYER_ACTION_MASK_GUARD = 0x400,
    PLAYER_ACTION_MASK_SWITCH_INTERACTION = 0x1000,
    PLAYER_ACTION_MASK_HURT = 0x2000,
    PLAYER_ACTION_MASK_KNOCKED_DOWN = 0x4000,
    PLAYER_ACTION_MASK_DEATH = 0x8000,
    PLAYER_ACTION_MASK_SERVICE_HOLD = 0x10000,
    PLAYER_ACTION_MASK_REVIVAL = 0x40000,
    PLAYER_ACTION_MASK_FREEZE = 0x80000,
    PLAYER_ACTION_MASK_WARP = 0x100000,
    PLAYER_ACTION_MASK_SET_POSITION = 0x200000,
    PLAYER_ACTION_MASK_OFF_FLOOR = 0x400000,
    PLAYER_ACTION_MASK_LOBBY_ANIMATION = 0x800000,
    PLAYER_ACTION_MASK_LOBBY_CHAIR = 0x1000000,
};

// The phase run_action_state_phase runs on an action state, named after the
// handlers each state has for it. LOCAL and REMOTE are named for who runs them
// (run_control_state_phases): their handlers have no common meaning.
enum player_action_phase {
    PLAYER_ACTION_PHASE_ENTER = 0,
    PLAYER_ACTION_PHASE_UPDATE = 1, // every frame, from run_task
    PLAYER_ACTION_PHASE_INPUT = 2,
    // run last on a player this machine controls: after STATUS_ACTION and INPUT
    // while control_state is LOCAL, after STATUS_ACTION while it is LOCAL_NPC or SCRIPT
    PLAYER_ACTION_PHASE_LOCAL = 3,
    PLAYER_ACTION_PHASE_REQUEST = 5, // sends the packet that enters the state
    PLAYER_ACTION_PHASE_EXIT = 6,
    PLAYER_ACTION_PHASE_STATUS_ACTION = 7,
    PLAYER_ACTION_PHASE_REMOTE = 8, // run instead of the others while control_state is REMOTE
};

// The slots of TObjPlayer::equipped_items; an equippable item names its slot with
// TItem::get_attach_slot. No item class attaches to the slots without a name here.
enum equip_slot {
    EQUIP_SLOT_MAG = 1,
    EQUIP_SLOT_ARMOR = 2,
    EQUIP_SLOT_SHIELD = 3,
    EQUIP_SLOT_WEAPON = 6,
    EQUIP_SLOT_UNIT_1 = 9,
    EQUIP_SLOT_UNIT_2 = 10,
    EQUIP_SLOT_UNIT_3 = 11,
    EQUIP_SLOT_UNIT_4 = 12,
    EQUIP_SLOT_COUNT = 13,
};

struct TItem;

// TObjPlayer::marker_position: the point above the head (calc_marker_position) where the
// lobby marker is drawn; starts at the origin.
struct PlayerMarkerPosition : Vec {
    PlayerMarkerPosition();
};

// TObjPlayer::equipped_items: the item held in each equip slot (equip_slot).
struct EquippedItems {
    TItem *items[EQUIP_SLOT_COUNT];

    EquippedItems();
    // Empties the equip slots.
    void clear();
};

// An equipped item and the slot it sits in, kept while apply_battle_level_reset rebuilds the stats.
struct EquippedItemSlot {
    EquippedItemSlot();

    s16 slot;
    TItem *item;
};

s32 is_count_positive(s32 *count);

// TObjPlayer + 0x6AC: a ring of the player's last 16 ground positions. update_position_history
// steps index and stores position.x and position.z through set_position_history_entry.
struct MovementHistoryEntry {
    f32 x;
    f32 z;
};

struct MovementHistory {
    s32 index;
    MovementHistoryEntry entries[16];

    MovementHistory();
};

void clear_movement_history(MovementHistory *history);

LAYOUT_ASSERT(MovementHistory_size, sizeof(MovementHistory) == 0x84);

// One of the follow-camera offsets a shrunken player's camera uses.
struct PlayerCameraOffset : Vec {
    PlayerCameraOffset();
    void set(f32 x, f32 y, f32 z);
    Vec *get();
};

struct PlayerCameraOffsets {
    PlayerCameraOffsets();

    PlayerCameraOffset position;
    PlayerCameraOffset target;
};

// TObjPlayer + 0x5B0: the shrink state (quest opcodes shrink/unshrink, packets 6x87/6x88).
struct PlayerScaleState {
    PlayerScaleState();
    void init();
    void set_scalar(f32 scalar);
    void set_scale(f32 scale);
    Vec *get_scale();
    void set_actor_id(u16 id);
    u16 get_actor_id();
    // Bit 0: the player is drawn at scalar times its size.
    int is_scaled();
    f32 get_scalar();
    void shrink(f32 scalar);
    void clear_shrink_flag();
    void request_shrink();
    void request_size_restore();
    void update_camera();

    u16 actor_id;
    u16 padding;
    FlagWord flags;
    f32 scalar;
    Vec scale;
    PlayerCameraOffsets camera;
};

LAYOUT_ASSERT(PlayerScaleState_size, sizeof(PlayerScaleState) == 0x30);
LAYOUT_ASSERT(PlayerScaleFlagsOffset, offsetof(PlayerScaleState, flags) == 4);
LAYOUT_ASSERT(PlayerScaleCameraOffset, offsetof(PlayerScaleState, camera) == 0x18);

struct TObjPlayer;

// (name inferred) A player's walk/run speed, at TObjPlayer+0x5E0: update_run_movement and
// update_walk_movement scale the heading by speed.
struct PlayerMoveSpeed {
    PlayerMoveSpeed();
    void reset();
    f32 get_speed();
    void set_speed(f32 v);
    f32 get_unscaled_speed();
    void set_unscaled_speed(f32 v);
    s32 get_run_counter();
    void set_run_counter(s32 v);
    void increment_run_counter();
    f32 calc_speed(TObjPlayer *player, f32 speed);
    f32 calc_speed(TObjPlayer *player);
    void update(TObjPlayer *player, f32 speed);
    void update(TObjPlayer *player);

    f32 speed;
    s32 run_counter;
    f32 unscaled_speed; // (name inferred) speed before the player's scale_state scalar
    FlagWord flags;     // 4: move target reached or blocked; 8: slowed to 0.75
};

LAYOUT_ASSERT(PlayerMoveSpeed_size, sizeof(PlayerMoveSpeed) == 0x10);

// (name inferred) The action/animation a player is playing, at TObjPlayer+0x5F0;
// handle_6x52_set_animation_state and send_6x52_animation_state copy it to and from
// the 6x52 packet.
struct PlayerAnimationState {
    PlayerAnimationState();
    void reset();
    void set_state(s16 v);
    void set_action_id(s16 v);
    s16 get_action_id();
    void set_angle(s32 v);
    s32 get_angle();
    void set_animation(s16 v);
    s16 get_animation();
    s16 get_state();

    s16 state;
    s16 action_id;
    s32 angle;     // (name inferred) set from rotation_y
    s16 animation; // (name inferred) idle animation or requested_action
};

LAYOUT_ASSERT(PlayerAnimationState_size, sizeof(PlayerAnimationState) == 0xC);

// (name inferred) How far a dead player's body sinks, at TObjPlayer+0x5FC; update_death_pose
// advances progress and draw_body adds offset to the drawn height.
struct PlayerDeathSink {
    PlayerDeathSink();
    void reset();
    void set_progress(f32 v);
    void add_progress(f32 step);
    void update_offset();
    void calc_height(TObjPlayer *player);

    f32 offset;   // height * progress
    f32 height;   // (name inferred) clamped to -4..3 by calc_height
    f32 progress; // (name inferred) 0..1
};

LAYOUT_ASSERT(PlayerDeathSink_size, sizeof(PlayerDeathSink) == 0xC);

// A player's model draw state, saved around the body draw (save fills the
// first four fields, restore puts them back), and the constant colour the body
// is drawn with while it is translucent.
struct RenderMaterialState {
    s32 render_flags;     // model_render_flags
    s32 polygon_and_mask; // chunk_polygon_flags_and_mask
    s32 polygon_or_mask;  // chunk_polygon_flags_or_mask
    NJS_ARGB color;       // model_material_color
    NJS_ARGB fade_color;  // fade_color.a is the opacity, 1.0 opaque

    RenderMaterialState();
    f32 get_alpha();
    void save();
    void restore();
    void reset_fade_color();
    void reset_opacity();
};

// TObjPlayer + 0x634: the fade-in of a player who appears. update counts delay down in
// WAITING and starts the fade, raises the alpha by 0.1 a frame in FADING_IN and ends in
// SHOWN. The body stays hidden and without collision until the fade starts.
struct PlayerAppearFade {
    enum State {
        WAITING = 0,
        FADING_IN = 1,
        SHOWN = 2,
    };

    u16 client_id;
    s16 delay;
    s32 state;

    PlayerAppearFade();
    void reset();
    void set_client_id(u16 id);
    s32 is_shown();
    void begin();
    void update();
    BOOL is_fading();
};

LAYOUT_ASSERT(PlayerAppearFade_size, sizeof(PlayerAppearFade) == 0x8);

// qst_op_start_battlebgm and qst_op_end_battlebgm drive it; for the local player
// update_music runs it each frame and requests the battle music while the
// player's room has active enemies. Flag 1: battle music requested; flag 2: a
// quest holds the music (update_music leaves it alone).
struct BattleMusicState {
    FlagWord flags;
    // countdown to stop_music (see update_music); stop_music sets -1, which is
    // not ticked
    s32 timer;

    BattleMusicState();
    void reset();
    void clear_quest_held();
    void set_quest_held();
    void stop_music();
    void start_music();
    s32 tick_battle_music_timer();
    void update_music(TObjPlayer *player);
    int is_quest_held();
    void set_stop_timer(s32 v);
    void clear_battle_music_request();
    int is_battle_music_requested();
};

// The surface bits of the ground under the player, cleared when built.
struct ContactSurfaceFlags {
    FlagWord word;

    ContactSurfaceFlags();
    ~ContactSurfaceFlags();
    void reset();
};

// The flags of a ContactSurfaceState (set_grass, set_water, set_sand, set_foot_stamp).
enum contact_surface_flag {
    CONTACT_SURFACE_GRASS = 0x2,
    CONTACT_SURFACE_WATER = 0x4,
    CONTACT_SURFACE_SAND = 0x8,
    CONTACT_SURFACE_FOOT_STAMP = 0x10,
};

// What get_contact_surface_type returns: the first flag set, in this order.
enum contact_surface_type {
    CONTACT_SURFACE_TYPE_NONE = 0,
    CONTACT_SURFACE_TYPE_GRASS = 1,
    CONTACT_SURFACE_TYPE_WATER = 2,
    CONTACT_SURFACE_TYPE_SAND = 3,
    CONTACT_SURFACE_TYPE_FOOT_STAMP = 4,
};

// TObjPlayer + 0x360: get_contact_surface_type reads it for the footstep effects. update_actor_ground_y_at sets one
// flag per surface bit of the ground polygon under the player.
// check_surface_exit starts the timer (150 frames) when the player leaves water or sand, and emit_footstep_effect
// keeps leaving foot stamps while it runs.
struct ContactSurfaceState : ContactSurfaceFlags {
    s32 timer;      // -1 when stopped
    s32 prev_flags; // the flags of the previous frame, stored by save_prev_flags

    ContactSurfaceState();
    ~ContactSurfaceState();
    void init_timer();
    int has_water_ground_flag();
    s32 is_timer_running();
    s32 check_surface_exit();
    void set_timer(s32 v);
    s32 has_water_or_sand(s32 v);
    s32 get_changed_flags();
    int get_flags();
    s32 update_timer();
    void stop_timer();
    void save_prev_flags();
    void set_foot_stamp();
    void set_sand();
    void set_water();
    void set_grass();
    void clear_surface();
    void reset_flags();
    s32 get_contact_surface_type(); // contact_surface_type
    int has_foot_stamp_flag();
    int has_sand_ground_flag();
    int has_grass_ground_flag();
};

// TObjPlayer + 0x658: where a 6x55 intra-map warp puts the player.
// handle_6x55_intra_map_warp fills yaw and destination; the warp action
// counts timer down before it moves the player there.
struct PlayerIntraMapWarp {
    s32 timer;
    s32 yaw;
    Vec destination;

    PlayerIntraMapWarp();
};

LAYOUT_ASSERT(PlayerIntraMapWarp_size, sizeof(PlayerIntraMapWarp) == 0x14);

// TObjPlayer + 0x744: the entity a photon blast is aimed at and the point
// enter_photon_blast_action turns the player towards.
struct PhotonBlastAim {
    u16 target_id;
    s16 target_index; // the part of the target, as in PhotonBlastTarget
    Vec position;

    PhotonBlastAim();
    Vec *get_position();
    Vec *set_position(const Vec *src);
};

LAYOUT_ASSERT(PhotonBlastAim_size, sizeof(PhotonBlastAim) == 0x10);

struct TItemData;
struct PhotonBlastRequest;
struct Angle3;

class TPlyItem;
struct TItemWeapon;
struct TItemEquipBase;
struct ActorBodyHit;
class TItemShoot;
class TItemShootParticle;
class TItemList;
struct TWindowReturnCity;
class TObjHMS_EZRope_Player;
struct TObjHMSRopeSpec;
struct TObjHMSColliderSpec;
class TPlayerLobbyMarker;
class TPlyInventoryItem;
struct TechniqueContactList;
struct EndingPlayerRecord;
struct disp_data_part2;
struct PlayerCastMotionRecord;
struct PlayerSyncRecord;
struct PlayerCharDataEntry;
struct TLockOnCursor;
class LockOnActionSlot;
struct TMovie;
struct CapturedTargetList;
class TPlayerLobbyMarker;
struct PlayerRequirementStats;
struct PlayerAnimTableEntry;
struct PlayerCastMotionRecord;

// The frames a player stays protected from hits (after getting up, being
// hurt, or a mag's invincibility).
struct ProtectionTimer {
    s32 frames;

    ProtectionTimer();
    virtual ~ProtectionTimer();
    s32 get_frames();
    void set_frames(s32 frames);
    void clear();
    void reset();
};

LAYOUT_ASSERT(ProtectionTimer_size, sizeof(ProtectionTimer) == 0x8);

// Three factors that start at 1.0; init_action_provider resets them.
struct UnitScale {
    f32 x;
    f32 y;
    f32 z;

    UnitScale();
    void reset();
};

struct PlayerNpcControl {
    u16 controller_client_id;
    u16 reserved;
    s32 npc_type; // load_npc_player_template index (6x69 npc_type)

    PlayerNpcControl();
};

LAYOUT_ASSERT(PlayerNpcControl_size, sizeof(PlayerNpcControl) == 0x8);

struct ControllerInputContext;

struct StickEscapeDetector {
    s32 last_stick_angle;
    s32 last_turn_frame;
    const ControllerInputContext *input;

    StickEscapeDetector();
    s32 check_input_angle();
};

LAYOUT_ASSERT(StickEscapeDetector_size, sizeof(StickEscapeDetector) == 0xC);

class TPlyCharData;
typedef GC_Mtx PlayerJointMatrixSet[32];
// One player's 64 model joint matrices (0xC00 bytes).
typedef GC_Mtx PlayerModelJointMatrices[64];
extern u32 shared_state_flags;
extern int shared_count;
extern int shared_flag;

// TObjPlayer's class name, which has_name compares.
extern const char *TObjPlayer_name;

// Where a player who leaves the field arrives in the city (TObjPlayer::return_destination).
enum player_return_destination {
    PLAYER_RETURN_MEDICAL_CENTER = 0,
    PLAYER_RETURN_HUNTERS_GUILD = 1,
};

struct TObjPlayer : public TObjAction {
    // TObjAction::phase while the action state is PLAYER_ACTION_WARP (entered at FADE_OUT) or
    // PLAYER_ACTION_SET_POSITION (entered at WAIT_INACTIVE): update_warp_relocation's steps.
    enum warp_phase_id {
        WARP_PHASE_FADE_OUT = 0,      // fades out, then moves to the destination
        WARP_PHASE_WAIT_INACTIVE = 1, // until is_inactive
        WARP_PHASE_APPEAR_DELAY = 2,  // 4 frames hidden, then the appearance effect
        WARP_PHASE_FADE_IN = 3,
        WARP_PHASE_DONE = 4,
    };

    // TObjAction::phase during PLAYER_ACTION_PHOTON_BLAST.
    enum photon_blast_phase_id {
        PHOTON_BLAST_PHASE_WIND_UP = 0,     // the motion runs to its hold frame
        PHOTON_BLAST_PHASE_HOLD = 1,        // sways about the hold frame for the blast's countdown
        PHOTON_BLAST_PHASE_RELEASE = 2,     // the motion runs to the release frame
        PHOTON_BLAST_PHASE_WAIT_LAUNCH = 3, // paused until the blast is launched
        PHOTON_BLAST_PHASE_LAUNCHED = 4,
    };

    // TObjAction::phase during PLAYER_ACTION_TECHNIQUE.
    enum technique_cast_phase_id {
        TECHNIQUE_CAST_PHASE_START = 0,
        TECHNIQUE_CAST_PHASE_CHARGE = 1,      // for the technique's charge time
        TECHNIQUE_CAST_PHASE_RELEASE = 2,     // the motion runs to the cast motion's release frame
        TECHNIQUE_CAST_PHASE_WAIT_LAUNCH = 3, // paused until the cast is paid for and launched
        TECHNIQUE_CAST_PHASE_LAUNCHED = 4,    // for the technique's duration
        TECHNIQUE_CAST_PHASE_DONE = 5,        // back to the idle motion
    };

    // TObjAction::phase during the three attack stages (PLAYER_ACTION_ATTACK1..3).
    enum attack_phase_id {
        ATTACK_PHASE_START = 0,
        ATTACK_PHASE_CHARGE = 1,      // heavy and special attacks: the charge motion
        ATTACK_PHASE_CHARGE_HOLD = 2, // paused until recovery_timer (6 from begin) drops below 0: 7 frames
        ATTACK_PHASE_SWING = 3,       // normal attacks start here
        ATTACK_PHASE_FINISH = 4,      // back to the idle motion
    };

    // TObjAction::phase during PLAYER_ACTION_KNOCKED_DOWN.
    enum knockdown_phase_id {
        KNOCKDOWN_PHASE_FALL = 0,
        KNOCKDOWN_PHASE_DOWN = 1, // on the ground until frame_timer (30) drops below 0: 31 frames
        KNOCKDOWN_PHASE_GET_UP = 2,
    };

    TObjPlayer(TObject *parent, PlayerSyncRecord *record);
    TObjPlayer(TObject *parent, EndingPlayerRecord *src);
    TObjPlayer(TObject *parent, s32 slot, s32 role, TPlyCharData *record);
    // The key function: TObjPlayer.cpp defines it, so __vt__10TObjPlayer is emitted
    // with that TU's data.
    virtual void reset_motion_fields();
    virtual ~TObjPlayer();
    s32 calc_joint_matrices(NJS_MOTION *with, f32 at_frame, Mtx34 *matrices);
    CsnHit *apply_wall_response();
    void apply_battle_level_reset(s32 level);
    void set_action_provider_variant(s16);
    void send_current_position();
    s16 get_idle_animation();
    s16 get_mode_animation(u32 mode);
    s16 get_current_mode_animation();
    void restore_state_on_area_entry();
    void run_control_state_phases();
    void clear_state_flags(s32);
    virtual void get_anim_node_position(s32 node, Vec *out);
    virtual CsnHit *update_actor_ground_y();
    virtual CsnHit *update_actor_ground_y_at(Vec *pos);
    virtual void recalc_stats();
    virtual s32 update_slow_status();
    virtual s32 update_attack_stat_status();
    virtual s32 update_defense_stat_status();
    virtual s32 is_actor_cadence_frame(s32);
    virtual s32 add_actor_exp(s32);
    virtual void resurrect();
    s8 get_class_index();
    s32 can_use_more_materials_for_class();
    virtual void get_pos(Vec *out);
    virtual void apply_switch_attack();
    virtual void enemy_spawn_jellen_effect();
    virtual void trigger_switch_attack();
    virtual void enemy_spawn_zalure_effect();
    virtual f32 receive_physical_attack(TObjAction *attacker, f32 scale);
    virtual s32 update_poison_status();
    virtual s32 update_action_hold_status();
    virtual s32 update_confuse_timer();
    virtual s32 update_movement_status();
    virtual s32 update_shock_clock();
    void gain_photon_blast_charge(f32);
    void spend_photon_blast_charge(f32 charge);
    void gain_photon_blast_chain_charge(f32 amount);
    virtual void send_status_effect_add(DirectAttackPayload effect);
    virtual s32 vfunc_79();
    virtual const char *get_name();
    void set_floor(s32);
    void set_input_mode(s32);
    void set_move_mode(s32);
    void set_move_mode_from_class_flags();
    void init_from_source(PlayerSyncRecord *record);
    void init_control_mode(s32);
    s32 get_controller_port();
    void load_char_data(PlayerSyncRecord *record);
    void destroy_owned_object();
    void init_collision_body();
    void create_lockon_cursor();
    void update_lock_on_cursor();
    void clear_lock_on_cursor(PlayerSyncRecord *record);
    void setup_fresh_player_state(TPlyCharData *char_data);
    void init_class_flags(PlayerSyncRecord *record);
    void load_pending_actions_from_sync_record(PlayerSyncRecord *record);
    // restores pending_actions (and record_flags_hi) from a save record; apply_pending_action is the inverse
    void load_pending_actions(TPlyCharData *record);
    s32 setup_control_role(s32);
    s32 is_target_in_facing_cone(Vec *target);
    void create_inventory();
    void select_contextual_pickup_action();
    void init_trait_flags();
    void update_facing_vector();
    // Refills HP and TP after a revive; some field revives give half HP and leave TP.
    void restore_hp_tp();
    void load_action_motions(u16 entity_id);
    void update_body_parts(disp_data_part2 *visual);
    void update_body_parts();
    void free_loaded_buffers();
    void init_body_parts(disp_data_part2 *visual);
    void init_model_and_idle_pose();
    void init_model_buffer_and_actions(PlayerSyncRecord *record);
    s32 is_local_or_split_screen();
    int deliver_attack_hits(f32 damage_scale);
    void render_shadows();
    void render();
    void run_task();
    TItemList *find_revival_item();
    void request_inventory_item(TItemData *item);
    ActionPalette *select_action_palette(int secondary);
    s32 add_meseta(s32 amount);
    void request_normal_attack_stage1();

    // Bits of state_flags.
    enum state_flag_id {
        STATE_FLAG_MOVEMENT_HOLD = 0x1,     // 6x2C impose hold sets it, 6x2D release hold clears it
        STATE_FLAG_ITEM_DROP_PENDING = 0x2, // from a drop request until the drop list is empty
        STATE_FLAG_OFF_FLOOR = 0x4,         // enter_off_floor_state: the player is on another floor
        STATE_FLAG_ACTION_STATE_CHANGED =
            0x10,                           // set_action_state; cleared at the start of each run_control_state_phases
        STATE_FLAG_CHARGING = 0x80,         // an attack, technique or photon blast charge
        STATE_FLAG_CONTROLS_LOCKED = 0x100, // is_controls_locked
        STATE_FLAG_FROZEN = 0x200,          // set_frozen_flag
        STATE_FLAG_ACTION_INPUT_DISABLED = 0x400, // disable_action_input
        STATE_FLAG_CITY_RETURN = 0x800,           // a return to the medical center or the guild is under way
        STATE_FLAG_WARP_DISABLED = 0x1000,        // disable_warp
        STATE_FLAG_TELEPORTED = 0x4000,           // set_teleported_flag
        STATE_FLAG_QUEST_CONTROL = 0x8000,        // set_player_quest_control_flag
        STATE_FLAG_TRAP_VISION = 0x10000,         // can_see_traps
        STATE_FLAG_ITEMS_HIDDEN = 0x20000,        // hide_items
        STATE_FLAG_INVISIBLE = 0x40000,           // 6x22 set player invisible, 6x23 visible
        STATE_FLAG_RECORD_EXPORT = 0x80000,       // while the player is copied to a record
        STATE_FLAG_OFFLINE_CITY_ARRIVED =
            0x100000,                  // place_on_area_entry has put the player at the offline city arrival point
        STATE_FLAG_VISIBLE = 0x200000, // set_visible_flag
        STATE_FLAG_POSITION_KNOWN = 0x400000,           // set by the set-position paths; the appear fade waits for it
        STATE_FLAG_STEALTH_SUIT = 0x800000,             // set_stealth_suit_flags
        STATE_FLAG_KEEPS_WEAPON_ON_DEATH = 0x1000000,   // disable_drop_weapon_on_death
        STATE_FLAG_ROOM_CONTROL = 0x2000000,            // set_player_room_control_flag
        STATE_FLAG_CHAIR_SEATED = 0x4000000,            // set_chair_seated
        STATE_FLAG_OPPOSITE_GENDER_MOTIONS = 0x8000000, // set_opposite_gender_motions
        STATE_FLAG_ALT_CHAIR = 0x10000000,              // set_alt_chair
        STATE_FLAG_LOBBY_POSE_HOLD = 0x20000000,        // clear_lobby_pose_hold
        STATE_FLAG_TARGETING_DISABLED = 0x40000000,     // disable_player_targeting: is_target_valid fails
    };

    u32 state_flags;
    u8 mag_level; // class flag 0 of a character record (get_mag_level)
    s8 class_flag_1;
    u8 battle_mode; // class flag 2 of a character record (get_battle_mode)
    s8 pad_33b;
    s32 action_state;
    PlayerActionPaletteState action_palette_state;
    PhotonChairSeat chair_seat;
    ContactSurfaceState contact_surface;
    TWindowReturnCity *return_city_window;
    s32 regen_timer; // frames toward the next regeneration tick (tick_regen_timer)
    MaterialUsage materials;
    // Inferred: the action provider init_action_provider creates
    // (TPlyMotionCtrlGame or TPlyMotionCtrlLobby).
    TPlyMotionCtrl *action_provider;
    PlayerFollowParticles follow_particles;
    player_return_destination return_destination; // where the player returns from the field
    TPlayerLobbyMarker *lobby_marker;             // set_lobby_marker creates it on the lobby floor
    s32 language;
    s16 lobby_animation;
    u8 pad_3c2[0x2];
    f32 lobby_animation_frame; // frame the lobby animation (PLAYER_ACTION_LOBBY_ANIMATION) resumes at
    s32 entrance_id;
    u32 sent_status_flags;  // the status bits of actorFlags last sent as 6x0C/6x0D
    s32 controller_port;    // 0-3, set by init_control_mode for a local player
    s32 freeze_escape_step; // added to the freeze timer on each stick escape (negative)
    s32 input_mode;
    s32 move_mode;
    s32 current_area;
    s32 current_floor;
    s32 control_role;
    Angle3 target_rotation; // y is the heading it turns to
    Vec move_target; // (name inferred) run/walk-to target: calc_movement_target and handle_6x40/6x42 set x/z, update_*_movement steer to it
    Vec facing; // (sin, 0, cos) of rotation_y (update_facing_vector)
    Vec ground_normal;
    FlagWord pending_actions; // action bits apply_pending_action copies into the save record
    s32 record_flags_hi; // (name inferred) load_pending_actions restores it from the packed byte of record items 4-7
    TLockOnCursor *lock_on_cursor; // created by create_lockon_cursor for local players
    PlayerTechniqueState technique_state;
    PhotonBlastGauge photon_blast_gauge;
    TPlyDispConfig action_palettes;
    TObject *death_fade;                // the TFadeRed of a dying player
    TFontPlayerStatusHelp *lobby_label; // the TFontSmallLobby name label on lobby floor 15
    PlayerPadBinding pad_binding;
    PlayerScaleState scale_state;
    PlayerMoveSpeed move_speed;
    PlayerAnimationState anim_state;
    PlayerDeathSink death_sink;
    RenderMaterialState render_material_state;
    PlayerAppearFade appear_fade;
    BattleMusicState battle_music;
    ProtectionTimer protection; // frames the player cannot be hurt
    StickEscapeDetector stick_escape_detector;
    PlayerIntraMapWarp intra_map_warp;
    UnitScale unit_scale;
    PlayerNpcControl npc_control;
    CollisionBody collision_body;
    MovementHistory movement_history;
    MovementHold movement_hold;
    PhotonBlastAim photon_blast_aim;
    PlayerBattleScore battle_score;
    PlayerTrapCounts trap_counts;
    PlayerSonarStock sonar_stock;
    PlayerAttackController attack_state; // the attack accuracy/damage-scale block
    PlayerPkState pk_state;
    PlayerTelepipe telepipe;              // PlayerTelepipe::init_fields, PlayerTelepipe::send_telepipe_packet
    PlayerMarkerPosition marker_position; // above the head (calc_marker_position), where the lobby marker is drawn

    // Bits of death_flags.
    enum death_flag_id {
        DEATH_FLAG_ALREADY_DOWN = 0x1,    // died while knocked down: the death state keeps the pose
        DEATH_FLAG_NO_REVIVAL_ITEM = 0x2, // prepare_death found no revival item
        DEATH_FLAG_REVIVED_BY_ITEM = 0x4, // a revival item was used up
    };

    FlagWord death_flags;
    disp_data_part2 appearance;
    // The part models TChCrLoadReq loads after the body (TObjMotion::model):
    // the hair and head hang from node 0x3B, the attachment from node 0x3A.
    NJS_OBJECT *hair_model;
    NJS_OBJECT *head_model;
    NJS_OBJECT *attachment_model;
    // Texture sets TChCrLoadReq fills for the head/hair, the attachment and the body.
    CharacterTextureLoadSet head_textures;
    CharacterTextureLoadSet attachment_textures;
    CharacterTextureLoadSet body_textures;
    s32 model_load_flags;         // nonzero while the models load (update_body_parts sets 255); not drawn until 0
    TPlyItem *inventory_objects;  // created by create_inventory
    EquippedItems equipped_items; // read through get_equipped_item
    player_stats base_stats;
    AttackParams attack_stats;
    ActorParamBlock resistance_stats;
    // Guild card tag (tag triplet + guild card number) the lobby entry gives the player.
    PlayerGuildCardTag guild_card_tag;
    // The photon blast gauge's charge, 0-100.
    s32 get_photon_blast_charge();
    int is_frozen();
    void unequip_item(TItem *item);
    void send_6x26_unequip_item(u32 item_id);
    player_class_type get_class_type();
    s32 get_entrance_id();
    void set_entrance_id(s32 id);
    s32 is_action_available();
    static void set_shared_flag(int flag);
    // Twelve model joint matrix blocks, one per player slot.
    static PlayerModelJointMatrices *shared_model_buffer;
    // Twelve PlayerJointMatrixSet blocks of item node matrices, one per player slot.
    static PlayerJointMatrixSet *player_shared_buffer_base;
    // The party's photon blast requests (alloc_shared_buffers makes them, free_shared_data frees them).
    static PhotonBlastRegistry *shared_photon_blast_state;
    // The twelve player slots' characters (create_active_players builds the players from them).
    static PlayerCharDataEntry char_data_array[];
    static void set_shared_count(int count);
    void apply_velocity();
    void damp_planar_velocity();
    s16 clamp_tp();
    static void clear_s16_arrays(TObjAction *p);
    // Adds amount to kill_count (TObjControl adds 1 per enemy the player kills); 0 once it is capped at 999.
    s32 add_kill_count(s32 amount);
    int get_tp_materials_clamped();
    int get_hp_material_points();
    void spawn_recovery_effect();
    void set_attribute_entry(s32 i, WeaponAttribute *attribute);
    WeaponAttribute *get_attribute_entry(s32 i);
    static f32 calc_distance_to_client(const TObjBase *actor, u16 client, Vec *delta);
    s32 get_floor();
    s32 is_on_current_floor();
    s32 get_area();
    static s32 get_player_count();
    static TObjAction *get_hit_actor(int index);
    s32 has_movement_hold();
    s32 check_flag(s32 flag);
    // Set while a menu window holds the player's input, with the action buttons masked.
    s32 is_controls_locked();
    s32 is_drop_weapon_on_death_disabled();
    // Where the player stood before this frame's move.
    Vec *get_prev_position_ptr();
    static void set_com_card_window(s32 client);
    TItem *get_equipped_weapon(); // equipped_items[EQUIP_SLOT_WEAPON]
    s32 test_action_mask(s32 bits);
    s32 is_walking();
    s32 is_in_death_state();
    int is_hurt_or_knocked_down();
    int is_running();
    s32 is_reviving();
    s32 is_in_freeze_state();
    int is_inactive();
    s16 get_atp();
    s16 get_atp_range();
    static void init_render_globals();
    // attack_state.get_validated_attack_stage(): the pending stage, 0 when it is not valid.
    s16 get_attack_stage();
    TItem *get_equipped_item(s32 slot);
    // State flag 0x20000. While it is set the player's items stay hidden: TItem::update_owner_visibility
    // hides them, TItemTimerParticle spawns no particle and TItemMag::on_unequip keeps the
    // photon blast charge (set off-floor, where items are disabled, and around silent re-equips).
    s32 are_items_hidden();
    s32 is_hidden();
    static TItem *get_slot_value(TItem **slots, int slot);
    void play_sound_if_on_floor(s32 sound_id);
    TItemList *pickup_item(TItem *item);
    s32 can_pickup_item_by_id(TItem *item);
    s32 can_pickup_item(TItemData *data);
    // equipped_items[EQUIP_SLOT_MAG], or 0.
    TItem *get_equipped_mag();
    // The items equipped in the armor and shield slots, or 0.
    TItem *get_equipped_armor();
    TItem *get_equipped_shield();
    static s32 count_nearby_players_with_shield(u16 idx, const TItemData *item);
    void set_trap_vision_flag();
    void clear_trap_vision_flag_unless_android();
    void set_state_flags(u32 v);
    s16 get_attack_kind();
    CapturedTargetList *get_lockon_targets();
    f32 get_attack_damage_scale();
    int is_target_near();
    s16 get_kill_count();
    void set_kill_count(s16 count);
    // Plays the music of a bgm_zone_category_id unless it is already the current zone.
    static void set_camera_mode(s32 zone);
    s16 get_evp();
    int is_charging();
    static s32 is_online();
    static s32 is_camera_ready();
    static s32 is_camera_mode_active();
    // Wraps the free ::is_split_screen_active (returns it as a u8 bool).
    static s32 is_multi_view();
    static s32 is_player_valid_target(u16 client_index);
    void update_movement_effects();
    static int get_max_level();
    void update_position(PlayerSyncRecord *record);
    s32 has_active_camera_event();
    void init_from_data(PlayerSyncRecord *record);
    void reset_state();
    void update_state();
    void update_if_active();
    int can_cast_technique();
    void init_player_data(player_stats *src);
    void init_remote_pad_binding(PlayerSyncRecord *record);
    void init_data_table_ptr();
    void update_recobox();
    void destroy_child();
    void load_character_state(TPlyCharData *record);
    void update_action_animation();
    void update_input_and_draw();
    void free_chara_making();
    static TObjPlayer *create(u32 slot, PlayerCharDataEntry *entry);
    static void free_shared_data();
    static s32 is_in_quest();
    int is_android();
    int is_newman();
    void mark_meseta_clamped();
    void mark_exp_clamped();
    void mark_level_clamped();
    void mark_stat_clamped();
    void clear_position_known_flag();
    short get_death_action();
    short get_knockdown_action();
    short get_hurt_action();
    short get_interact_action();
    short get_set_angle_action();
    short get_use_item_action();
    short get_photon_blast_action();
    short get_technique_action();
    short get_attack3_action();
    short get_attack2_action();
    short get_attack1_action();
    short get_run_action();
    // The slow walk while the move speed is slowed (PlayerMoveSpeed flag 8), else the walk.
    s16 get_walk_action();
    void clear_visible_flag();
    int check_off_floor_flag();
    void clear_teleported_flag();
    void set_teleported_flag();
    s32 is_teleported_flag_set();
    void set_return_destination(player_return_destination destination);
    // Quest opcode set_returnhunter: sets PLAYER_RETURN_HUNTERS_GUILD.
    void set_return_hunter();
    player_return_destination get_return_destination();
    int is_targeting_disabled();
    void clear_item_drop_pending();
    int unregister_sub();
    void set_control_role(s32 v);
    s32 get_control_role();
    void set_language(s32 v);
    void reset_entrance_id();
    void set_def_materials_used(u8 v);
    void set_evade_materials_used(u8 v);
    void set_mind_materials_used(u8 v);
    void set_power_materials_used(u8 v);
    static s32 decrement_clamp(s32 *value, s32 amount);
    void set_visible_flag();
    s32 check_position_known_flag();
    void clear_quest_control_flag();
    s32 check_quest_control_flag();
    s32 interpolate_angle(s32 from_angle, s32 to_angle, s32 *step);
    // Turns the player toward its chair seat and moves it along its velocity.
    void turn_toward_chair_seat();
    void update_state_group();
    void enter_lobby_chair_state();
    void start_action();
    void set_attack_state();
    void send_state_sync();
    int try_lobby_chair_change_action();
    void update_lobby_chair_controls();
    s16 select_idle_action();
    void update_dispatch_v76();
    void do_action();
    void update_if_flagged();
    int try_lobby_animation_change_action();
    void enter_set_position_action();
    void send_position_update();
    void restore_after_warp();
    void enter_warp_action();
    void send_warp_position();
    u16 get_npc_controller();
    void set_npc_controller(u16 client);
    s32 get_npc_type();
    void set_npc_type(s32 npc_type);
    void send_position_when_warp_done();
    void reset_lobby_state();
    void try_use_mag();
    void enter_freeze_action();
    void send_name_and_state();
    void update_gated_action();
    void update_frozen_release();
    s32 try_change_action();
    void clear_action_request();
    void enter_service_hold_action();
    void send_6x52_animation_state();
    static void service_hold_phase8_nop();
    void update_service_hold();
    static void service_hold_phase2_nop();
    void set_motion();
    void init_action();
    void send_6x4F_revived();
    void update_timer_action();
    void update_active_state();
    void send_6x4E_player_revivable();
    void update_action_render();
    void reset_on_death();
    void exit_death_state();
    void update_death_pose();
    void enter_death_state();
    void prepare_death();
    void set_death_marker_pos();
    void request_revival_if_not_dead();
    void check_reopen_return_city_window();
    void exit_fall_reaction();
    void update_fall_reaction();
    void begin_fall_reaction();
    void complete_fall_reaction();
    void check_and_trigger_19_5();
    void exit_hurt_reaction();
    void update_move_state();
    void send_6x4B_hurt_reaction();
    void complete_hurt_reaction();
    void request_freeze_if_frozen();
    void begin_set_angle();
    void send_set_angle_position();
    int try_apply_status_action();
    s32 try_status_action();
    s32 has_freeze_status();
    // Action state machine: run_action_state_phase dispatches a state's phase to its handler.
    void run_action_state_phase(s16 state, s16 phase);
    void run_idle_state_phase(s16 phase);
    void run_walk_state_phase(s16 phase);
    void run_action3_phase(s16 phase);
    void dispatch_run_state(s16 phase);
    void run_attack_stage1_phase(s16 phase);
    void run_attack_stage2_phase(s16 phase);
    void run_attack_stage3_phase(s16 phase);
    void dispatch_technique_cast_state(s16 phase);
    void dispatch_photon_blast_action(s16 phase);
    void run_guard_reaction_phase(s16 phase);
    void run_set_angle_phase(s16 phase);
    void run_switch_interaction_phase(s16 phase);
    void run_hurt_state_phase(s16 phase);
    void run_fall_reaction_phase(s16 phase);
    void run_death_state_phase(s16 phase);
    void run_revival_state_phase(s16 phase);
    void run_service_hold_state_phase(s16 phase);
    void run_freeze_state_phase(s16 phase);
    void run_warp_action_phase(s16 phase);
    void run_set_position_action_phase(s16 phase);
    void run_off_floor_state_phase(s16 phase);
    void run_lobby_animation_state_phase(s16 phase);
    void run_lobby_chair_state_phase(s16 phase);
    void apply_velocity_if_ready();
    void start_action_c();
    void send_6x50_switch_interaction();
    void send_switch_interaction_position();
    void exit_guard_reaction();
    void apply_damped_velocity_if_free();
    void apply_velocity_if_free();
    void complete_guard_reaction();
    void select_hit_action();
    static void create_photon_blast_party_effects(u16 id);
    static PhotonBlastRequestSlot *find_photon_blast_by_section_id(u16 section_id);
    static u16 get_current_target_id();
    static void update_photon_blast_state();
    static void apply_photon_blast(u16 client_id, s16 kind);
    void update_active_instance(int index);
    f32 calc_photon_blast_charge(s32 damage);
    void send_6x37_photon_blast();
    s32 check_conditions(s16 blast);
    void exit_photon_blast_action();
    void update_photon_blast_action();
    void pause_at_photon_blast_release();
    void send_photon_blast_at_release();
    int try_apply_status_action_default();
    void update_cursor(s32 parameter);
    void pay_tp_and_send_6x48_cast();
    void exit_technique_cast();
    void update_technique_cast();
    void finish_technique_cast_remote();
    void finish_technique_cast();
    int apply_status_action_a();
    void reset_linked_obj();
    void send_attack_stage3_request();
    void finish_attack_stage3();
    static void check_attack_stage3_input();
    int try_apply_status_action_attack3();
    void reset_target_link();
    void send_attack_stage2_request();
    void finish_attack_stage2();
    int apply_status_action();
    void start_attack_preparation();
    void setup_attack_stage();
    void send_attack_target_packet();
    s32 check_mode_action(s32 action);
    s32 can_perform_physical_action();
    void update_by_state();
    void apply_movement_if_ready();
    void update_anim_action();
    void reset_lockon();
    void finish_attack_stage1();
    void update_active_item();
    void clear_override_speed_and_velocity();
    void send_6x42_run_to_position();
    void handle_ring_release();
    void try_trigger_effect();
    void select_run_request();
    int apply_status_action_b();
    void calc_movement_target(s32 angle, f32 *out_x, f32 *out_z);
    void clear_velocity_and_override_speed();
    void send_6x40_walk_to_position();
    void handle_ring_hit();
    void check_ring_action();
    void select_walk_request();
    void cleanup_idle_entry();
    static void exit_idle_state();
    void update_action();
    void start_animation();
    void send_6x3E_stop_at_position();
    // 6x3F: tells the other clients the player is at pos, facing angle.
    void send_6x3F_set_position(const Vec *pos, s32 angle);
    static void complete_idle_state();
    int try_apply_status_action_idle();
    void update_lobby_chair(s32 value);
    void get_chair_state(s32 value);
    void clear_alt_chair();
    short get_chair_seat_animation();
    s32 get_chair_target_angle();
    int uses_opposite_gender_motions();
    void set_chair_seat_animation(s16 value);
    int uses_alt_chair();
    void set_opposite_gender_motions();
    void set_alt_chair();
    void clear_frozen_flag();
    void set_frozen_flag();
    void set_float_param(s16 value);
    // The speed of the requested action in the action table.
    f32 get_action_rate_entry();
    void set_override_blend_speed(f32 value);
    void set_action_flag();
    void set_action_palette_state_mode(u8 mode);
    void clear_charging_flag();
    s32 get_getup_protection_ticks();
    s32 get_hurt_protection_ticks();
    const Vec *get_offline_city_arrival_position();
    s32 get_guild_return_yaw();
    s32 get_hospital_yaw();
    const Vec *get_hospital_position();
    const PlayerAnimTableEntry *get_anim_table_entry(s32 picture);
    const TObjMotionAction *get_table_entry_by_clamped_index();
    s32 get_footstep_floor_index();
    f32 get_photon_blast_complete_threshold();
    f32 get_photon_blast_upper_bound();
    f32 get_photon_blast_hold_frame();
    f32 get_attack_recovery_count();
    static s32 get_current_state_field(s8 cls, s32 lvl);
    s32 get_class_state_field(s32 lvl);
    player_stats *get_class_stat_entry();
    f32 get_tp_class_factor();
    f32 get_class_hp_factor();
    int get_floor_surface_type();
    s32 get_falz_phase();
    s32 get_section_id();
    static s32 validate_and_clear_slot(PlayerTechniqueState *techs, s16 tech);
    static void setup_effect_slots(s32 v1_flags, ActionPalette *palette);
    void export_character_data(TPlyCharData *character);
    void export_state_to_record(TPlyCharData *record);
    void copy_battle_mode(TPlyCharData *record);
    void copy_class_flag_1_to_record(TPlyCharData *record);
    void copy_mag_level_to_record(TPlyCharData *record);
    void apply_pending_action(TPlyCharData *record);
    void set_action_state(s16 state, s16 value);
    void clear_record_export_flag();
    void set_record_export_flag();
    static void enable_foot_stamp(PlayerFollowParticles *particles, TObjPlayer *player);
    static void clear_foot_stamp(PlayerFollowParticles *particles, TObjPlayer *player);
    static void draw_player_model_by_client(u16 client_id, NJS_MOTION *motion, f32 frame, f32 alpha);
    static void draw_player_model_by_id(s32 client_id, f32 alpha);
    static void rebuild_players_for_stage(s32 stage);
    static void spawn_appearance_effect(u16 client);
    // A weapon shot callback: news the shoot model that draws the shot.
    static void clear_photon_blast_slots();
    void place_on_area_entry();
    void release_child_object();
    void init_action_provider();
    void apply_motion_entry();
    void init_idle_animation();
    static void create_active_players();
    static void refresh_player_lobby_headers();
    static TObjPlayer *create_player_instance(s32 slot, PlayerCharDataEntry *player);
    static void alloc_shared_buffers();
    static s8 get_rules_active();
    static void new_child_object(u16 player_id);
    int test_motion_blending();
    static void start_photon_blast(s32 kind, s32 client_id);
    s32 get_total_deaths();
    void init_local_pad_binding();
    void stop_force_if_alive();
    void update_battle_control_if_unlocked();
    void apply_opposite_gender_motion_list();
    u8 get_technique_level(s16 technique) const;
    s16 get_motion_body_type();
    void send_6x30_level_down();
    s32 is_selected_palette_channel_active(s32 secondary, s32 row, s32 index);
    void set_selected_palette_tag_mode(s32 secondary, s32 row, s32 index, action_palette_mode mode);
    u16 get_selected_palette_tag_mode(s32 secondary, s32 row, s32 index);
    void set_inventory_item(TPlyInventoryItem *slot, const TPlyInventoryItem *item);
    f32 get_battle_value(u16 client, s16 technique);
    TPlayerLobbyMarker *set_lobby_marker(u8 material);
    s32 are_traps_full();
    s32 is_alive_and_ready();
    void refill_traps();
    s32 update_movement_by_screen();
    s32 get_battle_place();
    s32 calc_battle_score();
    int get_pk_team();
    void record_kill(TObject *victim, s32 count);
    s32 record_death(TObject *killer, s32 count);
    s16 get_handle_value();
    s32 get_class_flags();
    s32 check_technique_castable();
    void sync_current_floor();
    void sync_current_area();
    static int read_current_floor_area(TObjPlayer *player);
    void set_flag_drop_weapon_on_death();
    void disable_drop_weapon_on_death();
    static void update_photon_chair(TObjPlayer *player);
    void refresh_equipment_slot();
    void clear_stealth_suit_flags();
    void set_stealth_suit_flags();
    // Clear / set ACTOR_FLAG_HIDDEN; hiding also disables collision body 0 and showing enables it again.
    void clear_hidden();
    void set_hidden();
    void play_heal_effect();
    void play_photon_blast_feedback();
    void start_fall_rumble();
    void draw();
    void disable_pk_mode();
    static void send_disable_pk_mode(TObjPlayer *player);
    void enable_pk_mode();
    static void send_enable_pk_mode(TObjPlayer *player);
    void send_use_medical_center();
    void send_medical_center_revive_all_players();
    void send_enable_stealth_suit_effect();
    void send_disable_stealth_suit_effect();
    void send_enable_drop_weapon_on_death();
    void send_disable_drop_weapon_on_death();
    void send_level_up_all_techniques(u8 num_levels);
    int is_pk_enabled();
    // Draws a head, cap or attachment part model (a chunk model) at the current matrix.
    static void draw_part_model(NJS_OBJECT *model);
    // Hidden by 6x22 or by a 6x21 floor change, shown again by 6x23.
    int is_invisible();
    s32 is_in_tl03_state();
    void sync_status_effect_flags();
    void cancel_status_effects();
    s32 get_next_level_exp();
    void prepare_hospital_return();
    void stop_battle();
    s32 create_return_city_window();
    void enable_warp();
    void disable_warp();
    int is_warp_enabled();
    void disable_primary_action_input();
    void disable_action_input();
    void enable_action_input();
    s32 is_action_input_disabled();
    void disable_palette_slot(s32 slot);
    void enable_palette_slot(s32 slot);
    void enable_all_palette_slots();
    s32 is_palette_slot_enabled(s32 slot);
    int try_use_item_by_type(int kind, int group, int subgroup);
    s32 check_can_add_item(s8 kind, s8 group);
    s32 can_use_item(TItem *item);
    s32 dispatch_palette_action(u32 act);
    s32 handle_palette_button_input();
    s32 execute_palette_action(s32 slot, TObjColli *target);
    void hold_battle_music();
    void release_battle_music();
    void start_battle_music();
    void stop_battle_music();
    s32 classify_action_state();
    void update_foot_stamp(int marker);
    void play_footstep_sound(f32 first_frame, f32 second_frame);
    void revive();
    u32 get_recovery_need_flags();
    s32 can_use_action();
    s32 is_target_valid();
    void update_subsystems();
    static u16 get_battle_ctrl_id(u16 client);
    void release_item_drop_hold();
    void apply_material_color_override();
    // The player of client id when it is on the current floor, else NULL.
    static TObjPlayer *get_battle_ctrl_flag(u16 id);
    s32 is_outside_movement_hold(f32 *pos);
    static void play_effect(TObjPlayer *player, s32 effect_id, s32 mode);
    s32 get_clamped_index();
    void apply_input_mode();
    void select_class_action_provider();
    int has_valid_handle();
    void reset_equip_slots();
    s32 get_camera_field();
    void disable_lock_on_cursor();
    void enable_lock_on_cursor();
    // The lock-on cursor slot that matches the action palette mode and slot, NULL without one.
    LockOnActionSlot *find_palette_lockon_slot();
    s32 is_quest_interaction_blocked();
    s32 has_cursor_action();
    static s32 is_effect_channel_active(TObjPlayer *player, s32 index);
    void refresh_party_cursors();
    void set_selected_palette_tag(s32 secondary, s32 row, s32 idx, action_palette_mode mode, u16 slot);
    u16 get_selected_palette_tag_slot(s32 secondary, s32 row, s32 index);
    ActionPalette *refresh_effect();
    void update_ground_contact();
    s32 check_actor_blocking_move();
    u32 resolve_move_collision();
    void rewind_position_history();
    s32 is_matching_id(s16 action);
    static s16 add_stat_clamped(s32 amount, s16 *stat, s16 max);
    s16 add_lck(s32 amount);
    s16 add_evp(s32 amount);
    s16 add_ata(s32 amount);
    s16 add_mst(s32 amount);
    s16 add_hp(s32 amount);
    s16 add_dfp(s32 amount);
    s16 add_stat(s32 amount);
    void update_aim_angle(s32 aim);
    void clamp_stats(player_stats *out, player_stats *class_stats);
    void notify_volopt_if_ready();
    void spawn_level_change_feedback(const char *message);
    s32 apply_exp_level_growth();
    void update_status_effects();
    void update_position_history();
    void end_service_hold();
    void begin_service_hold();
    void get_hand_joint_position(Vec *out_pos);
    void close_sub_window();
    s32 find_inventory_item_id(s8 kind, s8 group);
    s32 try_add_sale_meseta(s32 item_id, s32 amount, s32 count);
    void drop_items_on_death();
    static void send_6x2A_drop_item(TObjPlayer *player, s32 item_id, Vec *pos, s32 amount);
    s32 send_trap_packet(int kind);
    void request_meseta_drop(s32 amount);
    void request_item_drop(s32 key, s32 count);
    s32 count_items_of_type(u8 kind, u8 group, u8 subgroup);
    void remove_item_amount(s32 item_id, s32 amount);
    s32 can_inventory_accept_item(TItemData *item);
    s32 update_target_lock();
    // Runs the equipped shield's guard action, or the plain TEffGuard effect without a shield.
    void perform_guard();
    void unequip_all_units();
    void equip_item_to_slot(TItem *item, s32 slot);
    static void bind_saved_inventory_equipment(TObjPlayer *player, TPlyInventoryItem *records, int count);
    static void equip_saved_item_if_slot_empty(TObjPlayer *player, TPlyInventoryItem *record);
    s32 check_switch_available(s32 item_id);
    s32 try_end_service_hold();
    static void hold_all_players_for_service();
    // The callers pass the angle to the object as well; this does not use it.
    s32 try_request_action(s16 action, s32 angle);
    s32 try_begin_service_hold_animation(s16 anim);
    s32 try_begin_service_hold();
    s32 register_player_slot();
    void apply_state_transform();
    void draw_head_attachments();
    void render_body_pass(f32 f);
    void draw_body(s32 detail);
    void draw_projected_shadow(Vec *scale, s32 force_draw);
    // Empty; every render path calls it after drawing the body, inside the
    // saved material state.
    void draw_body_overlay();
    s32 is_in_lobby();
    s32 is_stealth_suit_active();
    void draw(f32 at_frame);
    void restore_hp_and_tp();
    s32 get_regen_interval(s32 timer);
    void unregister();
    void init_player_substructs(const TPlyDispConfig *config);
    void init_action_palette_defaults();
    void send_respawn_position();
    void init_battle(PlayerSyncRecord *record);
    void reset_area_entry_state();
    void send_6x30_change_player_level();
    void swap_inventory_items(s32 first_id, s32 second_id);
    void update_warp_relocation();
    s32 try_camera_action(s32 tech);
    static void update_party_cursors(ActionPalette *palette, TObjPlayer *player);
    s32 is_palette_entry_displayable(u8 kind, u8 sub);
    s32 can_use_palette_action(u8 kind, u8 arg);
    f32 select_normal_attack_marker();
    static void spawn_particle_at_entity_slot(TObject *layer, TItemEquipBase *weapon, u16 id, s32 body);
    static void spawn_fire_explosion_at_item(s32 id, ActorBodyHit *hit, Vec *velocity);
    static void spawn_fire_explosion(TItemWeapon *weapon, const Vec *position);
    s32 can_use_camera_field();
    void init_parts();
    u16 get_action_palette_entry(s32 index);
    u32 is_item_drop_pending();
    u8 get_battle_mode();
    u8 get_class_flag_1();
    u8 get_def_materials_used();
    u8 get_evade_materials_used();
    u8 get_mind_materials_used();
    u8 get_power_materials_used();
    u8 get_luck_materials_used();
    void set_luck_materials_used(u8 v);
    static s32 clamp_index_to_max(s32 level);
    s32 clamp_nested_index();
    // Clear / set state flag 0x20000 (see are_items_hidden).
    void show_items();
    void hide_items();
    void clear_room_control_flag();
    int check_room_control_flag();
    void set_position_history_entry(s32 index, f32 x, f32 z);
    void set_item_drop_pending();
    int has_action_state_changed();
    int has_action_request();
    int has_hit_flag(); // the non-virtual twin of TObjAction::was_hit (ACTOR_FLAG_HIT)
    void set_floor_index(s32 v);
    GC_Mtx *item_node_matrices;
    void revive_or_spawn_marker();
    void add_luck_material(u8 amount);
    void add_dfp_material(u8 amount);
    void add_evp_material(u8 amount);
    void add_mind_material(u8 amount);
    void add_power_material(u8 amount);
    void add_tp_material(u8 amount);
    void add_hp_material(u8 amount);
    s32 try_pickup_item();
    void emit_footstep_effect(f32 first_frame, f32 second_frame);
    void update_target();
    void check_level_up();
    // The stats shown with `incoming` equipped in place of what its slot holds
    // (1 when filled), and with the item `key` taken off (2 when filled).
    s32 preview_equip_stats(PlayerRequirementStats *out, TItemData *incoming);
    s32 preview_unequip_stats(PlayerRequirementStats *out, s32 key);
    void send_unequip_held_item();
    void restart_death_pose();
    static PhotonBlastRequest *get_photon_blast_element(s32 index);
    void enter_photon_blast_action();
    void prepare_photon_blast_action();
    void enter_technique_cast();
    void request_technique_cast();
    void update_run_movement();
    void update_walk_movement();
    void check_idle_movement_request();
    u8 get_mag_level();
    const Vec *get_guild_return_position();
    s32 can_guard();
    // Sets the player's cast level of technique `tech`, capped at the level it has learned.
    static void set_technique_level_clamped(TObjPlayer *player, u8 level, s16 tech);
    static void send_6x29_delete_item(TObjPlayer *player, s32 item_id, s32 count);
    void fill_player_record(PlayerSyncRecord *record);
    static void foreach_player(void (*callback)(TObjPlayer *));
    s32 calc_scaled_value(s32 value);
    void prepare_guild_return(s32);
    void apply_camera_shake(TObjColli *target, s32 damage);
    static s32 begin_action_state(TPlyCharData *character);
    // Calls callback with each occupied entry of the player table.
    static void for_each_player_slot(void (*callback)(TObjPlayer *));
    // Restores the player to full health and clears its status effects.
    static void recover_player_full(TObjPlayer *player);
    void send_6x4A_shield_attack();
    void update_action_state();
    s32 is_item_area_enabled_here();
    s32 has_slow_status();
    s32 has_confuse_status();
    void delete_multiple_inventory_items(s32 *item_ids, s32 count);
    static s32 is_in_city();
    void recover_full();
    void apply_speed_scale(f32 speed);
    s32 test_ordered_anim_markers(f32 first_frame, f32 second_frame);
    void remove_status_effect(DirectAttackPayload effect);
    void send_status_effect_remove(DirectAttackPayload effect);
    void dispatch_status_effect_msg(DirectAttackPayload effect);
    s32 query_state_if_present(TPlyInventoryItem *out);

    // Placeholder-named members defined in the player units.
    static void request_shadow_pass();
    static void end_screen_quad();
    s32 get_language();
    void record_meseta_pickup(s32 amount);
    static void send_local_player_visible();
    static void send_local_player_invisible();
    void resend_status_effects();
    void reset_pending_action();
    void release_pending_action();
    void reset_action_input();
    void release_action_palettes();
    void release_lock_on_cursor();
    void send_selected_spawn_position(u16 id);
    void release_area_placement();
    void assign_owner_ids();
    void reset_technique_caps();
    void release_technique_caps();
    void release_area_sync();
    void release_char_data();
    void reset_pad_binding();
    void release_pad_binding();
    void release_motion();
    void reset_body_parts();
    void set_regen_timer(s32 v);
    void get_position_history_entry(int index, f32 *x, f32 *z);
    s32 get_state_flags();
    int has_died_without_revival_item();
    static int default_action_provider_variant();
    void lobby_chair_phase8_nop();
    void finish_chair_sit_down();
    void lobby_animation_phase1_nop();
    void send_6x58_lobby_animation();
    void send_6x57();
    void lobby_animation_phase8_nop();
    void lobby_animation_phase2_nop();
    void enter_off_floor_state();
    void update_off_floor_state();
    void fade_out_off_floor();
    void keep_off_floor_hidden();
    void exit_off_floor_state();
    void off_floor_phase2_nop();
    void off_floor_phase7_nop();
    void warp_phase8_nop();
    void warp_phase2_nop();
    void warp_phase7_nop();
    void return_to_idle_when_unfrozen();
    void freeze_phase2_nop();
    void revival_phase2_nop();
    void revival_phase7_nop();
    void death_phase7_nop();
    void fall_reaction_phase8_nop();
    void fall_reaction_phase2_nop();
    void hurt_phase8_nop();
    void hurt_phase2_nop();
    void set_angle_phase6_nop();
    void update_set_angle_movement();
    void send_6x51_set_player_angle();
    void set_angle_phase8_nop();
    void set_angle_phase2_nop();
    void switch_interaction_phase6_nop();
    void switch_interaction_phase8_nop();
    void switch_interaction_phase2_nop();
    int try_switch_interaction_status_action();
    void guard_reaction_phase8_nop();
    void guard_reaction_phase2_nop();
    void photon_blast_phase2_nop();
    void technique_cast_phase2_nop();
    void update_attack_stage3();
    void attack_stage3_phase8_nop();
    void update_attack_stage2();
    void attack_stage2_phase8_nop();
    void update_attack_stage();
    void enter_attack_stage1();
    void enter_attack_stage2();
    void enter_attack_stage3();
    void enter_fall_reaction();
    void start_hurt_reaction();
    void start_guard_reaction();
    s32 try_equip_item(s16 tech);
    s32 can_start_technique(s32 tech);
    void check_attack_stage2_input();
    s32 select_attack_palette_slot();
    void attack_stage1_phase8_nop();
    int try_attack_stage1_status_action();
    int try_run_status_action();
    void action3_phase6_nop();
    void action3_phase1_nop();
    void action3_phase0_nop();
    void action3_phase5_nop();
    void action3_phase8_nop();
    void action3_phase3_nop();
    void action3_phase2_nop();
    int try_walk_status_action();
    void idle_phase8_nop();
    void leave_chair_seat();
    void clear_chair_seated();
    void clear_opposite_gender_motions();
    int create_photon_chair();
    void set_chair_seated();
    // The chair-seated bit set_chair_seated sets.
    int is_mounted();
    void clear_lobby_pose_hold();
    s32 get_offline_city_arrival_yaw();
    const PlayerCastMotionRecord *get_cast_motion_record();
    s32 can_equip_item(s32 tech);
    void clear_links();
    void ensure_default();
    int has_lobby_pose_hold();
    s32 is_action_channel_available(s32 channel);
    void notify_lobby();
    short get_stand_up_action();
    s32 update_aim_target();
    s32 update_combat_stats();
    void update_timer_state();
    s32 tick_regen_timer();
    void send_6xA1_player_id();
    s32 get_regen_timer();
    int is_motion_paused();
    // End of placeholder-named members.

    // Per-part init steps: from a joining player's record and from a saved character.
    void init_session_technique_caps(PlayerSyncRecord *record);
    void init_saved_technique_caps(TPlyCharData *record);
    void init_session_area_sync(PlayerSyncRecord *record);
    s32 build_player_equipment_requirement_stats(PlayerRequirementStats *player_requirement_stats);
    int is_android_player();
    void update_player_action_palette(u8 slot);
    // Nonzero when the player has no trap of this kind left.
    s32 is_trap_stock_empty(s32 kind);
    void set_selected_palette_tag_slot(s32 secondary, s32 row, s32 index, u16 slot);
    // Whether any of mask is set in the flags of collision body `body` (name inferred).
    s32 has_collision_body_flags(s32 body, u32 mask);
    void assign_inventory_item_ids(TPlyInventoryItem *records, s32 count);
    // Sends subject's name after the colour code `color` (and, for a player, its battle score) to every message window.
    void draw_player_status(TObjBase *subject, const char *color);
    // The tag mode of palette entry `index`, and the tag setter of the primary or secondary palette.
    u16 get_action_palette_mode(s32 index);
    void init_from_sync_record_stub(PlayerSyncRecord *record);
    // Buys item for the player: 0 once bought, 1 when it does not fit the inventory, 2 when the
    // player cannot pay for it.
    s32 try_buy_item(TItemData *item);
    // Thin wrapper: sends 6x29 to delete the item with this id (count of it) from the player.
    void delete_item(s32 id, s32 count);
    void rebuild_player_inventory();
    // The inventory id of the item with this kind/group/index code, or -1.
    s32 find_inventory_item_id_by_code(u8 kind, u8 group, u8 index);
    void draw_status_line(const char *color, const char *name, s32 value);
    void show_sub_status_window(const char *color, const char *name);
    void queue_player_kill();
};

s32 check_demo_mode();

void try_begin_service_hold_callback(TObjPlayer *player);

void clear_teleported_flag_callback(TObjPlayer *player);

LAYOUT_ASSERT(PlayerPaletteModifierOffset, offsetof(TObjPlayer, photon_blast_gauge) == 0x4AC);
LAYOUT_ASSERT(PlayerActionPalettesOffset, offsetof(TObjPlayer, action_palettes) == 0x500);
LAYOUT_ASSERT(PlayerStateAfterPalettes, offsetof(TObjPlayer, pad_binding) == 0x550);
LAYOUT_ASSERT(PlayerCollisionBodyOffset, offsetof(TObjPlayer, collision_body) == 0x680);
LAYOUT_ASSERT(PlayerAppearanceOffset, offsetof(TObjPlayer, appearance) == 0x85C);
LAYOUT_ASSERT(PlayerHairModelOffset, offsetof(TObjPlayer, hair_model) == 0x8AC);
LAYOUT_ASSERT(PlayerHeadTexturesOffset, offsetof(TObjPlayer, head_textures) == 0x8B8);
LAYOUT_ASSERT(PlayerAttachmentTexturesOffset, offsetof(TObjPlayer, attachment_textures) == 0xA24);
LAYOUT_ASSERT(PlayerBodyTexturesOffset, offsetof(TObjPlayer, body_textures) == 0xB90);
LAYOUT_ASSERT(PlayerModelLoadFlagsOffset, offsetof(TObjPlayer, model_load_flags) == 0xCFC);
LAYOUT_ASSERT(PlayerInventoryObjectOffset, offsetof(TObjPlayer, inventory_objects) == 0xD00);
LAYOUT_ASSERT(PlayerBaseStatsOffset, offsetof(TObjPlayer, base_stats) == 0xD38);
LAYOUT_ASSERT(PlayerAttackStatsOffset, offsetof(TObjPlayer, attack_stats) == 0xD5C);
LAYOUT_ASSERT(PlayerResistanceStatsOffset, offsetof(TObjPlayer, resistance_stats) == 0xD8C);

LAYOUT_ASSERT(TObjPlayer_area_offset, offsetof(TObjPlayer, current_area) == 0x3E0);
LAYOUT_ASSERT(TObjPlayer_render_material_state_offset, offsetof(TObjPlayer, render_material_state) == 0x608);
LAYOUT_ASSERT(TObjPlayer_appear_fade_offset, offsetof(TObjPlayer, appear_fade) == 0x634);
LAYOUT_ASSERT(TObjPlayer_protection_offset, offsetof(TObjPlayer, protection) == 0x644);
LAYOUT_ASSERT(TObjPlayer_unit_scale_offset, offsetof(TObjPlayer, unit_scale) == 0x66C);
LAYOUT_ASSERT(TObjPlayer_intra_map_warp_offset, offsetof(TObjPlayer, intra_map_warp) == 0x658);
LAYOUT_ASSERT(TObjPlayer_npc_control_offset, offsetof(TObjPlayer, npc_control) == 0x678);
LAYOUT_ASSERT(TObjPlayer_movement_history_offset, offsetof(TObjPlayer, movement_history) == 0x6AC);
LAYOUT_ASSERT(TObjPlayer_movement_hold_offset, offsetof(TObjPlayer, movement_hold) == 0x730);
LAYOUT_ASSERT(TObjPlayer_photon_blast_aim_offset, offsetof(TObjPlayer, photon_blast_aim) == 0x744);
LAYOUT_ASSERT(TObjPlayer_battle_score_offset, offsetof(TObjPlayer, battle_score) == 0x754);
LAYOUT_ASSERT(TObjPlayer_pk_state_offset, offsetof(TObjPlayer, pk_state) == 0x828);
LAYOUT_ASSERT(PlayerItemNodeMatricesOffset, offsetof(TObjPlayer, item_node_matrices) == 0xDB4);
LAYOUT_ASSERT(TObjPlayer_size, sizeof(TObjPlayer) == 0xDB8);

void set_position_known_flag(TObjPlayer *player);

class TFadeRed;
// Runs when a dying player's tint fade reaches full: the player of the fade's viewport goes down.
void complete_deferred_player_death(TFadeRed *fade);

// Sends 6x2D: releases the movement hold on the player.
void send_release_hold(TObjPlayer *player);
// Sends 6x2C: holds the player in place for `frames` frames (-1: until released).
void send_impose_hold(TObjPlayer *player, int frames);

// The owner joint each item attach slot hangs the equipped model from
// (TItemEquipBase::set_attach_slot); defined with the player.
extern s16 item_equip_attach_equip_flag_table[];

// The demo camera check_demo_mode tests; TCamSetEditor looks at its entry of
// demo_camera_params_table.
extern s16 demo_camera_index;

// The player object of each client id (NULL while the slot is empty).
extern TObjPlayer *player_slot_table[CLIENT_SLOT_COUNT];

void send_6x25_equip_item(TObjPlayer *player, s32 item_id, s32 slot);

// Clears the player's STATE_FLAG_FROZEN; run on every player slot.
void unfreeze_player(TObjPlayer *player);

// Empty; pickup_item calls it when an item can be picked up and again as it joins the inventory.
void on_inventory_item_added(TItem *item);

void emit_sand_footstep_effect(PlayerFollowParticles *particles);

void emit_water_footstep_effect(PlayerFollowParticles *particles);

void emit_grass_footstep_effect(PlayerFollowParticles *particles);

// Photon blast motion frames of one weapon handle.
struct PhotonBlastMotionTiming {
    f32 hold_frame;
    f32 upper_bound;
    f32 complete_threshold;
};

s32 count_members();
s32 is_technique_ready();

inline s32 TObjPlayer::can_use_more_materials_for_class() {
    return this->materials.can_use_more_materials(get_class_index());
}

inline s32 ProtectionTimer::get_frames() {
    return frames;
}

inline f32 PlayerScaleState::get_scalar() {
    return scalar;
}

inline int PlayerScaleState::is_scaled() {
    return flags.test_flags_any(1);
}

inline s32 get_player_status_color(TObjPlayer *player) {
    return player->appearance.name_colour;
}

inline s32 TObjPlayer::get_control_role() {
    return control_role;
}

#include "pso/network/client_id.h"
#include "pso/network/TPlyJoinLobbyEntry.h"
#include "pso/player/PlayerSyncRecord.h"
#include "pso/camera/TCameraCtrl.h"
#include "pso/player/PlayerSlots.h"
#include "ArrayCount.h"
#include "pso/player/InventoryItemList.h"

inline void TObjPlayer::get_pos(Vec *out) {
    this->get_anim_node_position(58, out);
}

inline void TObjPlayer::spend_photon_blast_charge(f32 charge) {
    photon_blast_gauge.subtract_photon_blast_charge(charge);
}

inline void TObjPlayer::gain_photon_blast_chain_charge(f32 amount) {
    add_photon_blast_chain_charge(&photon_blast_gauge, amount);
}

inline s32 TObjPlayer::vfunc_79() {
    return 0;
}

inline s32 TObjPlayer::is_in_quest() {
    return (u8)(is_quest_active() == 1);
}

inline void TObjPlayer::set_regen_timer(s32 v) {
    this->regen_timer = v;
}

inline s32 TObjPlayer::get_regen_timer() {
    return this->regen_timer;
}

inline int TObjPlayer::is_newman() {
    return (this->appearance.class_flags & CLASS_FLAG_NEWMAN) != 0;
}

inline int TObjPlayer::is_android() {
    return (this->appearance.class_flags & CLASS_FLAG_ANDROID) != 0;
}

inline void TObjPlayer::mark_meseta_clamped() {
    pending_actions.set(0x20);
}

inline void TObjPlayer::mark_exp_clamped() {
    pending_actions.set(4);
}

inline void TObjPlayer::mark_level_clamped() {
    pending_actions.set(2);
}

inline void TObjPlayer::mark_stat_clamped() {
    pending_actions.set(8);
}

inline s8 TObjPlayer::get_rules_active() {
    return lobby_rule_settings.get_rules_active();
}

inline void TObjPlayer::clear_position_known_flag() {
    clear_state_flags(STATE_FLAG_POSITION_KNOWN);
}

inline short TObjPlayer::get_death_action() {
    return action_provider->get_death_action();
}

inline short TObjPlayer::get_knockdown_action() {
    return action_provider->get_knockdown_action();
}

inline short TObjPlayer::get_hurt_action() {
    return action_provider->get_hurt_action();
}

inline short TObjPlayer::get_interact_action() {
    return action_provider->get_interact_action();
}

inline short TObjPlayer::get_set_angle_action() {
    return action_provider->get_interact_action();
}

inline short TObjPlayer::get_use_item_action() {
    return action_provider->get_use_item_action();
}

inline short TObjPlayer::get_photon_blast_action() {
    return action_provider->get_photon_blast_action();
}

inline short TObjPlayer::get_technique_action() {
    return action_provider->get_technique_action();
}

inline short TObjPlayer::get_attack3_action() {
    return action_provider->get_attack3_action();
}

inline short TObjPlayer::get_attack2_action() {
    return action_provider->get_attack2_action();
}

inline short TObjPlayer::get_attack1_action() {
    return action_provider->get_attack1_action();
}

inline short TObjPlayer::get_run_action() {
    return action_provider->get_run_action();
}

inline TObjPlayer *get_local_player() {
    return get_player_by_client_id(local_client_id);
}

inline void TObjPlayer::clear_visible_flag() {
    clear_state_flags(STATE_FLAG_VISIBLE);
}

inline int TObjPlayer::check_off_floor_flag() {
    return check_flag(STATE_FLAG_OFF_FLOOR);
}

inline void clear_teleported_flag_callback(TObjPlayer *player) {
    player->clear_teleported_flag();
}

inline void TObjPlayer::clear_teleported_flag() {
    clear_state_flags(STATE_FLAG_TELEPORTED);
}

inline void TObjPlayer::set_teleported_flag() {
    this->set_state_flags(STATE_FLAG_TELEPORTED);
}

inline void TObjPlayer::set_return_destination(player_return_destination destination) {
    this->return_destination = destination;
}

inline player_return_destination TObjPlayer::get_return_destination() {
    return this->return_destination;
}

inline int TObjPlayer::is_targeting_disabled() {
    return (this->state_flags & STATE_FLAG_TARGETING_DISABLED) != 0;
}

inline void TObjPlayer::clear_item_drop_pending() {
    this->state_flags &= ~STATE_FLAG_ITEM_DROP_PENDING;
}

inline u32 TObjPlayer::is_item_drop_pending() {
    return (this->state_flags & STATE_FLAG_ITEM_DROP_PENDING) != 0;
}

inline void PlayerSyncRecord::set_battle_mode(u8 v) {
    inventory.items[15].m_present[3] = v;
}

inline u8 TObjPlayer::get_battle_mode() {
    return battle_mode;
}

inline void PlayerSyncRecord::set_class_flag_1(u8 v) {
    inventory.items[14].m_present[3] = v;
}

inline u8 TObjPlayer::get_class_flag_1() {
    return this->class_flag_1;
}

inline void PlayerSyncRecord::set_mag_level(u8 v) {
    inventory.items[13].m_present[3] = v;
}

inline u8 TObjPlayer::get_mag_level() {
    return mag_level;
}

inline void PlayerSyncRecord::set_luck_materials_used(u8 v) {
    inventory.items[12].m_present[3] = v;
}

inline u8 TObjPlayer::get_luck_materials_used() {
    return materials.get_luck_used();
}

inline void PlayerSyncRecord::set_def_materials_used(u8 v) {
    inventory.items[11].m_present[3] = v;
}

inline u8 TObjPlayer::get_def_materials_used() {
    return materials.get_def_used();
}

inline void PlayerSyncRecord::set_evade_materials_used(u8 v) {
    inventory.items[10].m_present[3] = v;
}

inline u8 TObjPlayer::get_evade_materials_used() {
    return materials.get_evade_used();
}

inline void PlayerSyncRecord::set_mind_materials_used(u8 v) {
    inventory.items[9].m_present[3] = v;
}

inline u8 TObjPlayer::get_mind_materials_used() {
    return materials.get_mind_used();
}

inline void PlayerSyncRecord::set_power_materials_used(u8 v) {
    inventory.items[8].m_present[3] = v;
}

inline u8 TObjPlayer::get_power_materials_used() {
    return materials.get_power_used();
}

inline InventoryItemList::InventoryItemList() {
    s32 i;
    count = 0;
    for (i = 0; i < ARRAY_COUNT(items); i++) {
        items[i].init();
    }
}

inline void TObjPlayer::set_move_mode(s32 v) {
    this->move_mode = v;
}

inline void TObjPlayer::set_input_mode(s32 v) {
    this->input_mode = v;
}

inline s32 TObjPlayer::has_collision_body_flags(s32 body, u32 mask) {
    return (u8)((bodies[body].flags & mask) != 0);
}

inline void TObjPlayer::get_position_history_entry(int index, f32 *x, f32 *z) {
    *x = movement_history.entries[index].x;
    *z = movement_history.entries[index].z;
}

inline s32 TObjPlayer::clamp_index_to_max(s32 level) {
    s32 max_level;

    max_level = level;
    if (max_level < 0) {
        max_level = 0;
    } else if (max_level > get_max_level()) {
        max_level = get_max_level();
    }
    return max_level;
}

inline s32 TObjPlayer::clamp_nested_index() {
    return clamp_index_to_max(this->stat_block->level);
}

inline s32 TObjPlayer::get_floor() {
    return current_floor;
}

inline s32 TObjPlayer::get_player_count() {
    return lobby_player_count;
}

inline TItem *TObjPlayer::get_equipped_weapon() {
    return get_slot_value(equipped_items.items, EQUIP_SLOT_WEAPON);
}

// More inline members. The files that emit them keep each header's functions together as a group of its own.
#include "pso/player/TObjPlayerItemInline.h"
#include "pso/player/PlayerStateInline.h"
#include "pso/player/TObjPlayerInline2.h"

inline s32 TObjPlayer::has_movement_hold() {
    return check_flag(STATE_FLAG_MOVEMENT_HOLD);
}

inline s32 TObjPlayer::check_flag(s32 flag) {
    return (state_flags & flag) != 0;
}

inline s32 TObjPlayer::is_teleported_flag_set() {
    return check_flag(STATE_FLAG_TELEPORTED);
}

inline void TObjPlayer::clear_record_export_flag() {
    clear_state_flags(STATE_FLAG_RECORD_EXPORT);
}

inline void TObjPlayer::set_record_export_flag() {
    set_state_flags(STATE_FLAG_RECORD_EXPORT);
}

inline int TObjPlayer::get_floor_surface_type() {
    return contact_surface.get_contact_surface_type();
}

inline s32 TObjPlayer::get_falz_phase() {
    return attack_state.get_begun_stage();
}

inline int TObjPlayer::test_motion_blending() {
    return this->motion_flags & MOTION_BLENDING;
}

inline void TObjPlayer::clear_trap_vision_flag_unless_android() {
    if (!(appearance.class_flags & CLASS_FLAG_ANDROID)) {
        clear_state_flags(STATE_FLAG_TRAP_VISION);
    }
}

inline void TObjPlayer::clear_state_flags(s32 mask) {
    state_flags &= ~mask;
}

inline void TObjPlayer::set_trap_vision_flag() {
    set_state_flags(STATE_FLAG_TRAP_VISION);
}

inline void TObjPlayer::set_state_flags(u32 v) {
    state_flags |= v;
}

inline u16 TObjPlayer::get_npc_controller() {
    return npc_control.controller_client_id;
}

#endif
