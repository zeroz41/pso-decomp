#include "types.h"
#include "pso/boss/olgaflow/Boss6SubordinateActions.h"
#include "pso/boss/olgaflow/TBoss6Type2.h"
#include <stdlib.h>
#include "pso/boss/olgaflow/TBoss6Rock.h"
#include "pso/boss/olgaflow/TBoss6Mag.h"
#include "pso/network/TGameProtocol.h"
#include "pso/network/protocol/SubcommandHandlers.h"
#include "pso/network/protocol/subcmd_6x.h"
#include "pso/enemy/TObjEnemyCustom.h"
#include "ArrayCount.h"

int olga_flow_subordinate_actions_enabled;

void build_6xAD_olga_flow_subordinate_boss_actions(G_OlgaFlowSubordinateBossActions_6xAD *packet) {
    packet->subcommand = SUBCMD_6xAD_OLGA_FLOW_SUBORDINATE_BOSS_ACTIONS;
    packet->size = sizeof(*packet) / 4;
}

void G_OlgaFlowSubordinateBossActions_6xAD::bswap() {
    bswap_header();
}

void G_OlgaFlowSubordinateBossActions_6xAD::send() {
    bswap();
    send_subcommand(this);
}

void enable_olga_flow_subordinate_actions(void) {
    olga_flow_subordinate_actions_enabled = 1;
}

void disable_olga_flow_subordinate_actions(void) {
    olga_flow_subordinate_actions_enabled = 0;
}

void handle_6xAD_olga_flow_subordinate_boss_actions(game_subcommand *subcommand) {
    G_OlgaFlowSubordinateBossActions_6xAD *command = static_cast<G_OlgaFlowSubordinateBossActions_6xAD *>(subcommand);
    Vec v[3];
    s8 boss;
    s32 n;
    s8 *p;
    s32 i;
    s32 j;
    if (olga_flow_subordinate_actions_enabled == 0) {
        return;
    }
    command->bswap();
    boss = command->actions[0];
    if (boss >= 0) {
        p = &command->actions[1];
        n = 0;
        for (i = 0; i < ARRAY_COUNT(v); i++, p += 2) {
            if (p[0] < 0 || p[1] < 0) {
                break;
            }
            TBoss6Type2::grid_to_world_pos(p[0], p[1], &v[i]);
            n++;
        }
        TBoss6Mag::set_mine_targets_by_index(boss, v, n);
    }
    for (j = 0; j < ARRAY_COUNT(command->actions); j++) {
        if (command->actions[j] >= 0 && j >= 7 && j <= 38) {
            s8 c = command->actions[j];
            s32 idx = j - 7;
            s32 a = 0;
            s32 type = c & 0xF;
            s32 f;
            if (c & 0x40) {
                a = 1;
            }
            f = 0;
            if (c & 0x20) {
                f = 1;
            }
            switch (type) {
            case 0:
                TBoss6Rock::set_rock_target(idx, a, f);
                break;
            case 1:
                TBoss6Rock::clear_rock_state(idx);
                break;
            }
        }
    }
}

void clear_6xAD_action_buffer(s8 *buf) {
    s32 var_ctr;

    for (var_ctr = 64; var_ctr != 0; var_ctr -= 1) {
        *buf = -1;
        buf += 1;
    }
}

void send_6xAD_olga_flow_subordinate_boss_actions(u8 *actions) {
    G_OlgaFlowSubordinateBossActions_6xAD b;
    s32 i;
    if (is_local_client_floor_leader()) {
        build_6xAD_olga_flow_subordinate_boss_actions(&b);
        for (i = 0; i < ARRAY_COUNT(b.actions); i++) {
            b.actions[i] = actions[i];
        }
        b.send();
    }
}

// The two packet flag bits are loaded from .sdata2 ahead of the function's float literals: file constants
// whose address the read takes, emitted at their first user (the TBoss6Type2.cpp form).
static const u8 random_action_flag = 0x40;
static const u8 forced_action_flag = 0x20;

void send_subordinate_actions(s32 kind, const s32 *ids, s32 n, s32 force) {
    u8 actions[64];
    s32 i;

    clear_6xAD_action_buffer((s8 *)actions);
    for (i = 0; i < n; i++) {
        s32 off = ids[i] + 7;
        u8 flags = 0;
        if ((1.0f / 32768.0f) * (f32)rand() > 0.5f) {
            const u8 &random = random_action_flag;
            flags = random;
        }
        if (force != 0 || (1.0f / 32768.0f) * (f32)rand() < 0.25f) {
            const u8 &forced = forced_action_flag;
            flags |= forced;
        }
        actions[off] = flags | (s8)kind;
    }
    send_6xAD_olga_flow_subordinate_boss_actions(actions);
}

void send_6xAD_grid_positions(s32 index, Vec *points, s32 count) {
    s8 a;
    s8 b;
    u8 buf[68];
    Vec *p;
    s32 j;
    s32 i;
    if (count < 0 || count > 3) {
        return;
    }
    clear_6xAD_action_buffer((s8 *)buf);
    buf[0] = index;
    p = points;
    j = 1;
    for (i = 0; i < count; i++, p++, j += 2) {
        TBoss6Type2::world_to_grid_pos(p, &a, &b);
        buf[j] = a;
        buf[j + 1] = b;
    }
    send_6xAD_olga_flow_subordinate_boss_actions(buf);
}

void send_subordinate_actions_group0(const s32 *ids, s32 cnt, s32 force) {
    send_subordinate_actions(0, ids, cnt, force);
}
