#ifndef PSO_UI_WINDOW_TWINDOWEFFECTPARTY_H
#define PSO_UI_WINDOW_TWINDOWEFFECTPARTY_H

#include "types.h"
#include "pso/system/task/TObject.h"
#include "pso/system/NinjaTypes.h"
#include <dolphin/mtx/GeoTypes.h>

class TParticleCtrl;
struct TWindowSimpleStatus;

// TWindowEffectParty::state: where run_task moves the effect next.
enum TWindowEffectParty_state {
    EFFECT_PARTY_STATE_START = 0,
    EFFECT_PARTY_STATE_MOVE_TO_PARTY_COLUMN = 1, // sideways to x 296, keeping its y
    EFFECT_PARTY_STATE_MOVE_TO_TARGET_Y = 2,     // along x 296 to the target's y
    EFFECT_PARTY_STATE_MOVE_TO_TARGET = 3,
    EFFECT_PARTY_STATE_ARRIVED = 4, // queues its destruction
};

struct TWindowEffectParty : public TObject {
    static const char *class_name;
    TWindowEffectParty(TObject *object, u16 source, u16 target, s32 effect_id);
    virtual ~TWindowEffectParty();
    s8 state;
    s8 source_slot;
    s8 target_slot;
    u8 _pad1F[0x1];
    f32 pos_x;
    f32 pos_y;
    f32 target_x;
    f32 target_y;
    TParticleCtrl *m_particle; // the continuous effect spawned by the ctor, released by the dtor
    virtual void render();
    virtual void run_task();
    s32 step_toward_target(f32 to_x, f32 to_y);
    void calc_effect_position(Vec *out);
    void set_slot_position(s32 slot, f32 *position);
    static void *create(TObject *owner, u16 from, u16 to, u32 kind);
};

LAYOUT_ASSERT(TWindowEffectParty_size, sizeof(TWindowEffectParty) == 0x34);

TWindowSimpleStatus *get_simple_status_window(s8 i);

#endif
