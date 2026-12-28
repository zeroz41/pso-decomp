#include "types.h"
#include <string.h>
#include "pso/system/CharacterSaveRecordLookup.h"
#include "pso/network/TProtocol.h"
#include "pso/network/TLobby.h"
#include "pso/ui/window/TWindowSubComCard.h"
#include "pso/enemy/BattleParamTables.h"
#include "pso/network/TLobbyAutoReply.h"
#include "pso/ui/window/TextBuilder.h"

s32 auto_reply_flags;

void reset_auto_reply_flags_callback() {
    reset_auto_reply_flags();
}

void clear_auto_reply_flags() {
    reset_auto_reply_flags();
}

void reset_auto_reply_flags() {
    auto_reply_flags = 0;
}

s32 is_active() {
    return *(s8 *)get_card_window_area() == 0 ? 0 : 1;
}

s32 set_flag_bit0(s32 enabled) {
    s32 flags;
    s32 ret;

    ret = get_flag_bit0();
    if (ret == enabled) {
        return 0;
    }
    flags = auto_reply_flags & ~0x1;
    if (enabled != 0) {
        flags = auto_reply_flags | 1;
    }
    auto_reply_flags = flags;
    return 1;
}

int get_flag_bit0() {
    return (auto_reply_flags & 0x1);
}

void set_short_mail_text(char *text) {
    char *mail_text = get_character_save_record(0xFFFFU)->short_mail_text;
    mask_profanity_words(text, get_shared_text_buffer());
    strncpy(mail_text, get_shared_text_buffer(), SHORT_MAIL_TEXT_SIZE - 1);
    mail_text[SHORT_MAIL_TEXT_SIZE - 1] = 0;
    auto_reply_flags |= 4;
    if (is_active()) {
        set_flag_bit0(1);
        return;
    }
    set_flag_bit0(0);
}

const char *get_card_window_area() {
    return get_character_save_record(0xFFFF)->short_mail_text;
}

void sync_auto_reply_state() {
    if ((auto_reply_flags & 4) || (auto_reply_flags & 1) != ((auto_reply_flags >> 1) & 1)) {
        if (get_flag_bit0() != 0) {
            TLobby::protocol_instance->send_text_packet_c7((char *)(get_card_window_area()));
        } else {
            TLobby::protocol_instance->send_disable_auto_reply();
        }
        auto_reply_flags &= ~4;
        auto_reply_flags = get_flag_bit0() != 0 ? (auto_reply_flags | 2) : (auto_reply_flags & ~2);
    }
}
