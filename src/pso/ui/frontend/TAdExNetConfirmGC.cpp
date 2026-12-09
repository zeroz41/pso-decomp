#include "types.h"
#include "pso/ui/frontend/TAdExNetConfirmGC.h"
#include "pso/network/NetworkConnect.h"
#include "pso/ui/keyboard/SystemBootInit.h"
#include "pso/ui/keyboard/KeyBoardMenu.h"
#include "pso/ui/frontend/TAdWarningBaseGC.h"
#include "pso/network/NetworkSettings.h"

#include "pso/ui/frontend/TAdMultiChgGameModeGC.h"
#include "pso/network/TLobby.h"
#include "pso/system/task/TObject.h"
#include "pso/system/TextGroup.h"

const char *TAdExNetConfirmGC_class_name = "TAdExNetConfirmGC";

TAdExNetConfirmGC::TAdExNetConfirmGC(TObject *parent) : TAdWarningBaseGC(parent) {
    m_name = TAdExNetConfirmGC_class_name;
    if ((has_network_adapter(NETWORK_ADAPTER_MODE_MODEM) != 0) ||
        (has_network_adapter(NETWORK_ADAPTER_MODE_BROADBAND) != 0)) {
        if (load_network_info() != 0) {
            init_account_entries();
        } else {
            request_main_phase(MAIN_PHASE_MODEM_CHECK);
        }
        queue_destruction();
        TAdMultiChgGameModeGC::open_single_ply_chr_select_scene();
        return;
    }
}

TAdExNetConfirmGC::~TAdExNetConfirmGC() {}

void TAdExNetConfirmGC::run_task() {
    update_state();
}

void TAdExNetConfirmGC::on_close() {
    TAdMultiChgGameModeGC::open_time_set_scene();
}

const char *TAdExNetConfirmGC::get_message_text() {
    if (is_network_adapter_unrecognized() != 0) {
        return get_localized_text_entry(TEXT_GROUP_NETWORK_ADAPTER_CHECK,
                                        TEXT_NETWORK_ADAPTER_CHECK_DEVICE_NOT_RECOGNIZED);
    }
    return get_localized_text_entry(TEXT_GROUP_NETWORK_ADAPTER_CHECK, TEXT_NETWORK_ADAPTER_CHECK_ADAPTER_REQUIRED);
}

void TAdExNetConfirmGC::render() {
    render_dialog();
}
