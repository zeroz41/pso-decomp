#ifndef PSO_PLAYER_PLAYERATTACKPARAMS_H
#define PSO_PLAYER_PLAYERATTACKPARAMS_H

#include "types.h"
#include <stddef.h>
#include "pso/system/data/FlagWord.h"

// An actor's attack parameters (TObjAction::attack_params, read with
// get_attack_params_atp_min/_atp_max and get_ata). An
// equipped item keeps its own bonus in the same layout and adds it to them.
struct AttackParams {
    s16 atp_min;
    s16 atp_max;
    s16 ata;
    s16 pad_6;
    f32 attack_range;
    s32 attack_angle;
    f32 damage_radius;
    s16 pad_14[4];
    s32 pad_1c[5];

    AttackParams &operator=(AttackParams &src);
    s16 get_atp_min();
    s16 get_atp_max();
    s16 get_ata();
    void byteswap_packet();
    f32 get_attack_range();
    void set_attack_range(f32 range);
    s32 get_attack_angle();
    f32 get_damage_radius();

    void sub_ata(s16 amount);
    void sub_atp_max(s16 amount);
    void sub_atp_min(s16 amount);
    void add_ata(s16 amount);
    void add_atp_max(s16 amount);
    void add_atp_min(s16 amount);
};

LAYOUT_ASSERT(AttackParamsRangeOffset, offsetof(AttackParams, attack_range) == 0x8);
LAYOUT_ASSERT(AttackParamsAngleOffset, offsetof(AttackParams, attack_angle) == 0xC);
LAYOUT_ASSERT(AttackParamsRadiusOffset, offsetof(AttackParams, damage_radius) == 0x10);
LAYOUT_ASSERT(AttackParamsSize, sizeof(AttackParams) == 0x30);

// An actor's parameter block (TObjAction at 0x31C); an equipped item keeps
// its own bonus in the same layout and adds it to it.
struct ActorParamBlock {
    s16 values[6];
    s32 pad_c[4];
    s32 value_1c;

    ActorParamBlock &operator=(ActorParamBlock &src);
    void swap_endian();
    // An equipped item's bonus to one value: values[0] EVP, [1] EFR,
    // [2] EIC, [3] ETH, [4] ELT, [5] EDK, value_1c DFP.
    void add_evp(s32 amount);
    void add_efr(s32 amount);
    void add_eic(s32 amount);
    void add_eth(s32 amount);
    void add_elt(s32 amount);
    void add_edk(s32 amount);
    void add_dfp(s16 amount);
    void sub_dfp(s16 amount);
    void sub_evp(s32 amount);
};

class TObjAction;

// The blocks an actor points at from 0x318 and 0x31C.
ActorParamBlock *get_actor_param_block(TObjAction *actor);
AttackParams *get_actor_attack_params(TObjAction *actor);

#endif
