#ifndef PSO_PLAYER_PLAYERFOLLOWPARTICLES_H
#define PSO_PLAYER_PLAYERFOLLOWPARTICLES_H

#include "types.h"
#include <dolphin/mtx/GeoTypes.h>
#include "pso/player/TPlyPtclObjectLeftHand.h"
#include "pso/player/TPlyPtclObjectRightHand.h"

class TObjBase;
class TParticleCtrl;

// The empty base of PlayerHandParticles.
struct PlayerHandParticlesBase {
    PlayerHandParticlesBase();
    ~PlayerHandParticlesBase();
};

// The hand particle followers a player keeps (created together by create_hand_particles).
struct PlayerHandParticles : PlayerHandParticlesBase {
    PlayerHandParticles();
    ~PlayerHandParticles();
    void prepare_heavy_attack_particles();
    void emit_jellen_support_effect();
    void emit_shifta_support_effect();
    void create_left_hand(TObjBase *owner);
    void create_right_hand(TObjBase *owner);
    TParticleCtrl *emit_movement_effect(u16 target_id);
    void emit_photon_blast_feedback(u16 target_id);
    void emit_heavy_attack_particles(u16 target_id);
    // Spawns effect id on the entity target_id; returns the particle (0 if none).
    TParticleCtrl *emit_effect_on_entity(u16 target_id, s32 id);
    TParticleCtrl *emit_heal_effect(u16 target_id);
    TParticleCtrl *emit_deband_support_effect(u16 target_id);
    TParticleCtrl *emit_zalure_support_effect(u16 target_id);
    TParticleCtrl *emit_grass_footstep_particle(const Vec *position);

    TPlyPtclObjectLeftHand *left_hand;
    TPlyPtclObjectRightHand *right_hand;
};

// Follow-particle state embedded in TObjPlayer at 0x384.
struct PlayerFollowParticles {
    u16 owner_id; // get_entity_id of the player that owns the followers
    u16 pad_2;
    PlayerHandParticles hands;
    Vec contact_points[3]; // hit contact points the followers start from

    PlayerFollowParticles();
    ~PlayerFollowParticles();
    void set_owner_id(u16 id);
    void prepare_heavy_attack_particles_default();
    void emit_jellen_support_effect_default();
    void emit_shifta_support();
    void create_hand_particles(TObjBase *owner);
    void set_owner(TObjBase *owner);
    TParticleCtrl *emit_movement_effect();
    void emit_idle_water_effect();
    void emit_photon_blast_feedback();
    void emit_heal_effect();
    void request_heavy_attack_particles();
    TParticleCtrl *emit_deband_support();
    TParticleCtrl *emit_zalure_support();
    Vec *get_grass_contact_point();
    Vec *get_surface_contact_point();
    void set_grass_contact_point(const Vec *point);
    void set_surface_contact_point(const Vec *point);
};

LAYOUT_ASSERT(PlayerFollowParticles_size, sizeof(PlayerFollowParticles) == 0x30);

inline void PlayerFollowParticles::prepare_heavy_attack_particles_default() {
    hands.prepare_heavy_attack_particles();
}

inline void PlayerHandParticles::prepare_heavy_attack_particles() {
    if (right_hand != NULL) {
        emit_effect_on_entity(right_hand->get_entity_id(), 17);
        emit_effect_on_entity(right_hand->get_entity_id(), 18);
    }
}

inline TParticleCtrl *PlayerFollowParticles::emit_zalure_support() {
    return hands.emit_zalure_support_effect(owner_id);
}

inline TParticleCtrl *PlayerHandParticles::emit_zalure_support_effect(u16 target_id) {
    return create_attached_oneshot_emitter(this, target_id, 508);
}

inline TParticleCtrl *PlayerFollowParticles::emit_deband_support() {
    return hands.emit_deband_support_effect(owner_id);
}

inline TParticleCtrl *PlayerHandParticles::emit_deband_support_effect(u16 target_id) {
    return emit_effect_on_entity(target_id, 508);
}

inline void PlayerFollowParticles::emit_jellen_support_effect_default() {
    hands.emit_jellen_support_effect();
}

inline void PlayerHandParticles::emit_jellen_support_effect() {
    if (left_hand != NULL) {
        create_attached_oneshot_emitter(this, left_hand->get_entity_id(), 28);
    }
    if (right_hand != NULL) {
        create_attached_oneshot_emitter(this, right_hand->get_entity_id(), 28);
    }
}

inline void PlayerFollowParticles::emit_shifta_support() {
    hands.emit_shifta_support_effect();
}

inline void PlayerHandParticles::emit_shifta_support_effect() {
    if (left_hand != NULL) {
        emit_effect_on_entity(left_hand->get_entity_id(), 28);
    }
    if (right_hand != NULL) {
        emit_effect_on_entity(right_hand->get_entity_id(), 28);
    }
}

inline void PlayerFollowParticles::emit_idle_water_effect() {
    emit_idle_water_splash(&hands, get_surface_contact_point());
}

inline Vec *PlayerFollowParticles::get_surface_contact_point() {
    return &contact_points[2];
}

inline TParticleCtrl *PlayerFollowParticles::emit_movement_effect() {
    return hands.emit_movement_effect(owner_id);
}

inline TParticleCtrl *PlayerHandParticles::emit_movement_effect(u16 target_id) {
    return emit_effect_on_entity(target_id, 276);
}

inline void PlayerFollowParticles::emit_heal_effect() {
    hands.emit_heal_effect(owner_id);
}

inline void emit_sand_footstep_effect(PlayerFollowParticles *particles) {
    emit_sand_step_particles(&particles->hands, particles->get_surface_contact_point());
}

inline void emit_water_footstep_effect(PlayerFollowParticles *particles) {
    emit_water_step_particles(&particles->hands, particles->get_surface_contact_point());
}

inline void emit_grass_footstep_effect(PlayerFollowParticles *particles) {
    particles->hands.emit_grass_footstep_particle(particles->get_grass_contact_point());
}

inline TParticleCtrl *PlayerHandParticles::emit_grass_footstep_particle(const Vec *position) {
    return emit_player_particle(this, position, 570);
}

inline Vec *PlayerFollowParticles::get_grass_contact_point() {
    return &contact_points[1];
}

inline void PlayerFollowParticles::emit_photon_blast_feedback() {
    hands.emit_photon_blast_feedback(owner_id);
}

inline void PlayerHandParticles::emit_photon_blast_feedback(u16 target_id) {
    emit_effect_on_entity(target_id, 5);
    emit_effect_on_entity(target_id, 44);
    emit_effect_on_entity(target_id, 59);
}

inline void PlayerFollowParticles::set_surface_contact_point(const Vec *point) {
    VecCopy(&contact_points[2], point);
}

inline void PlayerFollowParticles::set_grass_contact_point(const Vec *point) {
    VecCopy(&contact_points[1], point);
}

inline void PlayerFollowParticles::request_heavy_attack_particles() {
    hands.emit_heavy_attack_particles(owner_id);
}

inline void PlayerHandParticles::emit_heavy_attack_particles(u16 target_id) {
    emit_effect_on_entity(target_id, 187);
    emit_effect_on_entity(target_id, 439);
}

#endif
