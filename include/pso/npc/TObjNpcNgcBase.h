#ifndef PSO_NPC_TOBJNPCNGCBASE_H
#define PSO_NPC_TOBJNPCNGCBASE_H

#include "types.h"
#include "pso/npc/TObjNpcMale.h"

struct BmlResource;
struct BmlResourceDescriptor;

// One body resource to load: the slot of TObjNpcNgcBase::body_resources it fills.
struct NpcBodyResourceSlot {
    s32 slot;
    BmlResourceDescriptor *descriptor;
};

// The GameCube-only story NPCs: one class, a body model per NPC type loaded per area.
struct TObjNpcNgcBase : public TObjNpcMale {
    TObjNpcNgcBase(TObject *parent, EnemyPlacement *set_data, BmlResource *resource);
    virtual ~TObjNpcNgcBase();
    static void free_shared_resources();
    static void load_resources();
    static TObjEnemy *create_kenkyuw2(EnemyPlacement *set_data);
    static TObjEnemy *create_nctrunk2(EnemyPlacement *set_data);
    static TObjEnemy *create_nctrunk(EnemyPlacement *set_data);
    static TObjEnemy *create_gunsinei(EnemyPlacement *set_data);
    static TObjEnemy *create_ncman(EnemyPlacement *set_data);
    static TObjEnemy *create_ncwoman(EnemyPlacement *set_data);
    static TObjEnemy *create_ncchild(EnemyPlacement *set_data);
    static TObjEnemy *create_elly_t(EnemyPlacement *set_data);
    static TObjEnemy *create_nol_t(EnemyPlacement *set_data);
    static TObjEnemy *create_delta_w(EnemyPlacement *set_data);
    static TObjEnemy *create_paganini_t(EnemyPlacement *set_data);
    static TObjEnemy *create_leo_w(EnemyPlacement *set_data);
    static TObjEnemy *create_karen_t(EnemyPlacement *set_data);
    static TObjEnemy *create_michel_t(EnemyPlacement *set_data);

    static const char *class_name;

    // The loaded body BMLs by NPC slot (0 michel_t .. 13 kenkyuw2), NULL when not on this floor.
    static BmlResource *body_resources[14];
};

LAYOUT_ASSERT(TObjNpcNgcBase_size, sizeof(TObjNpcNgcBase) == 0x3B8);

#endif
