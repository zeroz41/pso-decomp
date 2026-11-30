#include "pso/object/switch/TSwitch.h"

#include "types.h"
#include <string.h>
#include "pso/object/base/TObjCharaHelpers.h"


void TSwitch::render() {  }
void TSwitch::run_task() {  }

u8 TSwitch::floor_switch_table[FLOOR_COUNT][32];

void restore_switch_table(const void *src, s32 size) {
    memcpy(TSwitch::floor_switch_table, src, size);
}

u32 copy_switch_table(void* destination) {
    memcpy(destination, TSwitch::floor_switch_table, sizeof(TSwitch::floor_switch_table));
    return sizeof(TSwitch::floor_switch_table);
}

s32 get_floor_switch_flag(u32 id, s16 floor) {
    u8 *row;
    s32 idx;
    s32 bit;
    if (floor < 0 || floor > FLOOR_COUNT - 1) {
        return -1;
    }
    if ((u16)id > 0xFF) {
        return -1;
    }
    id++;
    row = TSwitch::floor_switch_table[floor];
    idx = (u16)id / 8;
    bit = (u16)id % 8;
    if (bit > 0) {
        return (row[idx] & (1 << (8 - bit))) >> (8 - bit);
    }
    return row[idx - 1] & 1;
}

u8 is_floor_switch_set(u32 id, s16 floor) {
    return (u8) (get_floor_switch_flag(id, floor) != 0);
}

#pragma readonly_strings on
const char *switch_name = "TSwitch";


u8 is_current_floor_switch_set(u32 id) {
    return is_floor_switch_set(id, (s16)((s16)((int) (get_current_floor()))));
}

void clear_floor_switch_flag(u32 id, s16 floor) {
    u8 *row;
    s32 idx;
    s32 bit;
    if (floor < 0 || floor > FLOOR_COUNT - 1) {
        return;
    }
    if ((u16)id > 0xFF) {
        return;
    }
    id++;
    row = TSwitch::floor_switch_table[floor];
    idx = (u16)id / 8;
    bit = (u16)id % 8;
    if (bit != 0) {
        row[idx] &= ~(1 << (8 - bit));
    } else {
        row[idx - 1] &= ~1;
    }
}

void clear_current_floor_switch(s32 id) {
    clear_floor_switch_flag((u32)((u32)id), (s16)((s16)((int) (get_current_floor()))));
}

void set_floor_switch_flag(u32 id, s16 floor) {
    u8 *row;
    s32 idx;
    s32 bit;
    if (floor < 0 || floor > FLOOR_COUNT - 1) {
        return;
    }
    if ((u16)id > 0xFF) {
        return;
    }
    id++;
    row = TSwitch::floor_switch_table[floor];
    idx = (u16)id / 8;
    bit = (u16)id % 8;
    if (bit > 0) {
        row[idx] |= 1 << (8 - bit);
    } else {
        row[idx - 1] |= 1;
    }
}

void set_current_floor_switch(s32 id) {
    set_floor_switch_flag((u32)((u32)id), (s16)((s16)((int) (get_current_floor()))));
}

TSwitch::TSwitch(TObject *parent) : TObject(parent) {
    m_name = switch_name;
    pad_1c = 0;
    pad_20 = 0;
    pad_24 = 0;
}
void clear_switch_table(void) {
    memset(TSwitch::floor_switch_table, 0, sizeof(TSwitch::floor_switch_table));
}
void init_switch_table(void) {
    memset(TSwitch::floor_switch_table, 0, sizeof(TSwitch::floor_switch_table));
}

TSwitch::~TSwitch() {}
