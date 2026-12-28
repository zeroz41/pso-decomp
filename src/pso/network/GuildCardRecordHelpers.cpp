#include "pso/network/GuildCardRecord.h"
#include "pso/network/TLobby.h"
#include "pso/ui/window/TWindowCtrl.h"

// The com-card record's constructor and accessors and the short mail flag helpers.

void clear_short_mail_flag_4() {
    short_mail_flags &= ~4;
}

void set_short_mail_flag_bit2(void) {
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
