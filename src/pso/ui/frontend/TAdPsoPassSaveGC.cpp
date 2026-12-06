#include "types.h"
#include "pso/ui/keyboard/SystemBootInit.h"
#include "pso/ui/keyboard/KeyBoardMenu.h"
#include "pso/ui/frontend/TAdPsoPassSaveGC.h"
#include "pso/system/task/TObject.h"
#include "pso/ui/frontend/TAdTitleGC.h"
#include "pso/system/TextGroup.h"

s32 pso_pass_save_accepted;

const char *TAdPsoPassSaveGC::name = "TAdPsoPassSaveGC";

TAdPsoPassSaveGC::TAdPsoPassSaveGC(TObject *parent) : TAdYesNoBaseGC(parent) {
    m_name = TAdPsoPassSaveGC::name;
    new TAdTitleGC(this, 18);
}

TAdPsoPassSaveGC::~TAdPsoPassSaveGC() {}

void TAdPsoPassSaveGC::run_task() {
    run_dialog();
}

void TAdPsoPassSaveGC::on_accept() {
    pso_pass_save_accepted = 1;
    request_main_phase(MAIN_PHASE_ONLINE);
}

void TAdPsoPassSaveGC::on_cancel() {
    pso_pass_save_accepted = 0;
    request_main_phase(MAIN_PHASE_ONLINE);
}

const char *TAdPsoPassSaveGC::get_message_text() {
    return get_localized_text_entry(TEXT_GROUP_PASSWORD_SAVE, TEXT_PASSWORD_SAVE_SAVE_PASSWORD_PROMPT);
}

void TAdPsoPassSaveGC::render() {
    render_dialog();
}
