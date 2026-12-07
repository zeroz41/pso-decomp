#ifndef PSO_OBJECT_KEY_TOKEYANCIENT03_H
#define PSO_OBJECT_KEY_TOKEYANCIENT03_H

#include "types.h"
#include "pso/object/key/TOKey.h"
struct BmlResource;
struct NJS_TEXLIST;
#include "pso/system/NinjaTypes.h"

// The ruins door panel (fs_obj_o_doorpanel): held down while a player
// stands on it, its glow pulsing while it is up. The panel's slide is kept
// in scale (y from 0 down to -0.7).
class TOKeyAncient03 : public TOKey {
public:
    TOKeyAncient03(TObject *parent, ObjectSetData *set_data);
    virtual ~TOKeyAncient03();
    virtual void run_task();
    virtual void render();
    virtual s32 is_confirm_pressed();
    virtual void update_switch_on();
    virtual void update_switch_off();
    virtual void trigger_activate_sound();
    virtual void trigger_deactivate_sound();
    virtual void debug_draw_key_extra();
    void send_switch_changed(s32 flags);
    static TObjBase *create(ObjectSetData *set_data);
    static void cleanup_refs();
    static void load_resources();

    NJS_ARGB glow_color; // the constant material while up
    s32 glow_rising;
};

LAYOUT_ASSERT(TOKeyAncient03_size, sizeof(TOKeyAncient03) == 0xFC);

extern BmlResource *key_ancient03_model_archive;
// The red texture list while up, the model's own while down.
extern NJS_TEXLIST **key_ancient03_texture_variants;
#endif
