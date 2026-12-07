#include "pso/system/memory.h"
#include "types.h"
#include "pso/object/lobby/TLobbyEventTheme.h"
#include "pso/system/task/TMainTask.h"
#include "pso/render/psoLoadTexture.h"
#include "pso/network/TLobby.h"
#include "pso/network/LobbyEventTheme.h"
#include "pso/network/TPlyJoinLobbyEntry.h"
#include "pso/ui/frontend/TAdSinglePlyChrSelectGC.h"

TLobbyEventTheme *TLobbyEventTheme::instance;
NJS_TEXLIST *lobby_main_texture_gvm;

s32 get_theme_lobby_type() {
    s32 theme = TLobby::get_filtered_event_theme();
    switch (theme) {
    case LOBBY_EVENT_KOUHAKU:
        theme = LOBBY_EVENT_NONE;
        break;
    case LOBBY_EVENT_SAKURA_KOUHAKU:
        theme = LOBBY_EVENT_SAKURA;
        break;
    }
    return theme;
}

void load_obj_lobby_main() {
    lobby_main_texture_gvm = LoadPvmFileTls("obj_lobby_main.GVM");
}

void free_obj_lobby_main() {
    if (lobby_main_texture_gvm != NULL) {
        release_texture_list(lobby_main_texture_gvm);
        safe_free(lobby_main_texture_gvm);
        lobby_main_texture_gvm = NULL;
    }
}

TLobbyEventTheme::TLobbyEventTheme() : TObject(tl_00) {
    theme = TLobby::get_filtered_event_theme();
    change_flags = 0;
}

TLobbyEventTheme::~TLobbyEventTheme() {
    queue_destruction();
    instance = NULL;
}

void TLobbyEventTheme::create() {
    instance = new TLobbyEventTheme();
}

void TLobbyEventTheme::run_task() {
    s32 current = TLobby::get_filtered_event_theme();
    change_flags &= ~(CHANGED | STARTED | ENDED);
    if (theme != current) {
        change_flags |= CHANGED;
        if (theme == LOBBY_EVENT_NONE) {
            change_flags |= STARTED;
        } else if (current == LOBBY_EVENT_NONE) {
            change_flags |= ENDED;
        }
        theme = current;
    }
    update_theme(current);
}

NJS_TEXLIST *get_lobby_main_texlist() {
    return lobby_main_texture_gvm;
}

s32 TLobbyEventTheme::started() {
    if (instance != NULL) {
        return (instance->change_flags & 0x2) != 0;
    }
    return 0;
}

s32 TLobbyEventTheme::ended() {
    if (instance != NULL) {
        return (instance->change_flags & 0x4) != 0;
    }
    return 0;
}

s32 is_lobby_event_active(void) {
    return TLobby::get_filtered_event_theme() != LOBBY_EVENT_NONE;
}

s32 TLobby::get_filtered_event_theme() {
    switch (event_theme_id) {
    case LOBBY_EVENT_CHRISTMAS:
    case LOBBY_EVENT_VALENTINE:
    case LOBBY_EVENT_EASTER:
    case LOBBY_EVENT_HALLOWEEN:
    case LOBBY_EVENT_NEW_YEAR:
    case LOBBY_EVENT_SAKURA:
    case LOBBY_EVENT_WHITE_DAY:
    case LOBBY_EVENT_WEDDING:
    case LOBBY_EVENT_MOMIJI:
    case LOBBY_EVENT_KOUHAKU:
    case LOBBY_EVENT_SAKURA_KOUHAKU:
        return event_theme_id;
    }
    return LOBBY_EVENT_NONE;
}

void TLobbyEventTheme::update_theme(s32 theme) {}
