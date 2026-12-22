#include "types.h"
#include <string.h>
#include "pso/system/TextGroup.h"
#include "pso/ui/window/TWindowBase.h"
#include "pso/ui/window/TWindowMenu.h"
#include "pso/object/warp/TObjWarpBossMulti.h"
#include "pso/technique/TTecLukerCol.h"
#include "pso/ui/window/TWindowMessageYesNo.h"
#include "pso/object/warp/TObjCityMainWarpChallenge.h"
#include "pso/object/warp/BossWarpState.h"
#include "pso/object/warp/TObjCityMainWarp.h"
#include "pso/player/TObjPlayer.h"
#include "pso/ui/window/TWindowSubComCard.h"
#include "pso/ui/window/TWindowSubTradeMain.h"
#include "pso/ui/city/THunterGuildSeqOffline.h"
#include "pso/network/TLobby.h"
#include "pso/ui/window/TWindowCtrl.h"
#include "pso/ui/chat/TWindowSubShortMail.h"
#include "pso/ui/window/TWindowSubStatusDisp.h"
#include <ginja/GinjaMaterial.h>
#include <ginja/MatrixStack.h>
#include "pso/object/base/TObjMotion.h"
#include "pso/effect/particle/TParticleCtrl.h"
#include "pso/object/base/ActorCollision.h"
#include "pso/system/BmlResource.h"
#include "pso/system/NinjaTypes.h"
#include "pso/npc/TObjNpcEnemy.h"
#include <ginja/TextureState.h>
#include "pso/map/FloorArea.h"
#include "pso/system/SoundEffect.h"
#include "pso/player/PlayerCommands.h"
#include "pso/object/base/TObjAction.h"
#include <ginja/DebugFont.h>
#include "pso/system/task/TObject.h"
#include "pso/ui/keyboard/SystemBootInit.h"
#include "pso/ui/window/TWindowCheckBox.h"
#include "pso/ui/window/WindowLayout.h"
#include <ginja/ModelDrawContext.h>
#include <ginja/MatrixReflect.h>
#include "pso/network/client_id.h"
#include "pso/camera/TCameraCtrl.h"
#include "pso/render/NinjaUtil.h"
#include "pso/player/PlayerSlots.h"
#include "pso/ui/window/TWindowCondition.h"
#include "pso/enemy/TObjEnemyCustom.h"
#include "pso/object/switch/TSwitch.h"
#include "pso/boss/volopt/TObjVoloptCage.h"
#include "pso/ui/window/WindowMenuFactory.h"
#include "pso/ui/frontend/TAdChrSelASlotGC.h"
#include "pso/network/protocol/subcmd_6x.h"
#include "pso/network/protocol/protocol_types.h"
#include "pso/object/warp/ForestWarpResources.h"
#include "pso/network/TGameProtocol.h"
#include "pso/system/byteswap.h"
#include "pso/ui/window/TWindowMenuIconLine.h"
#include "ArrayCount.h"

const char *TObjCityMainWarpChallenge::class_name = "TObjCityMainWarpChallenge";
s32 city_main_warp_destination_id;
static const char debug_next_stage_format[] = "<- NEXT STAGE No.%d";
static const char debug_key_id_format_challenge[] = "<- KEY ID : %d";

void TWindowMenuIconLine::disable_input() {
    state_flags |= 0x40;
}

void TWindowMenuIconLine::set_close_flag() {
    state_flags |= 0x80;
}

int TWindowSubTradeMain::get_warp_state() {
    return quest_warp_enabled;
}

void G_SetBossWarpState_6x6A::init() {
    header.subcommand = SUBCMD_6x6A_SET_BOSS_WARP_STATE;
    header.size = 2;
}

void G_SetBossWarpState_6x6A::bswap() {
    ((G_ClientIDHeader *)&header)->bswap();
    bswap_16((u16 *)&state);
    bswap_16(&unused);
}

void G_SetBossWarpState_6x6A::send() {
    bswap();
    send_subcommand(this);
}

TObjCityMainWarpChallenge::TObjCityMainWarpChallenge(TObject *parent, ObjectSetData *set_data)
    : TObjAreaWarp(parent, set_data) {
    m_name = class_name;
    frame = 0.0f;
    warp_range = 19.0f;
    dest_floor = set_params[0];
    city_main_warp_destination_id = dest_floor;
    bodies = NULL;
    register_entity_by_id();
    player_list_window = NULL;
    yes_no_window = NULL;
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
    model = model_archive->models[0].model;
    motion = model_archive->motions[5].motion;
    if (field_collider != NULL) {
        field_collider->queue_destruction();
        field_collider = NULL;
    }
    for (int i = 0; i < ARRAY_COUNT(player_in_range); i++) {
        player_in_range[i] = 0;
    }
}

TObjCityMainWarpChallenge::~TObjCityMainWarpChallenge() {
    unregister_object_by_id();
    close_windows();
}

void TObjCityMainWarpChallenge::run_task() {
    if (check_demo_mode() != 1) {
        if (!(state_flags & BOSS_WARP_FLAG_HOLD_STATE) && state != next_state) {
            if (state_step != BOSS_WARP_STEP_LEAVE) {
                state_step = BOSS_WARP_STEP_LEAVE;
                update_state();
            }
            state = next_state;
            state_step = BOSS_WARP_STEP_ENTER;
        }
        count_players_in_warp_radius();
        update_state();
        if (motion != NULL) {
            frame += 4.0f;
            if ((1.0f + frame) >= (f32)motion->nbFrame) {
                frame = 0.0f;
            }
        }
    }
}

void TObjCityMainWarpChallenge::render() {
    if (dest_floor == 14) {
        if (xz_distance_squared(&camera_ctrl_instance->pos, &this->position) > 160000.0f) {
            return;
        }
    } else if (update_object_view_visibility(400.0f, 40.0f) == 0) {
        return;
    }
    set_texture_list(texture_list);
    push_matrix();
    post_translate_matrix(&this->position.x);
    rotate_matrix_y(0, this->rotation.y);
    draw_ginja_object(model_archive->models[12].model);
    begin_effect_render();
    draw_ginja_model_with_motion(model_archive->models[0].model, model_archive->motions[5].motion, frame);
    end_effect_render();
    pop_matrix();
}

void TObjCityMainWarpChallenge::debug_print_area_num() {
    s32 v = set_params[1];
    if (v < 0 || v > 0xFF) {
        key_id = -1;
    } else {
        key_id = v;
    }
    set_debug_text_color(0xFF00FF);
    if (get_current_floor_area() == AREA_PIONEER2_EP1) {
        debug_printf_at(0x130020, debug_next_stage_format, set_params[0]);
    }
    debug_printf_at(0x130021, debug_key_id_format_challenge, key_id);
}

void TObjCityMainWarpChallenge::update_state() {
    switch (state) {
    case BOSS_WARP_STATE_CONFIRM:
        update_challenge_state();
        return;
    case BOSS_WARP_STATE_ACTIVATED:
        update_warp_sequence();
        return;
    case BOSS_WARP_STATE_AREA_TRANSFER:
        update_area_transfer();
        return;
    case BOSS_WARP_STATE_BATTLE_IN_NEXT_AREA:
        update_warp_window();
        return;
    case BOSS_WARP_STATE_WAIT_FLOOR_SWITCH:
        update_floor_switch_state();
        return;
    }
}

void TObjCityMainWarpChallenge::update_warp_dialogs() {
    s32 i;
    s32 j;
    u32 color;
    TObjPlayer *player;
    f32 pos[2];

    switch (this->state) {
    case BOSS_WARP_STATE_CONFIRM:
        if (this->yes_no_window == 0) {
            this->yes_no_window = TWindowMessageYesNo::create(this, local_client_id, NULL, NULL);
            if (this->yes_no_window != 0) {
                this->yes_no_window->open_yes_no_prompt_with_text(
                    TWindowSubStatusDisp::get_message_10(TEXT_MENU_TRANSPORTER_CONFIRM_PLAYERS),
                    get_window_layout_position(54), 368.0f);
                this->yes_no_window->set_menu_selected_index(1);
                this->yes_no_window->set_choice_menu_flag70_bit10();
                TWindowCtrl::begin_client_keyboard_hold(local_client_id);
                request_active_window_close();
                TWindowCtrl::suppress_slot(local_client_id);
            }
        }
        break;
    case BOSS_WARP_STATE_ACTIVATED:
        if (this->yes_no_window == 0) {
            this->yes_no_window = TWindowMessageYesNo::create(this, local_client_id, NULL, NULL);
            if (this->yes_no_window != 0) {
                initialize_option_dialog(this->yes_no_window,
                                         TWindowSubStatusDisp::get_message_10(TEXT_MENU_TRANSPORTER_ACTIVATED),
                                         get_window_layout_position(54), 368.0f);
            }
        }
        break;
    }
    if (this->player_list_window == 0) {
        pos[0] = 229.0f;
        pos[1] = 104.0f;
        this->player_list_window = create_check_box_window_for_local_client(get_window_layout_position(52), pos);
        if (this->player_list_window != 0) {
            this->player_list_window->disable_input();
            this->player_list_window->set_close_flag();
            for (i = 0; i < this->player_count; i++) {
                this->player_list_window->dispatch_without_flags(this->player_names[i], i);
            }
        }
        request_active_window_close();
    }
    if (this->player_list_window != 0) {
        for (j = 0; j < this->player_count; j++) {
            this->player_list_window->advance_matching_entries(this->player_in_range[j] != 0, j);
            color = 0xF0F0F0FF;
            if (this->state == BOSS_WARP_STATE_ACTIVATED && (player = get_player_by_client_id(j)) != NULL &&
                (player)->check_player_flag1()) {
                color = 0xFFFF00FF;
            }
            this->player_list_window->set_item_color(color, j);
        }
    }
}

void TObjCityMainWarpChallenge::count_players_in_warp_radius() {
    s32 i;
    s32 inside;
    TObjPlayer *pl;
    s32 room;
    s32 old = player_count;
    TObjPlayer *pl2;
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
    if (old != player_count && player_list_window != 0) {
        ((TWindowBase *)player_list_window)->close();
        player_list_window = 0;
    }
    pl2 = get_player_by_client_id(local_client_id);
    if (pl2 != NULL && pl2->get_floor() == get_current_floor()) {
        if (xz_distance_squared(&pl2->position, &position) <= (25.0f + warp_range) * (25.0f + warp_range)) {
            if (pl2->is_warp_enabled()) {
                pl2->disable_warp();
            }
        } else if (!pl2->is_warp_enabled()) {
            pl2->enable_warp();
        }
    }
}

void TObjCityMainWarpChallenge::update_challenge_state() {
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
        model = model_archive->models[0].model;
        motion = model_archive->motions[5].motion;
        break;
    case BOSS_WARP_CONFIRM_STEP_WAIT_PLAYER:
        if (find_local_city_warp_player(this, warp_range) != 0) {
            update_warp_dialogs();
            trigger_warp_effect(local_client_id);
            state_step = BOSS_WARP_CONFIRM_STEP_ASK;
            break;
        }
        if (menu_window != NULL) {
            menu_window->close();
            menu_window = NULL;
        }
        if (player_list_window != 0) {
            ((TWindowBase *)player_list_window)->close();
            player_list_window = 0;
        }
        break;
    case BOSS_WARP_CONFIRM_STEP_ASK:
        update_warp_dialogs();
        if (yes_no_window != 0) {
            if (yes_no_window->is_cancelled()) {
                state_step = BOSS_WARP_CONFIRM_STEP_RELEASE;
            } else if (yes_no_window->is_child_visible()) {
                r = yes_no_window->get_selected_value();
                if (r == 0) {
                    trigger_warp_effect(local_client_id);
                    warp_triggered = 1;
                    send_6x6A_set_boss_warp_state(BOSS_WARP_STATE_ACTIVATED);
                    state_step = BOSS_WARP_CONFIRM_STEP_SENT;
                } else if (r == 1) {
                    state_step = BOSS_WARP_CONFIRM_STEP_RELEASE;
                }
            }
        }
        if (TWindowSubTradeMain::get_warp_state() != 0 && get_main_phase() == MAIN_PHASE_ONLINE &&
            is_local_client_floor_leader() && are_all_players_in_range()) {
            send_6x6A_set_boss_warp_state(BOSS_WARP_STATE_AREA_TRANSFER);
            state_step = BOSS_WARP_CONFIRM_STEP_SENT;
        }
        if (state_step != BOSS_WARP_CONFIRM_STEP_ASK) {
            close_windows();
        }
        break;
    case BOSS_WARP_CONFIRM_STEP_RELEASE:
        release_warp_effect(local_client_id);
        state_step = BOSS_WARP_CONFIRM_STEP_WAIT_PLAYER_LEAVE;
        break;
    case BOSS_WARP_CONFIRM_STEP_WAIT_PLAYER_LEAVE:
        if (find_local_city_warp_player(this, warp_range) == 0) {
            state_step = BOSS_WARP_CONFIRM_STEP_WAIT_PLAYER;
            break;
        }
        if (TWindowSubTradeMain::get_warp_state() != 0 && get_main_phase() == MAIN_PHASE_ONLINE &&
            is_local_client_floor_leader() && are_all_players_in_range()) {
            send_6x6A_set_boss_warp_state(BOSS_WARP_STATE_AREA_TRANSFER);
            state_step = BOSS_WARP_CONFIRM_STEP_SENT;
        }
        break;
    case BOSS_WARP_CONFIRM_STEP_SENT:
        break;
    case BOSS_WARP_STEP_LEAVE:
        close_windows();
        break;
    }
}

void TObjCityMainWarpChallenge::update_warp_sequence() {
    s32 r;
    switch (this->state_step) {
    case BOSS_WARP_STEP_ENTER:
        this->warp_countdown = 300;
        play_sound_effect(0x40003205, &this->position, 0, 0);
        this->state_step = BOSS_WARP_ACTIVATED_STEP_COUNTDOWN;
        this->model = model_archive->models[0].model;
        this->motion = model_archive->motions[5].motion;
        break;
    case BOSS_WARP_ACTIVATED_STEP_COUNTDOWN:
        if (find_local_city_warp_player(this, this->warp_range) != 0) {
            this->update_warp_dialogs();
            if (this->warp_triggered == 0) {
                this->trigger_warp_effect(local_client_id);
                this->warp_triggered = 1;
            }
        }
        if (TWindowSubTradeMain::get_warp_state() != 0) {
            warp_countdown--;
            if (is_local_client_floor_leader()) {
                if (this->warp_countdown <= 0) {
                    r = 1;
                } else {
                    r = this->are_all_players_in_range();
                }
                if (r != 0) {
                    this->send_6x6A_set_boss_warp_state(BOSS_WARP_STATE_AREA_TRANSFER);
                    this->state_step = BOSS_WARP_ACTIVATED_STEP_SENT;
                }
            }
        }
        break;
    case BOSS_WARP_ACTIVATED_STEP_SENT:
        break;
    case BOSS_WARP_STEP_LEAVE:
        close_windows();
        break;
    }
}

void TObjCityMainWarpChallenge::update_area_transfer() {
    TObjPlayer *player;

    switch (state_step) {
    case BOSS_WARP_STEP_ENTER:
        state_timer = 150;
        state_step = BOSS_WARP_TRANSFER_STEP_WAIT;
        state_flags |= BOSS_WARP_FLAG_HOLD_STATE;
        model = model_archive->models[0].model;
        motion = model_archive->motions[5].motion;
        return;
    case BOSS_WARP_TRANSFER_STEP_WAIT:
        if (TObjCityMainWarp::get_phase_flag() == 0) {
            player = find_local_city_warp_player(this, warp_range);
            if (player != NULL) {
                release_warp_effect(local_client_id);
                dest_floor = city_main_warp_destination_id;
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

void TObjCityMainWarpChallenge::update_warp_window() {
    switch (state_step) {
    case BOSS_WARP_STEP_ENTER:
        state_step = BOSS_WARP_STEP_RUN;
        model = NULL;
        return;
    case BOSS_WARP_STEP_RUN:
        if (find_local_city_warp_player(this, warp_range) != NULL) {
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

void TObjCityMainWarpChallenge::update_floor_switch_state() {
    switch (state_step) {
    case BOSS_WARP_STEP_ENTER:
        model = NULL;
        state_step = BOSS_WARP_STEP_RUN;
        break;
    case BOSS_WARP_STEP_RUN:
        if (key_id >= 0 && is_current_floor_switch_set((u16)key_id) == 1) {
            next_state = BOSS_WARP_STATE_CONFIRM;
        }
        break;
    case BOSS_WARP_STEP_LEAVE:
        break;
    }
}

void TObjCityMainWarpChallenge::trigger_warp_effect(s32 client) {
    TObjPlayer *player;

    player = get_player_by_client_id(client);
    if (player != NULL) {
        send_impose_hold(player, -1);
        disable_actions(player);
        this->warp_effect_timer = 300;
    }
}

void TObjCityMainWarpChallenge::release_warp_effect(s32 client) {
    TObjPlayer *player;

    player = get_player_by_client_id(client);
    if (player != NULL) {
        send_release_hold(player);
        enable_actions(player);
    }
}

void TObjCityMainWarpChallenge::send_6x6A_set_boss_warp_state(u16 value) {
    G_SetBossWarpState_6x6A pkt;
    pkt.init();
    pkt.header.entity_id = entity_id;
    pkt.state = value;
    pkt.send();
}

void TObjCityMainWarpChallenge::close_windows() {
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

TObjPlayer *find_local_city_warp_player(TObjAreaWarp *warp, f32 range) {
    TObjPlayer *player = get_player_by_client_id(local_client_id);
    if (player != NULL) {
        s32 current_floor = get_current_floor();
        s32 player_floor = player->get_floor();
        if ((player_floor == current_floor) &&
            (xz_distance_squared(&warp->position, &player->position) < (range * range))) {
            return player;
        }
    }
    return NULL;
}

s32 TObjCityMainWarpChallenge::are_all_players_in_range() {
    s32 r = 1;
    s32 i;
    TObjPlayer *p;
    for (i = 0; i < 4; i++) {
        p = get_player_by_client_id(i);
        if (p != 0) {
            if (p->get_floor() != get_current_floor() ||
                xz_distance_squared(&p->position, &position) > this->warp_range * this->warp_range) {
                r = 0;
            }
        }
    }
    return r;
}

s32 TObjCityMainWarp::get_phase_flag() {
    return ((get_main_phase() - MAIN_PHASE_ONLINE) == 0) ? TLobby::connection_lost : 0;
}
