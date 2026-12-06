#include "pso/system/memory.h"
#include "pso/system/ResourceFile.h"
#define TOBJECT_OUT_OF_LINE_HELPERS
#include "types.h"
#include "pso/system/task/TObject.h"
#include "pso/system/task/TMainTask.h"
#include "pso/render/TFogCtrl_EOR.h"
#include "pso/render/TFogCtrl.h"
#include "pso/quest/TQuestVmDownLoadServer.h"
#include "pso/ui/frontend/TAdEnterSerialAccessGC.h"
#include "pso/math/FloatRounding.h"
#include <ginja/GinjaDrawUtil.h>
#include <ginja/SceneFog.h>
#include <stddef.h>
#include "pso/map/FloorArea.h"
#include "pso/effect/particle/TParticleCtrl.h"
#include "pso/camera/TCameraCtrl.h"
#include "pso/network/TLobby.h"
#include "pso/ui/window/TWindowSubStatusDisp.h"
#include "pso/object/collision/TObjFogCollisionPoison.h"
#include "pso/player/TObjPlayer.h"
#include "pso/object/base/TObjCharaHelpers.h"
#include "pso/boss/darkfalz/TOBoss4Rock.h"
#include <ginja/AngleLookup.h>
#include <ginja/GinjaView.h>
#define PSO_SDK_COMPACT_MATH
#include <dolphin/gx/GXStruct.h>
#include <dolphin/gx/GXPixel.h>
#include "pso/system/GameModeQueries.h"
#include "pso/map/FloorArea.h"
#undef PSO_SDK_COMPACT_MATH
#include "AngleUnits.h"
#include "ArrayCount.h"
#include "fused.h"

extern "C" {
static const char fog_entry_file_name[] = "fogentry.dat";
static const char fog_entry_ult_file_name[] = "fogentry_a.dat";
const char *TFogCtrl_name = "TFogCtrl";
const char *TFogCtrl_EOR_name = "TFogCtrl_EOR";
}

extern "C" {
extern const f32 fog_ctrl_zero = 0.0f;
// The fog range-adjust width limit on a full screen (a split-screen view clamps to 320).
extern const f32 fog_range_adjust_max_width = 640.0f;
#define FOG_ZERO (*(const f32 *)&fog_ctrl_zero)
#define FOG_MAX  (*(const f32 *)&fog_range_adjust_max_width)
}

s32 area_fog_row_table[AREA_COUNT] = {
    33, 1,  2,  3,  4,  5,  14, 15, 30, 31, 32, 23, 16, 34, 35,  34, 19, 47,
    96, 97, 98, 64, 65, 24, 25, 26, 27, 28, 40, 41, 66, 99, 100, 16, 73, 75,
};
// The TFogCtrl of each view (one per player in split screen).
TFogCtrl *TFogCtrl::fog_instance_table[4];
FogEntry fog_default_entry;
FogEntry *fog_entry_array;
s32 fog_update_flags;
TFogCtrl_EOR *fog_ctrl_instance;

void init_scene_fog_system(void) {
    s32 i;
    fog_update_flags = 0;
    fog_default_entry.flags = 1;
    fog_default_entry.color = 0;
    fog_default_entry.end = 4000.0f;
    fog_default_entry.start = 100.0f;
    fog_default_entry.rate = 0.01f;
    fog_default_entry.pad_14 = 0;
    for (i = 0; i < ARRAY_COUNT(fog_default_entry.waves); i++) {
        fog_default_entry.waves[i] = FOG_ZERO;
        fog_default_entry.wave_phases[i] = 0;
    }
    fog_default_entry.waves[6] = FOG_MAX;
    fog_entry_array = new FogEntry[128];
    for (i = 0; i < 128; i++) {
        copy_fog_entry(&fog_entry_array[i], &fog_default_entry);
    }
    read_disc_file(fog_entry_file_name, fog_entry_array);
    for (i = 0; i < ARRAY_COUNT(TFogCtrl::fog_instance_table); i++) {
        TFogCtrl::fog_instance_table[i] = NULL;
    }
    end_effect_render();
    TFogCtrl::create_instance();
    TObjFogCollisionPoison::clear_state_array();
}

void TFogCtrl::reset() {
    fog_reset_stub();
    destroy_instance();
    if (fog_entry_array != NULL) {
        delete[] fog_entry_array;
    }
    fog_entry_array = NULL;
    set_scene_fog_color(0xFFFFFFFF);
    set_scene_fog_distances(1000.0f, 10000.0f);
    reset_scene_fog();
    begin_effect_render();
}

void create_area_fog_ctrl(void) {
    s32 i;
    if (is_split_screen()) {
        i = 0;
        do {
            new TFogCtrl(tl_02, i);
            i += 1;
        } while (i != 4);
    } else {
        new TFogCtrl(tl_02, 0);
    }
    TObjFogCollisionPoison::create();
    s32 row = area_fog_row_table[get_current_floor_area()];
    TFogCtrl::update_all(row, 1);
}

void TFogCtrl::update_fog_entries() {
    s32 i;
    if (is_ult_map()) {
        if (!(fog_update_flags & 2)) {
            read_disc_file(fog_entry_ult_file_name, fog_entry_array);
            fog_update_flags |= 2;
        }
    } else if (fog_update_flags & 2) {
        read_disc_file(fog_entry_file_name, fog_entry_array);
        fog_update_flags &= ~2;
    }
    for (i = 0; i != ARRAY_COUNT(fog_instance_table); i++) {
        if (fog_instance_table[i] != NULL) {
            fog_instance_table[i]->on_entries_loaded();
        }
    }
    end_effect_render();
}

void TFogCtrl::on_entries_loaded() {}

void TFogCtrl::release_fog_entries() {
    s32 i;
    for (i = 0; i != ARRAY_COUNT(fog_instance_table); i++) {
        if (fog_instance_table[i] != NULL) {
            fog_instance_table[i]->on_entries_released();
        }
    }
}

void TFogCtrl::on_entries_released() {}

#pragma push
#pragma opt_common_subs off

TFogCtrl::TFogCtrl(TObject *parent, s32 index) : TObject(parent) {
    s32 i;
    f32 zero;
    m_name = TFogCtrl_name;
    this->index = index;
    if (this->index >= 0 && this->index < ARRAY_COUNT(fog_instance_table)) {
        fog_instance_table[this->index] = this;
    }
    mode = FOG_CTRL_MODE_IDLE;
    zero = FOG_ZERO;
    for (i = 0; i < ARRAY_COUNT(slot_storage); i++) {
        slot_storage[i].entry = 0;
        copy_fog_entry(&slot_storage[i].params, &fog_default_entry);
        slot_storage[i].scroll = zero;
        slots[i] = &slot_storage[i];
    }
    selected = 0;
    zero = FOG_ZERO;
    request_from = 0;
    request_to = 0;
    request_selected = 0;
    pad_1a8 = 0;
    blend_from = 0;
    blend_to = 0;
    blend_selected = 0;
    blend_amount = zero;
    blend_rate = zero;
    locked = 0;
    dirty = 0;
    apply_slot_params(0);
}

#pragma pop

TFogCtrl::~TFogCtrl() {
    reset_scene_fog();
    end_effect_render();
    if (index >= 0 && index < ARRAY_COUNT(fog_instance_table)) {
        fog_instance_table[index] = NULL;
    }
}

void TFogCtrl::run_task() {
    u32 c0;
    u32 c1;
    FogSlot *mixed;
    FogSlot *from;
    FogSlot *to;
    s32 update;
    f32 amount;
    f32 inv;
    f32 a;
    f32 b;
    u32 color;

    update = 0;
    switch (mode) {
    case FOG_CTRL_MODE_IDLE:
        if (is_controller_animated(selected) != 0) {
            update = 1;
        }
        break;
    case FOG_CTRL_MODE_SWAP_SLOTS:
        swap_slots(request_to, request_selected);
        update = 1;
        selected = request_selected;
        mode = FOG_CTRL_MODE_IDLE;
        break;
    case FOG_CTRL_MODE_START_BLEND:
        blend_from = request_from;
        blend_to = request_to;
        blend_selected = request_selected;
        blend_amount = FOG_ZERO;
        if (blend_to == 0) {
            blend_rate = slots[blend_from]->params.rate;
        } else {
            blend_rate = slots[blend_to]->params.rate;
        }
        if (blend_rate <= FOG_ZERO) {
            blend_rate = 0.001f;
        }
        selected = 3;
        slots[3]->entry = slots[blend_to]->entry;
        mode = FOG_CTRL_MODE_BLENDING;
    case FOG_CTRL_MODE_BLENDING:
        mixed = slots[3];
        from = slots[blend_from];
        to = slots[blend_to];
        mixed->scroll = FOG_ZERO;
        amount = blend_amount;
        if (amount >= 1.0f) {
            swap_slots(request_to, request_selected);
            selected = blend_selected;
            mode = FOG_CTRL_MODE_IDLE;
        } else {
            c0 = from->params.color;
            c1 = to->params.color;
            inv = 1.0f - amount;
            a = (f32)((c0 >> 16) & 0xFF) * inv;
            b = (f32)((c1 >> 16) & 0xFF) * amount;
            color = (u8)(u32)(a + b) << 16;
            a = (f32)((c0 >> 8) & 0xFF) * inv;
            b = (f32)((c1 >> 8) & 0xFF) * amount;
            color |= (u8)(u32)(a + b) << 8;
            a = (f32)(c0 & 0xFF) * inv;
            b = (f32)(c1 & 0xFF) * amount;
            color |= (u8)(u32)(a + b);
            mixed->params.color = color;
            mixed->params.end = __fmadds(from->params.end, inv, to->params.end * amount);
            mixed->params.start = __fmadds(from->params.start, inv, to->params.start * amount);
            mixed->params.waves[0] = to->params.waves[0];
            mixed->params.waves[2] = __fmadds(from->params.waves[2], inv, to->params.waves[2] * amount);
            mixed->params.waves[4] = __fmadds(from->params.waves[4], inv, to->params.waves[4] * amount);
            mixed->params.waves[6] = __fmadds(from->params.waves[6], inv, to->params.waves[6] * amount);
            mixed->params.wave_phases[2] =
                __fmadds(from->params.wave_phases[2], inv, to->params.wave_phases[2] * amount);
            mixed->params.wave_phases[4] =
                __fmadds(from->params.wave_phases[4], inv, to->params.wave_phases[4] * amount);
            mixed->params.wave_phases[6] =
                __fmadds(from->params.wave_phases[6], inv, to->params.wave_phases[6] * amount);
            blend_amount += blend_rate;
        }
        update = 1;
        break;
    }
    if (update != 0) {
        apply_slot_params(selected);
    }
}

void TFogCtrl::render() {}

void TFogCtrl::load_entry_into_slot(s32 i, s32 entry) {
    s32 k;
    FogSlot *f = slots[i];
    f->entry = entry;
    copy_fog_entry(&f->params, TFogCtrl::get_entry(entry));
    f->scroll = FOG_ZERO;
    for (k = 0; k < ARRAY_COUNT(f->pad_48); k++) {
        f->pad_48[k] = 0;
    }
}

void TFogCtrl::swap_slots(s32 i, s32 j) {
    FogSlot *t = slots[i];
    slots[i] = slots[j];
    slots[j] = t;
}

s32 TFogCtrl::is_controller_animated(s32 idx) {
    f32 scroll;
    f32 next;
    FogSlot *slot = slots[idx];
    u32 flags = slot->params.flags;
    if (flags & FOG_ENTRY_WAVES) {
        if (FOG_ZERO != slot->params.waves[2] || FOG_ZERO != slot->params.waves[4] ||
            slot->params.wave_phases[6] != 0) {
            return 1;
        }
        return 0;
    }
    if (flags & FOG_ENTRY_SCROLL) {
        scroll = slot->scroll;
        floor_to_float(scroll);
        next = scroll + slot->params.waves[0];
        floor_to_float(next);
        if (next < FOG_ZERO) {
            next += 128.0f;
        } else if (next >= 128.0f) {
            next -= 128.0f;
        }
        slot->scroll = next;
        return 1;
    }
    return 0;
}

#pragma fp_contract on

void TFogCtrl::apply_slot_params(s32 idx) {
    FogEntry *row = &slots[idx]->params;
    f32 t;
    color = row->color;
    end = row->end;
    start = row->start;
    width = FOG_MAX;
    if (FOG_ZERO != row->waves[2]) {
        t = row->waves[2] * sin_table_lookup((s32)(DEGREES_TO_ANGLE * __fmadds((f32)actor_frame_tick, row->waves[0],
                                                                               (f32)row->wave_phases[2])));
        end += t;
    }
    if (FOG_ZERO != row->waves[4]) {
        t = row->waves[4] * sin_table_lookup((s32)(DEGREES_TO_ANGLE * __fmadds((f32)actor_frame_tick, row->waves[0],
                                                                               (f32)row->wave_phases[4])));
        start += t;
    }
    if (FOG_ZERO != row->waves[6]) {
        width = FUSED_MUL_ADD((f32)row->wave_phases[6],
                              sin_table_lookup((s32)(DEGREES_TO_ANGLE * ((f32)actor_frame_tick * row->waves[0]))),
                              row->waves[6]);
    }
    dirty |= 1;
}

#pragma fp_contract reset

s32 TFogCtrl::get_param() {
    return locked;
}

#pragma push
#pragma inline_depth(1)
#pragma auto_inline off
#pragma dont_inline off

void TFogCtrl::request_transition(s32 slot, s32 flags) {
    if (flags & 1) {
        mode = FOG_CTRL_MODE_SWAP_SLOTS;
    } else {
        mode = FOG_CTRL_MODE_START_BLEND;
    }
    request_from = selected;
    request_to = 2;
    request_selected = slot;
}

#pragma pop

#pragma push
#pragma inline_depth(1)
#pragma auto_inline off
#pragma dont_inline off

s32 TFogCtrl::request_fog(s32 entry, s32 flags) {
    if (get_param() != 0) {
        return 0;
    }
    if (slots[selected]->entry == entry) {
        return 1;
    }
    load_entry_into_slot(2, entry);
    request_transition(0, flags);
    return 1;
}

#pragma pop

#pragma push
#pragma inline_depth(1)
#pragma auto_inline off
#pragma dont_inline off

s32 TFogCtrl::select_fog(s32 entry, s32 flags) {
    if (get_param() != 0) {
        return 0;
    }
    if (slots[selected]->entry == entry) {
        return 1;
    }
    load_entry_into_slot(2, entry);
    request_transition(1, flags);
    return 1;
}

#pragma pop

#pragma push
#pragma inline_depth(1)
#pragma auto_inline off
#pragma dont_inline off

s32 TFogCtrl::restore_fog(s32 flags) {
    s32 current;
    if (get_param() != 0) {
        return 0;
    }
    current = selected;
    if (current == 0) {
        return 1;
    }
    if ((current == 3) && (blend_selected == 0)) {
        return 1;
    }
    if (flags & 1) {
        mode = FOG_CTRL_MODE_SWAP_SLOTS;
    } else {
        mode = FOG_CTRL_MODE_START_BLEND;
    }
    request_from = selected;
    request_to = 0;
    request_selected = 0;
    return 1;
}

#pragma pop

#pragma push
#pragma inline_depth(1)
#pragma auto_inline off
#pragma dont_inline off

void TFogCtrl::apply_fog_entry() {
    GXFogAdjTable tbl;
    set_scene_fog_type(2);
    set_scene_fog_color((color << 8) | (color >> 24));
    set_scene_fog_distances(start, end);
    if (!is_split_screen()) {
        if (width >= FOG_MAX) {
            width = FOG_MAX;
        } else if (width <= FOG_ZERO) {
            width = FOG_ZERO;
        }
        GXInitFogAdjTable(&tbl, width, scene_projection_state.matrix);
        GXSetFogRangeAdj(GX_TRUE, 0x140, &tbl);
    } else {
        if (width >= 320.0f) {
            width = 320.0f;
        } else if (width <= FOG_ZERO) {
            width = FOG_ZERO;
        }
        GXInitFogAdjTable(&tbl, width, scene_projection_state.matrix);
        GXSetFogRangeAdj(GX_TRUE, 0xA0, &tbl);
    }
    end_effect_render();
}

#pragma pop

#pragma push
#pragma inline_depth(1)
#pragma auto_inline off
#pragma dont_inline off

void TFogCtrl::clear_active_flag() {
    s32 dirty_flags;

    if (!is_split_screen()) {
        dirty_flags = dirty;
        if (dirty_flags & 1) {
            dirty = dirty_flags & ~1;
            apply_fog_entry();
        }
    } else {
        apply_fog_entry();
        dirty &= ~1;
    }
}

#pragma pop

#pragma push
#pragma inline_depth(1)
#pragma auto_inline off
#pragma dont_inline off

void TFogCtrl::update_all() {
    s32 i;
    if (!is_split_screen()) {
        for (i = 0; i != ARRAY_COUNT(fog_instance_table); i++) {
            if (fog_instance_table[i] != NULL) {
                fog_instance_table[i]->clear_active_flag();
            }
        }
    }
}

#pragma pop

#pragma push
#pragma inline_depth(1)
#pragma auto_inline off
#pragma dont_inline off

void TFogCtrl::clear_split_screen_fog() {
    TFogCtrl *fog;
    if (is_split_screen() == 1) {
        fog = fog_instance_table[TCameraCtrl::get_nth_view_player_id(TCameraCtrl::get_camera_mode())];
        if (fog != NULL) {
            fog->clear_active_flag();
        }
    }
}

#pragma pop

#pragma push
#pragma inline_depth(1)
#pragma auto_inline off
#pragma dont_inline off

FogEntry *TFogCtrl::get_entry(int a0) {
    return &fog_entry_array[a0];
}

#pragma pop

#pragma push
#pragma inline_depth(1)
#pragma auto_inline off
#pragma dont_inline off

FogEntry *copy_fog_entry(FogEntry *dst, FogEntry *src) {
    *dst = *src;
    return dst;
}

#pragma pop

#pragma push
#pragma inline_depth(1)
#pragma auto_inline off
#pragma dont_inline off

s32 TFogCtrl::get_current_entry() {
    return slots[0]->entry;
}

#pragma pop

#pragma push
#pragma inline_depth(1)
#pragma auto_inline off
#pragma dont_inline off

s32 TFogCtrl::restore_fog_for_player(s32 owner_client_id, s32 player) {
    if (!is_split_screen()) {
        owner_client_id = 0;
    }
    if ((owner_client_id >= 0) && (owner_client_id < ARRAY_COUNT(fog_instance_table))) {
        if (fog_instance_table[owner_client_id] != NULL) {
            return fog_instance_table[owner_client_id]->restore_fog(player);
        }
    }
    return 0;
}

#pragma pop

#pragma push
#pragma inline_depth(1)
#pragma auto_inline off
#pragma dont_inline off

s32 TFogCtrl::select_fog_for_viewport(s32 view, s32 entry, s32 flags) {
    if (!is_split_screen()) {
        view = 0;
    }
    if (view >= 0 && view < ARRAY_COUNT(fog_instance_table) && fog_instance_table[view] != NULL) {
        return fog_instance_table[view]->select_fog(entry, flags);
    }
    return 0;
}

#pragma pop

s32 TFogCtrl::update_all(s32 flags) {
    s32 i;
    for (i = 0; i != ARRAY_COUNT(fog_instance_table); i++) {
        if (fog_instance_table[i] != NULL) {
            fog_instance_table[i]->restore_fog(flags);
        }
    }
    return 1;
}

s32 TFogCtrl::update_first_active_fog() {
    s32 i;
    for (i = 0; i < ARRAY_COUNT(fog_instance_table); i++) {
        if (fog_instance_table[i] != NULL) {
            return fog_instance_table[i]->get_current_entry();
        }
    }
    return 0;
}

s32 TFogCtrl::apply_all(s32 entry, s32 flags) {
    s32 i;
    for (i = 0; i != ARRAY_COUNT(fog_instance_table); i++) {
        if (fog_instance_table[i] != NULL) {
            fog_instance_table[i]->select_fog(entry, flags);
        }
    }
    return 1;
}

s32 TFogCtrl::update_all(s32 entry, s32 flags) {
    s32 i;
    for (i = 0; i != ARRAY_COUNT(fog_instance_table); i++) {
        if (fog_instance_table[i] != NULL) {
            fog_instance_table[i]->request_fog(entry, flags);
        }
    }
    return 1;
}

void TFogCtrl::create_instance() {
    fog_ctrl_instance = new TFogCtrl_EOR();
}

void TFogCtrl::destroy_instance() {
    if (fog_ctrl_instance != NULL) {
        fog_ctrl_instance->queue_destruction();
    }
    fog_ctrl_instance = NULL;
}

TFogCtrl_EOR::TFogCtrl_EOR() : TObject(&end_of_render_root) {
    m_name = TFogCtrl_EOR_name;
}

TFogCtrl_EOR::~TFogCtrl_EOR() {}

void TFogCtrl_EOR::run_task() {
    TFogCtrl::update_all();
}

s32 TQuestVmDownLoadServer::poll_serial_access() {
    return TAdEnterSerialAccessGC::parse_serial_value();
}

s32 TQuestVmDownLoadServer::get_serial_access() {
    return TAdEnterSerialAccessGC::parse_serial_value();
}
