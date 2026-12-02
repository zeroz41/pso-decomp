#ifndef GINJA_GINJAPARAMETERHANDLER_H
#define GINJA_GINJAPARAMETERHANDLER_H

#include "types.h"

#ifdef __cplusplus
extern "C" {
#endif

// Native dispatch passes a value and its changed-bit mask in r3/r4. Only
// the channel-count handler consumes the second word.
typedef void (*GinjaParameterHandler)(u32 value, u32 changed);

#ifdef __cplusplus
}
#endif

#endif
