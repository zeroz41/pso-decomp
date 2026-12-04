#ifndef PSO_NETWORK_GUILDCARDRECORDHELPERS_H
#define PSO_NETWORK_GUILDCARDRECORDHELPERS_H

#ifndef GUILDCARDRECORD_CPP
#error "GuildCardRecordHelpers.h holds definitions of GuildCardRecord.cpp; include it only there"
#endif

// The com-card record's constructor and accessors and the short mail flag helpers, defined here and compiled only
// by GuildCardRecord.cpp, which includes this before its last function.

#include "pso/network/GuildCardRecord.h"
#include "pso/network/TLobby.h"
#include "pso/ui/window/TWindowCtrl.h"

extern int com_card_entry_count;

GuildCardRecord::GuildCardRecord() {}

s32 GuildCardRecord::get_serial() const {
    return serial;
}

int TLobby::get_com_card_data() {
    return com_card_entry_count;
}

char *GuildCardRecord::get_sub_disp_ptr() {
    return ext.player_name;
}

s32 GuildCardRecord::get_id() {
    return id;
}

void set_short_mail_flag_bit2(void) {
    short_mail_flags |= 4;
}

void TLobby::clear_flag_bit2() {
    short_mail_flags &= 0xFFFFFFFB;
}

#endif
