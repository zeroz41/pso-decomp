#include "types.h"
#include <ginja/DiscDirectory.h>
#define PSO_SDK_COMPACT_MATH
#include <dolphin/dvd.h>
#undef PSO_SDK_COMPACT_MATH

#pragma push
#pragma scheduling off
s32 change_disc_directory(char *dir) {
    DVDChangeDir(dir);
    return 0;
}
#pragma pop
