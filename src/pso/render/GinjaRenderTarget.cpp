#include "pso/render/GinjaRenderTarget.h"
#include "pso/render/GinjaTexture.h"
#include <ginja/GinjaTextureInput.h>
#include <ginja/TextureLoad.h>
#include <dolphin/gx.h>

void GinjaRenderTarget::init_render_target() {
    GinjaTextureInput input;
    texture_list.textures = &texture_entry;
    texture_list.nbTexture = 1;
    set_render_rect(&input, NULL, 4, 640, 480);
    set_texture_name(texture_list.textures, &input, 0x901, 0x08800000);
    load_result = load_texture_list(&texture_list);
}

void GinjaRenderTarget::release_texture() {
    load_result = 0;
    release_texture_list(&texture_list);
}

// Copies the 640x480 frame into the render target's texture as RGB565 and clears it.
void GinjaRenderTarget::copy_efb_to_texture() {
    GXColor clear_color = { 0, 0, 0, 0 };
    GXSetZMode(GX_FALSE, GX_ALWAYS, GX_TRUE);
    GXSetCopyClear(clear_color, GX_MAX_Z24);
    GXSetTexCopySrc(0, 0, 640, 480);
    GXSetTexCopyDst(640, 480, GX_TF_RGB565, GX_FALSE);
    GXCopyTex(texture_list.textures->texture->surface->header.pixels, GX_TRUE);
    GXPixModeSync();
}
