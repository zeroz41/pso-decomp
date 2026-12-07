#ifndef PSO_OBJECT_BASE_TOBJCOLLIDABLE_H
#define PSO_OBJECT_BASE_TOBJCOLLIDABLE_H

#include "types.h"
#include <stddef.h>
#include <dolphin/mtx/GeoTypes.h>
#include "pso/object/CursorAction.h"
#include "pso/object/base/TObjBase.h"
#include "pso/system/data/FlagWord.h"

struct QuestObjectEntry;
struct CsnGroundCandidates;

// One collision body of an actor (TObjCollidable::bodies points at the actor's
// array of them); init_collision_body_parts copies a static table of these.
struct CollisionBody {
    Vec offset;     // from the actor's position, turned by its y rotation
    f32 radius;     // a sphere's radius, a box's half depth (z)
    f32 half_width; // a box's half width (x)
    s32 shape;      // 0 sphere, 1 box
    u32 flags;
    Vec center; // offset placed in the world by refresh_collision_body_centers
    f32 defense; // per-body defense value the bosses fill in from their parameter blocks (0 for plain bodies); name inferred
};

// *dst = *src, the copy CodeWarrior 1.3.2 generates (TBoss1DragonColli's TU).
void copy_collision_body(CollisionBody *dst, const CollisionBody *src);

class TObjCollidable : public TObjBase {
public:
    TObjCollidable(TObject *parent);
    virtual ~TObjCollidable();
    f32 get_collision_body_radius(s32);
    // Whether collision body `body` has any of `flags` set (0 without bodies).
    s32 test_elt_flag(s32 body, s32 flags);
    virtual void reset_motion_fields();
    CollisionBody *find_actor_body_contact(TObjCollidable *target, f32 limit);
    void set_indexed_flags(s32, s32);
    void clear_player_status_flag(s32, u32);
    // actorFlags & flags.
    s32 test_actor_flags(u32 flags);
    s32 access_object_saved_state(QuestObjectEntry *saved_state, s16 load);
    void clear_hit_receive_state();
    // 1 when actor is set and obj_is_hit_receivable(actor) holds.
    static s32 is_valid_and_active(const TObjCollidable *actor);
    // Empty in this build; the ancient trap and chainsaw call it from their demo and debug-draw updates.
    void collision_update_stub();
    void *set_collision_body(CollisionBody *body);
    void clear_collision_bodies();
    // Clear / set the collision flag (bit 1) of every body.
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
    CollisionBody *check_actor_body_contact(TObjCollidable *, f32);
    void mark_enemy_body_contacts();
    void update_enemy_collision_flags();
    void check_object_collisions();
    // check_object_collisions, then the same against the enemies
    // (check_enemy_body_collisions); actors call it once per update.
    void update_collisions();
    void refresh_collision_body_centers();
    // Gives it an entity id if it has none and enters it in the id-sorted
    // entity table (unregister_object_by_id takes it out).
    void register_object_by_id();
    s32 unregister_object_by_id();
    void send_object_state_update(QuestObjectEntry *saved_state);
    // A player (client id, NO_ENTITY_ID for none) uses the action button on it.
    virtual void interact(u16 client);
    s32 set_flag8();
    s32 has_interactor();
    s32 get_cursor_action();
    void set_shadow_flag();
    void clear_shadow_flag();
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

LAYOUT_ASSERT(TObjCollidableHitReceiveStateOffset, offsetof(TObjCollidable, hit_receive_state) == 0x96);

// The actor and collision body a weapon's hit reports.
struct ActorBodyHit {
    TObjCollidable *target;
    s32 body; // index into target->bodies
};

void copy_actor_body_hit(ActorBodyHit *destination, const ActorBodyHit *source);

struct game_subcommand;
void handle_6x0B_update_object_state(game_subcommand *subcommand);

void free_collision_body_parts(TObjCollidable *actor);

// Mark body index of bodies as team 0 (bit 31) or team 1 (bit 30) for battle mode; actor is unused.
void set_collision_body_team0(TObjCollidable *actor, CollisionBody *bodies, s32 index);
void set_collision_body_team1(TObjCollidable *actor, CollisionBody *bodies, s32 index);

#endif
