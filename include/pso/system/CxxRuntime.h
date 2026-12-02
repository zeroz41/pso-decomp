#ifndef PSO_SYSTEM_CXXRUNTIME_H
#define PSO_SYSTEM_CXXRUNTIME_H

#include "types.h"

// CodeWarrior's C++ runtime entry points (Runtime.PPCEABI.H/MWCPlusLib.h) that game code calls by hand.

extern "C" {
// Copies size bytes from from to to (the copy the compiler emits for array members); returns to.
void *__copy(void *to, void *from, size_t size);
}

#endif
