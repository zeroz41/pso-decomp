#ifndef PSO_OBJECT_BASE_TOBJBASE_H
#define PSO_OBJECT_BASE_TOBJBASE_H

#include "types.h"
#include "pso/system/task/TObject.h"
#include "pso/system/NinjaTypes.h"
#include <dolphin/mtx/GeoTypes.h>
#include "pso/object/base/ActorFlags.h"

struct QuestObjectEntry;

struct NJS_OBJECT;
struct NJS_TEXLIST;
struct NJS_OBJECT;
struct ObjectSetData;

class TObjBase : public TObject {
public:
    TObjBase(TObject *parent);
    virtual ~TObjBase();
    virtual void apply_saved_state(QuestObjectEntry *state, s32 live);
    virtual void apply_object_set_data(ObjectSetData *set_data);
    virtual void reset_motion_fields();
    virtual Vec *get_center();
    virtual s32 update_object_view_visibility(f32, f32);
    virtual s32 classify_actor_view_detail(f32, f32, f32);
    virtual const char *get_name();
    // actorFlags |= flags.
    void set_actor_flags(s32 flags);
    // actorFlags &= ~flags.
    void clear_actor_flags(u32 flags);
    s16 get_room();
    void set_room(s16 room);
    // Gives it count + 1 consecutive ids from the pool its actorFlags type
    // bits pick, unless it already has one; returns its id.
    u16 get_or_assign_entity_id(s32 count);
    s32 mask_object_set_row_flags(s32 mask);
    s32 set_object_set_row_flags(s32 flags);
    void set_entity_id(u16 id);
    u16 get_entity_id();
    s32 test_actor_flags(u32 mask);
    Vec *get_position_ptr();
    void set_position(f32 a, f32 b, f32 c);
    Vec *set_position_from(const Vec *pos);
    void save_previous_position();
    Angle3 *get_rotation();
    NJS_TEXLIST *get_texlist();
    u16 entity_id;  // the object table id, NO_ENTITY_ID while unregistered
    s16 visibility; // update_object_view_visibility: 0 culled, 1 visible, 2 near
    s32 pad_20;
    NJS_TEXLIST *texlist; // its texture list, made current before it draws
    // Copied from the object's set entry when it is spawned; see
    // link_matching_objects.
    s16 room;
    s16 set_group;  // the object's group, or an enemy's wave number
    s16 set_index;  // index of its set entry, -1 for none
    s16 alt_room;   // the room set_room keeps for the key and quest states
    u32 actorFlags; // actor_status_flag ailment bits, then actor_flag_id bits
    NJS_OBJECT *model;
    Vec position;
    Vec prev_position; // where it stood before this frame's move
    Vec home_position; // the set position it returns to
    Angle3 rotation;
    Vec scale;         // the set entry's params 1-3, a scale for most objects
    Vec center;        // the point the virtual center getter returns
    void *set_entry;   // its row of the floor's object or enemy set
    s32 set_params[3]; // the set entry's params 4-6
};

// Whether obj (NULL allowed) is in play: it and its parents are not queued for
// destruction and it is not dead, untargetable or hidden.
s32 is_alive(TObjBase *obj);
// The same check compiled a second time in NpcPartnerControl.cpp (the original holds both copies);
// TNpcPlayer and TTecReverser call this one.
s32 is_active(TObjBase *obj);
// is_alive, and also not invulnerable.
s32 is_valid_target(TObjBase *obj);

u16 alloc_player_ids(s32 count);
u16 alloc_enemy_ids(s32 count);
u16 alloc_object_ids(s32 count);
void advance_enemy_id_counter(s32 count);
void advance_object_id_counter(s32 count);
// Restarts the enemy and object pools when an area is reloaded.
void reset_enemy_and_object_ids();
// The scene setup/teardown pair for the pools.
void reset_id_counters();
void free_id_counters();

extern u16 next_player_id;
extern u16 next_enemy_id;
extern u16 next_object_id;
extern u16 first_free_object_id;
extern u16 first_free_enemy_id;

inline u16 TObjBase::get_entity_id() {
    return entity_id;
}

inline void TObjBase::clear_actor_flags(u32 mask) {
    actorFlags &= ~mask;
}

inline void TObjBase::set_actor_flags(s32 flags) {
    actorFlags |= flags;
}

inline s32 TObjBase::test_actor_flags(u32 mask) {
    return actorFlags & mask;
}

inline void TObjBase::set_position(f32 a, f32 b, f32 c) {
    this->position.x = a;
    this->position.y = b;
    this->position.z = c;
}

inline Vec *TObjBase::get_position_ptr() {
    return &this->position;
}

inline NJS_TEXLIST *TObjBase::get_texlist() {
    return texlist;
}

#endif
