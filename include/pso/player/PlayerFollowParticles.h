#ifndef PSO_PLAYER_PLAYERFOLLOWPARTICLES_H
#define PSO_PLAYER_PLAYERFOLLOWPARTICLES_H

#include "types.h"
#include <dolphin/mtx/GeoTypes.h>

class TObjBase;
class TPlyPtclObjectLeftHand;
class TPlyPtclObjectRightHand;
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
    TParticleCtrl *check_hit_by_id(u16 target_id, s32 id);
    TParticleCtrl *check_hit_by_id_431(u16 target_id);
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
    void check_hit_by_id_431();
    void request_heavy_attack_particles();
    TParticleCtrl *emit_deband_support();
    TParticleCtrl *emit_zalure_support();
    Vec *get_grass_contact_point();
    Vec *get_surface_contact_point();
    void set_grass_contact_point(const Vec *point);
    void set_surface_contact_point(const Vec *point);
};

LAYOUT_ASSERT(PlayerFollowParticles_size, sizeof(PlayerFollowParticles) == 0x30);

#endif
