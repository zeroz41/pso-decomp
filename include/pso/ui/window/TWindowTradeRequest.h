#ifndef PSO_UI_WINDOW_TWINDOWTRADEREQUEST_H
#define PSO_UI_WINDOW_TWINDOWTRADEREQUEST_H

#include "types.h"
#include <stddef.h>
#include "pso/system/task/TObject.h"

struct TWindowMessageYesNo;

// The states of run_task.
enum TWindowTradeRequest_state {
    TRADE_REQUEST_STATE_INIT = 0,
    TRADE_REQUEST_STATE_PROMPT = 1,
    TRADE_REQUEST_STATE_ACCEPTED = 2,
    TRADE_REQUEST_STATE_DECLINED = 3,
};

struct TWindowTradeRequest : public TObject {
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
