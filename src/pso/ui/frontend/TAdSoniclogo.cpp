#include "pso/system/TScreenFadeOut.h"
#include "pso/system/TScreenFadeIn.h"
#include "pso/ui/frontend/TAdADXlogo.h"
#include "pso/ui/frontend/TAdSoniclogo.h"

#include "types.h"
#include "pso/ui/frontend/LogoState.h"
#include "pso/ui/TLogo.h"
#include "pso/ui/city/THunterGuildSeqOffline.h"
#include "pso/network/TLobby.h"
#include "pso/ui/frontend/TAdBackGC.h"
#include "pso/ui/frontend/TAdSinglePlyChrSelectGC.h"
#include "pso/system/task/TObject.h"
#include "pso/system/task/TMainTask.h"
#include "pso/ui/TCharSaveSequence.h"

NJS_TEXLIST *sonic_logo_object;
int TAdSoniclogo::state;
int TLogo::exit_requested_flag;
const char *TAdSoniclogo::class_name = "TAdSoniclogo";

void load_sonic_logo_texture() {
    sonic_logo_object = get_logo_texture_e_handle();
}

void free_sonic_logo_texture() {}

TAdSoniclogo::TAdSoniclogo(TObject *parent) : TObject(parent) {
    m_name = TAdSoniclogo::class_name;
    m_wait_frames = 0;
    TAdSoniclogo::state = LOGO_STATE_FADE_IN;
    TLogo::exit_requested_flag = 0;
    init_logo_state(1);
    new TScreenFadeIn(tl_00, request_destroy);
}

TAdSoniclogo::~TAdSoniclogo() {}

void TAdSoniclogo::run_task() {
    switch (TAdSoniclogo::state) {
    case LOGO_STATE_FADE_IN:
        break;
    case LOGO_STATE_SHOW:
        if (++m_wait_frames > 60) {
            TAdSoniclogo::state = LOGO_STATE_FADE_OUT;
            new TScreenFadeOut(tl_00, TLogo::request_exit);
        }
        break;
    case LOGO_STATE_FADE_OUT:
        break;
    }
}

void TAdSoniclogo::render() {
    render_logo_with_default(sonic_logo_object, 16, -1, -150.0f);
}

void TAdSoniclogo::request_destroy(TObject *fade) {
    fade->queue_destruction();
    TAdSoniclogo::state = LOGO_STATE_SHOW;
}
