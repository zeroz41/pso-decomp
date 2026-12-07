#include "pso/network/protocol/protocol_types.h"
#include "pso/boss/olgaflow/OlgaFlowActions.h"
#include "pso/network/TGameProtocol.h"
#include "types.h"
#include "pso/ui/window/TWindowBase.h"
#include "pso/ui/window/TWindowCallBack.h"
#include "pso/boss/olgaflow/TBoss6Type1.h"
#include "pso/boss/olgaflow/TBoss6Type2.h"
#include "pso/ui/window/TWindowDD.h"
#include "pso/ui/window/TWindowSubComCard.h"
#include "pso/ui/chat/TWindowSubSymbolChatPartsSet.h"
#include "pso/ui/window/WindowLayoutRecord.h"
#include "pso/system/vector.h"

WindowDescriptor window_callback_base_params = {
    { 0.0f, 0.0f },
    50045.0f,
    NULL,
    0x23,
};

const char *TWindowCallBack::class_name = "TWindowCallBack";

TWindowCallBack::TWindowCallBack(const NJS_POINT2 *position, const NJS_POINT2 *scale, WindowCallback callback_function)
    : TWindowBase(&window_callback_base_params, 4, position) {
    m_name = TWindowCallBack::class_name;
    copy_vec2(target_size, const_cast<NJS_POINT2 *>(scale));
    save_position();
    set_callback(callback_function);
}

TWindowCallBack::~TWindowCallBack() {}

void TWindowCallBack::run_task() {
    update_window();
    update_fade();
}

void TWindowCallBack::render() {
    WindowDrawContext *context = draw_default_entry();
    if (callback != NULL) {
        callback(this, context);
    }
}

void TWindowCallBack::set_callback(WindowCallback callback_function) {
    callback = callback_function;
}

void OlgaFlowPlotActionMsg::initialize() {
    header.subcommand = SUBCMD_6xA3_OLGA_FLOW_BOSS_ACTIONS;
    header.size = 5;
}

void OlgaFlowPlotActionMsg::send() {
    swap_entity_id();
    send_subcommand(this);
}

void OlgaFlowPlotActionMsg::swap_entity_id() {
    header.bswap();
}

void OlgaFlowType2ActionMsg::initialize() {
    header.subcommand = SUBCMD_6xA5_OLGA_FLOW_BOSS_ACTIONS;
    header.size = 5;
}

void OlgaFlowType2ActionMsg::swap_entity_id() {
    header.bswap();
}

void OlgaFlowType2ActionMsg::send() {
    swap_entity_id();
    send_subcommand(this);
}

s32 TBoss6Type1::get_gravity_attack_state() {
    return action_state;
}

s32 TBoss6Type2::get_state() {
    return this->action_state;
}
