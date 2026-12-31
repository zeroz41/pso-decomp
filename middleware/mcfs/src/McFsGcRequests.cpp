#include "types.h"
#include <mcfs/McFsGcRequests.h>
#include <mcfs/McFsGc.h>
#include <string.h>
#include <mcfs/CardFileEntry.h>
#include "ArrayCount.h"


s32 take_card_read_result(s32 channel, s32 *card_detail) {
    s32 r;
    s32 t;
    if (get_load_state() < 1) {
        return -1;
    }
    if (load_request_slots[channel].kind == 4) {
        *card_detail = load_request_slots[channel].result;
        t = load_request_slots[channel].status;
        r = t;
        if (t != 200) {
            load_request_slots[channel].buffer = NULL;
            memset(load_request_slots[channel].name, 0, sizeof(load_request_slots[channel].name));
            memset(load_request_slots[channel].new_name, 0, sizeof(load_request_slots[channel].new_name));
            load_request_slots[channel].kind = 0;
            load_request_slots[channel].step = 0;
            load_request_slots[channel].offset = 0;
            load_request_slots[channel].length = 0;
            load_request_slots[channel].file_index = -1;
            load_request_slots[channel].status = 0;
            load_request_slots[channel].result = 0;
        }
    } else {
        *card_detail = 0;
        r = -4;
    }
    return r;
}

s32 request_card_read(s32 file, void *buffer, s32 length, s32 offset) {
    s32 chan;

    if (get_load_state() < 1) {
        return -1;
    }
    if (file < 0 || file >= ARRAY_COUNT(card_open_files) || ((chan = card_open_files[file].channel) != 0 && chan != 1)) {
        return -2;
    }
    if (load_request_slots[chan].kind != 0) {
        return -4;
    }
    load_request_slots[chan].kind = 4;
    load_request_slots[chan].step = 9;
    load_request_slots[chan].status = 200;
    load_request_slots[chan].buffer = buffer;
    load_request_slots[chan].length = length;
    load_request_slots[chan].offset = offset;
    load_request_slots[chan].file_index = file;
    return 0;
}
s32 take_card_open_result(s32 channel, s32 *card_detail) {
    s32 r;
    s32 t;

    if (get_load_state() < 1) {
        return -1;
    }
    if (load_request_slots[channel].kind == 3) {
        *card_detail = load_request_slots[channel].result;
        t = load_request_slots[channel].status;
        r = t;
        if (t != 200) {
            if (r != 0) {
                memset(&card_open_files[load_request_slots[channel].file_index], 0, sizeof(card_open_files[load_request_slots[channel].file_index]));
                card_open_files[load_request_slots[channel].file_index].channel = 2;
            }
            load_request_slots[channel].buffer = NULL;
            memset(load_request_slots[channel].name, 0, sizeof(load_request_slots[channel].name));
            memset(load_request_slots[channel].new_name, 0, sizeof(load_request_slots[channel].new_name));
            load_request_slots[channel].kind = 0;
            load_request_slots[channel].step = 0;
            load_request_slots[channel].offset = 0;
            load_request_slots[channel].length = 0;
            load_request_slots[channel].file_index = -1;
            load_request_slots[channel].status = 0;
            load_request_slots[channel].result = 0;
        }
    } else {
        *card_detail = 0;
        r = -4;
    }
    return r;
}

s32 begin_card_file_request(s32 chan, const char *name) {
    s32 i;
    if (get_load_state() < 1) {
        return -1;
    }
    if (strlen(name) >= sizeof(load_request_slots[0].name)) {
        return -2;
    }
    if (load_request_slots[chan].kind != 0) {
        return -4;
    }
    for (i = 0; i < ARRAY_COUNT(card_open_files); i++) {
        if (card_open_files[i].in_use == 0) {
            break;
        }
    }
    if (i == ARRAY_COUNT(card_open_files)) {
        return -204;
    }
    card_open_files[i].in_use = 1;
    card_open_files[i].channel = chan;
    load_request_slots[card_open_files[i].channel].kind = 3;
    load_request_slots[card_open_files[i].channel].step = 8;
    load_request_slots[card_open_files[i].channel].status = 200;
    memset(load_request_slots[card_open_files[i].channel].name, 0, sizeof(load_request_slots[card_open_files[i].channel].name));
    strcpy(load_request_slots[card_open_files[i].channel].name, name);
    load_request_slots[card_open_files[i].channel].file_index = i;
    return i;
}

void unmount_card(s32 chan) {
    CARDUnmount(chan);
}
s32 take_card_mount_result(s32 channel, s32 *card_detail) {
    s32 r;
    s32 t;

    if (get_load_state() < 1) {
        return -1;
    }
    if (load_request_slots[channel].kind == 1) {
        *card_detail = load_request_slots[channel].result;
        t = load_request_slots[channel].status;
        r = t;
        if (t != 200) {
            load_request_slots[channel].buffer = NULL;
            memset(load_request_slots[channel].name, 0, sizeof(load_request_slots[channel].name));
            memset(load_request_slots[channel].new_name, 0, sizeof(load_request_slots[channel].new_name));
            load_request_slots[channel].kind = 0;
            load_request_slots[channel].step = 0;
            load_request_slots[channel].offset = 0;
            load_request_slots[channel].length = 0;
            load_request_slots[channel].file_index = -1;
            load_request_slots[channel].status = 0;
            load_request_slots[channel].result = 0;
        }
    } else {
        *card_detail = 0;
        r = -4;
    }
    return r;
}

s32 request_card_mount(s32 chan) {
    s32 r;
    if (get_load_state() < 1) {
        return -1;
    }
    if (load_request_slots[chan].kind != 0) {
        r = -4;
    } else {
        load_request_slots[chan].kind = 1;
        load_request_slots[chan].step = 1;
        r = 0;
        load_request_slots[chan].status = 200;
    }
    return r;
}

s32 take_card_find_result(s32 card_channel, s32 *card_detail) {
    s32 r;
    s32 t;

    if (get_load_state() < 1) {
        return -1;
    }
    if (load_request_slots[card_channel].kind == 9) {
        *card_detail = load_request_slots[card_channel].result;
        t = load_request_slots[card_channel].status;
        r = t;
        if (t != 200) {
            load_request_slots[card_channel].buffer = NULL;
            memset(load_request_slots[card_channel].name, 0, sizeof(load_request_slots[card_channel].name));
            memset(load_request_slots[card_channel].new_name, 0, sizeof(load_request_slots[card_channel].new_name));
            load_request_slots[card_channel].kind = 0;
            load_request_slots[card_channel].step = 0;
            load_request_slots[card_channel].offset = 0;
            load_request_slots[card_channel].length = 0;
            load_request_slots[card_channel].file_index = -1;
            load_request_slots[card_channel].status = 0;
            load_request_slots[card_channel].result = 0;
        }
    } else {
        *card_detail = 0;
        r = -4;
    }
    return r;
}
s32 request_card_find(s32 card_channel, const char *name) {
    s32 r = 0;
    s32 n = 0;

    if (get_load_state() < 1) {
        return -1;
    }
    if (strlen(name) >= sizeof(load_request_slots[0].name)) {
        return -2;
    }
    if (load_request_slots[card_channel].kind != 0) {
        return -4;
    }
    while (r != 1) {
        if (0x19000 <= n) {
            break;
        }
        r = CARDProbe(card_channel);
        n++;
    }
    if (r != 1) {
        return -100;
    }
    load_request_slots[card_channel].kind = 9;
    load_request_slots[card_channel].step = 1;
    load_request_slots[card_channel].status = 200;
    memset(load_request_slots[card_channel].name, 0, sizeof(load_request_slots[card_channel].name));
    strcpy(load_request_slots[card_channel].name, name);
    return 0;
}
