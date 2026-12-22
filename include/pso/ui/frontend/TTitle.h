#ifndef PSO_UI_FRONTEND_TTITLE_H
#define PSO_UI_FRONTEND_TTITLE_H
// Owns the title layers, attract timer, and game-mode transitions.
#include <stddef.h>
#include "types.h"
#include "pso/system/task/TObject.h"
#include "pso/system/NinjaTypes.h"
#include <ginja/GinjaMaterialState.h>

class TTitleMenu;
class TTitleFront;
class TTitleBack;

class TTitle : public TObject {
public:
    TTitle(TObject *parent);
    virtual ~TTitle();
    virtual void run_task();
    virtual void render();
    void set_flag_and_clear_download();
    s32 start_offline_seq();
    // Once the title menu has a confirmed entry: fades out and runs the state handler for its cursor.
    void dispatch_title_choice();
    void enter_chg_game_mode();
    void enter_game_mode_change();
    void request_change_game_mode();
    void open_keyboard();
    void close_auxiliary_window();
    void title_choice_stub();
    int get_transition_cursor();

    TTitleBack *title_layer;
    TTitleFront *overlay_layer;
    TTitleMenu *transition_controller;
    s32 pad_28;
    TObject *auxiliary_window;
    s32 pad_30;
    s32 attract_tick;
    s32 attract_timeout;
    u32 transition_flags;
    TObject *transition_children[3];
};

void hide_title_layers_and_release(TTitle *scene);
LAYOUT_ASSERT(TTitle_size, sizeof(TTitle) == 0x4C);

LAYOUT_ASSERT(TTitle_title_layer_offset, offsetof(TTitle, title_layer) == 0x1C);
LAYOUT_ASSERT(TTitle_controller_offset, offsetof(TTitle, transition_controller) == 0x24);
LAYOUT_ASSERT(TTitle_auxiliary_window_offset, offsetof(TTitle, auxiliary_window) == 0x2C);
LAYOUT_ASSERT(TTitle_attract_tick_offset, offsetof(TTitle, attract_tick) == 0x34);
LAYOUT_ASSERT(TTitle_flags_offset, offsetof(TTitle, transition_flags) == 0x3C);
LAYOUT_ASSERT(TTitle_children_offset, offsetof(TTitle, transition_children) == 0x40);

s8 lobby_server_choice_stub(void);

void initialize_lobby_title_scene(void);

struct TitleTextureFilenameTable {
    const char *archive[5];
};

__declspec(section ".data") extern NJS_TEXLIST title_texture_list;
extern NJS_SPRITE lobby_record_table[46];

#endif
