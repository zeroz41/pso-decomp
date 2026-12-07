#include "types.h"
#include <string.h>
#include "pso/network/TLobby.h"
#include "pso/network/TProtocol.h"
#include "pso/network/LobbyName.h"

char lobby_name[24] = { 0 };

void clear_lobby_name() {
    s32 i;
    for (i = 0; i < 20; i++) {
        lobby_name[i] = 0;
    }
}

s32 start_lobby_name_request() {
    clear_lobby_name();
    if (TLobby::protocol_instance == NULL) {
        return 0;
    }
    TLobby::protocol_instance->m_recv_handlers.handle_8A_lobby_name_packet = receive_lobby_name;
    TLobby::protocol_instance->send_lobby_name_request();
    return 1;
}

void receive_lobby_name(char *name) {
    clear_lobby_name();
    strncpy(lobby_name, name, LOBBY_NAME_LENGTH);
    lobby_name[LOBBY_NAME_LENGTH] = 0;
}
