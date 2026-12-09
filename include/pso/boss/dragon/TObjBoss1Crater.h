#ifndef PSO_BOSS_DRAGON_TOBJBOSS1CRATER_H
#define PSO_BOSS_DRAGON_TOBJBOSS1CRATER_H

#include "types.h"
#include "pso/object/base/TAttackCollider.h"

class AreaAttackHistory;
class PointerBuffer;
class TParticleCtrl;
struct Vec;

struct TObjBoss1Crater : public TObjEneDD_Damage {
    TObjBoss1Crater(TObject *parent, TObjBase *owner, Vec *pos);
    virtual ~TObjBoss1Crater();
    virtual void area_attack_receive_direct(TObjAction *target, const f32 *recoil, DirectAttackPayload *attack);
    virtual void run_task();
    virtual void render();
    static s32 is_count_below_limit();
    static TObjBoss1Crater *create(TObject *parent, Vec *pos);
    TParticleCtrl *emitter;            // particle emitter 0x40 over the crater
    AreaAttackHistory *attack_history; // actors it hit, four at most
    s32 hit_timers[4];                 // frames until each attack_history entry is dropped (60 on a hit)
    s32 attack_kind;                   // ATTACK_KIND_FIRE, or ATTACK_KIND_ICE_NO_FREEZE in V2 mode
    static const char *name;
    // free_dragon_area_objects calls it with the other arena objects' teardown hooks; empty.
    static void free_resources();
    static s32 instance_count;
    static TObjBoss1Crater *instance_list[20];
};

LAYOUT_ASSERT(TObjBoss1Crater_size, sizeof(TObjBoss1Crater) == 0xCC);

// Horizontal distance from position to the nearest crater, 0 when there is none.
f32 calc_nearest_crater_distance(Vec *position);
// load_dragon_area_objects calls it: empties TObjBoss1Crater__instance_list.
void clear_boss1_crater_instances(void);

// An attack-target list's entry count.
s32 attack_target_list_count(PointerBuffer *buffer);
// Drops entry index, moving the last entry into its place.
void attack_target_list_remove(PointerBuffer *buffer, s32 index);

// Frees what load_dragon_ground_assets loads: the arena texture list and the ground archive.
void free_dragon_ground_assets(void);
void load_dragon_ground_assets(void);

#endif
