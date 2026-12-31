#include "pso/system/TLanguage.h"
#include "pso/network/TProtocol.h"
#include "pso/ui/window/TWindowMenu.h"
#include "pso/quest/TQuestListOnline.h"
#include "pso/ui/window/TWindowMakeTeam.h"
#include "pso/ui/frontend/TAdEnterSerialAccessGC.h"
#include "pso/ui/frontend/TAdEnterPasswordGC.h"
#include "pso/ui/window/TWindowMenuTeamStatus.h"
#include "pso/map/MapSetData.h"
#include "pso/object/TObjControl.h"
#include "pso/system/TextGroup.h"

// Small accessors the lobby code uses: its texts, windows, input buffers and seeds.

void *TProtocol::operator new(size_t size) {
    return obj_heap->heap_alloc(size);
}

char *get_password_input_buffer(void) {
    return TAdEnterPasswordGC::input_buffer;
}

const char *get_online_message_text(s32 id) {
    return text_language_group_table[TEXT_GROUP_ONLINE_MESSAGES][id];
}

const char *get_connection_message_text(s32 id) {
    return text_language_group_table[TEXT_GROUP_CONNECTION_MESSAGES][id];
}

char *get_raw_serial_input_buffer(void) {
    return TAdEnterSerialAccessGC::raw_serial_buffer;
}

char *get_serial_number_string() {
    return TAdEnterSerialAccessGC::hex_to_decimal_string(get_raw_serial_input_buffer());
}

char *get_access_key_input_buffer(void) {
    return TAdEnterSerialAccessGC::access_key_input_buffer;
}

int TWindowMakeTeam::is_registered() {
    return flags & 1;
}

u8 TWindowMakeTeam::read_mode() {
    return mode;
}

u8 TWindowMakeTeam::get_mode() {
    return mode;
}

s32 TWindowMakeTeam::get_kind() {
    return kind;
}

int TWindowMakeTeam::is_closed() {
    return (flags & 2) != 0;
}

int TWindowMenuIconLine::is_cancelled() {
    return (this->state_flags & STATE_FLAG_CANCELLED) != 0;
}

int TWindowMenuIconLine::is_decided() {
    return (this->state_flags & STATE_FLAG_DECIDED) != 0;
}

void TWindowMenu::disable_cursor_wrap() {
    menu_flags |= 0x1;
}

void set_quest_list_online_state(s32 state) {
    if (quest_list_online_instance != NULL) {
        quest_list_online_instance->set_state(state);
    }
}

void set_area_random_seed(int a0) {
    area_random_seed = a0;
}

void set_item_drop_server_seed(u32 seed) {
    item_drop_server_seed = seed;
}
