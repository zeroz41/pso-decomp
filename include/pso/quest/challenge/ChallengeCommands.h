#ifndef PSO_QUEST_CHALLENGE_CHALLENGECOMMANDS_H
#define PSO_QUEST_CHALLENGE_CHALLENGECOMMANDS_H

#include "types.h"

struct game_subcommand;
struct G_SelectChallengeModeFailureOption_6x97;

void send_challenge_dead_flag(s32 index);
void send_own_challenge_records(void);

struct G_SelectChallengeModeFailureOption_6x97;
void handle_6x97_select_challenge_mode_failure_option(game_subcommand *subcommand);

void send_challenge_retry_cmd(s32 choice);

// The challenge mode packets' build / byte swap / send functions (ChallengePackets.cpp).
struct G_ShowChallengeTimeRecordsWindow_6x8A;
struct G_SetChallengeTime_6x95;
struct G_SetChallengeDeadFlag_6x9D;
void build_6x8A_packet(G_ShowChallengeTimeRecordsWindow_6x8A *packet);
void build_6x95_packet(G_SetChallengeTime_6x95 *packet);
void build_6x97_packet(G_SelectChallengeModeFailureOption_6x97 *packet);
void bswap_client_id_packet(G_SelectChallengeModeFailureOption_6x97 *packet);
void send_and_handle_60_wrapper(G_SelectChallengeModeFailureOption_6x97 *packet);
void build_6x9D_packet(G_SetChallengeDeadFlag_6x9D *packet);
void send_challenge_dead_flag_packet(G_SetChallengeDeadFlag_6x9D *packet);

#endif
