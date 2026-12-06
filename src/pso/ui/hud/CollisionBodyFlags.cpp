#include "types.h"
#include "pso/object/base/TObjCollidable.h"
#include "pso/system/data/FlagWord.h"
#include "pso/ui/hud/CollisionBodyFlags.h"
#include "pso/object/base/EntityId.h"

s32 TObjCollidable::is_body_flag_valid(s32 index, u16 client) {
    if (body_flags == NULL) {
        return 0;
    }
    if (client >= (u32)CLIENT_SLOT_COUNT) {
        return 0;
    }
    return index < body_count;
}

void TObjCollidable::set_body_flag(s32 index, u16 client) {
    if (is_body_flag_valid(index, client)) {
        body_flags[index].set(1 << client);
    }
}

void TObjCollidable::clear_body_flag(s32 index, u16 client) {
    if (is_body_flag_valid(index, client)) {
        body_flags[index].clear(1 << client);
    }
}

s32 TObjCollidable::test_body_flag(s32 index, u16 client) {
    if (is_body_flag_valid(index, client)) {
        return body_flags[index].test_flags_any(1 << client);
    }
    return 0;
}

void set_bodies_collision_flag(CollisionBody *arr, s32 n);

void TObjCollidable::enable_all_bodies() {
    set_bodies_collision_flag(bodies, body_count);
}

void clear_bodies_collision_flag(CollisionBody *arr, s32 n);

void TObjCollidable::disable_all_bodies() {
    clear_bodies_collision_flag(bodies, body_count);
}

void set_bodies_collision_flag(CollisionBody *arr, s32 n) {
    s32 i;
    for (i = 0; i < n; i++) {
        arr->flags |= 1;
        arr++;
    }
}

void clear_bodies_collision_flag(CollisionBody *arr, s32 n) {
    s32 i;
    for (i = 0; i < n; i++) {
        arr->flags &= ~1;
        arr++;
    }
}

void set_collision_body_team1(TObjCollidable *actor, CollisionBody *bodies, s32 index) {
    if (bodies != NULL) {
        bodies[index].flags |= COLLISION_BODY_TEAM1;
    }
}

void set_collision_body_team0(TObjCollidable *actor, CollisionBody *bodies, s32 index) {
    if (bodies != NULL) {
        bodies[index].flags |= COLLISION_BODY_TEAM0;
    }
}

void load_main_cursor_resources() {}

void free_main_cursor_resources() {}
