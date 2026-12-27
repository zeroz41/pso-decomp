#include "types.h"
#include "pso/boss/olgaflow/Boss6SubordinateActions.h"
#include "pso/boss/olgaflow/TBoss6Type2.h"
#include <stdlib.h>
#include "pso/effect/item/TItemEffOrgaFlowShot.h"
#include "pso/network/protocol/subcmd_6x.h"
#include "pso/enemy/TObjEnemyCustom.h"
#include "ArrayCount.h"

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
// read through inlined references, emitted at their first user (the TBoss6Type2.cpp form).
static const u8 random_action_flag = 0x40;
static const u8 forced_action_flag = 0x20;

inline const u8 &get_random_action_flag() {
    return random_action_flag;
}

inline const u8 &get_forced_action_flag() {
    return forced_action_flag;
}

void send_subordinate_actions(s32 kind, const s32 *ids, s32 n, s32 force) {
    u8 actions[64];
    s32 i;

    clear_6xAD_action_buffer((s8 *)actions);
    for (i = 0; i < n; i++) {
        s32 off = ids[i] + 7;
        u8 flags = 0;
        if ((1.0f / 32768.0f) * (f32)rand() > 0.5f) {
            flags = get_random_action_flag();
        }
        if (force != 0 || (1.0f / 32768.0f) * (f32)rand() < 0.25f) {
            flags |= get_forced_action_flag();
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
