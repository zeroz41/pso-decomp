#include "types.h"
#include "pso/system/FileExtension.h"
#include <string.h>
#include "pso/network/TLobby.h"
#include "pso/ui/window/TWindowMakeTeam.h"
#include "pso/ui/window/TWindowSubTradeMain.h"


extern const char file_extension_dot[] = ".";
void file_debug_printf(const char *format, ...) {}

s32 replace_file_extension(char *dest, char *filename, const char *suffix) {
    char buf[32];
    char *p;
    s32 n;
    memset(buf, 0, sizeof(buf));
    if (dest == 0) {
        dest = filename;
    }
    p = buf;
    for (n = sizeof(buf); n != 0; n--) {
        if (*filename == '.' || *filename == 0) {
            break;
        }
        *p = *filename;
        p++;
        filename++;
    }
    if (p > &buf[sizeof(buf) - 5]) {
        return -1;
    }
    p[1] = 0;
    strcat(buf, suffix);
    strncpy(dest, buf, sizeof(buf));
    return 0;
}

s32 change_file_extension(char *dest, char *filename, const char *ext) {
    char buf[32];
    char *p;
    s32 n;
    if (dest == 0) {
        dest = filename;
    }
    p = buf;
    for (n = sizeof(buf); n != 0; n--) {
        *p = *filename;
        if (*p == '.' || *p == 0) {
            break;
        }
        p++;
        filename++;
    }
    if (p > &buf[sizeof(buf) - 5]) {
        return -1;
    }
    *p = 0;
    strcat(buf, file_extension_dot);
    strcat(buf, ext);
    strncpy(dest, buf, sizeof(buf));
    return 0;
}

int compare_file_extension(const char *path, const char *ext) {
    const char *s = path;
    while (*s) {
        if (*s == '.') {
            return strcmp(s + 1, ext);
        }
        s++;
    }
    return -1;
}
