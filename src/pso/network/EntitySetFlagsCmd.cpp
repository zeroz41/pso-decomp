#include "pso/network/protocol/protocol_types.h"
#include "types.h"
#include "pso/network/TGameProtocol.h"
#include "pso/network/EntitySetFlagsCmd.h"
#include "pso/network/protocol/subcmd_6x.h"
#include "pso/system/byteswap.h"
#include "pso/network/TLobby.h"
#include "pso/player/TObjPlayer.h"
#include "pso/enemy/TEnemyTaskList.h"
#include "pso/enemy/TObjEnemy.h"

void append_wave_member(TEnemyTaskList *list, TObjEnemy *enemy) {
    if (list->m_count < list->m_capacity) {
        list->m_enemies[list->m_count] = enemy;
        list->m_records[list->m_count++] = (EnemySetRecord *)enemy->set_entry;
    }
}

void build_6x76_set_entity_set_flags(G_SetEntitySetFlags_6x76 *cmd) {
    cmd->header.subcommand = SUBCMD_6x76_SET_ENTITY_SET_FLAGS;
    cmd->header.size = sizeof(G_SetEntitySetFlags_6x76) / 4;
}

void G_SetEntitySetFlags_6x76::send() {
    bswap();
    send_subcommand(this);
}

void G_SetEntitySetFlags_6x76::bswap() {
    ((G_ClientIDHeader *)&header)->bswap();
    bswap_16((u16 *)&floor);
    bswap_16((u16 *)&flags);
}
