#ifndef PSO_AUDIO_LSC_LOG_H
#define PSO_AUDIO_LSC_LOG_H

#include "types.h"

// Receives each lsc_log_printf line with the context given to lsc_set_log_callback.
typedef void (*LscLogCallback)(s32 context, u8 *text);

extern "C" {
void lsc_log_printf(const char *fmt, ...);
void lsc_set_log_callback(LscLogCallback callback, s32 context);
}

#endif
