#ifndef PSO_UI_WINDOW_TWINDOWTRADEREQUEST_H
#define PSO_UI_WINDOW_TWINDOWTRADEREQUEST_H

#include "types.h"
#include <stddef.h>
#include "pso/system/task/TObject.h"

struct TWindowMessageYesNo;

struct TWindowTradeRequest : public TObject {
    // The states of run_task.
    enum state_id {
        STATE_INIT = 0,
        STATE_PROMPT = 1,
        STATE_ACCEPTED = 2,
        STATE_DECLINED = 3,
    };

    TWindowTradeRequest(TObject *parent);
    virtual ~TWindowTradeRequest();
    static const char *class_name;
    s32 state;
    TWindowMessageYesNo *dialog;
    static void close_request_window();
    static void reset_trade();
    virtual void render();
    virtual void run_task();
};

LAYOUT_ASSERT(TradeRequestDialogOffset, offsetof(TWindowTradeRequest, dialog) == 0x20);
LAYOUT_ASSERT(TWindowTradeRequest_size, sizeof(TWindowTradeRequest) == 0x24);
#endif
