#include "types.h"
#include "pso/player/PlayerTrapCounts.h"
#include "ArrayCount.h"
#include "pso/player/PlayerClassFlags.h"

PlayerTrapCounts::PlayerTrapCounts() {
    clear();
}

void PlayerTrapCounts::set_count(s8 count, s32 kind) {
    if (count < 0 || count > 20) {
        count = 20;
    }
    counts[kind] = count;
}

s8 PlayerTrapCounts::get_count(s32 kind) {
    if (counts[kind] < 0 || counts[kind] > 20) {
        counts[kind] = 0;
    }
    return counts[kind];
}

s32 PlayerTrapCounts::consume(s32 amount, s32 kind) {
    counts[kind] = (u8)counts[kind] - amount;
    if (counts[kind] < 0) {
        counts[kind] = 0;
        return 0;
    }
    return 1;
}

s8 calc_trap_capacity(s32 level, s8 char_class, s32 kind) {
    s32 level_number;
    s8 capacity;

    level_number = level + 1;
    capacity = 0;
    switch (char_class) {
    case CHAR_CLASS_RAMAR:
        break;
    case CHAR_CLASS_HUCAST:
        switch (kind) {
        case TRAP_KIND_SLOW:
            break;
        case TRAP_KIND_FIRE:
            capacity = (level_number / 11) + 2;
            break;
        case TRAP_KIND_FREEZE:
        case TRAP_KIND_CONFUSE:
            capacity = (level_number / 7) + 2;
            break;
        }
        break;
    case CHAR_CLASS_RACAST:
        switch (kind) {
        case TRAP_KIND_SLOW:
            break;
        case TRAP_KIND_FIRE:
            capacity = (level_number / 7) + 2;
            break;
        case TRAP_KIND_FREEZE:
            capacity = (level_number / 9) + 2;
            break;
        case TRAP_KIND_CONFUSE:
            capacity = (level_number / 11) + 2;
            break;
        }
        break;
    case CHAR_CLASS_RACASEAL:
        switch (kind) {
        case TRAP_KIND_SLOW:
            break;
        case TRAP_KIND_FIRE:
            capacity = (level_number / 7) + 2;
            break;
        case TRAP_KIND_FREEZE:
            capacity = (level_number / 11) + 2;
            break;
        case TRAP_KIND_CONFUSE:
            capacity = (level_number / 9) + 2;
            break;
        }
        break;
    case CHAR_CLASS_HUCASEAL:
        switch (kind) {
        case TRAP_KIND_SLOW:
            break;
        case TRAP_KIND_FIRE:
            capacity = (level_number / 9) + 2;
            break;
        case TRAP_KIND_FREEZE:
            capacity = (level_number / 10) + 2;
            break;
        case TRAP_KIND_CONFUSE:
            capacity = (level_number / 10) + 2;
            break;
        }
        break;
    }
    if ((capacity < 0) || (capacity > 20)) {
        return 20;
    }
    return capacity;
}

void PlayerTrapCounts::refill(s32 level, s8 char_class) {
    s32 kind;
    for (kind = 0; kind < ARRAY_COUNT(counts); kind++) {
        s8 capacity = calc_trap_capacity(level, char_class, kind);
        set_count(capacity, kind);
    }
}

s32 PlayerTrapCounts::is_full(s32 level, s8 char_class) {
    s32 kind;
    s8 max;
    for (kind = 0; kind < ARRAY_COUNT(counts); kind++) {
        if (kind != 2) {
            max = calc_trap_capacity(level, char_class, kind);
            if (kind < ARRAY_COUNT(counts) && counts[kind] < max) {
                return 0;
            }
        }
    }
    return 1;
}

void PlayerTrapCounts::clear() {
    s8 *count = counts;
    s32 i;

    for (i = 4; i != 0; i -= 1) {
        *count = 0;
        count += 1;
    }
}

s32 PlayerTrapCounts::is_empty(s32 kind) {
    return counts[kind] <= 0 ? 1 : 0;
}

void PlayerSonarStock::set_count(s32 value) {
    if (value < 0 || value > 99) {
        value = 0;
    }
    count = value;
}

s32 PlayerSonarStock::get_count() {
    s32 value = count;
    if (value < 0 || value > 99) {
        return 0;
    }
    return value;
}

s32 PlayerSonarStock::consume(s32 amount) {
    count -= amount;
    if (count < 0) {
        count = 0;
        return 0;
    }
    return 1;
}
