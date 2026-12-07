#include "types.h"
#include <ginja/DiscDirectory.h>
#include <dolphin/dvd.h>

s32 change_disc_directory(char *dir) {
    DVDChangeDir(dir);
    return 0;
}
