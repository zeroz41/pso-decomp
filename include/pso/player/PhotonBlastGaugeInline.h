#ifndef PSO_PLAYER_PHOTONBLASTGAUGEINLINE_H
#define PSO_PLAYER_PHOTONBLASTGAUGEINLINE_H

// PhotonBlastGauge's inline members and PlayerAttackController's constructor and destructor, included at the end of
// PhotonBlastGauge.h.

#include "pso/player/PhotonBlastGauge.h"
#include "pso/player/PlayerAttackController.h"

inline void PhotonBlastGauge::set_blast(s16 v) {
    blast = v;
}

inline void PhotonBlastGauge::decrement_donation_state() {
    donation.decrement_state();
}

inline void PhotonBlastDonation::decrement_state() {
    state -= 1;
}

inline int PhotonBlastGauge::has_ready_flag() {
    return flags.test_flags_any(2);
}

inline void PhotonBlastGauge::set_client_id(u16 id) {
    client_id = id;
}

inline PhotonBlastGauge::~PhotonBlastGauge() {}

inline void PhotonBlastGauge::clear_photon_blast_state() {
    ((FlagWord *)&flags)->clear(0x3E);
}

inline void PhotonBlastGauge::trigger_photon_blast() {
    ((FlagWord *)&flags)->clear(4);
}

inline void PhotonBlastGauge::check_photon_blast_flag() {
    ((FlagWord *)&flags)->set(8);
}

inline int PhotonBlastGauge::check_flag_clear() {
    return flags.test_flags_any(1) == 0;
}

inline int PhotonBlastGauge::is_blast_launched() {
    return flags.test_flags_any(8);
}

inline void PhotonBlastGauge::set_complete_threshold(f32 threshold) {
    complete_threshold = threshold;
}

inline s32 PhotonBlastGauge::get_countdown() {
    return countdown;
}

inline void PhotonBlastGauge::decrement_countdown() {
    countdown--;
}

inline f32 PhotonBlastGauge::get_frame_step() {
    return frame_step;
}

inline void PhotonBlastGauge::set_frame_step(f32 v) {
    frame_step = v;
}

inline void PhotonBlastGauge::set_countdown(s32 v) {
    countdown = v;
}

inline PhotonBlastTarget *PhotonBlastGauge::get_target(s32 i) {
    return &targets[i];
}

inline void PhotonBlastGauge::set_charge(f32 v) {
    charge = v;
}

inline void PhotonBlastGauge::start_photon_blast_action() {
    ((FlagWord *)&flags)->set(4);
}

inline f32 PhotonBlastGauge::get_dist() {
    return complete_threshold;
}

inline PlayerAttackController::~PlayerAttackController() {}

inline PlayerAttackController::PlayerAttackController() {
    evp_scale = 1.0f;
    reset();
}

#endif
