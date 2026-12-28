#ifndef PSO_PLAYER_PLAYERPKSTATEINLINE_H
#define PSO_PLAYER_PLAYERPKSTATEINLINE_H

// PlayerPkState's and the battle score's inline members, included at the end of PlayerPkState.h.

#include "pso/player/PlayerBattleScore.h"
#include "pso/player/PlayerPkState.h"
#include "pso/network/LobbyRuleSettings.h"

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
