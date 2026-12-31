#ifndef PSO_OBJECT_BASE_TOBJCOLLI_H
#define PSO_OBJECT_BASE_TOBJCOLLI_H

#include "types.h"
#include <stddef.h>
#include <dolphin/mtx/GeoTypes.h>
#include "pso/object/CursorAction.h"
#include "pso/object/base/TObjBase.h"
#include "pso/object/base/CollisionActorLookup.h"
#include "pso/system/data/FlagWord.h"

struct QuestObjectEntry;
struct CsnGroundCandidates;

// CollisionBody::shape: which overlap tests and contact response the body takes.
enum collision_body_shape {
    COLLISION_SHAPE_SPHERE = 0, // radius
    COLLISION_SHAPE_BOX = 1,    // half_width (x) by radius (z)
};

// CollisionBody::flags. A separate space from the actor flags, even where the numbers coincide.
enum collision_body_flag {
    // Two bodies are only tested against each other when both are enabled and share a height layer
    // (check_body_flags).
    COLLISION_BODY_ENABLED = 0x1,
    COLLISION_BODY_LOW = 0x2,
    COLLISION_BODY_HIGH = 0x4,
    // No contact at all with bodies of that kind (check_body_flags).
    COLLISION_BODY_IGNORE_PLAYER = 0x8,
    COLLISION_BODY_IGNORE_NPC = 0x10,
    COLLISION_BODY_IGNORE_ENEMY = 0x20,
    COLLISION_BODY_IGNORE_OBJECT = 0x40,
    COLLISION_BODY_IGNORE_ATTACK = 0x80,
    // The contact with a body of that kind is noticed but not responded to: nothing is pushed out
    // and an attack does not land (check_body_flag_pair).
    COLLISION_BODY_NO_RESPONSE_PLAYER = 0x100,
    COLLISION_BODY_NO_RESPONSE_NPC = 0x200,
    COLLISION_BODY_NO_RESPONSE_ENEMY = 0x400,
    COLLISION_BODY_NO_RESPONSE_OBJECT = 0x800,
    COLLISION_BODY_NO_RESPONSE_ATTACK = 0x1000,
    // The kind of body the two groups above refer to.
    COLLISION_BODY_PLAYER = 0x2000,
    COLLISION_BODY_NPC = 0x4000,   // NPC partners and scripted NPCs, on top of the player kind
    COLLISION_BODY_ENEMY = 0x8000, // enemies, and the objects that take hits like one
    COLLISION_BODY_OBJECT = 0x10000,
    COLLISION_BODY_INTERACT = 0x20000, // what the interact cursor locks on to (items, switches, talk triggers)
    COLLISION_BODY_ATTACK = 0x40000,   // attack colliders and technique shots
    // Results of the last contact search of the actor's first body, per group of the entity table:
    // it touches a body of that group / the response to that contact moved the actor.
    COLLISION_BODY_TOUCHES_PLAYER = 0x80000,
    COLLISION_BODY_TOUCHES_ENEMY = 0x100000,
    COLLISION_BODY_TOUCHES_OBJECT = 0x200000,
    COLLISION_BODY_BLOCKED_BY_PLAYER = 0x400000,
    COLLISION_BODY_BLOCKED_BY_ENEMY = 0x800000,
    COLLISION_BODY_BLOCKED_BY_OBJECT = 0x01000000,
    COLLISION_BODY_INVULNERABLE = 0x02000000,   // attacks on this body do no damage
    COLLISION_BODY_HIT = 0x04000000,            // an attack landed on this body and is not yet processed
    COLLISION_BODY_NO_LOCK_ON = 0x08000000,     // the lock-on cursor lists it as excluded
    COLLISION_BODY_LOCK_ON_LISTED = 0x10000000, // set by TLockOnCursor::publish_target_list
    COLLISION_BODY_THIN_BOX = 0x20000000,       // a box that pushes players out across its thin side only
    COLLISION_BODY_TEAM1 = 0x40000000,          // battle mode teams (set_collision_body_team1 / team0)
    COLLISION_BODY_TEAM0 = 0x80000000,
};

// One collision body of an actor (TObjColli::bodies points at the actor's
// array of them); init_collision_body_parts copies a static table of these.
struct CollisionBody {
    Vec offset;     // from the actor's position, turned by its y rotation
    f32 radius;     // a sphere's radius, a box's half depth (z)
    f32 half_width; // a box's half width (x)
    s32 shape;      // collision_body_shape
    u32 flags;      // collision_body_flag
    Vec center;     // offset placed in the world by refresh_collision_body_centers
    f32 defense; // per-body defense value the bosses fill in from their parameter blocks (0 for plain bodies); name inferred
};

struct TObjPlayer;

class TObjColli : public TObjBase {
public:
    TObjColli(TObject *parent);
    virtual ~TObjColli();
    f32 get_collision_body_radius(s32);
    // Whether collision body `body` has any of `flags` set (0 without bodies).
    s32 test_collision_body_flags(s32 body, s32 flags);
    virtual void reset_motion_fields();
    CollisionBody *find_actor_body_contact(TObjColli *target, f32 limit);
    void set_collision_body_flags(s32, s32);
    void clear_collision_body_flags(s32, u32);
    void set_hit_receive_state();
    static TObjPlayer *get_player_data(int index);
    s32 access_object_saved_state(QuestObjectEntry *saved_state, s16 load);
    void clear_hit_receive_state();
    // 1 when actor is set and obj_is_hit_receivable(actor) holds.
    static s32 is_valid_and_active(const TObjColli *actor);
    // Empty in this build; the ancient trap and chainsaw call it from their demo and debug-draw updates.
    void collision_update_stub();
    CollisionBody *set_collision_body(CollisionBody *body);
    void clear_collision_bodies();
    // Clear / set COLLISION_BODY_ENABLED on every body.
    void disable_all_bodies();
    void enable_all_bodies();
    // A per-client mark on each body: is_body_flag_valid checks the body index and client (< CLIENT_SLOT_COUNT),
    // test_body_flag reads body_flags[index] against the client's bit, set_body_flag / clear_body_flag change it.
    s32 is_body_flag_valid(s32 index, u16 client);
    s32 test_body_flag(s32 index, u16 client);
    void set_body_flag(s32 index, u16 client);
    void clear_body_flag(s32 index, u16 client);
    // The radius of collision body `body`.
    f32 get_body_radius(s32 body);
    CollisionBody *check_actor_body_contact(TObjColli *, f32);
    void mark_enemy_body_contacts();
    void update_object_contact_flags();
    void check_player_collisions();
    // check_player_collisions, then the same against the enemies
    // (check_enemy_body_collisions); actors call it once per update.
    void update_collisions();
    // Gives it an entity id if it has none and enters it in the id-sorted
    // entity table (unregister_object_by_id takes it out).
    void register_object_by_id();
    s32 unregister_object_by_id();
    void send_object_state_update(QuestObjectEntry *saved_state);
    // A player (client id, NO_ENTITY_ID for none) uses the action button on it.
    virtual void interact(u16 client);
    s32 finish_set_entry();
    s32 has_interactor();
    s32 get_cursor_action();
    void set_shadow_flag();
    void clear_shadow_flag();
    void check_enemy_body_collisions();
    // Enters the actor in the id-sorted entity table; returns its entity id.
    u16 register_entity_by_id();
    void free_collision_body_parts();
    // Gives the actor a copy of `count` collision bodies (once) and its contact
    // list; returns the actor's bodies.
    CollisionBody *init_collision_body_parts(const CollisionBody *bodies, s32 count);
    // Drops pos onto the ground under it (from 10 units up, through the actor's
    // ground cache when it has one); 1 if found, the ground normal in *normal.
    s32 project_actor_to_ground(Vec *pos, Vec *normal);
    s32 respond_to_body_contact(TObjColli *other, CollisionBody *contact);
    // Mark body index of body_list as COLLISION_BODY_TEAM1 or COLLISION_BODY_TEAM0 for battle mode.
    void set_collision_body_team1(CollisionBody *body_list, s32 index);
    void set_collision_body_team0(CollisionBody *body_list, s32 index);
    // Pushes the actor out of the other actor's body it ran into (a sphere or a
    // box); 1 when it moved.
    s32 resolve_actor_sphere_contact(TObjColli *other, CollisionBody *contact);
    // Enters this actor and its body index in the hit pair table unless the pair is already there.
    void add_unique_pair_entry(s32 body);
    // The ground polygons project_actor_to_ground last found (csnVectorUnder's
    // cache), NULL to query without one.
    CsnGroundCandidates *ground_cache;
    u16 interactor;        // client id of the player interacting, NO_ENTITY_ID for none
    u16 hit_receive_state; // 1 allows this object to receive hits
    CursorAction cursor_action;
    FlagWord *body_flags;    // one word per collision body
    FlagWord own_body_flags; // body_flags of an actor with a single body
    CollisionBody *bodies;
    s32 body_count;
};

LAYOUT_ASSERT(TObjColliHitReceiveStateOffset, offsetof(TObjColli, hit_receive_state) == 0x96);

// Places obj's collision bodies in the world: each center is its offset turned by obj's y
// rotation plus obj's position. Does nothing for NULL or an object queued for destruction.
void refresh_collision_body_centers(TObjColli *obj);

// The actor and collision body a weapon's hit reports.
struct ActorBodyHit {
    TObjColli *target;
    s32 body; // index into target->bodies
};

struct game_subcommand;
void handle_6x0B_update_object_state(game_subcommand *subcommand);

void free_main_cursor_resources(void);
void load_main_cursor_resources(void);

inline void TObjColli::interact(u16 client) {
    this->interactor = client;
}

inline s32 obj_is_hit_receivable(const TObjColli *target) {
    return target->hit_receive_state == 1;
}

extern TObjColli *entity_table[396];

inline TObjPlayer *TObjColli::get_player_data(int index) {
    return (TObjPlayer *)entity_table[index];
}

inline void TObjColli::set_hit_receive_state() {
    hit_receive_state = 1;
}

inline s32 TObjColli::get_cursor_action() {
    return cursor_action.get();
}

// The actor table's counts (the variables are in TObjColli.cpp, get_registered_player_count is in TBoss1Dragon.cpp).
s32 get_registered_player_count();

inline int get_entity_table_count() {
    return entity_table_count;
}

inline void TObjColli::clear_shadow_flag() {
    this->m_flags &= ~RENDERING_SHADOWS;
}

inline void TObjColli::set_shadow_flag() {
    this->m_flags |= RENDERING_SHADOWS;
}

#endif
