#ifndef PSO_UI_WINDOW_TWINDOWEFFECTLIGHT_H
#define PSO_UI_WINDOW_TWINDOWEFFECTLIGHT_H

#include "pso/system/task/TObject.h"
#include "types.h"
#include <stddef.h>

// TWindowEffectLight::effect_kind: what the flash is drawn as.
enum TWindowEffectLight_kind {
    // Outlines in one colour, over an action palette slot.
    EFFECT_LIGHT_KIND_GREEN_OUTLINE = 0,
    EFFECT_LIGHT_KIND_RED_OUTLINE = 1,
    EFFECT_LIGHT_KIND_WHITE_OUTLINE = 2,
    // Bars over a soft keyboard key, named after the columns the key spans.
    EFFECT_LIGHT_KIND_KEY_1_COLUMN = 3,
    EFFECT_LIGHT_KIND_KEY_2_COLUMNS = 4,
    EFFECT_LIGHT_KIND_KEY_4_COLUMNS = 5,
    EFFECT_LIGHT_KIND_KEY_10_COLUMNS = 6,
};

class TWindowEffectLight : public TObject {
public:
    static const char *class_name;
    TWindowEffectLight(void *position, s16 kind, u32 id);
    virtual ~TWindowEffectLight();
    void draw_capped_bar(f32 width);
    void draw_outline_quad(s32);
    virtual void render();
    virtual void run_task();

public:
    f32 calc_scale();
    u32 calc_alpha();
    static void *create(void *position, s16 effect_kind, u32 player_id);

    f32 x;
    f32 y;
    s16 effect_kind;
    s16 age;
    u32 player_id;
};

LAYOUT_ASSERT(TWindowEffectLight_size, sizeof(TWindowEffectLight) == 0x2C);
LAYOUT_ASSERT(TWindowEffectLight_kind_offset, offsetof(TWindowEffectLight, effect_kind) == 0x24);
LAYOUT_ASSERT(TWindowEffectLight_age_offset, offsetof(TWindowEffectLight, age) == 0x26);
LAYOUT_ASSERT(TWindowEffectLight_player_offset, offsetof(TWindowEffectLight, player_id) == 0x28);

#endif
