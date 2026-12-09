#include "pso/ui/window/TMessageWindowController.h"
#include "pso/ui/window/TWindowBase.h"
#include "pso/quest/TQuestListChallenge.h"
#include "pso/quest/TQuestListOnline.h"
#include "pso/ui/window/TWindowAddition.h"
#include "pso/network/TLobby.h"
#include "pso/quest/TQuestVmDownLoadServer.h"
#include "pso/ui/hud/TRaderMapCore.h"
#include "pso/ui/window/TWindowMessagePage.h"
#include "pso/ui/window/TWindowSubStatusDisp.h"
#include "pso/ui/window/ChallengeRank.h"
#include "pso/quest/TQuestThread.h"
#include <stdio.h>
#include <string.h>
#include "pso/quest/TQuestListOnline.h"
#include "pso/system/GameModeQueries.h"
#include "pso/ui/CounterTextLookup.h"
#include "pso/network/client_id.h"
#include "pso/ui/hud/SplitScreenQuery.h"
#include "ArrayCount.h"

TShopMessage::TShopMessage() {
    window = NULL;
    memset(buffer, 0, sizeof(buffer));
    input = NULL;
    output = NULL;
}

TShopMessage::~TShopMessage() {
    if (window != NULL) {
        window->close();
        window = NULL;
    }
}

TWindowMessagePage *TShopMessage::create_window(const NJS_POINT2 *position, const NJS_POINT2 *extent) {
    f32 scale;
    if (get_active_view_count() > 2)
        scale = 0.75f;
    else
        scale = 1.0f;
    if (window == NULL) {
        window = (TWindowMessagePage *)TWindowMessagePage::set_text(position, extent, 1);
        window->set_position_xy(scale, scale);
        return window;
    }
    return NULL;
}

TWindowMessagePage *TShopMessage::create_message_window(const NJS_POINT2 *position, const NJS_POINT2 *extent,
                                                        s32 flags) {
    f32 scale;
    if (get_active_view_count() > 2)
        scale = 0.75f;
    else
        scale = 1.0f;
    if (window == NULL) {
        window = (TWindowMessagePage *)TWindowMessagePage::create(position, extent, 1, flags);
        window->set_position_xy(scale, scale);
        return window;
    }
    return NULL;
}

void TShopMessage::close() {
    if (window != NULL) {
        window->close();
        window = NULL;
    }
}

void TShopMessage::format_shop_message(s32 index, s32 flags) {
    const char *text;
    if (window != NULL) {
        text = get_shop_text(index);
        memset(buffer, 0, sizeof(buffer));
        parse_message_text(text, buffer);
        window->set_message(buffer, flags | 0x80);
    }
}

void TShopMessage::display_message(const char *text, s32 flags) {
    if (window != NULL) {
        memset(buffer, 0, sizeof(buffer));
        parse_message_text(text, buffer);
        window->set_message(buffer, flags | 0x80);
    }
}

void TShopMessage::format_guild_message(s32 index, s32 flags) {
    const char *text;
    if (window != NULL) {
        text = get_guild_text(index);
        memset(buffer, 0, sizeof(buffer));
        parse_message_text(text, buffer);
        window->set_message(buffer, flags | 0x80);
    }
}

void TShopMessage::send_message(s32 index, s32 flags) {
    if (window != NULL) {
        window->set_message(get_appraisal_text(index), flags | 0x80);
    }
}

s32 TShopMessage::is_ready() {
    TWindowMessagePage *current = window;
    if (current != NULL)
        return current->is_ready();
    return 1;
}

char *TShopMessage::parse_message_text(const char *source, char *destination) {
    u8 byte;
    begin_parse(source, destination);
    while (!at_end()) {
        byte = read_byte();
        switch ((s8)byte) {
        case '<':
            parse_tag_command();
            break;
        case '>':
            for (;;) {
            }
        case '=':
        default:
            append_byte(byte);
            break;
        }
    }
    append_byte(0);
    return destination;
}

void TShopMessage::begin_parse(const char *source, char *destination) {
    input = source;
    output = destination;
}

void TShopMessage::append_byte(u8 byte) {
    char *old = output;
    output = old + 1;
    *old = byte;
}

void TShopMessage::append_text(const char *text) {
    s32 length = strlen(text);
    strcpy(output, text);
    output += length;
}

u8 TShopMessage::read_byte() {
    const char *old = input;
    input = old + 1;
    return *old;
}

s32 TShopMessage::at_end() {
    return (u8)((s8)*input == 0);
}

void TShopMessage::parse_tag_command() {
    MessageTagCommand commands[5] = {
        { "quest name", &TShopMessage::append_quest_name },   { "block space", &TShopMessage::append_block_space },
        { "quest title", &TShopMessage::append_quest_title }, { "title string", &TShopMessage::append_title_string },
        { "file num", &TShopMessage::append_file_number },
    };
    char buf[64];
    u32 n = 0;
    while (n < ARRAY_COUNT(buf) && !at_end()) {
        u8 ch = read_byte();
        switch ((s8)ch) {
        case '>': {
            u32 i;
            buf[n] = 0;
            for (i = 0; i < ARRAY_COUNT(commands); i++) {
                if (strcmp(commands[i].name, buf) == 0) {
                    (this->*commands[i].callback)();
                }
            }
            return;
        }
        }
        buf[n] = ch;
        n++;
    }
}

void TShopMessage::append_quest_name() {
    const char *text = TQuestThread::get_quest_name();
    if (strcmp(text, "ERROR") == 0) {
        append_text(text);
        return;
    }
    append_text(text);
}

void TShopMessage::append_quest_title() {
    const char *text = NULL;
    s32 mode;
    if (is_split_screen_active() == 1) {
        mode = get_game_play_mode();
        switch (mode) {
        case GAME_PLAY_MODE_CHALLENGE:
        case GAME_PLAY_MODE_BATTLE:
            text = get_selected_quest_text();
            break;
        }
    } else {
        text = TQuestListOnline::get_selected_entry();
    }
    if (text != NULL) {
        append_text(text);
        return;
    }
    append_text("ERROR");
}

void TShopMessage::append_block_space() {
    char buf[32];
    s32 value = TQuestVmDownLoadServer::get_total_blocks();
    memset(buf, 0, sizeof(buf));
    sprintf(buf, "%d", value);
    append_text(buf);
}

void TShopMessage::append_title_string() {
    const char *text = get_challenge_rank_title(local_client_id);
    if (text != NULL) {
        append_text(text);
        return;
    }
    append_text("ERROR");
}

void TShopMessage::append_file_number() {
    char buf[32];
    memset(buf, 0, sizeof(buf));
    sprintf(buf, "%d", 2);
    append_text(buf);
}
