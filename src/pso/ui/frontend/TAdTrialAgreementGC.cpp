#include "pso/system/save/CardFileInfo.h"
#include "types.h"
#include "pso/ui/keyboard/SystemBootInit.h"
#include "pso/system/main_loop.h"
#include "pso/ui/frontend/TAdTrialAgreementGC.h"
#include "pso/ui/frontend/TAdPlayerLoadGC.h"
#include "pso/ui/frontend/TAdScrollWinGC.h"
#include "pso/system/NinjaTypes.h"
#include "pso/ui/frontend/TAdPlayerLoadGC_MemCard.h"
#include "pso/ui/frontend/TAdAgreementBaseGC.h"
#include "pso/network/TLobby.h"
#include "pso/ui/hud/TRaderMapCore.h"
#include "pso/render/MaterialColorFade.h"
#include "pso/boss/derolle/TBoss2DeRolLe.h"
#include "pso/ui/TitleTextureResources.h"
#include <ginja/ChunkMaterialState.h>
#include "pso/ui/TTitleMenu.h"
#include "pso/ui/window/TWindowChoiceSetting.h"
#include "pso/ui/frontend/TAdMultiPlyChrSelectGC.h"
#include "pso/system/task/TMainTask.h"
#include "pso/effect/particle/TParticleCtrl.h"
#include "pso/camera/TCameraCtrl.h"
#include "pso/player/TObjPlayer.h"
#include "pso/ui/TTitleLogo.h"
#include <ginja/ScreenQuadDraw.h>
#include "pso/ui/window/TWindowSubStatusDisp.h"
#include "pso/render/render_util.h"
#include "pso/system/task/TObject.h"
#include "pso/system/ControllerInput.h"
#include "pso/ui/frontend/TAdMultiChgGameModeGC.h"

const char *TAdTrialAgreementGC::name = "TAdTrialAgreementGC";

TAdTrialAgreementGC::TAdTrialAgreementGC(TObject *parent) : TAdAgreementBaseGC(parent) {
    m_name = TAdTrialAgreementGC::name;
    scroll_window = NULL;
    if (check_card_file() != 0) {
        on_agree();
        queue_destruction();
        return;
    }
    scroll_window = new TAdScrollWinGC(this, TAdScrollWinGC::MODE_LICENSE_TERMS, 0);
}

TAdTrialAgreementGC::~TAdTrialAgreementGC() {}

void TAdTrialAgreementGC::run_task() {
    update_state();
}

s32 TAdTrialAgreementGC::check_card_file() {
    s32 card_file;

    if (TAdPlayerLoadGC::probe_card_slot(0) == 0) {
        return 0;
    }
    if (TAdPlayerLoadGC::probe_and_check_card(0) == 0) {
        return 0;
    }
    wait_for_load();
    if (TAdPlayerLoadGC::check_memcard_status(0) != MEMCARD_RESULT_OK) {
        return 0;
    }
    wait_for_load();
    card_file = TAdPlayerLoadGC::find_card_file(0, pso_system_card_filename);
    if ((card_file == MEMCARD_RESULT_OK) || ((card_file + 0x10000) == (u32)(MEMCARD_RESULT_FILE_CORRUPT + 0x10000))) {
        return 1;
    }
    return 0;
}

void TAdTrialAgreementGC::wait_for_load() {
    for (;;) {
        if ((TAdPlayerLoadGC::probe_card_slot(0) == 0) || (poll_memcard_result(0) == 0)) {
            break;
        }
        render_tick();
    }
}

void TAdTrialAgreementGC::on_closing() {
    if (scroll_window != NULL) {
        scroll_window->close_window();
        scroll_window = NULL;
    }
}

void TAdTrialAgreementGC::on_agree() {
    TAdMultiChgGameModeGC::open_time_set_scene();
}

void TAdTrialAgreementGC::on_decline() {
    request_main_phase(MAIN_PHASE_RESET);
}

void TAdTrialAgreementGC::render() {
    check_main_task_state();
}
