#include "pso/system/TScreenFadeOut.h"
#include <ginja/GinjaMaterialState.h>
#include "pso/system/TScreenFadeIn.h"
#include "pso/ui/frontend/TAdSEGAlogo.h"
#include "types.h"
#include "pso/ui/frontend/LogoState.h"
#include "pso/ui/frontend/TitleBackground.h"
#include "pso/ui/city/THunterGuildSeqOffline.h"
#include "pso/system/NinjaTypes.h"
#include "pso/ui/frontend/TAdSinglePlyChrSelectGC.h"
#include "pso/network/TLobby.h"
#include "pso/system/task/TObject.h"
#include "pso/system/task/TMainTask.h"
#include "pso/render/GinjaTexture.h"
#include "pso/player/PrsTextureLoad.h"
#include "pso/ui/TLogo.h"
#include "pso/ui/TCharSaveSequence.h"

#pragma push
#pragma const_strings off
// The logo textures: eight ADX, eight SEGA and eight Sonic Team frames.
NJS_TEXNAME texture_logo_e_texnames[24] = {
    { "gc_adx01", 0, 0 },      { "gc_adx02", 0, 0 },      { "gc_adx03", 0, 0 },      { "gc_adx04", 0, 0 },
    { "gc_adx05", 0, 0 },      { "gc_adx06", 0, 0 },      { "gc_adx07", 0, 0 },      { "gc_adx08", 0, 0 },
    { "sega_logo_e01", 0, 0 }, { "sega_logo_e02", 0, 0 }, { "sega_logo_e03", 0, 0 }, { "sega_logo_e04", 0, 0 },
    { "sega_logo_e05", 0, 0 }, { "sega_logo_e06", 0, 0 }, { "sega_logo_e07", 0, 0 }, { "sega_logo_e08", 0, 0 },
    { "st_logo01", 0, 0 },     { "st_logo02", 0, 0 },     { "st_logo03", 0, 0 },     { "st_logo04", 0, 0 },
    { "st_logo05", 0, 0 },     { "st_logo06", 0, 0 },     { "st_logo07", 0, 0 },     { "st_logo08", 0, 0 },
};
__declspec(section ".data") NJS_TEXLIST texture_logo_e_descriptor = { texture_logo_e_texnames, 24 };
const char *TAdSEGAlogo::class_name = "TAdSEGAlogo";
#pragma pop

NJS_TEXLIST *logo_texture_e_handle;
int TAdSEGAlogo::state;
int sega_logo_done_flag;

void TLogo::request_exit(TObject *fade) {
    fade->queue_destruction();
    TLogo::exit_requested_flag = 1;
}

void register_texture_logo_e(void) {
    logo_texture_e_handle = &texture_logo_e_descriptor;
    load_streamed_prs_texture("logo_e", &texture_logo_e_descriptor);
}

void free_held_object() {
    if (logo_texture_e_handle != NULL) {
        release_texture_list(logo_texture_e_handle);
        logo_texture_e_handle = NULL;
    }
}

TAdSEGAlogo::TAdSEGAlogo(TObject *parent) : TObject(parent) {
    m_name = TAdSEGAlogo::class_name;
    m_wait_frames = 0;
    TAdSEGAlogo::state = LOGO_STATE_FADE_IN;
    sega_logo_done_flag = 0;
    init_logo_state(0);
    new TScreenFadeIn(tl_00, request_destroy);
}

TAdSEGAlogo::~TAdSEGAlogo() {}

void TAdSEGAlogo::run_task() {
    switch (TAdSEGAlogo::state) {
    case LOGO_STATE_FADE_IN:
        break;
    case LOGO_STATE_SHOW:
        if ((f32)++m_wait_frames > 60.0f) {
            TAdSEGAlogo::state = LOGO_STATE_FADE_OUT;
            new TScreenFadeOut(tl_00, TAdSEGAlogo::destroy_and_mark_done);
        }
        break;
    case LOGO_STATE_FADE_OUT:
        break;
    }
}

void TAdSEGAlogo::render() {
    render_logo_with_default(logo_texture_e_handle, 8, -1, -150.0f);
}

void TAdSEGAlogo::request_destroy(TObject *fade) {
    fade->queue_destruction();
    TAdSEGAlogo::state = LOGO_STATE_SHOW;
}

void TAdSEGAlogo::destroy_and_mark_done(TObject *fade) {
    fade->queue_destruction();
    sega_logo_done_flag = 1;
}
