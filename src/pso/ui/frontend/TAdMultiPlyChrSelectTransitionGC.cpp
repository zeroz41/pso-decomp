#include "pso/ui/frontend/TAdPlyPltAnimCtrlGC.h"
#include "types.h"
#include <stddef.h>
#include "pso/enemy/BattleParamTables.h"
#include "pso/ui/frontend/TAdMultiPlyChrSelectGC.h"
#include "pso/ui/frontend/TWindowSubStatusSimple.h"
#include "pso/ui/window/TWindowBase.h"
#include "pso/ui/window/TWindowCallBack.h"
#include "pso/ui/window/TWindowSubStatusDisp.h"
#include "pso/ui/keyboard/SystemBootInit.h"
#include "pso/network/TLobby.h"
#include "pso/ui/frontend/TAdEnterSerialAccessGC.h"
#include "fused.h"

TWindowSubStatusSimple *sub_status_simple_instance;

extern "C" void update_transition_anim_if_active(TWindowCallBack *, WindowDrawContext *);

TWindowSubStatusSimple::TWindowSubStatusSimple(TObject *parent, s32 client) : TObject(parent) {
    this->parent = parent;
    this->position0X = 650.0f;
    this->position0Y = 425.0f;
    this->target0X = 616.0f + calc_clock_x_offset();
    this->target0Y = 425.0f;
    this->position1X = 650.0f;
    this->position1Y = 425.0f;
    this->target1X = 650.0f;
    this->target1Y = 425.0f;
    this->client = client;
    this->timer = 0;
    sub_status_simple_instance = this;
    this->statusWindow = new TWindowSubStatusDisp(this->client);
    this->callback = create_callback_at_zero_vec2(update_transition_anim_if_active);
}

TWindowSubStatusSimple::~TWindowSubStatusSimple() {
    if (this->callback != NULL) {
        this->callback->close();
        this->callback = NULL;
    }
    if (this->statusWindow != NULL) {
        this->statusWindow->close();
        this->statusWindow = NULL;
    }
    sub_status_simple_instance = NULL;
}

#pragma fp_contract on

void TWindowSubStatusSimple::run_task() {
    FUSED_ADD_TO(this->position0X, 0.1f, this->target0X - this->position0X);
    FUSED_ADD_TO(this->position0Y, 0.1f, this->target0Y - this->position0Y);
    FUSED_ADD_TO(this->position1X, 0.1f, this->target1X - this->position1X);
    FUSED_ADD_TO(this->position1Y, 0.1f, this->target1Y - this->position1Y);
    if (get_main_phase() == MAIN_PHASE_ONLINE) {
        switch (this->timer) {
        case 150:
            this->position1X = 650.0f;
            this->position1Y = 425.0f;
            this->target1X = 616.0f + calc_location_text_x_offset();
            this->target1Y = 425.0f;
            break;
        case 300:
            this->position0X = 650.0f;
            this->position0Y = 425.0f;
            this->target0X = 616.0f + calc_clock_x_offset();
            this->target0Y = 425.0f;
            this->timer = 0;
            break;
        }
        ++this->timer;
    }
}

#pragma fp_contract reset

void TWindowSubStatusSimple::render() {}

void TWindowSubStatusSimple::update_transition_anim() {
    f32 fade1;
    f32 fade0;
    s32 timer;
    s32 elapsed;

    timer = this->timer;
    if (timer <= 150) {
        fade0 = 1.0f;
        fade1 = (15.0f - (f32)timer) / 15.0f;
    } else {
        elapsed = timer - 150;
        fade1 = 1.0f;
        fade0 = (15.0f - (f32)elapsed) / 15.0f;
    }
    draw_play_time_clock(this->position0X, this->position0Y, -1.5f, fade0);
    draw_lobby_location_text(this->position1X, this->position1Y, -1.5f, fade1);
}

extern "C" void update_transition_anim_if_active(TWindowCallBack *, WindowDrawContext *) {
    if (sub_status_simple_instance != NULL) {
        sub_status_simple_instance->update_transition_anim();
    }
}
