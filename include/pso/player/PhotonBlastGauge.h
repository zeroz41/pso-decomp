#ifndef PSO_PLAYER_PHOTONBLASTGAUGE_H
#define PSO_PLAYER_PHOTONBLASTGAUGE_H

#include "types.h"
#include "pso/system/data/FlagWord.h"
#include <stddef.h>
#include "pso/player/PlayerAttackController.h"

class TObjAction;

// The photon blast donation state at PhotonBlastGauge + 0x4C. donate_to_photon_blast
// (the 6x38 donate path) sets state to 8 and adds one to count; is_ready needs
// count below 3.
struct PhotonBlastDonation {
    void reset_fields();
    s32 get_state();
    s32 get_count();
    void set_target_count(s32 v);
    void set_target_index(s32 v);
    void add_count(int n);
    PhotonBlastDonation *init_reset_fields();
    void decrement_state();

    s32 state;
    s32 count;
};

// A player's photon blast state (TObjPlayer + 0x4AC): the charge the mag's
// support events and the photon blast window read.
struct PhotonBlastGauge {
    PhotonBlastGauge();
    ~PhotonBlastGauge();
    // Empties the charge.
    void clear_charge();
    f32 get_charge();
    // The equipped mag's level for blast (0-5), -1 when no mag holds it.
    void set_blast_level(s16 blast, s8 level);
    u8 get_blast_level(s16 blast);
    int check_flag_clear();
    int is_blast_launched();
    void set_complete_threshold(f32 threshold);
    s32 get_countdown();
    void decrement_countdown();
    f32 get_frame_step();
    void set_frame_step(f32 v);
    void set_countdown(s32 v);
    PhotonBlastTarget *get_target(s32 i);
    int has_ready_flag();
    s32 get_target_count();
    s16 get_valid_index();
    void set_section_index(s16 count);
    void reinit_photon_blast_gauge();
    void send_6x3A_clear_photon_blast_ready_flag();
    void send_6x39_photon_blast_ready();
    s32 is_ready();
    void reset_targets();
    void donate_to_photon_blast(TObjAction *donor, u16 target_id);
    s32 subtract_photon_blast_charge(f32 amount);
    void add_photon_blast_charge(f32 amount);
    void send_photon_blast_ready();
    void update_if_ready();
    void reset_photon_blast_gauge();
    void reset_state();
    static int is_valid_index(s16 index);
    void clear_ready_flag();
    void set_ready_flag();
    void clear_donated();
    void set_donated();
    void clear_charge_capped();
    void set_charge_capped();
    u16 get_type();
    s32 is_photon_blast_charge_full();
    void reset_blast();
    void clear_photon_blast_state();
    void trigger_photon_blast();
    void check_photon_blast_flag();
    void set_charge(f32 v);
    void start_photon_blast_action();
    f32 get_dist();
    // Flag 4: the player has an open photon blast request others can donate to.
    int is_blast_requested();
    void set_client_id(u16 id);
    void set_blast(s16 v);
    void decrement_donation_state();

    // The owner's client id, sent in the 6x39/6x3A packets.
    u16 client_id;
    // The blast in use (0-5, -1 for none; is_valid_index).
    s16 blast;
    // How many of targets are in use (0-10).
    s16 target_count;
    u8 pad_6[0x2];
    // Loaded from the blast's table entry, counted down each frame of the blast.
    s32 countdown;
    // Added to the player's motion frame each frame of the blast.
    f32 frame_step;
    // Set from get_photon_blast_complete_threshold() when the blast ends.
    f32 complete_threshold;
    PhotonBlastTarget targets[10];
    f32 charge;
    FlagWord flags;
    s8 blast_levels[6];
    u8 pad_4a[0x2];
    PhotonBlastDonation donation;
};

LAYOUT_ASSERT(PhotonBlastGaugeFlagOffset, offsetof(PhotonBlastGauge, flags) == 0x40);
LAYOUT_ASSERT(PhotonBlastGaugeSize, sizeof(PhotonBlastGauge) == 0x54);

inline void PhotonBlastDonation::reset_fields() {
    state = 0;
    count = 0;
}

inline s32 PhotonBlastDonation::get_state() {
    return state;
}

inline s32 PhotonBlastDonation::get_count() {
    return count;
}

inline void PhotonBlastDonation::set_target_count(s32 v) {
    count = v;
}

inline void PhotonBlastDonation::set_target_index(s32 v) {
    state = v;
}

inline void PhotonBlastDonation::add_count(int n) {
    count += n;
}

inline PhotonBlastDonation *PhotonBlastDonation::init_reset_fields() {
    reset_fields();
    return this;
}

inline int PhotonBlastGauge::is_valid_index(s16 index) {
    return ((index >= 0) && (index < 6)) || (index == -1);
}

inline void PhotonBlastGauge::clear_ready_flag() {
    flags.clear(2);
}

inline void PhotonBlastGauge::set_ready_flag() {
    flags.set(2);
}

inline void PhotonBlastGauge::clear_donated() {
    flags.clear(0x20);
}

inline void PhotonBlastGauge::set_donated() {
    flags.set(0x20);
}

inline void PhotonBlastGauge::clear_charge_capped() {
    flags.clear(0x10);
}

inline void PhotonBlastGauge::set_charge_capped() {
    flags.set(0x10);
}

inline u16 PhotonBlastGauge::get_type() {
    return client_id;
}

inline s32 PhotonBlastGauge::is_photon_blast_charge_full() {
    return charge >= 100.0f;
}

inline void PhotonBlastGauge::reset_blast() {
    blast = 6;
}

void add_photon_blast_chain_charge(PhotonBlastGauge *gauge, f32 amount);

struct game_subcommand;
void handle_6x38_donate_to_photon_blast(game_subcommand *subcommand);
void handle_6x39_set_photon_blast_ready_flag(game_subcommand *subcommand);
void handle_6x3A_clear_photon_blast_ready_flag(game_subcommand *subcommand);
void handle_6x3B_clear_temporary_photon_blast_state_flags(game_subcommand *subcommand);

// The action entry value of a palette slot with nothing assigned.
inline int get_empty_action_entry(void) {
    return -1;
}

inline u8 PhotonBlastGauge::get_blast_level(s16 blast) {
    return blast_levels[blast];
}

inline void PhotonBlastGauge::set_blast_level(s16 blast, s8 level) {
    blast_levels[blast] = level;
}

inline f32 PhotonBlastGauge::get_charge() {
    return charge;
}

inline void PhotonBlastGauge::clear_charge() {
    charge = 0.0f;
}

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

// PlayerAttackController's constructor and destructor stand here to keep their place among the inline functions.
inline PlayerAttackController::~PlayerAttackController() {}

inline PlayerAttackController::PlayerAttackController() {
    evp_scale = 1.0f;
    reset();
}

#endif
