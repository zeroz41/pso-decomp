#ifndef PSO_OBJECT_LOBBY_TLOBBYEVENTTHEME_H
#define PSO_OBJECT_LOBBY_TLOBBYEVENTTHEME_H

#include "types.h"
#include "pso/system/task/TObject.h"
#include "pso/render/GinjaTexture.h"

// The lobby task that follows TLobby's event theme (TLobby::get_filtered_event_theme)
// and flags, for the frame it changes, whether an event started or ended. The
// lobby objects poll started() / ended() to show or hide themselves.
class TLobbyEventTheme : public TObject {
public:
    enum {
        CHANGED = 1 << 0,
        STARTED = 1 << 1,
        ENDED = 1 << 2,
    };

    TLobbyEventTheme();
    virtual ~TLobbyEventTheme();
    virtual void run_task();

    // Called every frame with the current theme; does nothing.
    void update_theme(s32 theme);

    static void create();
    static s32 ended();
    static s32 started();

    static TLobbyEventTheme *instance;

    u32 change_flags;
    s32 theme;
};

LAYOUT_ASSERT(TLobbyEventTheme_size, sizeof(TLobbyEventTheme) == 0x24);

// The lobby texture list (obj_lobby_main.GVM), loaded and freed with the lobby.
extern NJS_TEXLIST *lobby_main_texture_gvm;
NJS_TEXLIST *get_lobby_main_texlist();

void load_obj_lobby_main();
void free_obj_lobby_main();
s32 get_theme_lobby_type();

s32 is_lobby_event_active(void);

#endif
