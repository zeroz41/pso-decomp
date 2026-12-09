#include "types.h"
#include "pso/boss/goldragon/AreaAttackHistory.h"
#include "pso/system/memory.h"
#include "pso/boss/goldragon/TBoss8Dragon.h"
#include "pso/object/ambient/TObjGrassWeb.h"

#include "pso/enemy/AttackTargetHistory.h"
#include "pso/boss/darkfalz/TOBoss4Rock.h"

s32 pointer_buffer_has_space(PointerBuffer *buffer) {
    return buffer->count < buffer->capacity;
}

int attack_target_history_contains(AreaAttackHistory *history, void *target) {
    for (s32 i = 0; i < history->count; ++i) {
        if (history->entries[i] == target)
            return 1;
    }
    return 0;
}

s32 push_attack_target_entry(PointerBuffer *buffer, void *entry) {
    s32 count = buffer->count;
    if (count < buffer->capacity) {
        buffer->entries[count] = entry;
        return buffer->count++;
    }
    return -1;
}

PointerBuffer::~PointerBuffer() {
    if (entries != NULL) {
        delete[] entries;
        entries = NULL;
    }
}

PointerBuffer::PointerBuffer(s32 capacity, void *empty) {
    if (capacity > 0) {
        entries = new void *[capacity];
    } else {
        entries = NULL;
    }
    this->empty = empty;
    count = 0;
    this->capacity = capacity;
    clear_pointer_buffer(this);
}

AreaAttackHistory::AreaAttackHistory(s32 capacity) : PointerBuffer(capacity, NULL) {}

AreaAttackHistory::~AreaAttackHistory() {}

s32 attack_target_history_add(AreaAttackHistory *history, TObjAction *target) {
    if (pointer_buffer_has_space(history) && !attack_target_history_contains(history, target)) {
        push_attack_target_entry(history, target);
        return 1;
    }
    return 0;
}
