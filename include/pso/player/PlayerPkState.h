#ifndef PSO_PLAYER_PLAYERPKSTATE_H
#define PSO_PLAYER_PLAYERPKSTATE_H

#include "types.h"
#include "pso/player/PlayerBattleScore.h"
#include "pso/network/LobbyRuleSettings.h"

// TObjPlayer + 0x828: player-killing state. The 6x1B/6x1C enable/disable PK mode packets set
// and clear enabled; team is the battle team compared before damage is credited.
struct PlayerPkState {
    s32 enabled;
    s32 team;

    s32 get_team();
    s32 is_enabled();
    void set_team(s32 id);
    void disable();
    void enable();
    PlayerPkState();
    void reset();
    void bswap();
};

LAYOUT_ASSERT(PlayerPkState_size, sizeof(PlayerPkState) == 0x8);

inline s32 PlayerPkState::is_enabled() {
    return enabled;
}

inline f32 DamageStatSlot::get_bonus_weight() {
    return bonus_weight;
}

inline s32 DamageStatSlot::get_total() {
    return (s32)total;
}

inline void DamageStatSlot::set_total(f32 v) {
    total = v;
}

inline s32 PlayerPkState::get_team() {
    return team;
}

inline void PlayerPkState::set_team(s32 id) {
    team = id;
}

inline void PlayerBattleScore::set_timer(s32 v) {
    timer = v;
}

inline void PlayerPkState::disable() {
    enabled = 0;
}

inline void PlayerPkState::enable() {
    enabled = 1;
}

inline PlayerPkState::PlayerPkState() {
    reset();
}

inline void PlayerPkState::reset() {
    enabled = 0;
    team = 0;
}

inline LobbyRuleSettings::LobbyRuleSettings() {
    reset_settings_to_default();
}

#endif
