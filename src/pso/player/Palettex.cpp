#include "types.h"
#include "pso/player/Palettex.h"
#include "pso/player/PalettexState.h"
#include "pso/player/PlayerSlots.h"
#include "pso/player/TObjPlayer.h"
#include "pso/quest/TQuestThread.h"
#include "ArrayCount.h"

PalettexState palettex_states[4];

void PalettexState::run_callback() {
    TQuestThread::create_in_root(get_callback_label());
}

void reset_client_quest_slot_table() {
    s32 i;
    for (i = 0; i < ARRAY_COUNT(palettex_states); i++) {
        palettex_states[i].reset();
    }
}

s32 is_local_client(u16 client_index) {
    TObjPlayer *player = get_player_by_client_id(client_index);
    if (player == NULL) {
        return 0;
    }
    if (player->is_locally_controlled()) {
        return 1;
    }
    return 0;
}

void activate_palettex(u16 client_index) {
    if (is_local_client(client_index)) {
        palettex_states[client_index].activate();
    }
}

void restore_palettex(u16 client_index) {
    if (is_local_client(client_index)) {
        palettex_states[client_index].restore();
    }
}

s32 is_palettex_activated(u16 client_index) {
    if (is_local_client(client_index)) {
        return palettex_states[client_index].is_activated();
    }
    return 0;
}

void enable_palettex(u16 client_index) {
    if (is_local_client(client_index)) {
        palettex_states[client_index].enable();
    }
}

void disable_palettex(u16 client_index) {
    if (is_local_client(client_index)) {
        palettex_states[client_index].disable();
    }
}

s32 is_palettex_enabled(u16 client_index) {
    if (is_local_client(client_index)) {
        return palettex_states[client_index].is_enabled();
    }
    return 0;
}

void set_palettex_callback(u16 client_index, s32 label) {
    if (is_local_client(client_index)) {
        palettex_states[client_index].set_callback_label(label);
    }
}

void run_palettex_callback(u16 client_index) {
    if (is_local_client(client_index)) {
        palettex_states[client_index].run_callback();
    }
}
