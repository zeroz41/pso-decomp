#include "pso/system/memory.h"
#include "types.h"
#include "ByteOrder.h"
#include "pso/render/psoLoadTexture.h"
#include "pso/network/TProtocol.h"
#include "pso/render/TPvrWave.h"
#include "pso/quest/TQuestVmDownLoadServer.h"
#include "pso/render/GinjaTexture.h"
#include "pso/camera/TCameraCtrl.h"
#include <ginja/TextureState.h>
#include "pso/object/base/TObjAction.h"
#include "pso/system/BmlResource.h"
#include "pso/render/render_util.h"
#include <ginja/nuReLoadTexture.h>
#include "pso/system/AsyncFileRead.h"
#include "pso/system/scene/OfflineGameScene.h"

TPvrWave::TPvrWave(NJS_TEXLIST *list) {
    phase = 0;
    image_data = 0;
    output = NULL;
    displacement_map = NULL;
    height = 0;
    width = 0;
    texture_list = list;
}

void TPvrWave::init_image_buffer(GvrTexture *image, u8 *displacement_map) {
    GvrTexture *header;

    this->image_data = image;
    this->displacement_map = displacement_map;
    this->width = (s32)pso_read_be16(&this->image_data->width);
    this->height = (s32)pso_read_be16(&this->image_data->height);
    header = this->image_data;
    this->texture_id = (s32)pso_read_be16(&header->global_index[0]);
    this->texture_id |= pso_read_be16(&header->global_index[1]) << 16;
    this->output = (GvrTexture *)alloc((this->height * (this->width * 2)) + 32);
    this->texture_list->textures = &this->texture_name;
    this->texture_list->nbTexture = 1;
    set_render_rect(&this->texture_input, this->output->texels, 5, this->width, this->height);
    set_texture_name(&this->texture_name, &this->texture_input, this->texture_id, 0x40800000);
    psoLoadTexture(this->texture_list);
}

TPvrWave::~TPvrWave() {
    release_texture_list(this->texture_list);
    safe_free(this->output);
}

void TPvrWave::advance_wrapped_cursor() {
    s32 cursor;
    s32 width;

    this->phase = (this->phase + 1);
    cursor = this->phase;
    width = this->width;
    if (cursor >= width) {
        this->phase = cursor - width;
    }
}

void TPvrWave::distort_image() {
    s32 y;
    u8 *dx;
    u8 *dy;
    u16 *image;
    u16 *out;
    s32 x;
    y = 0;
    out = output->texels;
    dx = displacement_map;
    image = image_data->texels;
    dy = dx + height * width;
    for (; y < height; y++) {
        for (x = 0; x < width; x++) {
            s32 at = phase + x;
            u16 sx;
            u16 sy;
            u16 color;
            u8 ox;
            s32 idx;
            u8 oy;
            if (at >= width) {
                at -= width;
            }
            idx = at + y * width;
            ox = dx[idx];
            oy = dy[idx];
            sx = ox + x;
            if (sx >= width) {
                sx -= width;
            }
            sy = oy + y;
            if (sy >= height) {
                sy -= height;
            }
            color = pso_read_be16(&image[sx + sy * width]) | 0x8000;
            pso_write_be16(&out[calc_gx_tile_index(x, y, width)], color);
        }
    }
    reload_texture_num(0, output->texels, NJD_TEXATTR_TYPE_MEMORY, 0);
}

void TPvrWave::update_texture_wave_image() {
    if (!is_split_screen() || (TCameraCtrl::get_camera_no() == 0)) {
        set_texture_list(texture_list);
        advance_wrapped_cursor();
        distort_image();
    }
}
