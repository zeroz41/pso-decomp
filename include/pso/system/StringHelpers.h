#ifndef PSO_SYSTEM_STRINGHELPERS_H
#define PSO_SYSTEM_STRINGHELPERS_H

#include "types.h"

// Small string helpers (file name inferred).

char to_upper_latin1(char c);
// bounded_strlen(str, 256).
s32 measure_string_len(const char *str);
// The length of str, at most max; 0 for a null string.
s32 bounded_strlen(const char *str, u32 max);

#endif
