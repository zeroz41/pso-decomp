#ifndef __MWERKS__
// The host's C library declares these its own way.
#include <stdlib.h>
#else
#ifndef _STDLIB_H_
#define _STDLIB_H_

#ifdef __cplusplus
extern "C" {
#endif

void exit(int status);

#ifdef __cplusplus
}
#endif

#endif
#endif
