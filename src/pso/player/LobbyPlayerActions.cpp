// TPlyMotionCtrlLobby's lobby gender queries, action numbers and loaded
// motion set flags.
#include "types.h"
#include "pso/system/data/FlagWord.h"
#include "pso/player/LobbyPlayerActionProvider.h"
#include "pso/player/PlayerClassFlags.h"

void TPlyMotionCtrlLobby::clear_loaded_motions() {
    lobby_loaded_motion_sets.reset();
}

s32 TPlyMotionCtrlLobby::male_motions_loaded() {
    return lobby_loaded_motion_sets.test_flags_any(1);
}

void TPlyMotionCtrlLobby::set_male_motions_loaded() {
    lobby_loaded_motion_sets.set(1);
}

s32 TPlyMotionCtrlLobby::female_motions_loaded() {
    return lobby_loaded_motion_sets.test_flags_any(2);
}

void TPlyMotionCtrlLobby::set_female_motions_loaded() {
    lobby_loaded_motion_sets.set(2);
}

int TPlyMotionCtrlLobby::get_motion_count() {
    return 56;
}

int TPlyMotionCtrlLobby::get_key_4_action() {
    return 53;
}

int TPlyMotionCtrlLobby::get_key_3_action() {
    return 52;
}

int TPlyMotionCtrlLobby::get_key_2_action() {
    return 51;
}

int TPlyMotionCtrlLobby::get_key_1_action() {
    return 50;
}

int TPlyMotionCtrlLobby::get_alt_chair_sit_action() {
    return 49;
}

int TPlyMotionCtrlLobby::get_chair_sit_action() {
    return 48;
}

int TPlyMotionCtrlLobby::get_key_l_action() {
    return 47;
}

int TPlyMotionCtrlLobby::get_key_v_action() {
    return 46;
}

int TPlyMotionCtrlLobby::get_key_x_action() {
    return 45;
}

int TPlyMotionCtrlLobby::get_key_z_action() {
    return 44;
}

int TPlyMotionCtrlLobby::get_key_e_action() {
    return 43;
}

int TPlyMotionCtrlLobby::get_key_a_action() {
    return 42;
}

int TPlyMotionCtrlLobby::get_key_p_action() {
    return 41;
}

int TPlyMotionCtrlLobby::get_key_y_action() {
    return 40;
}

int TPlyMotionCtrlLobby::get_key_g_action() {
    return 39;
}

int TPlyMotionCtrlLobby::get_key_f_action() {
    return 38;
}

int TPlyMotionCtrlLobby::get_key_d_action() {
    return 37;
}

int TPlyMotionCtrlLobby::get_key_c_action() {
    return 36;
}

int TPlyMotionCtrlLobby::get_key_t_action() {
    return 35;
}

int TPlyMotionCtrlLobby::get_key_s_action() {
    return 34;
}

int TPlyMotionCtrlLobby::get_key_w_action() {
    return 33;
}

int TPlyMotionCtrlLobby::get_key_k_action() {
    return 32;
}

int TPlyMotionCtrlLobby::get_key_r_action() {
    return 31;
}

int TPlyMotionCtrlLobby::get_key_j_action() {
    return 30;
}

int TPlyMotionCtrlLobby::get_key_q_action() {
    return 29;
}

int TPlyMotionCtrlLobby::get_key_n_action() {
    return 28;
}

int TPlyMotionCtrlLobby::get_key_o_action() {
    return 27;
}

int TPlyMotionCtrlLobby::get_key_b_action() {
    return 26;
}

int TPlyMotionCtrlLobby::get_key_h_action() {
    return 25;
}

int TPlyMotionCtrlLobby::get_death_action() {
    return 18;
}

int TPlyMotionCtrlLobby::get_key_0_action() {
    return 24;
}

int TPlyMotionCtrlLobby::get_key_9_action() {
    return 23;
}

int TPlyMotionCtrlLobby::get_key_8_action() {
    return 22;
}

int TPlyMotionCtrlLobby::get_key_7_action() {
    return 21;
}

int TPlyMotionCtrlLobby::get_key_6_action() {
    return 20;
}

int TPlyMotionCtrlLobby::get_lock_on_idle_action() {
    return 19;
}

int TPlyMotionCtrlLobby::get_key_f12_action() {
    return 17;
}

int TPlyMotionCtrlLobby::get_key_f11_action() {
    return 16;
}

int TPlyMotionCtrlLobby::get_key_f10_action() {
    return 15;
}

int TPlyMotionCtrlLobby::get_key_f9_action() {
    return 14;
}

int TPlyMotionCtrlLobby::get_key_f8_action() {
    return 13;
}

int TPlyMotionCtrlLobby::get_key_f7_action() {
    return 12;
}

int TPlyMotionCtrlLobby::get_key_f6_action() {
    return 11;
}

int TPlyMotionCtrlLobby::get_key_f5_action() {
    return 10;
}

int TPlyMotionCtrlLobby::get_use_item_action() {
    return 9;
}

int TPlyMotionCtrlLobby::get_interact_action() {
    return 8;
}

int TPlyMotionCtrlLobby::get_hurt_action() {
    return 7;
}

int TPlyMotionCtrlLobby::get_knockdown_action() {
    return 6;
}

u8 *TPlyMotionCtrlLobby::get_motion_buffer() {
    return lobby_action_motion_buffer;
}

int TPlyMotionCtrlLobby::is_female() {
    return get_gender() == GENDER_FEMALE;
}

int TPlyMotionCtrlLobby::is_female(s32 body_type) {
    return get_gender(body_type) == GENDER_FEMALE;
}

int TPlyMotionCtrlLobby::is_male() {
    return get_gender() == GENDER_MALE;
}

int TPlyMotionCtrlLobby::is_male(s32 body_type) {
    return get_gender(body_type) == GENDER_MALE;
}
