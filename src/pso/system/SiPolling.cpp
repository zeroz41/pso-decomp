#include "types.h"
#include <dolphin/os/OSInterrupt.h>
#include <dolphin/os/OSTime.h>
#include <dolphin/os/OSSerial.h>
#include "pso/system/SiPolling.h"

extern "C" {
SiPollingCallback si_polling_callback;
s32 key_board_control_polling_channel_mask;
}

void call_si_polling_callback(__OSInterrupt interrupt, OSContext *saved_context) {
    OSContext ctx;
    if (si_polling_callback != NULL) {
        OSClearContext(&ctx);
        OSSetCurrentContext(&ctx);
        si_polling_callback();
        OSClearContext(&ctx);
        OSSetCurrentContext(saved_context);
    }
}

SiPollingCallback set_si_polling_callback(SiPollingCallback callback) {
    SiPollingCallback previous;
    previous = si_polling_callback;
    si_polling_callback = callback;
    if (callback != NULL) {
        SIRegisterPollingHandler(((call_si_polling_callback)));
    } else {
        SIUnregisterPollingHandler(((call_si_polling_callback)));
    }
    return previous;
}
