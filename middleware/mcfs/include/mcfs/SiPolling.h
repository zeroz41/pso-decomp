#ifndef PSO_SYSTEM_SIPOLLING_H
#define PSO_SYSTEM_SIPOLLING_H

#include "types.h"
#include <dolphin/os/OSInterrupt.h>

void call_si_polling_callback(__OSInterrupt interrupt, OSContext *saved_context);
// Called from the SI polling interrupt while set; set_si_polling_callback returns the one it replaces.
typedef void (*SiPollingCallback)(void);

SiPollingCallback set_si_polling_callback(SiPollingCallback callback);

#endif
