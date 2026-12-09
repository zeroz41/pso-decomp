#ifndef PSO_TECHNIQUE_TTECSHOOT_H
#define PSO_TECHNIQUE_TTECSHOOT_H
#include <stddef.h>
#include "types.h"
#include "pso/effect/TEffect.h"
#include "pso/object/base/TObjMotion.h"
#include "pso/map/CsnGroundCandidates.h"
#include "pso/technique/TechniqueParams.h"

class TObjAction;
struct CsnGroup;
struct CollisionBody;
struct TechniqueContactList;

class TTecShoot : public TEffect {
public:
    // Flies from `pos` towards the point `target`.
    TTecShoot(TObjBase *source, Vec *pos, Vec *target, s32 level);
    TTecShoot(TObjBase *source, Vec *pos, int angle, s32 level);
    virtual ~TTecShoot();
    void check_technique_projectile_wall_hit();
    // Slides along the floor (Barta) instead of flying straight.
    void step_ground_technique_projectile();
    void move_ground_technique_projectile();
    void move_technique_projectile();
    virtual void run_task();
    virtual void render();
    // Runs when the shot ends on a wall or without a character to hit.
    virtual void spawn_miss_effect();
    virtual void debug_print_tech_params();
    virtual void apply_to_target(TObjAction *);
    void advance_lifetime_or_destroy();
    void dispatch_all_technique_contacts();
    void dispatch_technique_contact(s32);
    TechniqueContactList *query_technique_player_contacts(TObjBase *source);
    TechniqueContactList *query_technique_enemy_contacts(TObjBase *source);
    Vec *get_pos_ptr();
    f32 range;
    f32 traveled;
    Vec previous; // position before the last move
    CsnGroundCandidates ground_candidates;
    s16 level;
    s16 band;
    u16 sourceId;
    u8 pad_CA[0x2];
    TechniqueParams params; // calc_technique_parameters for the cast's level
    CollisionBody *contact;
    CollisionBody collisionBody;
    TObjColli *collidable;
    f32 halfWidth;
};

LAYOUT_ASSERT(TechniqueGroundCandidatesOffset, offsetof(TTecShoot, ground_candidates) == 0x84);

#endif
