#include "types.h"
#include "pso/system/save/MemCardWorkArea.h"
#include "pso/system/memory.h"
#include <dolphin/os/OSThread.h>
#include <dolphin/card.h>
#include "pso/network/TLobby.h"
#include "pso/ui/keyboard/TKeyBoardControl.h"
#include "pso/ui/frontend/TAdPlayerLoadGC_MemCard.h"

u8 *player_data_load_buffer;

void alloc_buffer() {
    // The card library's work areas for both slots (init_memcard).
    player_data_load_buffer = (u8 *)xmalloc(CARD_NUM_CHANS * CARD_WORKAREA_SIZE);
}

void free_player_data_load_buffer(void) {
    if (player_data_load_buffer != NULL) {
        xfree(player_data_load_buffer);
        player_data_load_buffer = NULL;
    }
}

void load_player_data() {
    init_memcard(0, 0, player_data_load_buffer, 0);
}

u8 *get_player_data_load_buffer() {
    return player_data_load_buffer;
}
