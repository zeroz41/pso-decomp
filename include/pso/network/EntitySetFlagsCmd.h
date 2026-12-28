#ifndef PSO_NETWORK_ENTITYSETFLAGSCMD_H
#define PSO_NETWORK_ENTITYSETFLAGSCMD_H

#include "types.h"
#include "pso/network/protocol/protocol_types.h"
#include "pso/network/TGameProtocol.h"
#include "pso/network/protocol/subcmd_6x.h"
#include "pso/system/byteswap.h"
#include "pso/enemy/TEnemyTaskList.h"
#include "pso/enemy/TObjEnemy.h"

inline void append_wave_member(TEnemyTaskList *list, TObjEnemy *enemy) {
    if (list->m_count < list->m_capacity) {
        list->m_enemies[list->m_count] = enemy;
        list->m_records[list->m_count++] = (EnemySetRecord *)enemy->set_entry;
    }
}

inline void build_6x76_set_entity_set_flags(G_SetEntitySetFlags_6x76 *cmd) {
    cmd->subcommand = SUBCMD_6x76_SET_ENTITY_SET_FLAGS;
    cmd->size = sizeof(G_SetEntitySetFlags_6x76) / 4;
}

inline void G_SetEntitySetFlags_6x76::send() {
    bswap();
    send_subcommand(this);
}

inline void G_SetEntitySetFlags_6x76::bswap() {
    bswap_header();
    bswap_16((u16 *)&floor);
    bswap_16((u16 *)&flags);
}

#endif
