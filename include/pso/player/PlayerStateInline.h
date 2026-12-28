#ifndef PSO_PLAYER_PLAYERSTATEINLINE_H
#define PSO_PLAYER_PLAYERSTATEINLINE_H

// The inline members of the player's small state classes, included at the end of TObjPlayer.h.

#include "pso/player/TObjPlayer.h"
#include "pso/player/TPlayerLobbyMarker.h"
#include "pso/player/TPlayerReadyCallback.h"
#include "pso/player/MovementHold.h"
#include "pso/player/PlayerRequirementStats.h"
#include "pso/player/PlayerTaskEffects.h"
#include "pso/player/PlayerTrapCounts.h"

inline int ContactSurfaceState::has_water_ground_flag() {
    return word.test_flags_any(CONTACT_SURFACE_WATER);
}

inline void TPlayerLobbyMarker::set_material_index(u8 v) {
    this->material_index = v;
}

inline TPlayerReadyCallback::TPlayerReadyCallback(TObject *parent, u16 id, void (*fn)(TObjPlayer *)) : TObject(parent) {
    player_id = id;
    callback = fn;
}

inline s32 PlayerActionPaletteState::is_slot_enabled(s32 slot) {
    return !(disabled_slots & (1 << slot));
}

inline void PlayerActionPaletteState::enable_all_slots() {
    disabled_slots = 0;
}

inline void PlayerActionPaletteState::enable_slot(s32 slot) {
    disabled_slots &= ~(1 << slot);
}

inline void PlayerActionPaletteState::disable_slot(s32 slot) {
    disabled_slots |= 1 << slot;
}

inline void PlayerActionPaletteState::set_slot(u8 slot) {
    tag.set_action_palette_tag_slot(slot);
}

inline void PlayerActionPaletteState::set_mode(u8 mode) {
    tag.set_action_palette_tag_mode(mode);
}

inline void BattleMusicState::clear_quest_held() {
    flags.clear(2);
}

inline void BattleMusicState::set_quest_held() {
    flags.set(2);
}

inline s32 ContactSurfaceState::is_timer_running() {
    return (u8)(timer != -1);
}

inline s32 MovementHold::count_down() {
    if (--frames < 0) {
        return 0;
    }
    return 1;
}

inline s16 MovementHold::get_frames() {
    return frames;
}

inline s32 ContactSurfaceState::check_surface_exit() {
    if (has_water_or_sand(get_changed_flags()) && has_water_or_sand(prev_flags)) {
        set_timer(150);
        return 1;
    }
    return 0;
}

inline void ContactSurfaceState::set_timer(s32 v) {
    timer = v;
}

inline s32 ContactSurfaceState::has_water_or_sand(s32 v) {
    return (u8)((v & (CONTACT_SURFACE_WATER | CONTACT_SURFACE_SAND)) != 0);
}

inline s32 ContactSurfaceState::get_changed_flags() {
    return prev_flags ^ get_flags();
}

inline int ContactSurfaceState::get_flags() {
    return word.get_bits();
}

inline MovementHold::MovementHold() {
    reset();
}

inline void MovementHold::reset() {
    frames = 0;
    effect_type = 0;
    radius_sq = 0.0f;
    center.z = 0.0f;
    center.x = 0.0f;
}

inline f32 MovementHold::get_radius_sq() {
    return radius_sq;
}

inline f32 *MovementHold::get_center() {
    return &center.x;
}

inline void MovementHold::set_radius_sq(f32 v) {
    radius_sq = v;
}

inline void MovementHold::set_center(f32 x, f32 z) {
    center.x = x;
    center.z = z;
}

inline void MovementHold::set_frames(s16 v) {
    frames = v;
}

inline void MovementHold::set_effect_type(s16 v) {
    effect_type = v;
}

inline u8 PlayerActionPaletteState::get_slot() const {
    return tag.get_action_palette_tag_slot();
}

inline u8 PlayerActionPaletteState::get_mode() const {
    return tag.get_action_palette_tag_mode();
}

inline PlayerLevelStats::PlayerLevelStats() {
    clear_fields();
    hp_max = tp_max = 0;
}

inline s32 ContactSurfaceState::update_timer() {
    if (is_timer_running()) {
        if (--timer < 0) {
            stop_timer();
        }
    }
    return timer;
}

inline void ContactSurfaceState::stop_timer() {
    timer = -1;
}

inline void ContactSurfaceState::save_prev_flags() {
    prev_flags = get_flags();
}

inline void PlayerAnimationState::set_angle(s32 v) {
    angle = v;
}

inline void PlayerAnimationState::set_state(s16 v) {
    state = v;
}

inline void PlayerAnimationState::set_animation(s16 v) {
    animation = v;
}

inline void PlayerAnimationState::set_action_id(s16 v) {
    action_id = v;
}

inline f32 PlayerMoveSpeed::get_speed() {
    return speed;
}

inline void ContactSurfaceState::set_foot_stamp() {
    word.set(CONTACT_SURFACE_FOOT_STAMP);
}

inline void ContactSurfaceState::set_sand() {
    word.set(CONTACT_SURFACE_SAND);
}

inline void ContactSurfaceState::set_water() {
    word.set(CONTACT_SURFACE_WATER);
}

inline void ContactSurfaceState::set_grass() {
    word.set(CONTACT_SURFACE_GRASS);
}

inline void ContactSurfaceState::clear_surface() {
    reset_flags();
}

inline void ContactSurfaceState::reset_flags() {
    word.reset();
}

inline void set_equip_slot_entry(TItem **slots, s32 slot, TItem *item) {
    slots[slot] = item;
}

inline void EquippedItems::clear() {
    s32 i;
    TItem **slot = items;
    for (i = 0; i < EQUIP_SLOT_COUNT; i++) {
        *slot++ = 0;
    }
}

inline Vec *get_marker_position(Vec *position) {
    return position;
}

inline s32 PlayerAppearFade::is_shown() {
    return (u8)(state == SHOWN);
}

inline s16 PlayerAnimationState::get_action_id() {
    return action_id;
}

inline Vec *PlayerScaleState::get_scale() {
    return &scale;
}

inline void PlayerScaleState::set_actor_id(u16 id) {
    actor_id = id;
}

inline Vec *ArrivalOverride::get_pos() {
    return &pos;
}

inline s32 ArrivalOverride::get_heading() {
    return heading;
}

inline void ArrivalOverride::set_active(s32 v) {
    active = v;
}

inline s32 ArrivalOverride::get_active() {
    return active;
}

inline void PlayerDeathSink::reset() {
    offset = 0.0f;
    height = 0.0f;
    progress = 0.0f;
}

inline void PlayerActionPaletteState::init_tag() {
    disabled_slots = 0;
    tag.init();
}

inline void BattleMusicState::reset() {
    timer = 0;
    flags.reset();
}

inline void UnitScale::reset() {
    z = y = x = 1.0f;
}

inline void PlayerAppearFade::set_client_id(u16 id) {
    client_id = id;
}

inline void PlayerDeathSink::set_progress(f32 v) {
    progress = v;
}

inline PlayerActionPaletteState::~PlayerActionPaletteState() {}

inline ContactSurfaceState::~ContactSurfaceState() {}

inline ContactSurfaceFlags::~ContactSurfaceFlags() {}

inline ProtectionTimer::~ProtectionTimer() {}

inline EquippedItems::EquippedItems() {
    clear();
}

inline PlayerMarkerPosition::PlayerMarkerPosition() {
    z = 0.0f;
    y = 0.0f;
    x = 0.0f;
}

inline PlayerSonarStock::PlayerSonarStock() {
    count = 0;
}

inline MovementHistory::MovementHistory() {
    clear_movement_history(this);
}

inline UnitScale::UnitScale() {
    reset();
}

inline PlayerIntraMapWarp::PlayerIntraMapWarp() {
    destination.z = 0.0f;
    destination.y = 0.0f;
    destination.x = 0.0f;
    yaw = 0;
    timer = 0;
}

inline ProtectionTimer::ProtectionTimer() {
    clear();
}

inline BattleMusicState::BattleMusicState() {
    reset();
}

inline PlayerAppearFade::PlayerAppearFade() {
    reset();
}

inline void PlayerAppearFade::reset() {
    state = WAITING;
    client_id = NO_ENTITY_ID;
    delay = 0;
}

inline RenderMaterialState::RenderMaterialState() {
    reset_fade_color();
}

inline f32 RenderMaterialState::get_alpha() {
    return fade_color.a;
}

inline PlayerDeathSink::PlayerDeathSink() {
    reset();
}

inline PlayerAnimationState::PlayerAnimationState() {
    reset();
}

inline void PlayerAnimationState::reset() {
    state = 0;
    action_id = 0;
    angle = 0;
    animation = 0;
}

inline PlayerMoveSpeed::PlayerMoveSpeed() {
    reset();
}

inline PlayerScaleState::PlayerScaleState() {
    init();
}

inline void PlayerScaleState::init() {
    actor_id = NO_ENTITY_ID;
    flags.reset();
    set_scalar(0.4f);
}

inline void PlayerScaleState::set_scalar(f32 scalar) {
    this->scalar = scalar;
    set_scale(scalar);
}

inline void PlayerScaleState::set_scale(f32 scale) {
    this->scale.z = scale;
    this->scale.y = scale;
    this->scale.x = scale;
}

inline PlayerCameraOffsets::PlayerCameraOffsets() {}

inline PlayerCameraOffset::PlayerCameraOffset() {
    z = 0.0f;
    y = 0.0f;
    x = 0.0f;
}

inline ContactSurfaceState::ContactSurfaceState() {
    init_timer();
}

inline void ContactSurfaceState::init_timer() {
    timer = -1;
}

inline ContactSurfaceFlags::ContactSurfaceFlags() {
    reset();
}

inline void ContactSurfaceFlags::reset() {
    word.reset();
}

inline PlayerActionPaletteState::PlayerActionPaletteState() {
    disabled_slots = 0;
}

inline ArrivalOverride::ArrivalOverride() {
    active = 0;
    heading = 0;
    pos.z = 0.0f;
    pos.y = 0.0f;
    pos.x = 0.0f;
}

inline s32 PlayerAnimationState::get_angle() {
    return angle;
}

inline s16 PlayerAnimationState::get_animation() {
    return animation;
}

inline s16 PlayerAnimationState::get_state() {
    return state;
}

inline void PlayerDeathSink::add_progress(f32 step) {
    progress += step;
    if (progress > 1.0f) {
        progress = 1.0f;
    }
}

inline f32 PlayerMoveSpeed::get_unscaled_speed() {
    return unscaled_speed;
}

inline void PlayerMoveSpeed::increment_run_counter() {
    run_counter++;
}

inline s32 PlayerMoveSpeed::get_run_counter() {
    return run_counter;
}

#endif
