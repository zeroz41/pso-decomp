#include "types.h"
#include "pso/ui/frontend/TAdTrialModemChkGC.h"
#include "pso/network/NetworkConnect.h"
#include "pso/ui/keyboard/KeyBoardMenu.h"
#include "pso/ui/frontend/TAdWarningBaseGC.h"
#include "pso/system/SwitcherLaunch.h"
#include "pso/network/NetworkSettings.h"

#include "pso/network/TLobby.h"
#include "pso/ui/keyboard/SystemBootInit.h"
#include "pso/audio/MusicControl.h"
#include "pso/system/TextGroup.h"

const char *TAdTrialModemChkGC::name = "TAdTrialModemChkGC";

TAdTrialModemChkGC::TAdTrialModemChkGC(TObject *parent) : TAdWarningBaseGC(parent) {
    m_name = TAdTrialModemChkGC::name;
}

TAdTrialModemChkGC::~TAdTrialModemChkGC() {}

void TAdTrialModemChkGC::run_task() {
    update_state();
}

void TAdTrialModemChkGC::on_close() {
    request_main_phase(MAIN_PHASE_RESET);
}

const char *TAdTrialModemChkGC::get_message_text() {
    return get_localized_text_entry(TEXT_GROUP_NO_DATA, TEXT_NO_DATA_NO_DATA);
}

void TAdTrialModemChkGC::render() {
    render_dialog();
}

void TAdTrialModemChkGC::init_modem_check_phase() {
    stop_audio_streams();
}

void TAdTrialModemChkGC::check_modem_result() {
    if (load_network_info() != 0) {
        init_account_entries();
        launch_browser(0);
        return;
    }
    launch_browser(1);
}

void TAdTrialModemChkGC::exit_modem_check_phase() {}
