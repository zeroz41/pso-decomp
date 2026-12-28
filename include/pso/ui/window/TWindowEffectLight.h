#ifndef PSO_UI_WINDOW_TWINDOWEFFECTLIGHT_H
#define PSO_UI_WINDOW_TWINDOWEFFECTLIGHT_H

#include "pso/system/task/TObject.h"
#include "types.h"
#include <stddef.h>

class TWindowEffectLight : public TObject {
public:
    // effect_kind: what the flash is drawn as.
    enum kind_id {
        // Outlines in one colour, over an action palette slot.
        KIND_GREEN_OUTLINE = 0,
        KIND_RED_OUTLINE = 1,
        KIND_WHITE_OUTLINE = 2,
        // Bars over a soft keyboard key, named after the columns the key spans.
        KIND_KEY_1_COLUMN = 3,
        KIND_KEY_2_COLUMNS = 4,
        KIND_KEY_4_COLUMNS = 5,
        KIND_KEY_10_COLUMNS = 6,
    };

    static const char *class_name;
    TWindowEffectLight(NJS_POINT2 *position, s16 kind, u32 id);
    virtual ~TWindowEffectLight();
    void draw_capped_bar(f32 width);
    void draw_outline_quad(s32);
    virtual void render();
    virtual void run_task();

public:
    f32 calc_scale();
    u32 calc_alpha();
    static TWindowEffectLight *create(NJS_POINT2 *position, s16 effect_kind, u32 player_id);

    NJS_POINT2 position;
    s16 effect_kind;
    s16 age;
    u32 player_id;
};

LAYOUT_ASSERT(TWindowEffectLight_size, sizeof(TWindowEffectLight) == 0x2C);
LAYOUT_ASSERT(TWindowEffectLight_kind_offset, offsetof(TWindowEffectLight, effect_kind) == 0x24);
LAYOUT_ASSERT(TWindowEffectLight_age_offset, offsetof(TWindowEffectLight, age) == 0x26);
LAYOUT_ASSERT(TWindowEffectLight_player_offset, offsetof(TWindowEffectLight, player_id) == 0x28);

#endif
