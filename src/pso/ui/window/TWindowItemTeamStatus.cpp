#include "types.h"
#include "pso/system/TextGroup.h"
#include "pso/ui/window/TWindowItemIconLine.h"
#include "pso/ui/window/WindowDrawContext.h"
#include "pso/ui/window/TWindowItemTeamStatus.h"
#include "pso/enemy/BattleParamTables.h"
#include "pso/ui/window/WindowTextDraw.h"
#include "pso/ui/window/TextBuilder.h"
#include "pso/system/memory.h"
#include "pso/ui/window/TWindowSubStatusDisp.h"
#include <string.h>
#include "pso/system/GameModeQueries.h"

int TWindowItemTeamStatus::has_content() {
    return (this->flags & 0x4) != 0;
}

TWindowItemTeamStatus::TWindowItemTeamStatus(TypeLayoutRecord *rec, s32 client) : TWindowItemCursor(client) {
    this->height = 18.0f;
    this->icon = ITEM_LIST_ICON_NONE;
    this->episode = -1;
    this->mode = -1;
    this->difficulty = -1;
    this->player_count = -1;
    this->max_players = -1;
    this->text = NULL;
    this->index = 0;
}

TWindowItemTeamStatus::~TWindowItemTeamStatus() {
    if (this->text != NULL) {
        delete[] this->text;
        this->text = NULL;
    }
}

void TWindowItemTeamStatus::update() {}

void TWindowItemTeamStatus::render(WindowDrawContext *context) {
    WindowDrawContext *win = context;
    f32 scale;
    f32 y;
    ItemListPosition pos;
    static const char *separator = "/";
    if (has_content() == 0) {
        return;
    }
    y = win->inner_position.y + this->y;
    if ((this->height + y) < win->clip_y0) {
        return;
    }
    if ((win->inner_position.y + this->y) > win->clip_y1) {
        return;
    }
    if (win->open_tick < 0) {
        return;
    }
    pos.x = win->inner_position.x + this->x;
    pos.y = win->inner_position.y + this->y;
    scale = -1.0f / (0.1495f + win->depth);
    draw_item_list_icon(win, &pos, (u8)this->icon, -1, scale);
    pos.x += 18.0f;
    set_text_draw_params(win, 1, 1, scale, 100000.0f);
    draw_window_text((f32 *)&pos, this->text, -1, 1, 100000.0f);
    pos.x += 210.0f;
    draw_window_text((f32 *)&pos, get_episode_name(this->episode), -1, 0, 100000.0f);
    pos.x += 108.0f;
    draw_window_text((f32 *)&pos, get_game_mode_name(this->mode), -1, 0, 100000.0f);
    pos.x += 96.0f;
    draw_window_text((f32 *)&pos, get_difficulty_name(this->difficulty), -1, 0, 100000.0f);
    pos.x += 126.0f;
    text_builder_reset();
    text_builder_append_int(this->player_count);
    text_builder_append(separator);
    text_builder_append_int(this->max_players);
    draw_window_text((f32 *)&pos, get_shared_text_buffer(), -1, 0, 100000.0f);
}

const char *TWindowItemTeamStatus::get_episode_name(s8 episode) {
    if (episode == 0) {
        return NULL;
    }
    return TWindowSubStatusDisp::get_message_10(episode + (TEXT_MENU_EPISODE_1 - 1));
}

const char *TWindowItemTeamStatus::get_game_mode_name(s8 mode) {
    if (mode == GAME_PLAY_MODE_NORMAL) {
        return NULL;
    }
    return TWindowSubStatusDisp::get_message_10(mode + TEXT_MENU_PLAY_MODE_NORMAL);
}

const char *TWindowItemTeamStatus::get_difficulty_name(s8 difficulty) {
    return TWindowSubStatusDisp::get_message_10(difficulty + TEXT_MENU_DIFFICULTY_NORMAL);
}

void TWindowItemTeamStatus::fill(s32 locked, const char *name, s8 player_count, s8 max_players, s8 difficulty, s8 mode,
                                 s8 episode, s32 index) {
    s32 len;
    if (locked != 0) {
        this->icon = 24;
    } else {
        this->icon = ITEM_LIST_ICON_NONE;
    }
    len = measure_string_len(name);
    this->text = new char[len + 1];
    strncpy(this->text, name, len);
    *(char *)(len + (uaddr)this->text) = 0;
    this->episode = episode;
    this->mode = mode;
    this->difficulty = difficulty;
    this->player_count = player_count;
    this->max_players = max_players;
    this->index = index;
    this->flags |= 5;
}
