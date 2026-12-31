#ifndef PSO_UI_WINDOW_TWINDOWITEMTEXTURE_H
#define PSO_UI_WINDOW_TWINDOWITEMTEXTURE_H

#include "types.h"

struct NJS_TEXLIST;

#include "pso/ui/window/TWindowItem.h"
#include "pso/system/NinjaTypes.h"
#include <stddef.h>

struct SpritePartLayoutRecord;
struct DirectSpritePartLayoutRecord;

class TWindowItemTexture : public TWindowItem {
public:
    NJS_POINT2 pos;
    NJS_POINT2 size;
    f32 depth;
    f32 u0;
    f32 v0;
    f32 u1;
    f32 v1;
    s32 color;
    NJS_TEXLIST **texture_list_slot;
    s32 texture; // texture number in *texture_list_slot

    TWindowItemTexture(SpritePartLayoutRecord *source, s32 client);
    TWindowItemTexture(DirectSpritePartLayoutRecord *source, s32 client);
    virtual ~TWindowItemTexture();
    virtual void update();
    virtual void render(WindowDrawContext *context);

    void swap_sprite_v_edges();
    void swap_sprite_u_edges();
    void set_sprite_uv_bounds(f32 u0, f32 v0, f32 u1, f32 v1);
    void set_sprite_uv_from_pixels(f32 x, f32 y);
    void set_sprite_dimensions(f32 width, f32 height);
    // Shows the status icon help_mode (a status_effect_icon_id; hidden for STATUS_EFFECT_ICON_NONE).
    void set_help_mode(s32 help_mode);
};

LAYOUT_ASSERT(TWindowItemTextureSize, sizeof(TWindowItemTexture) == 0x38);
LAYOUT_ASSERT(TWindowItemTextureUvOffset, offsetof(TWindowItemTexture, u0) == 0x1C);
LAYOUT_ASSERT(TWindowItemTextureTextureOffset, offsetof(TWindowItemTexture, texture) == 0x34);

#endif
