#include "types.h"
#include "pso/render/ColorLineList.h"
#include "pso/boss/olgaflow/TBoss6EmptyWarp.h"
#include "pso/audio/MusicControl.h"

#include "pso/boss/olgaflow/TBoss6PlotFalz.h"
#include "pso/boss/olgaflow/TBoss6Thanks.h"
#include "pso/render/render_util.h"
#include "pso/ui/window/TWindowCtrlMain.h"
#include "pso/system/SoundEffect.h"
#include "pso/system/task/TObject.h"
#include "pso/system/task/TMainTask.h"

const char *TBoss6EmptyWarp::name = "TBoss6EmptyWarp";

// Full-screen quad drawn over the view by TBoss6EmptyWarp::render.
NJS_POINT2 empty_warp_overlay_vertices[4] = {
    { 0.0f, 0.0f },
    { 640.0f, 0.0f },
    { 640.0f, 480.0f },
    { 0.0f, 480.0f },
};
// draw_strip_swap_color rotates the colours in place and back, so they are const only where constants can be written.
#ifdef __MWERKS__
extern const NJS_COLOR empty_warp_overlay_colors[4] = { { 0 }, { 0 }, { 0 }, { 0 } };
#else
NJS_COLOR empty_warp_overlay_colors[4] = { { 0 }, { 0 }, { 0 }, { 0 } };
#endif

TBoss6EmptyWarp *TBoss6EmptyWarp::create() {
    return new TBoss6EmptyWarp(tl_02);
}

TBoss6EmptyWarp::TBoss6EmptyWarp(TObject *parent) : TObject(parent) {
    m_name = name;
    TBoss6PlotFalz::hold_all_players_for_service();
    warp_delay = 0;
}

TBoss6EmptyWarp::~TBoss6EmptyWarp() {
    TBoss6PlotFalz::end_cutscene_camera();
}

void TBoss6EmptyWarp::run_task() {
    if (TBoss6PlotFalz::is_flag_set()) {
        queue_destruction();
        return;
    }
    warp_delay += 1;
    if (warp_delay > 3) {
        init_warp();
        if (TBoss6Thanks::is_thanks_pending()) {
            TBoss6Thanks::create();
            play_area_music("T2.adx");
        } else {
            play_area_music("HALL.adx");
        }
        queue_destruction();
    }
}

void draw_empty_warp_overlay(void);

void TBoss6EmptyWarp::render() {
    draw_empty_warp_overlay();
}

void draw_empty_warp_overlay(void) {
    NJS_POINT2COL list;
    list.col = (NJS_COLOR *)empty_warp_overlay_colors;
    list.tex = NULL;
    list.num = 4;
    list.p = empty_warp_overlay_vertices;
    set_depth_buffer_settings_1();
    draw_strip_swap_color(&list, 4, 2, -1.0f);
    restore_saved_depth_alpha_state();
}
