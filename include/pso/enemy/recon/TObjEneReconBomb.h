#ifndef PSO_ENEMY_RECON_TOBJENERECONBOMB_H
#define PSO_ENEMY_RECON_TOBJENERECONBOMB_H

#include "types.h"
#include "pso/object/base/TObjChara.h"

struct BmlResource;

class TObjEneRecon;

// The bomb's states (run_task).
enum TObjEneReconBomb_state {
    RECON_BOMB_STATE_FALLING = 0,
    RECON_BOMB_STATE_BOUNCING = 1,
    RECON_BOMB_STATE_RESTING = 2,
    RECON_BOMB_STATE_BLAST = 3,
};

struct TObjEneReconBomb : public TObjChara {
    TObjEneReconBomb(TObject *parent, TObjEneRecon *recon, const Vec *pos);
    virtual ~TObjEneReconBomb();
    virtual void render();
    virtual void run_task();
    static void release_resources();
    static TObjEneReconBomb *create(TObject *parent, TObjEneRecon *recon, const Vec *pos);
    static void load_resources();
    s32 has_player_nearby();

    TObjEneRecon *owner; // the Recon that dropped it; its blast hits players in the owner's name
    u16 owner_id;        // get_entity_id(owner)
    u8 pad_33A[0x2];
    Vec velocity;     // starts at launch_speed along the owner's heading; gravity 0.1, drag 0.95
    f32 ground_y;     // height of the ground under it; the blob shadow sits there
    f32 blast_radius; // players within it (xz) take the blast
    f32 blast_power;  // DirectAttackPayload power of the blast
    f32 launch_speed;
    s32 lifetime;                 // frames before it goes off by itself
    TObjEneReconBomb_state state; // RESTING lasts until a player comes near
    s32 age;                      // frames since the drop
};

LAYOUT_ASSERT(TObjEneReconBomb_size, sizeof(TObjEneReconBomb) == 0x364);

#endif
