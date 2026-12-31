#include "types.h"
#include <ginja/DiscDirectory.h>
#include <dolphin/dvd.h>

s32 change_disc_directory(const char *dir) {
    DVDChangeDir(dir);
    return 0;
}
