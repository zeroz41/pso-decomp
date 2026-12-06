#include <cri/adx/Adxf.h>
#include <cri/adx/AdxTalk.h>
#include <cri/adx/AdxUiBridge.h>
#include <musyx/musyx.h>
#include "pso/audio/SoundBankTables.h"
#include "pso/network/TLobby.h"

// --- data head (folded from pso/audio/SoundBankTables.cpp) ---

extern "C" {
extern const char sound_bank_filename_player_proj[] = "player.proj";
extern const char sound_bank_filename_player_pool[] = "player.pool";
extern const char sound_bank_filename_player_sdir[] = "player.sdir";
extern const char sound_bank_filename_player_samp[] = "player.samp";
extern const char sound_bank_filename_weapon_proj[] = "weapon.proj";
extern const char sound_bank_filename_weapon_pool[] = "weapon.pool";
extern const char sound_bank_filename_weapon_sdir[] = "weapon.sdir";
extern const char sound_bank_filename_weapon_samp[] = "weapon.samp";
extern const char sound_bank_filename_technic_proj[] = "technic.proj";
extern const char sound_bank_filename_technic_pool[] = "technic.pool";
extern const char sound_bank_filename_technic_sdir[] = "technic.sdir";
extern const char sound_bank_filename_technic_samp[] = "technic.samp";
extern const char sound_bank_filename_system_proj[] = "system.proj";
extern const char sound_bank_filename_system_pool[] = "system.pool";
extern const char sound_bank_filename_system_sdir[] = "system.sdir";
extern const char sound_bank_filename_system_samp[] = "system.samp";
extern const char sound_bank_filename_a_enemy_proj[] = "a_enemy.proj";
extern const char sound_bank_filename_a_enemy_pool[] = "a_enemy.pool";
extern const char sound_bank_filename_a_enemy_sdir[] = "a_enemy.sdir";
extern const char sound_bank_filename_a_enemy_samp[] = "a_enemy.samp";
extern const char sound_bank_filename_a_env_proj[] = "a_env.proj";
extern const char sound_bank_filename_a_env_pool[] = "a_env.pool";
extern const char sound_bank_filename_a_env_sdir[] = "a_env.sdir";
extern const char sound_bank_filename_a_env_samp[] = "a_env.samp";
extern const char sound_bank_filename_b1_enemy_proj[] = "b1_enemy.proj";
extern const char sound_bank_filename_b1_enemy_pool[] = "b1_enemy.pool";
extern const char sound_bank_filename_b1_enemy_sdir[] = "b1_enemy.sdir";
extern const char sound_bank_filename_b1_enemy_samp[] = "b1_enemy.samp";
extern const char sound_bank_filename_b2_enemy_proj[] = "b2_enemy.proj";
extern const char sound_bank_filename_b2_enemy_pool[] = "b2_enemy.pool";
extern const char sound_bank_filename_b2_enemy_sdir[] = "b2_enemy.sdir";
extern const char sound_bank_filename_b2_enemy_samp[] = "b2_enemy.samp";
extern const char sound_bank_filename_b3_enemy_proj[] = "b3_enemy.proj";
extern const char sound_bank_filename_b3_enemy_pool[] = "b3_enemy.pool";
extern const char sound_bank_filename_b3_enemy_sdir[] = "b3_enemy.sdir";
extern const char sound_bank_filename_b3_enemy_samp[] = "b3_enemy.samp";
extern const char sound_bank_filename_b4_enemy_proj[] = "b4_enemy.proj";
extern const char sound_bank_filename_b4_enemy_pool[] = "b4_enemy.pool";
extern const char sound_bank_filename_b4_enemy_sdir[] = "b4_enemy.sdir";
extern const char sound_bank_filename_b4_enemy_samp[] = "b4_enemy.samp";
extern const char sound_bank_filename_b5_enemy_proj[] = "b5_enemy.proj";
extern const char sound_bank_filename_b5_enemy_pool[] = "b5_enemy.pool";
extern const char sound_bank_filename_b5_enemy_sdir[] = "b5_enemy.sdir";
extern const char sound_bank_filename_b5_enemy_samp[] = "b5_enemy.samp";
extern const char sound_bank_filename_b6_enemy_proj[] = "b6_enemy.proj";
extern const char sound_bank_filename_b6_enemy_pool[] = "b6_enemy.pool";
extern const char sound_bank_filename_b6_enemy_sdir[] = "b6_enemy.sdir";
extern const char sound_bank_filename_b6_enemy_samp[] = "b6_enemy.samp";
extern const char sound_bank_filename_b7_enemy_proj[] = "b7_enemy.proj";
extern const char sound_bank_filename_b7_enemy_pool[] = "b7_enemy.pool";
extern const char sound_bank_filename_b7_enemy_sdir[] = "b7_enemy.sdir";
extern const char sound_bank_filename_b7_enemy_samp[] = "b7_enemy.samp";
extern const char sound_bank_filename_b81_enemy_proj[] = "b81_enemy.proj";
extern const char sound_bank_filename_b81_enemy_pool[] = "b81_enemy.pool";
extern const char sound_bank_filename_b81_enemy_sdir[] = "b81_enemy.sdir";
extern const char sound_bank_filename_b81_enemy_samp[] = "b81_enemy.samp";
extern const char sound_bank_filename_b82_enemy_proj[] = "b82_enemy.proj";
extern const char sound_bank_filename_b82_enemy_pool[] = "b82_enemy.pool";
extern const char sound_bank_filename_b82_enemy_sdir[] = "b82_enemy.sdir";
extern const char sound_bank_filename_b82_enemy_samp[] = "b82_enemy.samp";
extern const char sound_bank_filename_c_enemy_proj[] = "c_enemy.proj";
extern const char sound_bank_filename_c_enemy_pool[] = "c_enemy.pool";
extern const char sound_bank_filename_c_enemy_sdir[] = "c_enemy.sdir";
extern const char sound_bank_filename_c_enemy_samp[] = "c_enemy.samp";
extern const char sound_bank_filename_c_env_proj[] = "c_env.proj";
extern const char sound_bank_filename_c_env_pool[] = "c_env.pool";
extern const char sound_bank_filename_c_env_sdir[] = "c_env.sdir";
extern const char sound_bank_filename_c_env_samp[] = "c_env.samp";
extern const char sound_bank_filename_city_proj[] = "city.proj";
extern const char sound_bank_filename_city_pool[] = "city.pool";
extern const char sound_bank_filename_city_sdir[] = "city.sdir";
extern const char sound_bank_filename_city_samp[] = "city.samp";
extern const char sound_bank_filename_d1_enemy_proj[] = "d1_enemy.proj";
extern const char sound_bank_filename_d1_enemy_pool[] = "d1_enemy.pool";
extern const char sound_bank_filename_d1_enemy_sdir[] = "d1_enemy.sdir";
extern const char sound_bank_filename_d1_enemy_samp[] = "d1_enemy.samp";
extern const char sound_bank_filename_d1_env_proj[] = "d1_env.proj";
extern const char sound_bank_filename_d1_env_pool[] = "d1_env.pool";
extern const char sound_bank_filename_d1_env_sdir[] = "d1_env.sdir";
extern const char sound_bank_filename_d1_env_samp[] = "d1_env.samp";
extern const char sound_bank_filename_d2_enemy_proj[] = "d2_enemy.proj";
extern const char sound_bank_filename_d2_enemy_pool[] = "d2_enemy.pool";
extern const char sound_bank_filename_d2_enemy_sdir[] = "d2_enemy.sdir";
extern const char sound_bank_filename_d2_enemy_samp[] = "d2_enemy.samp";
extern const char sound_bank_filename_d2_env_proj[] = "d2_env.proj";
extern const char sound_bank_filename_d2_env_pool[] = "d2_env.pool";
extern const char sound_bank_filename_d2_env_sdir[] = "d2_env.sdir";
extern const char sound_bank_filename_d2_env_samp[] = "d2_env.samp";
extern const char sound_bank_filename_f_enemy_proj[] = "f_enemy.proj";
extern const char sound_bank_filename_f_enemy_pool[] = "f_enemy.pool";
extern const char sound_bank_filename_f_enemy_sdir[] = "f_enemy.sdir";
extern const char sound_bank_filename_f_enemy_samp[] = "f_enemy.samp";
extern const char sound_bank_filename_f_env_proj[] = "f_env.proj";
extern const char sound_bank_filename_f_env_pool[] = "f_env.pool";
extern const char sound_bank_filename_f_env_sdir[] = "f_env.sdir";
extern const char sound_bank_filename_f_env_samp[] = "f_env.samp";
extern const char sound_bank_filename_j_enemy_proj[] = "j_enemy.proj";
extern const char sound_bank_filename_j_enemy_pool[] = "j_enemy.pool";
extern const char sound_bank_filename_j_enemy_sdir[] = "j_enemy.sdir";
extern const char sound_bank_filename_j_enemy_samp[] = "j_enemy.samp";
extern const char sound_bank_filename_j_env_proj[] = "j_env.proj";
extern const char sound_bank_filename_j_env_pool[] = "j_env.pool";
extern const char sound_bank_filename_j_env_sdir[] = "j_env.sdir";
extern const char sound_bank_filename_j_env_samp[] = "j_env.samp";
extern const char sound_bank_filename_m_enemy_proj[] = "m_enemy.proj";
extern const char sound_bank_filename_m_enemy_pool[] = "m_enemy.pool";
extern const char sound_bank_filename_m_enemy_sdir[] = "m_enemy.sdir";
extern const char sound_bank_filename_m_enemy_samp[] = "m_enemy.samp";
extern const char sound_bank_filename_m_env_proj[] = "m_env.proj";
extern const char sound_bank_filename_m_env_pool[] = "m_env.pool";
extern const char sound_bank_filename_m_env_sdir[] = "m_env.sdir";
extern const char sound_bank_filename_m_env_samp[] = "m_env.samp";
extern const char sound_bank_filename_nb_enemy_proj[] = "nb_enemy.proj";
extern const char sound_bank_filename_nb_enemy_pool[] = "nb_enemy.pool";
extern const char sound_bank_filename_nb_enemy_sdir[] = "nb_enemy.sdir";
extern const char sound_bank_filename_nb_enemy_samp[] = "nb_enemy.samp";
extern const char sound_bank_filename_nb_env_proj[] = "nb_env.proj";
extern const char sound_bank_filename_nb_env_pool[] = "nb_env.pool";
extern const char sound_bank_filename_nb_env_sdir[] = "nb_env.sdir";
extern const char sound_bank_filename_nb_env_samp[] = "nb_env.samp";
extern const char sound_bank_filename_t_enemy_proj[] = "t_enemy.proj";
extern const char sound_bank_filename_t_enemy_pool[] = "t_enemy.pool";
extern const char sound_bank_filename_t_enemy_sdir[] = "t_enemy.sdir";
extern const char sound_bank_filename_t_enemy_samp[] = "t_enemy.samp";
extern const char sound_bank_filename_t_env_proj[] = "t_env.proj";
extern const char sound_bank_filename_t_env_pool[] = "t_env.pool";
extern const char sound_bank_filename_t_env_sdir[] = "t_env.sdir";
extern const char sound_bank_filename_t_env_samp[] = "t_env.samp";
extern const char sound_bank_filename_v1_enemy_proj[] = "v1_enemy.proj";
extern const char sound_bank_filename_v1_enemy_pool[] = "v1_enemy.pool";
extern const char sound_bank_filename_v1_enemy_sdir[] = "v1_enemy.sdir";
extern const char sound_bank_filename_v1_enemy_samp[] = "v1_enemy.samp";
extern const char sound_bank_filename_v1_env_proj[] = "v1_env.proj";
extern const char sound_bank_filename_v1_env_pool[] = "v1_env.pool";
extern const char sound_bank_filename_v1_env_sdir[] = "v1_env.sdir";
extern const char sound_bank_filename_v1_env_samp[] = "v1_env.samp";
extern const char sound_bank_filename_v2_enemy_proj[] = "v2_enemy.proj";
extern const char sound_bank_filename_v2_enemy_pool[] = "v2_enemy.pool";
extern const char sound_bank_filename_v2_enemy_sdir[] = "v2_enemy.sdir";
extern const char sound_bank_filename_v2_enemy_samp[] = "v2_enemy.samp";
extern const char sound_bank_filename_v2_env_proj[] = "v2_env.proj";
extern const char sound_bank_filename_v2_env_pool[] = "v2_env.pool";
extern const char sound_bank_filename_v2_env_sdir[] = "v2_env.sdir";
extern const char sound_bank_filename_v2_env_samp[] = "v2_env.samp";
extern const char sound_bank_filename_w_enemy_proj[] = "w_enemy.proj";
extern const char sound_bank_filename_w_enemy_pool[] = "w_enemy.pool";
extern const char sound_bank_filename_w_enemy_sdir[] = "w_enemy.sdir";
extern const char sound_bank_filename_w_enemy_samp[] = "w_enemy.samp";
extern const char sound_bank_filename_w_env_proj[] = "w_env.proj";
extern const char sound_bank_filename_w_env_pool[] = "w_env.pool";
extern const char sound_bank_filename_w_env_sdir[] = "w_env.sdir";
extern const char sound_bank_filename_w_env_samp[] = "w_env.samp";
extern const char sound_bank_filename_noname[] = "noname";

s16 sound_bank_load_list_city[] = { SOUND_BANK_CITY, -1 };
s16 sound_bank_load_list_b1_enemy[] = { SOUND_BANK_B1_ENEMY, -1 };
s16 sound_bank_load_list_b2_enemy[] = { SOUND_BANK_B2_ENEMY, -1 };
s16 sound_bank_load_list_b3_enemy[] = { SOUND_BANK_B3_ENEMY, -1 };
s16 sound_bank_load_list_b4_enemy[] = { SOUND_BANK_B4_ENEMY, -1 };
s16 sound_bank_load_list_b5_enemy[] = { SOUND_BANK_B5_ENEMY, -1 };
s16 sound_bank_load_list_b7_enemy[] = { SOUND_BANK_B7_ENEMY, -1 };
s16 sound_bank_load_list_b6_enemy[] = { SOUND_BANK_B6_ENEMY, -1 };

u32 sound_bank_file_sizes[153] = {
    0x200, 0x684,  0x994,  0x7B040,  0x3A4, 0xFB8, 0x1294, 0x12A180, 0x2A8, 0xCF8, 0xC1C,  0x130198,
    0x1F0, 0x6A8,  0x904,  0xB65B0,  0x2E0, 0xA40, 0xCF4,  0x163750, 0x1A4, 0x5B8, 0x70C,  0xB3D90,
    0x148, 0x3E8,  0x55C,  0xF5D50,  0x108, 0x418, 0x55C,  0x89DB8,  0x1A4, 0x758, 0x9DC,  0xD7898,
    0x2D0, 0xAE8,  0xE5C,  0x251150, 0x168, 0x468, 0x5EC,  0xD16F8,  0x174, 0x498, 0x634,  0x114320,
    0x1B0, 0x598,  0x754,  0x140A58, 0x2A8, 0xAB8, 0xE5C,  0x244C10, 0x2A8, 0x9B8, 0xD84,  0x242498,
    0x278, 0xA98,  0xDCC,  0x190948, 0x1C4, 0x5F8, 0x754,  0xCFBE0,  0xC8,  0x248, 0x244,  0x41758,
    0x354, 0xD18,  0x100C, 0x19F4E0, 0x128, 0x378, 0x4CC,  0x4E990,  0x354, 0xD18, 0x100C, 0x19F4E0,
    0x128, 0x348,  0x484,  0x81BD0,  0x2E4, 0x948, 0xAFC,  0xDFC60,  0x1A0, 0x5A8, 0x70C,  0xD01E0,
    0x414, 0xD18,  0x1294, 0x151E38, 0x22C, 0x7E8, 0xA24,  0x149FE0, 0x194, 0x688, 0x8BC,  0xFECE0,
    0x178, 0x558,  0x6C4,  0x8BCA0,  0x2BC, 0x8D8, 0xC64,  0xBA3D8,  0x22C, 0x7E8, 0xA24,  0x149FE0,
    0x518, 0x1148, 0x1834, 0x216A30, 0x22C, 0x7E8, 0xA24,  0x149FE0, 0x38C, 0xDE0, 0x109C, 0x168EC8,
    0x174, 0x4B8,  0x634,  0xAF4D0,  0x300, 0xB68, 0xF34,  0x1EE3B0, 0x178, 0x4E8, 0x67C,  0x7C290,
    0x31C, 0x978,  0xD84,  0xFFDB8,  0x228, 0x7D8, 0xA24,  0x184320, 0x0,
};

const char *sound_bank_filenames[153] = {
    sound_bank_filename_player_proj,    sound_bank_filename_player_pool,    sound_bank_filename_player_sdir,
    sound_bank_filename_player_samp,    sound_bank_filename_weapon_proj,    sound_bank_filename_weapon_pool,
    sound_bank_filename_weapon_sdir,    sound_bank_filename_weapon_samp,    sound_bank_filename_technic_proj,
    sound_bank_filename_technic_pool,   sound_bank_filename_technic_sdir,   sound_bank_filename_technic_samp,
    sound_bank_filename_system_proj,    sound_bank_filename_system_pool,    sound_bank_filename_system_sdir,
    sound_bank_filename_system_samp,    sound_bank_filename_a_enemy_proj,   sound_bank_filename_a_enemy_pool,
    sound_bank_filename_a_enemy_sdir,   sound_bank_filename_a_enemy_samp,   sound_bank_filename_a_env_proj,
    sound_bank_filename_a_env_pool,     sound_bank_filename_a_env_sdir,     sound_bank_filename_a_env_samp,
    sound_bank_filename_b1_enemy_proj,  sound_bank_filename_b1_enemy_pool,  sound_bank_filename_b1_enemy_sdir,
    sound_bank_filename_b1_enemy_samp,  sound_bank_filename_b2_enemy_proj,  sound_bank_filename_b2_enemy_pool,
    sound_bank_filename_b2_enemy_sdir,  sound_bank_filename_b2_enemy_samp,  sound_bank_filename_b3_enemy_proj,
    sound_bank_filename_b3_enemy_pool,  sound_bank_filename_b3_enemy_sdir,  sound_bank_filename_b3_enemy_samp,
    sound_bank_filename_b4_enemy_proj,  sound_bank_filename_b4_enemy_pool,  sound_bank_filename_b4_enemy_sdir,
    sound_bank_filename_b4_enemy_samp,  sound_bank_filename_b5_enemy_proj,  sound_bank_filename_b5_enemy_pool,
    sound_bank_filename_b5_enemy_sdir,  sound_bank_filename_b5_enemy_samp,  sound_bank_filename_b6_enemy_proj,
    sound_bank_filename_b6_enemy_pool,  sound_bank_filename_b6_enemy_sdir,  sound_bank_filename_b6_enemy_samp,
    sound_bank_filename_b7_enemy_proj,  sound_bank_filename_b7_enemy_pool,  sound_bank_filename_b7_enemy_sdir,
    sound_bank_filename_b7_enemy_samp,  sound_bank_filename_b81_enemy_proj, sound_bank_filename_b81_enemy_pool,
    sound_bank_filename_b81_enemy_sdir, sound_bank_filename_b81_enemy_samp, sound_bank_filename_b82_enemy_proj,
    sound_bank_filename_b82_enemy_pool, sound_bank_filename_b82_enemy_sdir, sound_bank_filename_b82_enemy_samp,
    sound_bank_filename_c_enemy_proj,   sound_bank_filename_c_enemy_pool,   sound_bank_filename_c_enemy_sdir,
    sound_bank_filename_c_enemy_samp,   sound_bank_filename_c_env_proj,     sound_bank_filename_c_env_pool,
    sound_bank_filename_c_env_sdir,     sound_bank_filename_c_env_samp,     sound_bank_filename_city_proj,
    sound_bank_filename_city_pool,      sound_bank_filename_city_sdir,      sound_bank_filename_city_samp,
    sound_bank_filename_d1_enemy_proj,  sound_bank_filename_d1_enemy_pool,  sound_bank_filename_d1_enemy_sdir,
    sound_bank_filename_d1_enemy_samp,  sound_bank_filename_d1_env_proj,    sound_bank_filename_d1_env_pool,
    sound_bank_filename_d1_env_sdir,    sound_bank_filename_d1_env_samp,    sound_bank_filename_d2_enemy_proj,
    sound_bank_filename_d2_enemy_pool,  sound_bank_filename_d2_enemy_sdir,  sound_bank_filename_d2_enemy_samp,
    sound_bank_filename_d2_env_proj,    sound_bank_filename_d2_env_pool,    sound_bank_filename_d2_env_sdir,
    sound_bank_filename_d2_env_samp,    sound_bank_filename_f_enemy_proj,   sound_bank_filename_f_enemy_pool,
    sound_bank_filename_f_enemy_sdir,   sound_bank_filename_f_enemy_samp,   sound_bank_filename_f_env_proj,
    sound_bank_filename_f_env_pool,     sound_bank_filename_f_env_sdir,     sound_bank_filename_f_env_samp,
    sound_bank_filename_j_enemy_proj,   sound_bank_filename_j_enemy_pool,   sound_bank_filename_j_enemy_sdir,
    sound_bank_filename_j_enemy_samp,   sound_bank_filename_j_env_proj,     sound_bank_filename_j_env_pool,
    sound_bank_filename_j_env_sdir,     sound_bank_filename_j_env_samp,     sound_bank_filename_m_enemy_proj,
    sound_bank_filename_m_enemy_pool,   sound_bank_filename_m_enemy_sdir,   sound_bank_filename_m_enemy_samp,
    sound_bank_filename_m_env_proj,     sound_bank_filename_m_env_pool,     sound_bank_filename_m_env_sdir,
    sound_bank_filename_m_env_samp,     sound_bank_filename_nb_enemy_proj,  sound_bank_filename_nb_enemy_pool,
    sound_bank_filename_nb_enemy_sdir,  sound_bank_filename_nb_enemy_samp,  sound_bank_filename_nb_env_proj,
    sound_bank_filename_nb_env_pool,    sound_bank_filename_nb_env_sdir,    sound_bank_filename_nb_env_samp,
    sound_bank_filename_t_enemy_proj,   sound_bank_filename_t_enemy_pool,   sound_bank_filename_t_enemy_sdir,
    sound_bank_filename_t_enemy_samp,   sound_bank_filename_t_env_proj,     sound_bank_filename_t_env_pool,
    sound_bank_filename_t_env_sdir,     sound_bank_filename_t_env_samp,     sound_bank_filename_v1_enemy_proj,
    sound_bank_filename_v1_enemy_pool,  sound_bank_filename_v1_enemy_sdir,  sound_bank_filename_v1_enemy_samp,
    sound_bank_filename_v1_env_proj,    sound_bank_filename_v1_env_pool,    sound_bank_filename_v1_env_sdir,
    sound_bank_filename_v1_env_samp,    sound_bank_filename_v2_enemy_proj,  sound_bank_filename_v2_enemy_pool,
    sound_bank_filename_v2_enemy_sdir,  sound_bank_filename_v2_enemy_samp,  sound_bank_filename_v2_env_proj,
    sound_bank_filename_v2_env_pool,    sound_bank_filename_v2_env_sdir,    sound_bank_filename_v2_env_samp,
    sound_bank_filename_w_enemy_proj,   sound_bank_filename_w_enemy_pool,   sound_bank_filename_w_enemy_sdir,
    sound_bank_filename_w_enemy_samp,   sound_bank_filename_w_env_proj,     sound_bank_filename_w_env_pool,
    sound_bank_filename_w_env_sdir,     sound_bank_filename_w_env_samp,     sound_bank_filename_noname,
};

u16 sound_bank_file_crc16[152] = {
    0x526D, 0x59A2, 0x2B29, 0x7BED, 0x9EF6, 0x66C5, 0x7BCE, 0x28F2, 0x4E6B, 0xDB7E, 0xDD99, 0xF77B, 0x06AB, 0x7A22,
    0xBA6D, 0x5540, 0xBC16, 0x4DF0, 0xA5E2, 0x36B1, 0xFFB4, 0x163B, 0x6AB5, 0xF364, 0x75B2, 0x378E, 0xD0F1, 0x5145,
    0x172F, 0xAAB0, 0x925C, 0x88DD, 0x59A8, 0xB848, 0x6BEA, 0x3233, 0xC491, 0xFC36, 0x71C2, 0xCFC9, 0xD7C8, 0xE901,
    0xE3CB, 0xD0A2, 0x7D81, 0xA391, 0xE7CF, 0x2B13, 0xF6CB, 0xE590, 0xD07A, 0xF8CB, 0xBEA5, 0xEB4F, 0x1E5E, 0x7A24,
    0x859E, 0x4962, 0xC3C2, 0x93C4, 0x3957, 0xBCB9, 0x5D3C, 0x53E7, 0xDA66, 0x3A61, 0x84A8, 0xD12C, 0x2DF9, 0xDE89,
    0x0965, 0x6920, 0x8F31, 0x66C5, 0xA890, 0xBF6D, 0xD73A, 0x0B8F, 0x990C, 0x67F2, 0xC4FA, 0x66C5, 0xA890, 0xBF6D,
    0xFB0C, 0xB7BC, 0x372B, 0xCCF1, 0x0475, 0x6B4E, 0x60D9, 0xCD22, 0x9D4F, 0xBE45, 0x01BB, 0xE70F, 0x38E0, 0x471C,
    0xC6B9, 0xCE1F, 0x6025, 0xD873, 0x0F39, 0x868B, 0x70D0, 0xF40A, 0x4E4B, 0x7C47, 0xA0E4, 0xE2C4, 0xE8A3, 0x3409,
    0x0169, 0xD025, 0xA0CD, 0xAB1B, 0xDA1A, 0xD873, 0x0F39, 0x868B, 0x7160, 0x6829, 0xEBC0, 0xB4B5, 0xC60B, 0xD873,
    0x0F39, 0x868B, 0xB9BF, 0x176F, 0xDC0F, 0x9ADB, 0xE23D, 0x16FA, 0xD8A0, 0xF046, 0x9BEC, 0x3215, 0xF801, 0xE139,
    0x3FB9, 0x5819, 0xD53F, 0x6407, 0x35D4, 0xF385, 0xBE91, 0x6616, 0xF128, 0xE8D4, 0x044A, 0xDC83,
};

__declspec(section ".data") SoundEffectRange sound_effect_range_player = { 0x0, 0x21 };
__declspec(section ".data") SoundEffectRange sound_effect_range_weapon = { 0x22, 0x66 };
__declspec(section ".data") SoundEffectRange sound_effect_range_technic = { 0x67, 0x98 };
__declspec(section ".data") SoundEffectRange sound_effect_range_system = { 0xE7, 0x107 };
__declspec(section ".data") SoundEffectRange sound_effect_range_a_enemy = { 0x20E, 0x24F };
__declspec(section ".data") SoundEffectRange sound_effect_range_a_env = { 0x250, 0x26C };
__declspec(section ".data") SoundEffectRange sound_effect_range_b1_enemy = { 0x108, 0x11A };
__declspec(section ".data") SoundEffectRange sound_effect_range_b2_enemy = { 0x195, 0x1A7 };
__declspec(section ".data") SoundEffectRange sound_effect_range_b3_enemy = { 0x1EB, 0x20D };
__declspec(section ".data") SoundEffectRange sound_effect_range_b4_enemy = { 0x26D, 0x2A9 };
__declspec(section ".data") SoundEffectRange sound_effect_range_b7_enemy = { 0x39C, 0x3B5 };
__declspec(section ".data") SoundEffectRange sound_effect_range_c_enemy = { 0x13F, 0x176 };
__declspec(section ".data") SoundEffectRange sound_effect_range_c_env = { 0x177, 0x194 };
__declspec(section ".data") SoundEffectRange sound_effect_range_city = { 0x1A8, 0x1B1 };
__declspec(section ".data") SoundEffectRange sound_effect_range_d1_enemy = { 0x2AA, 0x2ED };
__declspec(section ".data") SoundEffectRange sound_effect_range_d1_env = { 0x2EE, 0x2FE };
__declspec(section ".data") SoundEffectRange sound_effect_range_d2_enemy = { 0x310, 0x353 };
__declspec(section ".data") SoundEffectRange sound_effect_range_d2_env = { 0x2FF, 0x30F };
__declspec(section ".data") SoundEffectRange sound_effect_range_f_enemy = { 0x99, 0xCC };
__declspec(section ".data") SoundEffectRange sound_effect_range_f_env = { 0xCD, 0xE6 };
__declspec(section ".data") SoundEffectRange sound_effect_range_j_enemy = { 0x354, 0x39B };
__declspec(section ".data") SoundEffectRange sound_effect_range_j_env = { 0x11B, 0x13E };
__declspec(section ".data") SoundEffectRange sound_effect_range_m_enemy = { 0x1B2, 0x1D2 };
__declspec(section ".data") SoundEffectRange sound_effect_range_m_env = { 0x1D3, 0x1EA };
__declspec(section ".data") SoundEffectRange sound_effect_range_v1_enemy = { 0x3B6, 0x3FA };
__declspec(section ".data") SoundEffectRange sound_effect_range_v1_env = { 0x3FB, 0x411 };
__declspec(section ".data") SoundEffectRange sound_effect_range_v2_enemy = { 0x412, 0x451 };
__declspec(section ".data") SoundEffectRange sound_effect_range_v2_env = { 0x452, 0x468 };
__declspec(section ".data") SoundEffectRange sound_effect_range_w_enemy = { 0x469, 0x49E };
__declspec(section ".data") SoundEffectRange sound_effect_range_w_env = { 0x49F, 0x4C3 };
__declspec(section ".data") SoundEffectRange sound_effect_range_b81_enemy = { 0x5C0, 0x5F2 };
__declspec(section ".data") SoundEffectRange sound_effect_range_b82_enemy = { 0x5F3, 0x622 };
__declspec(section ".data") SoundEffectRange sound_effect_range_b5_enemy = { 0x4C4, 0x4D8 };
__declspec(section ".data") SoundEffectRange sound_effect_range_b6_enemy = { 0x558, 0x56D };
__declspec(section ".data") SoundEffectRange sound_effect_range_nb_enemy = { 0x592, 0x5BF };
__declspec(section ".data") SoundEffectRange sound_effect_range_nb_env = { 0x56E, 0x591 };
__declspec(section ".data") SoundEffectRange sound_effect_range_t_enemy = { 0x4FD, 0x557 };
__declspec(section ".data") SoundEffectRange sound_effect_range_t_env = { 0x4D9, 0x4FC };

SoundEffectBankRoutes sound_effect_bank_range_routes = {
    {
        &sound_effect_range_player,
        &sound_effect_range_weapon,
        &sound_effect_range_technic,
        0,
        0,
        &sound_effect_range_system,
        0,
    },
    {
        0,
        0,
        &sound_effect_range_f_enemy,
        &sound_effect_range_b1_enemy,
        &sound_effect_range_c_enemy,
        &sound_effect_range_b2_enemy,
        &sound_effect_range_m_enemy,
        &sound_effect_range_b3_enemy,
        &sound_effect_range_a_enemy,
        &sound_effect_range_b4_enemy,
        &sound_effect_range_d1_enemy,
        &sound_effect_range_d2_enemy,
        &sound_effect_range_j_enemy,
        &sound_effect_range_b7_enemy,
        &sound_effect_range_v1_enemy,
        &sound_effect_range_v2_enemy,
        &sound_effect_range_w_enemy,
        &sound_effect_range_b81_enemy,
        &sound_effect_range_b5_enemy,
        &sound_effect_range_nb_enemy,
        &sound_effect_range_t_enemy,
        &sound_effect_range_b6_enemy,
    },
    {
        0,
        &sound_effect_range_city,
        &sound_effect_range_f_env,
        0,
        &sound_effect_range_c_env,
        0,
        &sound_effect_range_m_env,
        0,
        &sound_effect_range_a_env,
        0,
        &sound_effect_range_d1_env,
        &sound_effect_range_d2_env,
        &sound_effect_range_j_env,
        0,
        &sound_effect_range_v1_env,
        &sound_effect_range_v2_env,
        &sound_effect_range_w_env,
        0,
        0,
        &sound_effect_range_nb_env,
        &sound_effect_range_t_env,
        0,
    },
    {
        0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, &sound_effect_range_b82_enemy, 0, 0, 0, 0,
    },
};

u16 sound_bank_file_indices[SOUND_BANK_COUNT][4] = {
    { 0, 1, 2, 3 },         { 4, 5, 6, 7 },         { 8, 9, 10, 11 },       { 12, 13, 14, 15 },
    { 16, 17, 18, 19 },     { 20, 21, 22, 23 },     { 24, 25, 26, 27 },     { 28, 29, 30, 31 },
    { 32, 33, 34, 35 },     { 36, 37, 38, 39 },     { 40, 41, 42, 43 },     { 44, 45, 46, 47 },
    { 48, 49, 50, 51 },     { 52, 53, 54, 55 },     { 56, 57, 58, 59 },     { 60, 61, 62, 63 },
    { 64, 65, 66, 67 },     { 68, 69, 70, 71 },     { 72, 73, 74, 75 },     { 76, 77, 78, 79 },
    { 80, 81, 82, 83 },     { 84, 85, 86, 87 },     { 88, 89, 90, 91 },     { 92, 93, 94, 95 },
    { 96, 97, 98, 99 },     { 100, 101, 102, 103 }, { 104, 105, 106, 107 }, { 108, 109, 110, 111 },
    { 112, 113, 114, 115 }, { 116, 117, 118, 119 }, { 120, 121, 122, 123 }, { 124, 125, 126, 127 },
    { 128, 129, 130, 131 }, { 132, 133, 134, 135 }, { 136, 137, 138, 139 }, { 140, 141, 142, 143 },
    { 144, 145, 146, 147 }, { 148, 149, 150, 151 },
};

__declspec(section ".data") s16 sound_bank_load_list_common[] = {
    SOUND_BANK_PLAYER, SOUND_BANK_WEAPON, SOUND_BANK_TECHNIC, SOUND_BANK_SYSTEM, -1,
};
__declspec(section ".data") s16 sound_bank_load_list_f_enemy_f_env[] = { SOUND_BANK_F_ENEMY, SOUND_BANK_F_ENV, -1 };
__declspec(section ".data") s16 sound_bank_load_list_c_enemy_c_env[] = { SOUND_BANK_C_ENEMY, SOUND_BANK_C_ENV, -1 };
__declspec(section ".data") s16 sound_bank_load_list_m_enemy_m_env[] = { SOUND_BANK_M_ENEMY, SOUND_BANK_M_ENV, -1 };
__declspec(section ".data") s16 sound_bank_load_list_a_enemy_a_env[] = { SOUND_BANK_A_ENEMY, SOUND_BANK_A_ENV, -1 };
__declspec(section ".data") s16 sound_bank_load_list_d1_enemy_d1_env[] = { SOUND_BANK_D1_ENEMY, SOUND_BANK_D1_ENV, -1 };
__declspec(section ".data") s16 sound_bank_load_list_d2_enemy_d2_env[] = { SOUND_BANK_D2_ENEMY, SOUND_BANK_D2_ENV, -1 };
__declspec(section ".data") s16 sound_bank_load_list_j_enemy_j_env[] = { SOUND_BANK_J_ENEMY, SOUND_BANK_J_ENV, -1 };
__declspec(section ".data") s16 sound_bank_load_list_v1_enemy_v1_env[] = { SOUND_BANK_V1_ENEMY, SOUND_BANK_V1_ENV, -1 };
__declspec(section ".data") s16 sound_bank_load_list_v2_enemy_v2_env[] = { SOUND_BANK_V2_ENEMY, SOUND_BANK_V2_ENV, -1 };
__declspec(section ".data") s16 sound_bank_load_list_w_enemy_w_env[] = { SOUND_BANK_W_ENEMY, SOUND_BANK_W_ENV, -1 };
__declspec(section ".data") s16 sound_bank_load_list_b81_enemy_b82_enemy[] = { SOUND_BANK_B81_ENEMY,
                                                                               SOUND_BANK_B82_ENEMY, -1 };
__declspec(section ".data") s16 sound_bank_load_list_nb_enemy_nb_env[] = { SOUND_BANK_NB_ENEMY, SOUND_BANK_NB_ENV, -1 };
__declspec(section ".data") s16 sound_bank_load_list_t_enemy_t_env[] = { SOUND_BANK_T_ENEMY, SOUND_BANK_T_ENV, -1 };

s16 *sound_bank_load_routes[SOUND_ROUTE_COUNT] = {
    sound_bank_load_list_common,          sound_bank_load_list_city,
    sound_bank_load_list_f_enemy_f_env,   sound_bank_load_list_b1_enemy,
    sound_bank_load_list_c_enemy_c_env,   sound_bank_load_list_b2_enemy,
    sound_bank_load_list_m_enemy_m_env,   sound_bank_load_list_b3_enemy,
    sound_bank_load_list_a_enemy_a_env,   sound_bank_load_list_b4_enemy,
    sound_bank_load_list_d1_enemy_d1_env, sound_bank_load_list_d2_enemy_d2_env,
    sound_bank_load_list_j_enemy_j_env,   sound_bank_load_list_b7_enemy,
    sound_bank_load_list_v1_enemy_v1_env, sound_bank_load_list_v2_enemy_v2_env,
    sound_bank_load_list_w_enemy_w_env,   sound_bank_load_list_b81_enemy_b82_enemy,
    sound_bank_load_list_b5_enemy,        sound_bank_load_list_nb_enemy_nb_env,
    sound_bank_load_list_t_enemy_t_env,   sound_bank_load_list_b6_enemy,
};

u16 sound_bank_group_ids[SOUND_BANK_COUNT] = {
    0,  1,  2,  5, 15, 16, 6, 10, 14, 17, 30, 33, 23, 36, 37, 8,  9,  11, 18,
    19, 21, 20, 3, 4,  22, 7, 12, 13, 35, 34, 32, 31, 24, 25, 26, 27, 28, 29,
};
}
#include "pso/audio/SoundControlState.h"
#include "pso/system/memory.h"

#include "pso/ui/window/TWindowSubStatusDisp.h"
#include "pso/audio/SoundRequestVoice.h"
#include "pso/ui/LoadingInfoIcon.h"
#include "pso/system/main_loop.h"
#include <string.h>
#define PSO_SDK_COMPACT_MATH
#include <dolphin/os/OSTime.h>
#undef PSO_SDK_COMPACT_MATH
#include "types.h"
#include "pso/render/ScreenSpriteDraw.h"
#include "pso/system/MallocLoadFilePrc.h"
#include "ArrayCount.h"

SoundRequestVoice sound_request_voices[40];
u8 sound_bin_data[600];       // contents of SOUND.BIN (read by init_sound_aux_effects)
void *musyx_sdir_buffers[39]; // MusyX sdir buffers per sound bank (inferred)
u16 calculate_crc16_ccitt(const u8 *bytes, s32 count);

u16 update_crc16_ccitt(u16 crc, u8 c) {
    s32 i;
    u32 r = crc;
    r ^= c << 8;
    for (i = 0; i < 8; i++) {
        r <<= 1;
        if (r & 0x10000) {
            r ^= 0x1021;
        }
    }
    return r;
}

u16 calculate_crc16_ccitt(const u8 *bytes, s32 count) {
    u16 crc = 0;
    while (count-- > 0) {
        crc = update_crc16_ccitt(crc, *bytes);
        ++bytes;
    }
    return crc;
}

SoundControlState::SoundControlState() {
    stack[0] = 0;
    depth = 0;
    f294 = 0;
    f290 = 0;
    age = 0;
    group_state = -1;
    load_state = SOUND_LOAD_NONE;
    route_pos = -1;
    route = NULL;
    f2A8 = 0;
    surround_scale = 4.0f;
    rng_seed = 123456;
}

SoundControlState::~SoundControlState() {
    f294 = 0;
    f290 = 0;
    group_state = -1;
}

s32 SoundControlState::validate_and_set_selection(s32 route_id) {
    if ((route_id < 0) || (route_id >= SOUND_ROUTE_COUNT)) {
        return 4;
    }
    if ((route_id != SOUND_ROUTE_COMMON) && (group_state == -1)) {
        return 8;
    }
    if (group_state > 0) {
        pop_sound_groups(0);
    }
    sndVolume(0x7F, 0, 0xFF);
    if (load_state != SOUND_LOAD_READY) {
        return 9;
    }
    route_pos = -1;
    route = sound_bank_load_routes[route_id];
    next_group_state = route_id;
    return 0;
}

s32 SoundControlState::pop_sound_groups(s32 pop_all) {
    s32 idx;
    s32 n;
    fade_voice_channels(0);
    reset_sound_group_fade();
    if (group_state == -1) {
        return 8;
    }
    if (pop_all == 0) {
        while ((n = depth) > 0) {
            idx = stack[n];
            if (idx < 4) {
                break;
            }
            sndPopGroup();
            if (ents[idx].file_data[3] != NULL) {
                xfree(ents[idx].file_data[3]);
                ents[idx].file_data[3] = NULL;
            }
            if (ents[idx].file_data[2] != NULL) {
                xfree(ents[idx].file_data[2]);
                ents[idx].file_data[2] = NULL;
            }
            if (ents[idx].file_data[1] != NULL) {
                xfree(ents[idx].file_data[1]);
                ents[idx].file_data[1] = NULL;
            }
            if (ents[idx].file_data[0] != NULL) {
                xfree(ents[idx].file_data[0]);
                ents[idx].file_data[0] = NULL;
            }
            depth--;
        }
        group_state = 0;
    } else {
        while ((n = depth) > 0) {
            idx = stack[n];
            sndPopGroup();
            if (ents[idx].file_data[3] != NULL) {
                xfree(ents[idx].file_data[3]);
                ents[idx].file_data[3] = NULL;
            }
            if (ents[idx].file_data[2] != NULL) {
                xfree(ents[idx].file_data[2]);
                ents[idx].file_data[2] = NULL;
            }
            if (ents[idx].file_data[1] != NULL) {
                xfree(ents[idx].file_data[1]);
                ents[idx].file_data[1] = NULL;
            }
            if (ents[idx].file_data[0] != NULL) {
                xfree(ents[idx].file_data[0]);
                ents[idx].file_data[0] = NULL;
            }
            depth--;
        }
        group_state = -1;
    }
    return 0;
}

s32 SoundControlState::init_sound_aux_effects() {
    s32 i;
    s32 result;
    u32 size;

    for (i = 0; i < ARRAY_COUNT(sound_request_voices); i++) {
        sound_request_voices[i].set_owner(this);
    }
    tick = OSGetTick();
    elapsed = 0;
    voice_volume_adjustment = 0;
    route_pos = -1;
    route = NULL;
    group_state = -1;
    stack[0] = 0;
    depth = 0;
    set_output_mode(SOUND_OUTPUT_STEREO);
    memset(sound_bin_data, 0, sizeof(sound_bin_data));
    result = open_afs_file_wait_render(0, "SOUND.BIN", sound_bin_data, 160);
    if (result != 0) {
        return 1;
    }
    reverb_level = 0.0f;
    reverb.disabled = 0;
    reverb.parameterTime = 2.0f;
    reverb.parameterPreDelay = 0.1f;
    reverb.parameterDamping = 0.6f;
    reverb.parameterColoration = 0.9f;
    reverb.parameterCrossTalk = 0.0f;
    reverb.parameterMix = 1.0f;
    chorus.baseDelay = 15;
    chorus.variation = 0;
    chorus.period = 500;
    sndAuxCallbackPrepareReverbHI(&reverb);
    sndAuxCallbackPrepareChorus(&chorus);
    sndSetAuxProcessingCallbacks(0, sndAuxCallbackReverbHI, &reverb, 0xFF, 0, sndAuxCallbackChorus, &chorus, 0xFF, 0);
    memset(musyx_sdir_buffers, 0, SOUND_BANK_COUNT * sizeof(void *));
    for (i = 0; i < ARRAY_COUNT(sound_bank_file_indices); i++) {
        size = (sound_bank_file_sizes[sound_bank_file_indices[i][2]] + 0x7FF) & ~0x7FF;
        musyx_sdir_buffers[i] = xmalloc(size);
        if (musyx_sdir_buffers[i] == NULL) {
            return 3;
        }
        memset(musyx_sdir_buffers[i], 0, size);
        AdxfHandle *handle = ADXF_OpenAfs(0, sound_bank_file_indices[i][2]);
        if (handle != NULL) {
            ADXF_ReadNw(handle, (s32)size / 0x800, musyx_sdir_buffers[i]);
            set_read_params(&handle, (s32)size / 0x800, musyx_sdir_buffers[i]);
            do {
                draw_loading_compass();
                run_disk_error_check();
                render_tick();
            } while (ADXF_GetStat(handle) != 3);
            reset_read_state();
            ADXF_Close(handle);
        } else {
            return 2;
        }
    }
    load_state = SOUND_LOAD_READY;
    return result;
}

s32 SoundControlState::reset_sound_state() {
    pop_sound_groups(1);
    load_state = SOUND_LOAD_RESET;
    return 0;
}

s32 SoundControlState::update_sound_frame() {
    s32 t;
    s32 i;
    s32 j;
    s32 n;
    t = OSGetTick();
    elapsed = t - tick;
    tick = t;
    ms = OSTicksToMilliseconds(elapsed);
    update_sound_bank_load();
    advance_rng();
    for (i = 0; i < ARRAY_COUNT(sound_request_voices); i++) {
        tick_sound_voice(&sound_request_voices[i]);
    }
    n = 0;
    for (i = 0; i < ARRAY_COUNT(sound_request_voices); i++) {
        if (sound_request_voices[i].state != 3 && sound_request_voices[i].index == 6 &&
            sound_request_voices[i].index == 25) {
            n++;
        }
    }
    for (i = 0; i < ARRAY_COUNT(sound_request_voices); i++) {
        if (sound_request_voices[i].state != 3 &&
            !(sound_request_voices[i].index == 6 && sound_request_voices[i].index == 25)) {
            for (j = 0; j < n; j++) {
            }
        }
    }
    age++;
    return 0;
}

int SoundControlState::sound_retrace_stub() {
    return 0;
}

s32 SoundControlState::start_sound_bank_load(int id) {
    s32 i;
    s32 ret;
    if (ents[id].file_data[3] != 0) {
        xfree(ents[id].file_data[3]);
        ents[id].file_data[3] = 0;
    }
    if (ents[id].file_data[2] != 0) {
        xfree(ents[id].file_data[2]);
        ents[id].file_data[2] = 0;
    }
    if (ents[id].file_data[1] != 0) {
        xfree(ents[id].file_data[1]);
        ents[id].file_data[1] = 0;
    }
    if (ents[id].file_data[0] != 0) {
        xfree(ents[id].file_data[0]);
        ents[id].file_data[0] = 0;
    }
    for (i = 0; i < ARRAY_COUNT(bank_file_sizes); i++) {
        bank_file_sizes[i] = sound_bank_file_sizes[sound_bank_file_indices[id][i]];
        bank_file_sizes[i] = (bank_file_sizes[i] + 0x7FF) & ~0x7FF;
        ents[id].file_data[i] = xmalloc(bank_file_sizes[i]);
        if (ents[id].file_data[i] == 0) {
            ret = 3;
            goto fail;
        }
        ents[id].file_index[i] = sound_bank_file_indices[id][i];
        bank_file_handles[i] = ADXF_OpenAfs(0, sound_bank_file_indices[id][i]);
        if (bank_file_handles[i] == NULL) {
            ret = 2;
            goto fail;
        }
    }
    for (i = 0; i < ARRAY_COUNT(bank_file_handles); i++) {
        ADXF_ReadNw(bank_file_handles[i], (s32)(bank_file_sizes[i] / 0x800), ents[id].file_data[i]);
        set_entry_params(&bank_file_handles[i], i, bank_file_sizes[i] / 0x800, ents[id].file_data[i]);
    }
    return 0;
fail:
    if (ents[id].file_data[3] != 0) {
        xfree(ents[id].file_data[3]);
        ents[id].file_data[3] = 0;
    }
    if (ents[id].file_data[2] != 0) {
        xfree(ents[id].file_data[2]);
        ents[id].file_data[2] = 0;
    }
    if (ents[id].file_data[1] != 0) {
        xfree(ents[id].file_data[1]);
        ents[id].file_data[1] = 0;
    }
    if (ents[id].file_data[0] != 0) {
        xfree(ents[id].file_data[0]);
        ents[id].file_data[0] = 0;
    }
    return ret;
}

void fade_voice_channels(s32 step) {
    s32 i;
    for (i = 0; i < 32; i++) {
        start_voice_fade(&sound_request_voices[i], step);
    }
}

void reset_sound_group_fade() {
    s32 i;
    for (i = 0; i < 32; i++) {
        sound_request_voices[i].extra = -256;
    }
}

void SoundControlState::update_sound_bank_load() {
    s32 i;
    s32 j;
    s32 pos;
    s32 active;
    s32 done;
    s32 errors;
    s32 id;
    s32 file;
    u16 crc;
    if (route == NULL) {
        return;
    }
    load_state = SOUND_LOAD_BANKS;
    pos = route_pos;
    if (pos >= 0 && route[pos] == -1) {
        return;
    }
    if (pos == -1) {
        route_pos = 0;
        start_sound_bank_load(route[route_pos]);
        return;
    }
    errors = 0;
    done = 0;
    active = 0;
    if (pos >= 0) {
        for (i = 0; i < ARRAY_COUNT(bank_file_handles); i++) {
            if (bank_file_handles[i] != NULL) {
                active++;
                switch (ADXF_GetStat(bank_file_handles[i])) {
                case 2:
                case 1:
                    break;
                case 3:
                    done++;
                    break;
                case 4:
                default:
                    flush_checked_reads();
                    errors++;
                    break;
                }
            }
        }
    }
    if (errors == 0 && active != 0 && active == done) {
        for (j = 0; j < ARRAY_COUNT(bank_file_handles); j++) {
            if (bank_file_handles[j] != NULL) {
                ADXF_Close(bank_file_handles[j]);
                bank_file_handles[j] = NULL;
            }
        }
        clear_player_slot_tables(-1);
        id = route[route_pos];
        for (i = 0; i < 4; i++) {
            file = ents[id].file_index[i];
            crc = calculate_crc16_ccitt((const u8 *)ents[id].file_data[i], sound_bank_file_sizes[file]);
            if (crc != sound_bank_file_crc16[file]) {
                return;
            }
        }
        sndPushGroup(ents[id].file_data[0], sound_bank_group_ids[id], ents[id].file_data[3],
                     musyx_sdir_buffers[ents[id].file_index[2] / 4], ents[id].file_data[1]);
        stack[depth + 1] = id;
        depth++;
        if (ents[id].file_data[3] != 0) {
            xfree(ents[id].file_data[3]);
            ents[id].file_data[3] = 0;
        }
        route_pos++;
        if (route[route_pos] >= 0) {
            start_sound_bank_load(route[route_pos]);
            return;
        }
        group_state = next_group_state;
        route = NULL;
        route_pos = -1;
        load_state = SOUND_LOAD_READY;
    }
}

s32 SoundControlState::is_ready() {
    return (u8)(load_state == SOUND_LOAD_READY);
}

#pragma push
#pragma opt_common_subs off
#pragma opt_propagation off
#pragma opt_dead_assignments off

s32 resolve_sound_effect_bank(SoundControlState *owner, s32 kind, s32 bank, s32 index) {
    u8 *t = (u8 *)&sound_bank_file_sizes;
    s32 result = -1;
    ResolveSoundEffectBankRange *r = NULL;
    switch (kind) {
    case 0:
        switch (bank) {
        case SOUND_EFFECT_GROUP_PLAYER:
        case SOUND_EFFECT_GROUP_WEAPON:
        case SOUND_EFFECT_GROUP_TECHNIC:
        case SOUND_EFFECT_GROUP_SYSTEM: {
            s32 off = bank * 4;
            u8 *a = t + 0x728;
            r = *(ResolveSoundEffectBankRange **)(a + off);
        } break;
        case SOUND_EFFECT_GROUP_AREA_ENEMY:
            if (owner->group_state >= 0 && owner->group_state < SOUND_ROUTE_COUNT) {
                {
                    s32 off = owner->group_state * 4;
                    u8 *a = t + 0x744;
                    r = *(ResolveSoundEffectBankRange **)(a + off);
                }
            }
            break;
        case SOUND_EFFECT_GROUP_AREA_ENV:
            if (owner->group_state >= 0 && owner->group_state < SOUND_ROUTE_COUNT) {
                {
                    s32 off = owner->group_state * 4;
                    u8 *a = t + 0x79C;
                    r = *(ResolveSoundEffectBankRange **)(a + off);
                }
            }
            break;
        case SOUND_EFFECT_GROUP_AREA_ENEMY_EXTRA:
            if (owner->group_state >= 0 && owner->group_state < SOUND_ROUTE_COUNT) {
                {
                    s32 off = owner->group_state * 4;
                    u8 *a = t + 0x7F4;
                    r = *(ResolveSoundEffectBankRange **)(a + off);
                }
            }
            break;
        }
        break;
    }
    if (r != NULL && index >= 0 && index <= r->end - r->start) {
        result = index + r->start;
    }
    return result;
}

#pragma pop
#pragma push
#pragma opt_common_subs on
#pragma opt_propagation on
#pragma opt_dead_assignments on

s32 alloc_one_shot_sound_slot(u32 id, const Vec *position, s32 base, s32 flags) {
    s32 i;
    for (i = 0; i < 32; i++) {
        if ((sound_request_voices[i].state == SOUND_VOICE_STARTING ||
             sound_request_voices[i].state == SOUND_VOICE_PLAYING) &&
            sound_request_voices[i].kind == 0 && (s32)(id >> 16) == sound_request_voices[i].bank &&
            (s32)(id & 0xFFFF) == sound_request_voices[i].index && sound_request_voices[i].age <= 2) {
            if (sound_request_voices[i].base < base) {
                sound_request_voices[i].base = base;
            }
            return i;
        }
    }
    for (i = 0; i < 32; i++) {
        if (sound_request_voices[i].state == SOUND_VOICE_FREE) {
            goto found;
        }
    }
    return -6;
found:
    sound_request_voices[i].init_sound_voice(0, id >> 16, id & 0xFFFF, flags);
    sound_request_voices[i].base = base;
    sound_request_voices[i].extra = 0;
    sound_request_voices[i].spatial = 0;
    sound_request_voices[i].position = position;
    sound_request_voices[i].actor = 0;
    return i;
}

s32 alloc_looping_sound_slot(u32 id, const void *actor, const Vec *position, s32 base, s32 flags) {
    s32 i;
    for (i = 0; i < 32; i++) {
        if ((sound_request_voices[i].state == SOUND_VOICE_STARTING ||
             sound_request_voices[i].state == SOUND_VOICE_PLAYING) &&
            sound_request_voices[i].kind == 0 && (s32)(id >> 16) == sound_request_voices[i].bank &&
            (s32)(id & 0xFFFF) == sound_request_voices[i].index &&
            reinterpret_cast<saddr>(actor) == reinterpret_cast<saddr>(sound_request_voices[i].actor) &&
            (sound_request_voices[i].flags & 1)) {
            sound_request_voice_set_refresh(&sound_request_voices[i]);
            sound_request_voices[i].position = position;
            sound_request_voices[i].base = base;
            return i;
        }
    }
    for (i = 0; i < 32; i++) {
        if (sound_request_voices[i].state == SOUND_VOICE_FREE) {
            goto found;
        }
    }
    return -6;
found:
    sound_request_voices[i].init_sound_voice(0, id >> 16, id & 0xFFFF, flags | 1);
    sound_request_voices[i].base = base;
    sound_request_voices[i].extra = 0;
    sound_request_voices[i].spatial = 0;
    sound_request_voices[i].position = position;
    sound_request_voices[i].actor = actor;
    sound_request_voices[i].refresh = 5;
    return i;
}

#pragma pop

#pragma push
#pragma opt_common_subs off
#pragma opt_propagation off
#pragma opt_dead_assignments off

void set_sound_slot_pitch(s32 slot, s32 pitch, s32 duration) {
    if (slot < 0 || slot >= 32) {
        return;
    }
    set_voice_pitch_slide(&sound_request_voices[slot], (s32)((u32)pitch << 13) / 3072, duration);
}

void fade_out_sound_slot(s32 slot, s32 step) {
    if (slot < 0 || slot >= 32)
        return;
    start_voice_fade(&sound_request_voices[slot], step);
}

s32 get_sound_voice_state(s32 voice) {
    if ((voice >= 0) && (voice < ARRAY_COUNT(sound_request_voices))) {
        return sound_request_voices[voice].state;
    }
    return -9;
}

#pragma pop

void SoundControlState::set_reverb_level(f32 level) {
    f32 clamped;

    clamped = level;
    if (clamped < 0.0f) {
        clamped = 0.0f;
    }
    if (clamped > 1.0f) {
        clamped = 1.0f;
    }
    reverb_level = clamped;
}

void SoundControlState::set_output_mode(s32 mode) {
    switch (mode) {
    case SOUND_OUTPUT_MONO:
        sndOutputMode(SOUND_OUTPUT_MONO);
        this->output_mode = mode;
        return;
    case SOUND_OUTPUT_STEREO:
        sndOutputMode(SOUND_OUTPUT_STEREO);
        this->output_mode = mode;
        return;
    case SOUND_OUTPUT_SURROUND:
        sndOutputMode(SOUND_OUTPUT_SURROUND);
        this->output_mode = mode;
        return;
    }
}

void SoundControlState::set_voice_volume_adjustment(s32 adjustment) {
    voice_volume_adjustment = adjustment;
}

s32 SoundControlState::get_voice_volume_adjustment() {
    return voice_volume_adjustment;
}

f32 SoundControlState::get_surround_scale() {
    return surround_scale;
}

void set_sound_slot_special_scale(s32 slot, f32 scale) {
    if (slot < 0 || slot >= 32)
        return;
    sound_request_voices[slot].clamp_reverb(scale);
}

void set_sound_voice_position(s32 slot, const Vec *position) {
    if (slot < 0 || slot >= 32) {
        return;
    }
    sound_request_voices[slot].position = position;
}

s32 SoundControlState::advance_rng() {
    rng_seed = rng_seed * 0x10DCD + 1;
    return rng_seed;
}

void SoundControlState::set_stream_mix(AdxtPlayer *tracks, s32 vol, s32 pan, s32 span, s32 fxvol) {
    if (span < 0) {
        span = 0;
    }
    if (span > 127) {
        span = 127;
    }
    if (vol < 0) {
        vol = 0;
    }
    if (vol > 127) {
        vol = 127;
    }
    if (pan < 0) {
        pan = 0;
    }
    if (pan > 127) {
        pan = 127;
    }
    if (fxvol < 0) {
        fxvol = 0;
    }
    if (fxvol > 127) {
        fxvol = 127;
    }
    if (output_mode != SOUND_OUTPUT_SURROUND) {
        span = 0;
    }
    if (adxt_get_stat(tracks) == 3) {
        sndStreamMixParameter(adx_ui_bridge_get_stream_id(tracks, 0), (u8)vol, (u8)pan, (u8)span, (u8)fxvol);
    }
}
