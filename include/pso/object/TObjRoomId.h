#ifndef PSO_OBJECT_TOBJROOMID_H
#define PSO_OBJECT_TOBJROOMID_H

#include "types.h"
#include "pso/object/base/TObjMotion.h"

// A room trigger: a player inside the scale.x * 10 sphere is moved to room
// scale.y or scale.z by the side of the plane through the object with the
// facing `normal` (set param 5 turns it).
struct TObjRoomId : public TObjBase {
    TObjRoomId(TObject *parent, ObjectSetData *set_data);
    virtual ~TObjRoomId();
    static TObjBase *create(ObjectSetData *set_data);
    virtual void render();
    virtual void run_task();
    s32 is_player_in_range(u16 id, f32 range_squared);
    void draw_debug_line(s32 row, s32 column, const char *format);
    Vec normal;
};

// The entity id masked with 0x5000 (NO_ENTITY_ID stays NO_ENTITY_ID). For player
// ids, enemy ids below 0x2000 and object ids below 0x5000 that is the pool start:
// FIRST_PLAYER_ID, FIRST_ENEMY_ID or FIRST_OBJECT_ID.
u16 get_entity_id_kind(u16 entity_id);

LAYOUT_ASSERT(TObjRoomId_size, sizeof(TObjRoomId) == 0x9C);

BOOL is_item_light_interaction_blocked(void);
// TRUE when `object` is the room id object whose debug lines are drawn.
s32 is_current_room(void *object);

#endif
