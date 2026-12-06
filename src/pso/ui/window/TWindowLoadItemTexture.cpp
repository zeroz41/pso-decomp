#include "pso/ui/ItemTextureConstants.h"
#include "pso/ui/window/WindowLayoutEntries.h"
#include "pso/ui/window/WindowSpritePart.h"
#include "types.h"
#include "pso/ui/window/TWindowLoadItemTexture.h"
#include "pso/item/TItemTexLoad.h"
#include "pso/camera/TCameraCtrl.h"
#include "pso/ui/window/TWindowBase.h"
#include "pso/ui/window/TWindowDD.h"
#include "pso/system/task/TObject.h"

#include "pso/ui/window/WindowLayoutRecord.h"
#include "pso/system/task/TMainTask.h"

LoadItemTextureWindowLayout TWindowLoadItemTexture::layout_entries = {
    1,
    1,
    { LAYOUT_RECORD_SPRITE_PART, { -4.0f, -10.0f }, { 0.0f, 0.0f }, 0.0f, 0.0f, 0.5f, -1, NULL, 0, 6 },
};

WindowDescriptor TWindowLoadItemTexture::window_descriptor = {
    { 0.0f, 0.0f },
    38000.0f,
    &TWindowLoadItemTexture::layout_entries,
    0x2B,
};

const char *TWindowLoadItemTexture::class_name = "TWindowLoadItemTexture";

extern const f32 load_item_texture_window_extent[2] = { 160.0f, 120.0f };

void enable_item_texture_frame(TWindowLoadItemTexture *window) {
    window->frame_flags |= 1;
}

TWindowLoadItemTexture::TWindowLoadItemTexture(const NJS_POINT2 *position, f32 *extent, s32 client)
    : TWindowBase((u8 *)&TWindowLoadItemTexture::window_descriptor, (s16)client, (u8 *)position) {
    m_name = TWindowLoadItemTexture::class_name;
    switch (TCameraCtrl::get_camera_id()) {
    case 1:
        draw_scale[1] = draw_scale[0] = 1.0f;
        break;
    case 2:
        draw_scale[1] = draw_scale[0] = 0.5f;
        break;
    case 3:
    case 4:
        draw_scale[1] = draw_scale[0] = 0.37f;
        break;
    }
    target_size[0] = extent[0];
    target_size[1] = extent[1];
    save_position();
    WindowSpritePart *entry = static_cast<WindowSpritePart *>(get_array_entry(0));
    entry->w = extent[0];
    entry->h = extent[1];
    texture_loader = TItemTexLoad::create(tl_07);
    frame_flags = 0;
    load_state = 2;
}

TWindowLoadItemTexture::~TWindowLoadItemTexture() {
    texture_loader->queue_destruction();
}

void TWindowLoadItemTexture::run_task() {
    update_window();
    update_fade();
    update_window_entry_list(&entry_list);
}

void TWindowLoadItemTexture::render() {
    if ((s32)load_state == 1) {
        texture_list = texture_loader->ready_texture_list();
        if (texture_list != NULL) {
            bind_item_texture(this);
            load_state = 1;
        }
    }
    WindowDrawContext *context = setup_window_draw_context(draw_scale);
    if (frame_flags & 1) {
        draw_window_frame(context);
    }
    draw_visible_window_entries(this, &entry_list, context);
}

TWindowLoadItemTexture *TWindowLoadItemTexture::create(const NJS_POINT2 *position, s32 client) {
    TWindowLoadItemTexture *window =
        new TWindowLoadItemTexture(position, (f32 *)load_item_texture_window_extent, client);
    reinterpret_cast<WindowSpritePart *>(window->get_array_entry(0))
        ->set_sprite_uv_bounds(0.0f, 0.0f, 0.625f, 0.46875f);
    return window;
}

#pragma push
#pragma opt_common_subs off

TWindowLoadItemTexture *create_load_item_texture_window(const NJS_POINT2 *position, const f32 *extent, s32 client) {
    TWindowLoadItemTexture *window;
    WindowSpritePart *sprite;

    window = new TWindowLoadItemTexture(position, (f32 *)extent, client);
    enable_item_texture_frame(window);
    sprite = static_cast<WindowSpritePart *>(window->get_array_entry(0));
    sprite->x = __fmsubs(0.5f, window->target_size[0], 32.0f) - 4.0f;
    sprite->y = __fmsubs(0.5f, window->target_size[1], 32.0f) - 10.0f;
    sprite->w = 64.0f;
    sprite->h = 64.0f;
    sprite->set_sprite_uv_bounds(0.0f, 0.0f, 1.0f, 1.0f);
    return window;
}

#pragma pop

void bind_item_texture(TWindowLoadItemTexture *window) {
    WindowSpritePart *sprite = static_cast<WindowSpritePart *>(window->get_array_entry(0));
    sprite->texture_list_slot = &window->texture_list;
    sprite->flags &= ~2;
}

void TWindowLoadItemTexture::set_mag_slot_state(TItemData *item) {
    static_cast<WindowSpritePart *>(get_array_entry(0))->flags |= 2;
    if (texture_loader->load_item_icon(item) != 0) {
        load_state = 1;
        return;
    }
    load_state = 2;
}
