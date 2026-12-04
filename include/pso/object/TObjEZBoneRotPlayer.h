#ifndef PSO_OBJECT_TOBJEZBONEROTPLAYER_H
#define PSO_OBJECT_TOBJEZBONEROTPLAYER_H

#include "pso/object/TObjEZBoneRotBase.h"
#include "types.h"

class TObjPlayer;

class TObjEZBoneRotPlayer : public TObjEZBoneRotBase {
public:
    TObjEZBoneRotPlayer(TObjPlayer *parent, NJS_OBJECT *root, EZBoneRotDesc *desc);
    // Declared first: it is the key function, which puts the vtable in .data as in the original.
    virtual void run_task();
    virtual ~TObjEZBoneRotPlayer();
    void start_bone_rotation_sequence(s32);
    void calc_bone_offsets_recursive(NJS_OBJECT *bone, s32 angle, s32 amplitude);
public:
    static TObjEZBoneRotPlayer *create(TObjPlayer *player, NJS_OBJECT *root, EZBoneRotDesc *desc);
    void advance_bone_rotation();

    TObjPlayer *player;   // the player whose motion drives the swing
    s32 last_rotation_y;  // its rotation_y last frame
};

LAYOUT_ASSERT(TObjEZBoneRotPlayer_size, sizeof(TObjEZBoneRotPlayer) == 0xA0);

#endif
