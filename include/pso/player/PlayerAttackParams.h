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
    s16 pad_14;
    s16 pad_16;
    s16 pad_18;
    s16 pad_1a;
    s32 pad_1c;
    s32 pad_20;
    s32 pad_24;
    s32 pad_28;
    s32 pad_2c;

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
    s16 evp;
    s16 efr;
    s16 eic;
    s16 eth;
    s16 elt;
    s16 edk;
    s32 pad_c;
    s32 pad_10;
    s32 pad_14;
    s32 pad_18;
    s32 value_1c;

    void swap_endian();
    // An equipped item's bonus to one value (value_1c is DFP).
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

inline void ActorParamBlock::add_elt(s32 amount) {
    elt = elt + amount;
}

inline void ActorParamBlock::add_edk(s32 amount) {
    edk = edk + amount;
}

inline void ActorParamBlock::add_eth(s32 amount) {
    eth = eth + amount;
}

inline void ActorParamBlock::add_eic(s32 amount) {
    eic = eic + amount;
}

inline void ActorParamBlock::add_efr(s32 amount) {
    efr = efr + amount;
}

inline void ActorParamBlock::add_evp(s32 amount) {
    evp += amount;
}

inline void ActorParamBlock::add_dfp(s16 amount) {
    value_1c = value_1c + amount;
}

inline void ActorParamBlock::sub_dfp(s16 amount) {
    value_1c = value_1c - amount;
}

inline void ActorParamBlock::sub_evp(s32 amount) {
    evp -= amount;
}

class TObjAction;

// The blocks an actor points at from 0x318 and 0x31C.
ActorParamBlock *get_actor_param_block(TObjAction *actor);
AttackParams *get_actor_attack_params(TObjAction *actor);

inline void AttackParams::add_ata(s16 amount) {
    ata += amount;
}

inline void AttackParams::add_atp_max(s16 amount) {
    atp_max += amount;
}

inline void AttackParams::add_atp_min(s16 amount) {
    atp_min += amount;
}

#endif
