#include "pso/system/CharacterSaveRecordLookup.h"
#include "types.h"
#include "pso/ui/chat/ChatShortcuts.h"
#include "pso/network/TLobby.h"
#include "pso/network/TProtocol.h"
#include "pso/quest/QuestOpcodeHandlers.h"
#include "pso/player/TPlyGuildCardTag.h"
#include "pso/ui/window/TWindowCtrl.h"
#include "pso/ui/window/TWindowDD.h"
#include "pso/ui/window/WordSelectMessage.h"
#include "pso/ui/chat/TWindowSubSymbolChat.h"
#include "pso/ui/keyboard/SystemBootInit.h"
#include "pso/object/base/TObjBase.h"
#include "pso/player/PlayerSlots.h"
#include "pso/network/client_id.h"
#include "pso/ui/chat/ChatShortcuts.h"

ChatShortcut *get_chat_shortcut(s32 index) {
    CharacterSaveRecord *record = get_character_save_record(0xFFFF);
    ChatShortcut *shortcuts = record->chat_shortcuts;
    return &shortcuts[index];
}

s32 is_chat_shortcut_set(s32 index) {
    if (get_chat_shortcut(index)->value != CHAT_SHORTCUT_KIND_NONE) {
        return 1;
    }
    return 0;
}

ChatShortcut *store_chat_shortcut(s32 index, const ChatShortcut *src) {
    return &(*get_chat_shortcut(index) = *src);
}

void clear_chat_shortcut(s32 i) {
    ChatShortcut *shortcut = get_chat_shortcut(i);
    shortcut->value = CHAT_SHORTCUT_KIND_NONE;
}

void send_chat_shortcut(s32 index) {
    chat_accept_submission(get_chat_shortcut(index));
}

s32 chat_accept_submission(ChatShortcut *submission) {
    if (!TWindowCtrl::is_submit_cooldown_clear()) {
        return 0;
    }
    TWindowCtrl::start_submit_cooldown();
    chat_dispatch_accepted_result(submission);
    return 1;
}

void chat_dispatch_accepted_result(ChatShortcut *submission) {
    switch (submission->value) {
    case CHAT_SHORTCUT_KIND_TEXT:
        submit_chat_text(submission->body.text);
        return;
    case CHAT_SHORTCUT_KIND_WORD_SELECT:
        G_WordSelect_6x74::send_message(&submission->body.message);
        return;
    case CHAT_SHORTCUT_KIND_SYMBOL_CHAT:
        send_selected_symbol_chat(&submission->body.symbol_chat_preset);
    case CHAT_SHORTCUT_KIND_NONE:
        return;
    }
}

void submit_chat_text(char *text) {
    TObjBase *player = (TObjBase *)get_player_by_client_id(local_client_id);
    if (player != NULL && *text != 0) {
        capture_chat_sensor(text);
        if (get_main_phase() == MAIN_PHASE_ONLINE) {
#ifdef __MWERKS__
            // The tag is sent from a copy made as two words.
            const TPlyGuildCardTag &made = TPlyGuildCardTag(0, 0);
            SubmitChatTextTag tmp = *(SubmitChatTextTag *)&made;
            TLobby::protocol_instance->SndChat(*(TPlyGuildCardTag *)&tmp, text);
#else
            TPlyGuildCardTag tag(0, 0);
            TLobby::protocol_instance->SndChat(tag, text);
#endif
        } else {
            TWindowCtrl::open_text_balloon(player->get_entity_id(), text, 0xCB);
        }
    }
}

char *get_chat_shortcut_text(ChatShortcutBody *body) {
    return body->text;
}
