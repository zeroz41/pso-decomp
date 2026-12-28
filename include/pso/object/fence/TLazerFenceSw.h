#ifndef PSO_OBJECT_FENCE_TLAZERFENCESW_H
#define PSO_OBJECT_FENCE_TLAZERFENCESW_H

#include "types.h"
#include "pso/object/key/TOKey.h"
#include "pso/camera/TFadeInOut.h"

struct TLazerFenceSw : public TOKey {
    TLazerFenceSw(TObject *parent, ObjectSetData *set_entry);
    virtual ~TLazerFenceSw();
    virtual void trigger_deactivate_sound();
    virtual void trigger_activate_sound();
    virtual void debug_draw_key_id();
    virtual void update_switch_off();
    virtual void update_switch_on();
    u16 color_slot; // the beams' texture slot, picked by set param 2 ("SELECT COLOR")
    u16 pad_EA;
    f32 switch_frame;         // motion frame of the switch's own model
    TFadeInOut distance_fade; // fades the fence out (not in split screen)
    f32 uv_scroll;            // beam texture scroll, 0.2 a frame
    u32 last_scroll_tick;     // actor_frame_tick of the last scroll
    void draw_laser_beam();
    void render();
    void run_task();
    static TObjBase *create(ObjectSetData *set_data);
    static void load_resources();

    static const char *class_name;
};

LAYOUT_ASSERT(TLazerFenceSw_size, sizeof(TLazerFenceSw) == 0x118);
LAYOUT_ASSERT(TLazerFenceSw_distance_fade, offsetof(TLazerFenceSw, distance_fade) == 0xF0);

// Frees what TLazerFenceSw::load_resources loaded (the floor's resource table).
void free_lazer_fence_switch_resources();

#endif
