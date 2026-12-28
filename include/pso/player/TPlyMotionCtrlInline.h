#ifndef PSO_PLAYER_TPLYMOTIONCTRLINLINE_H
#define PSO_PLAYER_TPLYMOTIONCTRLINLINE_H

// TPlyMotionCtrl's members, defined inline for the player files that include this header.

inline BmlMotionEntry *TPlyMotionCtrl::get_motion_list(s32) {
    return 0;
}

inline int TPlyMotionCtrl::is_male() {
    return 0;
}

inline int TPlyMotionCtrl::load_motions(s32) {
    return 0;
}

SHARED_INLINE s32 TPlyMotionCtrl::get_motion_type() {
    return key.get_motion_type();
}

SHARED_INLINE s32 TPlyMotionCtrl::get_body_type() {
    return key.get_body_type();
}

inline int TPlyMotionCtrl::load_motion_set(s32, s32, s32) {
    return 0;
}

inline int TPlyMotionCtrl::get_death_action() {
    return -1;
}

inline int TPlyMotionCtrl::get_knockdown_action() {
    return -1;
}

inline int TPlyMotionCtrl::get_hurt_action() {
    return -1;
}

inline int TPlyMotionCtrl::get_interact_action() {
    return -1;
}

inline int TPlyMotionCtrl::get_use_item_action() {
    return -1;
}

inline int TPlyMotionCtrl::get_photon_blast_action() {
    return -1;
}

inline int TPlyMotionCtrl::get_technique_action() {
    return -1;
}

inline int TPlyMotionCtrl::get_attack3_action() {
    return -1;
}

inline int TPlyMotionCtrl::get_attack2_action() {
    return -1;
}

inline int TPlyMotionCtrl::get_attack1_action() {
    return -1;
}

inline int TPlyMotionCtrl::get_run_action() {
    return -1;
}

SHARED_INLINE void TPlyMotionCtrl::set_body_type(s32 body_type) {
    key.set_body_type(body_type);
}

SHARED_INLINE s32 is_action_id_none(s32 animation_number) {
    return (u8)(animation_number == -1);
}

SHARED_INLINE int get_ply_motion_ctrl_selector() {
    return ply_motion_ctrl_selector;
}

inline const TObjMotionAction *TPlyMotionCtrl::get_motion_actions(s32, s32) {
    return 0;
}

inline BmlMotionEntry *TPlyMotionCtrl::get_current_motion_list() {
    return NULL;
}

inline int TPlyMotionCtrl::get_alt_chair_sit_action() {
    return -1;
}

inline int TPlyMotionCtrl::get_chair_sit_action() {
    return -1;
}

SHARED_INLINE int get_no_action() {
    return -1;
}

inline int TPlyMotionCtrl::get_key_4_action() {
    return -1;
}

inline int TPlyMotionCtrl::get_key_3_action() {
    return -1;
}

inline int TPlyMotionCtrl::get_key_2_action() {
    return -1;
}

inline int TPlyMotionCtrl::get_key_1_action() {
    return -1;
}

inline int TPlyMotionCtrl::get_key_l_action() {
    return -1;
}

inline int TPlyMotionCtrl::get_key_v_action() {
    return -1;
}

inline int TPlyMotionCtrl::get_key_x_action() {
    return -1;
}

inline int TPlyMotionCtrl::get_key_z_action() {
    return -1;
}

inline int TPlyMotionCtrl::get_key_e_action() {
    return -1;
}

inline int TPlyMotionCtrl::get_key_a_action() {
    return -1;
}

inline int TPlyMotionCtrl::get_key_p_action() {
    return -1;
}

inline int TPlyMotionCtrl::get_key_y_action() {
    return -1;
}

inline int TPlyMotionCtrl::get_key_g_action() {
    return -1;
}

inline int TPlyMotionCtrl::get_key_f_action() {
    return -1;
}

inline int TPlyMotionCtrl::get_key_d_action() {
    return -1;
}

inline int TPlyMotionCtrl::get_key_c_action() {
    return -1;
}

inline int TPlyMotionCtrl::get_key_t_action() {
    return -1;
}

inline int TPlyMotionCtrl::get_key_s_action() {
    return -1;
}

inline int TPlyMotionCtrl::get_key_w_action() {
    return -1;
}

inline int TPlyMotionCtrl::get_key_k_action() {
    return -1;
}

inline int TPlyMotionCtrl::get_key_r_action() {
    return -1;
}

inline int TPlyMotionCtrl::get_key_j_action() {
    return -1;
}

inline int TPlyMotionCtrl::get_key_q_action() {
    return -1;
}

inline int TPlyMotionCtrl::get_key_n_action() {
    return -1;
}

inline int TPlyMotionCtrl::get_key_o_action() {
    return -1;
}

inline int TPlyMotionCtrl::get_key_b_action() {
    return -1;
}

inline int TPlyMotionCtrl::get_key_h_action() {
    return -1;
}

inline int TPlyMotionCtrl::get_key_0_action() {
    return -1;
}

inline int TPlyMotionCtrl::get_key_9_action() {
    return -1;
}

inline int TPlyMotionCtrl::get_key_8_action() {
    return -1;
}

inline int TPlyMotionCtrl::get_key_7_action() {
    return -1;
}

inline int TPlyMotionCtrl::get_key_6_action() {
    return -1;
}

inline int TPlyMotionCtrl::get_lock_on_idle_action() {
    return -1;
}

inline int TPlyMotionCtrl::get_key_f12_action() {
    return -1;
}

inline int TPlyMotionCtrl::get_key_f11_action() {
    return -1;
}

inline int TPlyMotionCtrl::get_key_f10_action() {
    return -1;
}

inline int TPlyMotionCtrl::get_key_f9_action() {
    return -1;
}

inline int TPlyMotionCtrl::get_key_f8_action() {
    return -1;
}

inline int TPlyMotionCtrl::get_key_f7_action() {
    return -1;
}

inline int TPlyMotionCtrl::get_key_f6_action() {
    return -1;
}

inline int TPlyMotionCtrl::get_key_f5_action() {
    return -1;
}

inline int TPlyMotionCtrl::get_stand_up_action() {
    return -1;
}

inline int TPlyMotionCtrl::get_walk_action() {
    return -1;
}

inline int TPlyMotionCtrl::get_slow_walk_action() {
    return -1;
}

inline int TPlyMotionCtrl::get_idle_action() {
    return -1;
}

#endif
