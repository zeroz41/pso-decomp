#include "pso/system/BmlAccessors.h"
#include "types.h"
#include "pso/object/warp/BossWarpState.h"
#include "pso/system/TextGroup.h"
#include "pso/ui/window/WindowMenuFactory.h"
#include "pso/system/task/TMainTask.h"
#include "pso/ui/window/TWindowBase.h"
#include "pso/object/warp/TObjWarpBase.h"
#include "pso/technique/TTelepipeSelectField.h"
#include "pso/ui/city/THunterGuildSeqOffline.h"
#include "pso/network/TLobby.h"
#include "pso/quest/challenge/ChallengeMode.h"
#include "pso/object/warp/TObjAreaWarp.h"
#include "pso/object/base/TObjMotion.h"
#include "pso/system/task/TObject.h"
#include <stddef.h>
#include <ginja/TextureState.h>
#include "pso/object/warp/TObjWarpBoss.h"
#include "pso/object/warp/TObjWarpBossMulti.h"
#include "pso/network/protocol/subcmd_6x.h"
#include "pso/system/ControllerInputState.h"
#include "pso/render/NinjaUtil.h"
#include "pso/network/client_id.h"
#include "pso/ui/keyboard/SystemBootInit.h"
#include "pso/map/FloorMapSelection.h"
#include "pso/object/switch/TSwitch.h"
#include <ginja/MatrixStack.h>
#include <ginja/MatrixReflect.h>
#include <ginja/ModelDrawContext.h>
#include "pso/boss/volopt/TObjVoloptCage.h"
#include <string.h>
#include "pso/system/BmlResourceDescriptor.h"
#include "pso/system/BmlResource.h"
#include "pso/system/NinjaTypes.h"
#include <ginja/DebugFont.h>

#include "pso/player/TObjPlayer.h"
#include "pso/effect/particle/TParticleCtrl.h"
#include "pso/object/container/TContainerAncient01.h"
#include "pso/quest/TQuestVmDownLoadServer.h"
#include "pso/ui/hud/TRaderMapCore.h"
#include "pso/ui/window/TWindowCtrl.h"
#include "pso/ui/window/TWindowMessageYesNo.h"
#include "pso/ui/window/TWindowSubComCard.h"
#include "pso/ui/window/TWindowMenu.h"
#include "pso/ui/chat/TWindowSubShortMail.h"
#include "pso/ui/window/TWindowSubStatusDisp.h"
#include "pso/ui/window/TWindowSubTradeMain.h"
#include "pso/npc/TObjNpcEnemy.h"
#include "pso/object/TObjLuker.h"
#include "pso/ui/frontend/TAdChrSelASlotGC.h"
#include "pso/map/FloorArea.h"
#include "pso/system/SoundEffect.h"
#include "pso/player/PlayerCommands.h"
#include "pso/object/base/ActorCollision.h"
#include <ginja/MatrixStack.h>
#include <ginja/GinjaMaterial.h>
#include "pso/object/base/TObjCharaHelpers.h"
#include "pso/ui/frontend/TAdVIConfigGC.h"
#include "pso/ui/window/TWindowCheckBox.h"
#include "pso/ui/window/WindowLayout.h"
#include "pso/camera/TCameraCtrl.h"
#include "pso/player/PlayerSlots.h"
#include "pso/ui/window/TWindowComCardFollower.h"
#include "pso/enemy/TObjEnemyCustom.h"
#include "pso/ui/hud/SplitScreenQuery.h"
#include "ArrayCount.h"
const char *boss_warp_model_names[4] = {
    "fs_obj_warp_dai.gj",
    "fs_obj_warp_dai_beam.gj",
    "fs_obj_warp_dai_beam02.gj",
    NULL,
};
const char *boss_warp_motion_names[3] = { "fs_obj_warp_dai_beam.njm", "fs_obj_warp_dai_beam02.njm", NULL };
BmlResourceDescriptor bm_obj_warpboss_resource_descriptor = { "bm_obj_warpboss.bml", boss_warp_model_names,
                                                              boss_warp_motion_names, 3, 2 };

const char *ancient_boss_warp_model_names[4] = {
    "fe_obj_df_warp_gawa.gj",
    "de_obj_df_warp_beam.gj",
    "de_obj_df_warp_sbeam.gj",
    NULL,
};
const char *ancient_boss_warp_motion_names[3] = { "de_obj_df_warp_beam.njm", "de_obj_df_warp_sbeam.njm", NULL };
BmlResourceDescriptor bm_obj_warpboss_ancient_resource_descriptor = {
    "bm_obj_warpboss_ancient.bml", ancient_boss_warp_model_names, ancient_boss_warp_motion_names, 3, 2,
};

const char *jungle_boss_warp_model_names[3] = { "fe_obj_warp4_dodai.gj", "fe_obj_warp4_jogo_light.gj", NULL };
__declspec(section ".data") const char *jungle_boss_warp_motion_names[2] = { "fe_obj_warp4_jogo_light.njm", NULL };
BmlResourceDescriptor bm_obj_warpboss_jungle_resource_descriptor = {
    "bm_obj_warpboss_jungle.bml", jungle_boss_warp_model_names, jungle_boss_warp_motion_names, 2, 1,
};

const char *warp_boss_name = "TObjWarpBoss";
const char *warp_boss_multi_name = "TObjWarpBossMulti";

extern "C" {
TObjPlayer *find_local_boss_warp_player(TObjAreaWarp *warp, f32 range);
BmlResource *boss_warp_resource_bundle;
NJS_OBJECT *boss_warp_base_model;
NJS_OBJECT *boss_warp_confirmation_model;
NJS_OBJECT *warp_boss_model;
NJS_MOTION *warp_boss_motion;
NJS_MOTION *warp_boss_bml_motion;
NJS_TEXLIST *boss_warp_base_textures;
NJS_TEXLIST *boss_warp_effect_textures;

const char debug_next_stage_label[] = "<- NEXT STAGE No.";
const char debug_key_id_format[] = "<- KEY ID : %d";
}

NJS_OBJECT *get_boss_warp_base_model(void) {
    return boss_warp_base_model;
}

NJS_OBJECT *get_boss_warp_confirmation_model(void) {
    return boss_warp_confirmation_model;
}

NJS_OBJECT *get_boss_warp_model(void) {
    return warp_boss_model;
}

NJS_MOTION *get_boss_warp_motion(void) {
    return warp_boss_motion;
}

NJS_MOTION *get_boss_warp_bml_motion(void) {
    return warp_boss_bml_motion;
}

NJS_TEXLIST *get_boss_warp_base_textures(void) {
    return boss_warp_base_textures;
}

NJS_TEXLIST *get_boss_warp_effect_textures(void) {
    return boss_warp_effect_textures;
}

void load_boss_warp_resources() {
    s32 area;
    BmlResource *resource;
    area = get_current_floor_area();
    if (area >= AREA_RUINS1 && area <= AREA_RUINS3) {
        resource = new BmlResource(5, &bm_obj_warpboss_ancient_resource_descriptor, 0, 0, NULL);
        boss_warp_resource_bundle = resource;
        boss_warp_base_model = get_bml_model(resource, 0);
        boss_warp_confirmation_model = get_bml_model(boss_warp_resource_bundle, 2);
        warp_boss_model = get_bml_model(boss_warp_resource_bundle, 1);
        warp_boss_motion = get_bml_motion(boss_warp_resource_bundle, 1);
        warp_boss_bml_motion = get_bml_motion(boss_warp_resource_bundle, 0);
        boss_warp_base_textures = get_bml_texlist(boss_warp_resource_bundle, 2);
        boss_warp_effect_textures = get_bml_texlist(boss_warp_resource_bundle, 2);
        return;
    }
    if (TContainerAncient01::is_global_state_in_table() || area == AREA_SEABED_UPPER || area == AREA_SEABED_LOWER) {
        resource = new BmlResource(5, &bm_obj_warpboss_jungle_resource_descriptor, 0, 0, NULL);
        boss_warp_resource_bundle = resource;
        boss_warp_base_model = get_bml_model(resource, 0);
        boss_warp_confirmation_model = get_bml_model(boss_warp_resource_bundle, 1);
        warp_boss_model = get_bml_model(boss_warp_resource_bundle, 1);
        warp_boss_motion = get_bml_motion(boss_warp_resource_bundle, 0);
        warp_boss_bml_motion = get_bml_motion(boss_warp_resource_bundle, 0);
        boss_warp_base_textures = get_bml_texlist(boss_warp_resource_bundle, 0);
        boss_warp_effect_textures = get_bml_texlist(boss_warp_resource_bundle, 0);
        return;
    }
    resource = new BmlResource(5, &bm_obj_warpboss_resource_descriptor, 0, 0, NULL);
    boss_warp_resource_bundle = resource;
    boss_warp_base_model = get_bml_model(resource, 0);
    boss_warp_confirmation_model = get_bml_model(boss_warp_resource_bundle, 2);
    warp_boss_model = get_bml_model(boss_warp_resource_bundle, 1);
    warp_boss_motion = get_bml_motion(boss_warp_resource_bundle, 1);
    warp_boss_bml_motion = get_bml_motion(boss_warp_resource_bundle, 0);
    boss_warp_base_textures = get_bml_texlist(boss_warp_resource_bundle, 2);
    boss_warp_effect_textures = get_bml_texlist(boss_warp_resource_bundle, 2);
}

void release_boss_warp_resources(void) {
    if (boss_warp_resource_bundle != 0) {
        delete boss_warp_resource_bundle;
        boss_warp_resource_bundle = 0;
    }
}

void *TObjWarpBoss::create(ObjectSetData *set_data) {
    if (!is_split_screen_active() && (get_main_phase() == MAIN_PHASE_OFFLINE_GAME)) {
        return TObjWarpBossMulti::create(set_data);
    }
    if (is_split_screen_active() == 1) {
        return TObjWarpBossMulti::create(set_data);
    }
    return new TObjWarpBoss(tl_05, set_data);
}

TObjWarpBoss::TObjWarpBoss(TObject *parent, ObjectSetData *set_data) : TObjAreaWarp(parent, set_data) {
    int i;
    m_name = warp_boss_name;
    frame = 0.0f;
    warp_range = 19.0f;
    dest_floor = get_boss_warp_destination();
    bodies = NULL;
    register_entity_by_id(this);
    player_list_window = NULL;
    yes_no_window = NULL;
    local_player_in_range = 0;
    if (get_current_floor_area() == AREA_PIONEER2_EP1) {
        key_id = -1;
    } else if (set_params[1] < 0 || set_params[1] > 0xFF) {
        key_id = -1;
    } else {
        key_id = set_params[1];
    }
    if (key_id >= 0) {
        next_state = BOSS_WARP_STATE_WAIT_FLOOR_SWITCH;
        state = BOSS_WARP_STATE_WAIT_FLOOR_SWITCH;
    } else {
        next_state = BOSS_WARP_STATE_CONFIRM;
        state = BOSS_WARP_STATE_CONFIRM;
    }
    state_step = BOSS_WARP_STEP_ENTER;
    state_flags = 0;
    model = NULL;
    motion = NULL;
    if (field_collider != NULL) {
        field_collider->queue_destruction();
        field_collider = NULL;
    }
    for (i = 0; i < ARRAY_COUNT(player_in_range); i++) {
        player_in_range[i] = 0;
    }
}

TObjWarpBoss::~TObjWarpBoss() {
    unregister_object_by_id();
    close_windows();
}

void TObjWarpBoss::run_task() {
    if (check_demo_mode() != 1) {
        if (!(state_flags & BOSS_WARP_FLAG_HOLD_STATE) && (state != next_state)) {
            if (state_step != BOSS_WARP_STEP_LEAVE) {
                state_step = BOSS_WARP_STEP_LEAVE;
                update();
            }
            state = next_state;
            state_step = BOSS_WARP_STEP_ENTER;
        }
        update_warp_occupants();
        update();
        if (motion != NULL) {
            frame += 4.0f;
            if ((1.0f + frame) >= (f32)motion->nbFrame) {
                frame = 0.0f;
            }
        }
    }
}

void TObjWarpBoss::render() {
    if (dest_floor == 14) {
        if (xz_distance_squared(&camera_ctrl_instance->pos, &position) > 160000.0f) {
            return;
        }
    } else if (update_object_view_visibility(400.0f, 40.0f) == 0) {
        return;
    }
    push_matrix();
    post_translate_matrix(&position.x);
    rotate_matrix_y(NULL, rotation.y);
    set_texture_list(boss_warp_base_textures);
    draw_ginja_object(boss_warp_base_model);
    if (model != NULL) {
        begin_effect_render();
        set_texture_list(boss_warp_effect_textures);
        draw_ginja_model_with_motion(model, motion, frame);
        end_effect_render();
    }
    pop_matrix();
}

void TObjWarpBoss::debug_print_area_num() {
    s32 id = set_params[1];
    if (id < 0 || id > 0xFF) {
        key_id = -1;
    } else {
        key_id = id;
    }
    set_debug_text_color(0xFF00FF);
    if (get_current_floor_area() == AREA_PIONEER2_EP1) {
        debug_printf_at(0x130020, debug_next_stage_label);
    }
    debug_printf_at(0x130021, debug_key_id_format, key_id);
}

void TObjWarpBoss::update() {
    update_warp_boss_visibility();
    switch (state) {
    case BOSS_WARP_STATE_CONFIRM:
        this->update_warp_confirmation();
        return;
    case BOSS_WARP_STATE_ACTIVATED:
        this->update_warp_state();
        return;
    case BOSS_WARP_STATE_AREA_TRANSFER:
        this->update_state();
        return;
    case BOSS_WARP_STATE_BATTLE_IN_NEXT_AREA:
        warp_boss_handle_window();
        return;
    case BOSS_WARP_STATE_WAIT_FLOOR_SWITCH:
        this->update_floor_switch_state();
        return;
    }
}

void TObjWarpBoss::update_warp_dialogs() {
    void *player;
    s32 i;
    s32 j;
    u32 color;
    f32 pos[2];
    void *p;
    switch (state) {
    case BOSS_WARP_STATE_CONFIRM:
        if ((TObjWarpBossMulti::is_lobby_active() == 0) && (yes_no_window == 0)) {
            yes_no_window = TWindowMessageYesNo::create(this, local_client_id, NULL, NULL);
            if (yes_no_window != 0) {
                yes_no_window->open_yes_no_prompt_with_text(
                    TWindowSubStatusDisp::get_message_10(TEXT_MENU_TRANSPORTER_CONFIRM_PLAYERS),
                    get_window_layout_position(54), 368.0f);
                yes_no_window->set_menu_selected_index(1);
                yes_no_window->set_choice_menu_flag70_bit10();
                TWindowCtrl::begin_client_keyboard_hold(local_client_id);
                request_active_window_close();
                TWindowCtrl::suppress_slot(local_client_id);
            }
        }
        break;
    case BOSS_WARP_STATE_ACTIVATED:
        if (yes_no_window == 0) {
            i = 54;
            yes_no_window = TWindowMessageYesNo::create(this, local_client_id, NULL, NULL);
            if (yes_no_window != 0) {
                initialize_option_dialog(yes_no_window,
                                         TWindowSubStatusDisp::get_message_10(TEXT_MENU_TRANSPORTER_ACTIVATED),
                                         get_window_layout_position(i), 368.0f);
            }
        }
        break;
    }
    if (player_list_window == 0) {
        pos[0] = 229.0f;
        pos[1] = 104.0f;
        player_list_window = create_check_box_window_for_local_client(get_window_layout_position(52), pos);
        if (player_list_window != 0) {
            player_list_window->disable_input();
            player_list_window->set_close_flag();
            for (i = 0; i < player_count; i++) {
                player_list_window->dispatch_without_flags(player_names[i], i);
            }
        }
        request_active_window_close();
    }
    if (player_list_window != 0) {
        for (j = 0; j < player_count; j++) {
            player_list_window->advance_matching_entries(player_in_range[j] != 0, j);
            color = 0xF0F0F0FF;
            TObjPlayer *player;
            if (state == BOSS_WARP_STATE_ACTIVATED && (player = get_player_by_client_id(j)) != NULL &&
                player->check_player_flag1()) {
                color = 0xFFFF00FF;
            }
            player_list_window->set_item_color(color, j);
        }
    }
}

void TObjWarpBoss::update_warp_occupants() {
    s32 i;
    s32 inside;
    TObjPlayer *pl;
    s32 room;
    s32 old;
    TObjPlayer *pl2;
    old = player_count;
    player_count = 0;
    players_in_range = 0;
    player_on_dest_floor = 0;
    for (i = 0; i < 4; i++) {
        pl = get_player_by_client_id(i);
        if (pl != NULL) {
            room = pl->get_floor();
            if (room == dest_floor) {
                player_on_dest_floor = 1;
            }
            inside = 0;
            if (room == get_current_floor()) {
                if (xz_distance_squared(&pl->position, &position) <= warp_range * warp_range) {
                    inside = 1;
                    players_in_range++;
                }
            }
            player_in_range[player_count] = inside;
            strcpy(player_names[player_count], pl->appearance.name);
            player_count++;
        }
    }
    for (i = player_count; i < ARRAY_COUNT(player_names); i++) {
        player_names[i][0] = 0;
    }
    if (old != player_count && player_list_window != NULL) {
        ((TWindowBase *)player_list_window)->close();
        player_list_window = NULL;
    }
    pl2 = get_player_by_client_id(local_client_id);
    if (pl2 != NULL && pl2->get_floor() == get_current_floor()) {
        if (xz_distance_squared(&pl2->position, &position) <= (25.0f + warp_range) * (25.0f + warp_range)) {
            if (pl2->is_warp_enabled()) {
                local_player_in_range = 1;
                pl2->disable_warp();
            }
        } else if (!pl2->is_warp_enabled() && local_player_in_range != 0) {
            local_player_in_range = 0;
            pl2->enable_warp();
        }
    }
}

void TObjWarpBoss::update_warp_confirmation() {
    s32 r;
    if (player_on_dest_floor == 1) {
        next_state = BOSS_WARP_STATE_BATTLE_IN_NEXT_AREA;
        return;
    }
    switch (state_step) {
    case BOSS_WARP_STEP_ENTER:
        warp_triggered = 0;
        warp_effect_timer = 0;
        state_step = BOSS_WARP_CONFIRM_STEP_WAIT_PLAYER;
        model = boss_warp_confirmation_model;
        motion = warp_boss_motion;
        break;
    case BOSS_WARP_CONFIRM_STEP_WAIT_PLAYER:
        if (is_warp_cancelled() == 0 && find_local_boss_warp_player(this, warp_range) != NULL) {
            update_warp_dialogs();
            warp_player(local_client_id);
            state_step = BOSS_WARP_CONFIRM_STEP_ASK;
            break;
        }
        if (menu_window != NULL) {
            menu_window->close();
            menu_window = NULL;
        }
        if (player_list_window != NULL) {
            ((TWindowBase *)player_list_window)->close();
            player_list_window = NULL;
        }
        break;
    case BOSS_WARP_CONFIRM_STEP_ASK:
        update_warp_dialogs();
        if (yes_no_window != NULL) {
            if (yes_no_window->is_cancelled()) {
                state_step = BOSS_WARP_CONFIRM_STEP_RELEASE;
            } else if (yes_no_window->is_child_visible()) {
                r = yes_no_window->get_selected_value();
                if (r == 0) {
                    warp_player(local_client_id);
                    warp_triggered = 1;
                    send_cmd_6A(BOSS_WARP_STATE_ACTIVATED);
                    state_step = BOSS_WARP_CONFIRM_STEP_SENT;
                } else if (r == 1) {
                    state_step = BOSS_WARP_CONFIRM_STEP_RELEASE;
                }
            }
        }
        if (is_warp_cancelled() != 0) {
            state_step = BOSS_WARP_CONFIRM_STEP_RELEASE;
        }
        if (TWindowSubTradeMain::get_warp_state() != 0 && get_main_phase() == MAIN_PHASE_ONLINE &&
            is_local_client_floor_leader() && are_all_players_in_range()) {
            send_cmd_6A(BOSS_WARP_STATE_AREA_TRANSFER);
            state_step = BOSS_WARP_CONFIRM_STEP_SENT;
        }
        if (state_step != BOSS_WARP_CONFIRM_STEP_ASK) {
            close_windows();
        }
        break;
    case BOSS_WARP_CONFIRM_STEP_RELEASE:
        release_player(local_client_id);
        state_step = BOSS_WARP_CONFIRM_STEP_WAIT_PLAYER_LEAVE;
        break;
    case BOSS_WARP_CONFIRM_STEP_WAIT_PLAYER_LEAVE:
        if (find_local_boss_warp_player(this, warp_range) == NULL) {
            state_step = BOSS_WARP_CONFIRM_STEP_WAIT_PLAYER;
            break;
        }
        if (TWindowSubTradeMain::get_warp_state() != 0 && get_main_phase() == MAIN_PHASE_ONLINE &&
            is_local_client_floor_leader() && are_all_players_in_range()) {
            send_cmd_6A(BOSS_WARP_STATE_AREA_TRANSFER);
            state_step = BOSS_WARP_CONFIRM_STEP_SENT;
        }
        break;
    case BOSS_WARP_STEP_LEAVE:
        close_windows();
        break;
    case BOSS_WARP_CONFIRM_STEP_SENT:
        break;
    }
}

void TObjWarpBoss::update_warp_state() {
    s32 warp_now;

    switch (state_step) {
    case BOSS_WARP_ACTIVATED_STEP_SENT:
        break;
    case BOSS_WARP_STEP_ENTER:
        warp_countdown = 300;
        play_sound_effect(0x40003205, &position, 0, 0);
        state_step = BOSS_WARP_ACTIVATED_STEP_COUNTDOWN;
        model = warp_boss_model;
        motion = warp_boss_bml_motion;
        return;
    case BOSS_WARP_ACTIVATED_STEP_COUNTDOWN:
        if (find_local_boss_warp_player(this, warp_range) != NULL) {
            update_warp_dialogs();
            if (warp_triggered == 0) {
                warp_player(local_client_id);
                warp_triggered = 1;
            }
        }
        if (TWindowSubTradeMain::get_warp_state() != 0) {
            warp_countdown--;
            if (warp_countdown <= 0) {
                warp_now = 1;
            } else {
                warp_now = are_all_players_in_range();
            }
            if (warp_now != 0) {
                send_cmd_6A(BOSS_WARP_STATE_AREA_TRANSFER);
                state_step = BOSS_WARP_ACTIVATED_STEP_SENT;
            }
        }
        break;
    case BOSS_WARP_STEP_LEAVE:
        close_windows();
        break;
    }
}

void TObjWarpBoss::update_state() {
    TObjPlayer *player;

    switch (state_step) {
    case BOSS_WARP_STEP_ENTER:
        state_timer = 150;
        state_step = BOSS_WARP_TRANSFER_STEP_WAIT;
        state_flags |= BOSS_WARP_FLAG_HOLD_STATE;
        model = warp_boss_model;
        motion = warp_boss_bml_motion;
        return;
    case BOSS_WARP_TRANSFER_STEP_WAIT:
        if (TObjWarpBossMulti::get_boss_warp_flag() == 0) {
            player = find_local_boss_warp_player(this, warp_range);
            if (player != 0) {
                release_player(local_client_id);
                confirm_area_transfer(player);
                state_step = BOSS_WARP_TRANSFER_STEP_FINISH;
            }
        }
        if (--state_timer <= 0) {
            state_step = BOSS_WARP_TRANSFER_STEP_FINISH;
        }
        break;
    case BOSS_WARP_STEP_LEAVE:
        break;
    case BOSS_WARP_TRANSFER_STEP_FINISH:
        state_flags &= ~BOSS_WARP_FLAG_HOLD_STATE;
        next_state = BOSS_WARP_STATE_BATTLE_IN_NEXT_AREA;
        break;
    }
}

void TObjWarpBoss::warp_boss_handle_window() {
    switch (state_step) {
    case BOSS_WARP_STEP_ENTER:
        state_step = BOSS_WARP_STEP_RUN;
        model = NULL;
        return;
    case BOSS_WARP_STEP_RUN:
        if (find_local_boss_warp_player(this, warp_range) != NULL) {
            if (menu_window == NULL) {
                menu_window = create_window_menu_default(get_window_layout_position(53), 7);
                if (menu_window != NULL) {
                    menu_window->add_text_entry(
                        TWindowSubStatusDisp::get_message_10(TEXT_MENU_TRANSPORTER_BATTLE_IN_NEXT_AREA), 0, 0, -1);
                    menu_window->disable_input();
                    menu_window->calc_window_size();
                    menu_window->align_menu_entry_positions();
                }
                TWindowCtrl::begin_client_keyboard_hold(local_client_id);
                request_active_window_close();
                TWindowCtrl::suppress_slot(local_client_id);
            }
        } else {
            if (menu_window != NULL) {
                menu_window->close();
                menu_window = NULL;
            }
            TWindowCtrl::end_client_keyboard_hold(local_client_id);
            TWindowCtrl::clear_flag();
            TWindowCtrl::unsuppress_slot(local_client_id);
        }
        if (player_on_dest_floor == 0) {
            next_state = BOSS_WARP_STATE_CONFIRM;
        }
        return;
    case BOSS_WARP_STEP_LEAVE:
        if (menu_window != NULL) {
            menu_window->close();
            menu_window = NULL;
        }
        TWindowCtrl::end_client_keyboard_hold(local_client_id);
        TWindowCtrl::clear_flag();
        TWindowCtrl::unsuppress_slot(local_client_id);
        break;
    }
}

void TObjWarpBoss::update_floor_switch_state() {
    switch (state_step) {
    case BOSS_WARP_STEP_ENTER:
        model = NULL;
        state_step = BOSS_WARP_STEP_RUN;
        return;
    case BOSS_WARP_STEP_RUN:
        if (key_id >= 0 && is_current_floor_switch_set((u16)key_id) == 1) {
            next_state = BOSS_WARP_STATE_CONFIRM;
        }
        return;
    case BOSS_WARP_STEP_LEAVE:
        break;
    }
}

void TObjWarpBoss::warp_player(s32 local_client_id) {
    TObjPlayer *player;

    player = get_player_by_client_id(local_client_id);
    if (player != NULL) {
        send_impose_hold(player, -1);
        obj_set_flag_20000(player);
        warp_effect_timer = 300;
    }
}

void TObjWarpBoss::release_player(s32 client) {
    TObjPlayer *player;

    player = get_player_by_client_id(client);
    if (player != NULL) {
        send_release_hold(player);
        obj_clear_flag30_20000(player);
    }
}

void TObjWarpBoss::send_cmd_6A(u16 value) {
    G_SetBossWarpState_6x6A pkt;
    pkt.init();
    pkt.header.entity_id = entity_id;
    pkt.state = value;
    pkt.send();
}

void handle_6x6A_set_boss_warp_state(G_SetBossWarpState_6x6A *packet) {
    TObjCollidable *entity;

    packet->bswap();
    entity = find_entity_by_id(packet->header.entity_id);
    if (entity != NULL) {
        ((TObjWarpBoss *)entity)->next_state = packet->state;
    }
}

void TObjWarpBoss::close_windows() {
    if (yes_no_window != NULL) {
        yes_no_window->close();
        yes_no_window = NULL;
    }
    if (menu_window != NULL) {
        menu_window->close();
        menu_window = NULL;
    }
    if (player_list_window != NULL) {
        ((TWindowBase *)player_list_window)->close();
        player_list_window = NULL;
    }
    TWindowCtrl::end_client_keyboard_hold(local_client_id);
    TWindowCtrl::clear_flag();
    TWindowCtrl::unsuppress_slot(local_client_id);
}

TObjPlayer *find_local_boss_warp_player(TObjAreaWarp *warp, f32 range) {
    s32 current_floor;
    s32 temp_r3b;
    TObjPlayer *player = get_player_by_client_id(local_client_id);
    if (player != 0) {
        current_floor = get_current_floor();
        temp_r3b = player->get_floor();
        if ((temp_r3b == current_floor) &&
            (xz_distance_squared(&warp->position, &player->position) < (range * range))) {
            return player;
        }
    }
    return 0;
}

s32 TObjWarpBoss::are_all_players_in_range() {
    s32 ok = 1;
    s32 i;
    for (i = 0; i < 4; i++) {
        TObjPlayer *p = get_player_by_client_id(i);
        if (p != 0) {
            if (p->get_floor() != get_current_floor() ||
                xz_distance_squared(&p->position, &position) > warp_range * warp_range) {
                ok = 0;
            }
        }
    }
    return ok;
}

s32 TObjWarpBossMulti::get_boss_warp_flag() {
    return ((get_main_phase() - MAIN_PHASE_ONLINE) == 0) ? TLobby::connection_lost : 0;
}

s32 TObjWarpBossMulti::is_lobby_active() {
    return is_challenge_boss_warp_disabled() ? 1 : 0;
}

s32 TObjWarpBoss::is_warp_cancelled() {
    if (TObjWarpBossMulti::is_lobby_active() == 0) {
        return 0;
    }
    if ((controller_input_state.controllers[0].stick_magnitude > 0.25f) ||
        (find_local_boss_warp_player(this, warp_range) == NULL)) {
        return 1;
    }
    return 0;
}

void TObjWarpBoss::update_warp_boss_visibility() {
    TObjPlayer *player;
    s32 can_use;

    player = get_player_by_client_id(local_client_id);
    can_use = 1;
    if ((player != NULL) && player->is_actor_dead()) {
        can_use = 0;
    }
    if ((player != NULL) && player->is_controls_locked()) {
        can_use = 0;
    }
    if (can_use == 0) {
        if (yes_no_window != NULL) {
            yes_no_window->suspend_update();
            yes_no_window->disallow_rendering();
        }
        if (menu_window != NULL) {
            menu_window->suspend_update();
            menu_window->disallow_rendering();
        }
        if (player_list_window != NULL) {
            player_list_window->suspend_update();
            player_list_window->disallow_rendering();
        }
    } else {
        if (yes_no_window != NULL) {
            yes_no_window->clear_update_suspension();
            yes_no_window->allow_rendering();
        }
        if (menu_window != NULL) {
            menu_window->clear_update_suspension();
            menu_window->allow_rendering();
        }
        if (player_list_window != NULL) {
            player_list_window->clear_update_suspension();
            player_list_window->allow_rendering();
        }
    }
}

TObjWarpBossMulti::TObjWarpBossMulti(TObject *parent, ObjectSetData *set_data) : TObjAreaWarp(parent, set_data) {
    int i;
    m_name = warp_boss_multi_name;
    dest_floor = get_boss_warp_destination();
    bodies = NULL;
    register_entity_by_id(this);
    update();
    init_warp_params();
    if (is_split_screen_active() == 1) {
        party_check = new WarpPartyCheck(&position, 19.0f);
    } else {
        party_check = NULL;
    }
    warp_range = 19.0f;
    for (i = 0; i < ARRAY_COUNT(player_in_range); i++) {
        player_in_range[i] = 0;
    }
}

TObjWarpBossMulti::~TObjWarpBossMulti() {
    unregister_object_by_id();
}

void TObjWarpBossMulti::run_task() {
    s32 i;
    TObjPlayer *pl;
    f32 r;

    for (i = 0; i < ARRAY_COUNT(player_in_range); i++) {
        pl = player_slot_table[i];
        if (pl != NULL && pl->is_locally_controlled()) {
            if (pl->get_floor() == get_current_floor()) {
                if (xz_distance_squared(&pl->position, &position) <= (r = 25.0f + warp_range) * r) {
                    if (pl->is_warp_enabled()) {
                        player_in_range[i] = 1;
                        pl->disable_warp();
                    }
                } else if (!pl->is_warp_enabled()) {
                    if (player_in_range[i] != 0) {
                        player_in_range[i] = 0;
                        pl->enable_warp();
                    }
                }
            }
        }
    }
    if (key_id >= 0) {
        if (is_current_floor_switch_set((u16)key_id) == 1) {
            state = WARP_BOSS_MULTI_STATE_USABLE;
        } else {
            state = WARP_BOSS_MULTI_STATE_WAIT_FLOOR_SWITCH;
        }
    }
    switch (state) {
    case WARP_BOSS_MULTI_STATE_WAIT_FLOOR_SWITCH:
        frame += frame_step;
        if (frame > (motion->nbFrame - 1)) {
            frame = 0.0f;
        }
        break;
    case WARP_BOSS_MULTI_STATE_USABLE:
        frame += frame_step;
        if (frame > (bml_motion->nbFrame - 1)) {
            frame = 0.0f;
        }
        handle_area_selection();
        break;
    }
}

void TObjWarpBossMulti::render() {
    if ((s32)dest_floor == 14) {
        if (xz_distance_squared(&camera_ctrl_instance->pos, &position) > 160000.0f) {
            return;
        }
    } else if (update_object_view_visibility(400.0f, 40.0f) == 0) {
        return;
    }
    push_matrix();
    post_translate_matrix(&position.x);
    rotate_matrix_y(NULL, rotation.y);
    set_texture_list(model_handle);
    draw_ginja_object(base_model);
    begin_effect_render();
    set_texture_list(effect_textures);
    switch (state) {
    case WARP_BOSS_MULTI_STATE_WAIT_FLOOR_SWITCH:
        draw_ginja_model_with_motion(confirmation_model, motion, frame);
        break;
    case WARP_BOSS_MULTI_STATE_USABLE:
        draw_ginja_model_with_motion(warp_model, bml_motion, frame);
        break;
    }
    end_effect_render();
    pop_matrix();
}

void TObjWarpBossMulti::debug_print_area_num() {
    update();
    set_debug_text_color(0xFF00FF);
    if (get_current_floor_area() == AREA_PIONEER2_EP1) {
        debug_printf_at(0x130020, debug_next_stage_label);
    }
    debug_printf_at(0x130021, debug_key_id_format, key_id);
    set_debug_text_color(0xF0F0F0FF);
}

void TObjWarpBossMulti::update() {
    s32 raw_key_id;

    if (get_current_floor_area() == AREA_PIONEER2_EP1) {
        key_id = -1;
    } else {
        raw_key_id = set_params[1];
        if ((raw_key_id < 0) || (raw_key_id > 0xFF)) {
            key_id = -1;
        } else {
            key_id = raw_key_id;
        }
    }
    if (key_id >= 0) {
        state = WARP_BOSS_MULTI_STATE_WAIT_FLOOR_SWITCH;
        return;
    }
    state = WARP_BOSS_MULTI_STATE_USABLE;
}

void TObjWarpBossMulti::init_warp_params() {
    base_model = get_boss_warp_base_model();
    confirmation_model = get_boss_warp_confirmation_model();
    warp_model = get_boss_warp_model();
    motion = get_boss_warp_motion();
    bml_motion = get_boss_warp_bml_motion();
    model_handle = get_boss_warp_base_textures();
    effect_textures = get_boss_warp_effect_textures();
    frame = 0.0f;
    frame_step = 4.0f;
}

void *TObjWarpBossMulti::create(ObjectSetData *set_data) {
    return new TObjWarpBossMulti(tl_05, set_data);
}
