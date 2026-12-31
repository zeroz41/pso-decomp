#include "types.h"
#include "pso/system/StringHelpers.h"

// Small string helpers (file name inferred): upper-casing a Latin-1 character and bounded string lengths.

char to_upper_latin1(char c) {
    if ((c >= 'a' && c <= 'z') || (c >= 0xC0 && c <= 0xFF)) {
        c -= 0x20;
    }
    return c;
}

s32 measure_string_len(const char *str) {
    return bounded_strlen(str, 256);
}

s32 bounded_strlen(const char *str, u32 max) {
    u32 i;
    if (str == 0) {
        return 0;
    }
    i = 0;
    while (*str != 0) {
        if (i >= max) {
            return max;
        }
        str++;
        i++;
    }
    return i;
}
