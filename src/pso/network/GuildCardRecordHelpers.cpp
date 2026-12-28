#include "pso/network/GuildCardRecord.h"
#include "pso/network/TLobby.h"
#include "pso/ui/window/TWindowCtrl.h"

// The com-card record's constructor and accessors and the short mail flag helpers.

void clear_com_card_active() {
    short_mail_flags &= ~4;
}

void set_com_card_active(void) {
    short_mail_flags |= 4;
}

s32 GuildCardRecord::get_id() {
    return id;
}

char *GuildCardRecord::get_sub_disp_ptr() {
    return ext.player_name;
}

int get_com_card_data() {
    return com_card_entry_count;
}

s32 GuildCardRecord::get_serial() const {
    return serial;
}

GuildCardRecord::GuildCardRecord() {}
