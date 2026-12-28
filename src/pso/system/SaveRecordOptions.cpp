#include "pso/system/CharacterSaveRecordLookup.h"
#include "types.h"
#include "pso/ui/frontend/TAdDialingSelectGC.h"
#include "pso/ui/window/TWindowShortListCtrl.h"
#include "pso/ui/window/TWindowSubStatusDisp.h"
#include "pso/network/client_id.h"
#include "pso/network/TDialCut.h"

// Text reveal step per frame for each message speed value (0 = show the text at once).
const f32 text_reveal_step_table[4] = { 34.0f, 51.0f, 68.0f, 0.0f };

// Idle time allowed for each auto-disconnect option value.
const s32 auto_disconnect_time_table[6] = { 900, 1800, 2700, 3600, 0, 0 };

// Bits 8-9 of the client's character save record word at +0x10 (1 when the slot has no record).
s32 TWindowSubStatusDisp::get_message_speed_option(s32 client_id) {
    if (client_id >= 4) {
        client_id = local_client_id;
    }
    CharacterSaveRecord *record = get_character_save_record(client_id);
    if (record == NULL) {
        return 1;
    }
    return ((u32)record->card_window_flags >> 8) & 3;
}

f32 TWindowSubStatusDisp::get_text_reveal_step(s32 client_id) {
    return text_reveal_step_table[get_message_speed_option(client_id)];
}

// Bits 10-12 of the client's character save record word at +0x10 (the auto-disconnect option).
s32 get_auto_disconnect_option(u32 client) {
    CharacterSaveRecord *record = get_character_save_record(client);
    if (record == NULL) {
        return 0;
    }
    return ((u32)record->card_window_flags >> 10) & 7;
}

s32 get_idle_timeout_limit(u32 client_id) {
    return auto_disconnect_time_table[get_auto_disconnect_option(client_id)];
}

// Bits 13-15 of the client's character save record word at +0x10.
s32 get_player_status_text_mode(s32 client_id) {
    CharacterSaveRecord *record = get_character_save_record(client_id);
    if (record == NULL) {
        return 0;
    }
    return ((u32)record->card_window_flags >> 13) & 7;
}

// Bits 16-17 of the client's character save record word at +0x10 (the short list's saved page).
s32 TWindowShortListCtrl::get_saved_page(s32 client_id) {
    CharacterSaveRecord *record = get_character_save_record(client_id);
    if (record == NULL) {
        return 0;
    }
    return ((u32)record->card_window_flags >> 16) & 3;
}
