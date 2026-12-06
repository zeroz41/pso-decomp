#include <ginja/MatrixStack.h>
#include "types.h"
#include "pso/ui/frontend/TAdChrSelPlayerGC.h"
#include "pso/ui/frontend/TAdPlyStatusGC.h"
#include "pso/boss/darkfalz/TOBoss4Rock.h"
#include "pso/system/BmlResource.h"
#include "pso/ui/frontend/TAdMultiPlyChrSelectGC.h"
#include "pso/player/TPlyCharData.h"
#include <ginja/ChunkMaterialState.h>
#include <ginja/MatrixStack.h>
#include "pso/player/TObjPlayer.h"
#include <ginja/TextureState.h>
#include "pso/render/MaterialColorFade.h"
#include "pso/ui/charcreate/CharacterPreview.h"
#include "pso/object/base/TObjMotion.h"
#include "pso/npc/TNpcPlayer.h"
#include "pso/ui/frontend/TAdMultiConfirmGC.h"
#include "pso/ui/charcreate/TCharaMaking.h"
#include "pso/ui/frontend/TAdSinglePlyChrSelectGC.h"
#include <ginja/GinjaTextureMatrices.h>
#include <ginja/MatrixReflect.h>
#include "pso/render/model_render_state.h"
#include "AngleUnits.h"
#include "fused.h"
#include "pso/player/PlayerClassFlags.h"

extern const char chr_sel_player_class_name_string[] = "TAdChrSelPlayerGC";
BmlResource *multi_ply_chr_select_resource_bundle;

const char *chr_sel_player_class_name = chr_sel_player_class_name_string;

TAdChrSelPlayerGC *multi_chr_select_player_slot_table[4] = { NULL };

TObjMotionAction chr_sel_player_actions[9] = {
    { MOTION_MODE_LOOP, 0, 33, 1.0f, 0 }, { MOTION_MODE_LOOP, 0, 1, 1.0f, 0 },  { MOTION_MODE_LOOP, 0, 0, 1.0f, 0 },
    { MOTION_MODE_LOOP, 0, 31, 1.0f, 0 }, { MOTION_MODE_LOOP, 0, 32, 1.0f, 0 }, { MOTION_MODE_LOOP, 0, 30, 1.0f, 0 },
    { MOTION_MODE_LOOP, 0, 47, 1.0f, 0 }, { MOTION_MODE_LOOP, 0, 48, 1.0f, 0 }, { MOTION_MODE_LOOP, 0, 46, 1.0f, 0 },
};

void load_multi_ply_chr_select_resources(void) {
    multi_ply_chr_select_resource_bundle = new BmlResource(1, &creation_menu_resource_descriptor, 0, 0, NULL);
}

void free_multi_ply_chr_select_resources(void) {
    if (multi_ply_chr_select_resource_bundle != NULL) {
        delete multi_ply_chr_select_resource_bundle;
        multi_ply_chr_select_resource_bundle = NULL;
    }
}

TAdChrSelPlayerGC *TAdMultiPlyChrSelectGC::get_or_create_player(TObject *parent, TAdChrSelPlayerGC_layout_mode mode,
                                                                s32 index, s32 slot) {
    if (multi_chr_select_player_slot_table[slot] == NULL) {
        multi_chr_select_player_slot_table[slot] = new TAdChrSelPlayerGC(parent, mode, index, slot);
    }
    return multi_chr_select_player_slot_table[slot];
}

TAdChrSelPlayerGC::TAdChrSelPlayerGC(TObject *parent, TAdChrSelPlayerGC_layout_mode mode, s32 index, s32 slot)
    : TObjMotion(parent) {
    this->slot = slot;
    formation_index = index;
    init_selection_model(mode);
}

void TAdChrSelPlayerGC::init_selection_model(TAdChrSelPlayerGC_layout_mode mode) {
    this->m_name = chr_sel_player_class_name;
    state = CHR_SEL_PLAYER_STATE_NONE;
    this->pending_state = 0;
    this->status_index = 0;
    layout_mode = mode;
    preview_data = NULL;
    this->joint_matrices = new Mtx34[64];
    TAdPlyStatusGC::get_instance(this, mode);
    place_model_for_mode(layout_mode);
}

#pragma push
#pragma pool_data off

#pragma fp_contract on

void TAdChrSelPlayerGC::place_model_for_mode(TAdChrSelPlayerGC_layout_mode) {
    spin_model = 0;
    switch (layout_mode) {
    case CHR_SEL_PLAYER_LAYOUT_LOADED_SIDE:
        position.x = 17.0f;
        position.y = -10.5f;
        position.z = -40.0f;
        rotation.x = 0;
        rotation.y = 0xF3D5;
        rotation.z = 0;
        spin_model = 1;
        break;
    case CHR_SEL_PLAYER_LAYOUT_ENTRY_CENTER:
    case CHR_SEL_PLAYER_LAYOUT_LOADED_CENTER:
        position.x = 0.0f;
        position.y = -10.5f;
        position.z = -40.0f;
        rotation.x = 0;
        rotation.y = 0xF3D5;
        rotation.z = 0;
        spin_model = 1;
        break;
    case CHR_SEL_PLAYER_LAYOUT_FORMATION_OF_2:
        position.x = FUSED_MUL_ADD(28.0f, formation_index, -14.0f);
        position.y = -10.0f;
        position.z = -110.0f;
        rotation.x = 0;
        rotation.y = DEGREES_TO_ANGLE * FUSED_SUB_MUL(7.25f, 14.5f, formation_index);
        rotation.z = 0;
        break;
    case CHR_SEL_PLAYER_LAYOUT_FORMATION_OF_3:
        position.x = FUSED_MUL_ADD(19.0f, formation_index, -19.0f);
        position.y = -10.0f;
        position.z = -110.0f;
        rotation.x = 0;
        rotation.y = DEGREES_TO_ANGLE * __fnmsubs(9.8f, formation_index, 9.8f);
        rotation.z = 0;
        break;
    case CHR_SEL_PLAYER_LAYOUT_FORMATION_OF_4: {
        f32 xs[4] = { -21.5f, -8.0f, 7.0f, 23.5f };
        f32 zs[4] = { -110.0f, -118.56f, -110.0f, -118.56f };
        f32 rs[4] = { 11.6f, 3.86f, -3.64f, -11.21f };
        position.x = xs[formation_index];
        position.y = -10.0f;
        position.z = zs[formation_index];
        rotation.x = 0;
        rotation.y = DEGREES_TO_ANGLE * rs[formation_index];
        rotation.z = 0;
        break;
    }
    }
}

#pragma fp_contract reset
#pragma pop

void TAdChrSelPlayerGC::set_index_and_close_status(TAdChrSelPlayerGC_layout_mode mode) {
    layout_mode = mode;
    place_model_for_mode(layout_mode);
    TAdPlyStatusGC *status = TAdPlyStatusGC::get_index();
    if (status != NULL) {
        status->close_window(mode);
    }
}

void TAdChrSelPlayerGC::set_status_value(s32 value) {
    status_index = value;
    TAdPlyStatusGC *status = TAdPlyStatusGC::get_index();
    if (status != NULL) {
        status->set_status_index(status_index);
    }
}

TAdChrSelPlayerGC::~TAdChrSelPlayerGC() {
    if (multi_chr_select_player_slot_table[slot] != NULL) {
        multi_chr_select_player_slot_table[slot] = NULL;
    }
    if (joint_matrices != NULL) {
        delete[] joint_matrices;
        joint_matrices = NULL;
    }
    if (preview_data != NULL) {
        delete preview_data;
        preview_data = NULL;
        TAdPlyStatusGC *status = TAdPlyStatusGC::get_index();
        if (status != NULL) {
            status->set_status_param(preview_data);
        }
    }
}

void TAdChrSelPlayerGC::run_task() {
    CharacterPreview *p;
    TAdPlyStatusGC *status;
    s32 t;
    switch (state) {
    case CHR_SEL_PLAYER_STATE_NONE:
        if (preview_data != NULL) {
            delete preview_data;
            preview_data = NULL;
        }
        if (pending_state != 0) {
            state = pending_state - 1;
            pending_state = 0;
        }
        break;
    case CHR_SEL_PLAYER_STATE_LOAD:
        if (preview_data != NULL) {
            delete preview_data;
            preview_data = NULL;
        }
        if (pending_state != 0) {
            state = pending_state - 1;
            pending_state = 0;
            break;
        }
        switch (layout_mode) {
        case CHR_SEL_PLAYER_LAYOUT_LOADED_SIDE:
            copy_player_visual_record((disp_data_part2 *)&visual_record,
                                      &TAdSinglePlyChrSelectGC::get_char_index(0xFFFF)->m_disp_part2);
            p = new CharacterPreview(this, &visual_record, 0);
            preview_data = p;
            rotation.y = 0xF3D5;
            break;
        case CHR_SEL_PLAYER_LAYOUT_ENTRY_CENTER:
            copy_player_visual_record((disp_data_part2 *)&visual_record,
                                      &TAdSinglePlyChrSelectGC::get_entry(status_index)->m_disp_part2);
            p = new CharacterPreview(this, &visual_record, 0);
            preview_data = p;
            rotation.y = 0xF3D5;
            break;
        case CHR_SEL_PLAYER_LAYOUT_LOADED_CENTER:
            copy_player_visual_record((disp_data_part2 *)&visual_record,
                                      &TAdSinglePlyChrSelectGC::get_char_index(0xFFFF)->m_disp_part2);
            p = new CharacterPreview(this, &visual_record, 0);
            preview_data = p;
            rotation.y = 0xF3D5;
            break;
        case CHR_SEL_PLAYER_LAYOUT_FORMATION_OF_2:
        case CHR_SEL_PLAYER_LAYOUT_FORMATION_OF_3:
        case CHR_SEL_PLAYER_LAYOUT_FORMATION_OF_4:
            copy_player_visual_record((disp_data_part2 *)&visual_record,
                                      &TAdSinglePlyChrSelectGC::get_char_table_entry(slot)->m_disp_part2);
            p = new CharacterPreview(this, &visual_record, slot);
            preview_data = p;
            break;
        }
        init_model_animation();
        state = CHR_SEL_PLAYER_STATE_LOADING;
        break;
    case CHR_SEL_PLAYER_STATE_LOADING:
        if (pending_state != 0) {
            if (preview_data != NULL) {
                delete preview_data;
                preview_data = NULL;
            }
            state = pending_state - 1;
            pending_state = 0;
        } else if (preview_data->is_unloaded()) {
            state = CHR_SEL_PLAYER_STATE_SHOWN;
            animation_ticks = 0;
        }
        break;
    case CHR_SEL_PLAYER_STATE_SHOWN:
        if (pending_state != 0) {
            if (preview_data != NULL) {
                delete preview_data;
                preview_data = NULL;
            }
            state = pending_state - 1;
            pending_state = 0;
        } else {
            if (spin_model == 1) {
                rotation.y = rotation.y - 0x100;
            }
            animation_ticks = animation_ticks + 1;
            t = animation_ticks;
            if (t == 900 || t == 1800) {
                set_cursor_index_1();
            } else if (t == 1350) {
                set_cursor_index_2();
            }
            if (animation_ticks == 2250) {
                reset_cursor();
                animation_ticks = 0;
            }
            advance_animation();
        }
        break;
    }
    status = TAdPlyStatusGC::get_index();
    if (status != NULL) {
        status->set_load_state(state);
        status->set_status_param(preview_data);
    }
}

void TAdChrSelPlayerGC::init_model_animation() {
    this->set_action_table(chr_sel_player_actions);
    this->set_motion_list(multi_ply_chr_select_resource_bundle->motions);
    set_cursor_index(0);
    set_animation((this->requested_action));
}

void TAdChrSelPlayerGC::set_cursor_index(s32 index) {
    s16 requested_action;

    this->requested_action = (s16)(index * 3);
    requested_action = this->requested_action;
    if ((requested_action < 0) || (requested_action > 8)) {
        this->requested_action = 0;
    }
    if (visual_record.classFlags & CLASS_FLAG_FEMALE) {
        this->requested_action = (this->requested_action + 1);
        if ((s32) static_cast<u8>(visual_record.classId) == CHAR_CLASS_FOMARL) {
            this->requested_action = (this->requested_action + 1);
        }
    }
}

void TAdChrSelPlayerGC::render() {
    if (state == CHR_SEL_PLAYER_STATE_SHOWN) {
        update_chara_making();
    }
}

void TAdChrSelPlayerGC::update_chara_making() {
    push_matrix();
    post_translate_matrix(&position.x);
    rotate_matrix_y(0, rotation.y);
    set_texture_list(preview_data->get_status_sub());
    draw_model_with_arg(preview_data->get_body_model());
    push_matrix_from(get_joint_matrix(58));
    set_texture_list(preview_data->get_status_data());
    TObjPlayer::draw_part_model(preview_data->get_attachment_model());
    pop_matrix();
    if (preview_data->get_head_model() != NULL) {
        push_matrix_from(get_joint_matrix(59));
        set_texture_list(preview_data->get_chara_making_data());
        TCharaMaking::enable_making();
        TObjPlayer::draw_part_model(preview_data->get_head_model());
        TCharaMaking::clear_flag_bit0();
        pop_matrix();
    }
    if (preview_data->get_hair_model() != NULL) {
        push_matrix_from(get_joint_matrix(59));
        set_texture_list(preview_data->get_chara_making_data());
        TCharaMaking::enable_making();
        draw_model_tinted_opaque(preview_data->get_hair_model(), &visual_record);
        TCharaMaking::clear_flag_bit0();
        pop_matrix();
    }
    pop_matrix();
}

void TAdChrSelPlayerGC::draw_model_with_arg(NJS_OBJECT *model) {
    this->model = model;
    set_motion_interpolation_flag();
    draw_saving_joints_checked();
}

void TAdChrSelPlayerGC::draw_model_tinted_opaque(NJS_OBJECT *model, CharacterAppearanceFields *appearance) {
    draw_model_tinted(model, appearance, 1.0f);
}

void TAdChrSelPlayerGC::draw_model_tinted(NJS_OBJECT *model, CharacterAppearanceFields *appearance, f32 alpha) {
    NJS_ARGB color;
    int one;
    saved_model_render_flags = model_render_flags;
    saved_chunk_polygon_flags_and_mask = chunk_polygon_flags_and_mask;
    saved_chunk_polygon_flags_or_mask = chunk_polygon_flags_or_mask;
    model_render_flags |= 0x10;
    one = 1;
    if (alpha < 1.0f) {
        set_chunk_material_override_pair(-one, NJD_FST_UA);
    }
    color.a = alpha;
    color.r = 0.003921569f * ((f32)appearance->red);
    color.g = 0.003921569f * ((f32)appearance->green);
    color.b = 0.003921569f * ((f32)appearance->blue);
    set_constant_material(&color);
    TObjPlayer::draw_part_model(model);
    chunk_polygon_flags_and_mask = saved_chunk_polygon_flags_and_mask;
    chunk_polygon_flags_or_mask = saved_chunk_polygon_flags_or_mask;
    model_render_flags = saved_model_render_flags;
}

BOOL is_player_model_shown(TAdChrSelPlayerGC *player) {
    return player->state == CHR_SEL_PLAYER_STATE_SHOWN ? TRUE : FALSE;
}

void enable_spin_model(TAdChrSelPlayerGC *player) {
    player->spin_model = 1;
}

void TAdChrSelPlayerGC::reset_cursor() {
    set_cursor_index(0);
}

void TAdChrSelPlayerGC::set_cursor_index_1() {
    set_cursor_index(1);
}

void TAdChrSelPlayerGC::set_cursor_index_2() {
    set_cursor_index(2);
}

void reset_animation_ticks(TAdChrSelPlayerGC *player) {
    player->animation_ticks = 0;
}
