#ifndef PSO_PLAYER_TARGETCURSORLIST_H
#define PSO_PLAYER_TARGETCURSORLIST_H

#include "types.h"
#include "pso/object/base/EntityId.h"

// A technique's target list: up to eleven targeted entities.
struct TargetCursorRecord {
    u16 id;
    s16 flag;
    f32 value;

    TargetCursorRecord();
    void init_cursor_record();
    void set_id(u16 id);
    void set_flag(s16 flag);
    void set_value(f32 value);
    f32 get_value();
};

struct TargetCursorList;
void clear_target_cursor_list(TargetCursorList *list);

struct TargetCursorList {
    s32 count;
    TargetCursorRecord records[11];

    TargetCursorList();
    void increment_count();
    TargetCursorRecord *get_record(int index);
    s32 get_count();
    void set_count(s32 count);
};

inline void clear_target_cursor_list(TargetCursorList *list) {
    list->count = 0;
}

inline void TargetCursorRecord::init_cursor_record() {
    id = NO_ENTITY_ID;
    flag = 0;
    value = 0.0f;
}

inline TargetCursorRecord::TargetCursorRecord() {
    init_cursor_record();
}

inline TargetCursorList::TargetCursorList() {
    clear_target_cursor_list(this);
}

inline void TargetCursorList::set_count(s32 count) {
    this->count = count;
}

inline s32 TargetCursorList::get_count() {
    return count;
}

inline TargetCursorRecord *TargetCursorList::get_record(int index) {
    return &records[index];
}

inline f32 TargetCursorRecord::get_value() {
    return value;
}

inline void TargetCursorList::increment_count() {
    count += 1;
}

inline void TargetCursorRecord::set_value(f32 value) {
    this->value = value;
}

inline void TargetCursorRecord::set_flag(s16 flag) {
    this->flag = flag;
}

inline void TargetCursorRecord::set_id(u16 id) {
    this->id = id;
}

#endif
