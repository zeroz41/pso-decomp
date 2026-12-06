#define TOBJECT_OUT_OF_LINE_HELPERS

#include "pso/system/TScreenFadeOut.h"
#include "pso/system/TScreenFadeIn.h"
#include "pso/ui/frontend/TAdSEGAlogo.h"
#include "types.h"
#include "pso/ui/frontend/LogoState.h"
#include "pso/ui/frontend/TAdADXlogo.h"
#include "pso/system/task/TMainTask.h"
#include "pso/system/task/TObject.h"
#include "pso/ui/city/THunterGuildSeqOffline.h"
#include "pso/network/TLobby.h"
#include "pso/ui/frontend/TAdBackGC.h"

const char *TAdADXlogo_name = "TAdADXlogo";

NJS_TEXLIST *TAdADXlogo::texture;
u32 TAdADXlogo::state;
u32 TAdADXlogo::done;

NJS_TEXLIST *get_logo_texture_e_handle() {
    return logo_texture_e_handle;
}

void TObject::queue_destruction() {
    m_flags |= QUEUE_DESTRUCTION;
}

void load_adx_logo_texture() {
    TAdADXlogo::texture = get_logo_texture_e_handle();
}

void free_adx_logo_texture() {}

TAdADXlogo::TAdADXlogo(TObject *parent) : TObject(parent) {
    m_name = TAdADXlogo_name;
    m_frames = 0;
    TAdADXlogo::state = LOGO_STATE_FADE_IN;
    TAdADXlogo::done = 0;
    new TScreenFadeIn(tl_00, fade_in_done);
}

TAdADXlogo::~TAdADXlogo() {}

void TAdADXlogo::run_task() {
    switch (TAdADXlogo::state) {
    case LOGO_STATE_FADE_IN:
        break;
    case LOGO_STATE_SHOW:
        if ((f32)++m_frames > 60.0f) {
            TAdADXlogo::state = LOGO_STATE_FADE_OUT;
            new TScreenFadeOut(tl_00, fade_out_done);
        }
        break;
    case LOGO_STATE_FADE_OUT:
        break;
    }
}

void TAdADXlogo::render() {
    render_logo_with_default(TAdADXlogo::texture, 0, -1, -150.0f);
}

void TAdADXlogo::fade_in_done(TObject *fade) {
    fade->queue_destruction();
    TAdADXlogo::state = LOGO_STATE_SHOW;
}

void TAdADXlogo::fade_out_done(TObject *fade) {
    fade->queue_destruction();
    TAdADXlogo::done = 1;
}
