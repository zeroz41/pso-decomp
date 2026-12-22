#include "pso/player/TPlyDispData.h"
#include "pso/item/item_create.h"
#include "pso/ui/window/WindowMenuFactory.h"
#include "pso/ui/city/JudgeItem.h"
#include "pso/ui/city/TShopJudgmentItemWindow.h"
#include "pso/ui/window/TWindowMenuIconLine.h"
#include "pso/ui/window/TWindowBase.h"
#include "types.h"
#include "pso/ui/window/WindowLayout.h"
#include "pso/ui/city/TShopItemTecSequence.h"
#include "pso/ui/window/TWindowShop.h"
#include "pso/object/base/TObjAction.h"
#include "pso/item/TItemIdCounters.h"
#include "pso/ui/CounterTextLookup.h"
#include "pso/network/client_id.h"
#include "pso/system/SoundEffect.h"
#include "pso/audio/SoundRequests.h"
#include "pso/audio/MusicControl.h"
#include "pso/network/protocol/protocol_types.h"
#include "pso/ui/city/TShopArmorListWindow.h"
#include "pso/ui/window/TWindowAddition.h"
#include "pso/ui/window/TWindowSubComCardList.h"
#include "pso/ui/city/TShopWindowBase.h"
#include "pso/ui/window/TWindowMenu.h"
#include "pso/ui/window/TWindowSubShortCutList.h"
#include "pso/item/TItem.h"
#include "pso/network/TLobby.h"
#include "pso/ui/window/TWindowHelpItem.h"
#include "pso/ui/window/TWindowShortListCtrl.h"
#include "pso/ui/window/TWindowSubComCard.h"
#include "pso/ui/window/TWindowSubItem.h"
#include "pso/ui/window/TWindowSubMag.h"
#include "pso/ui/window/TWindowLoadItemTexture.h"
#include "pso/ui/window/TWindowSubTradeMain.h"
#include "pso/player/TObjPlayer.h"
#include "pso/ui/Language.h"
#include "pso/system/task/TObject.h"
#include <string.h>
#include "pso/player/PlayerCommands.h"
#include "pso/player/TPlyItem.h"
#include "pso/object/base/TObjBase.h"
#include "pso/system/GameModeQueries.h"
#include "pso/ui/hud/SplitScreenQuery.h"

int get_shop_value() {
    return item_appraisal_score;
}

const char *shop_judgment_item_window_class_name = "TShopJudgmentItemWindow";

TShopJudgmentItemWindow::TShopJudgmentItemWindow(TObject *parent, TShopWindowBase *sequence, TObjPlayer *player)
    : TShopWindowBase(parent) {
    m_name = shop_judgment_item_window_class_name;
    this->unused_144 = 0;
    this->item_count = 0;
    this->unused_150 = 0;
    this->player = player;
    this->item_list = NULL;
    this->yes_no_menu = NULL;
    this->help_window = NULL;
    this->texture_window = NULL;
    this->result_item = NULL;
    this->sequence = sequence;
    this->m_16c = NULL;
    this->on_cancel = NULL;
    this->on_close = NULL;
}

TShopJudgmentItemWindow::~TShopJudgmentItemWindow() {
    if (item_list != NULL) {
        item_list->close();
        item_list = NULL;
    }
    if (texture_window != NULL) {
        texture_window->close();
        texture_window = NULL;
    }
    if (yes_no_menu != NULL) {
        yes_no_menu->close();
        yes_no_menu = NULL;
    }
    if (result_item != NULL) {
        result_item->queue_destruction();
        result_item = NULL;
    }
}

void TShopJudgmentItemWindow::update_state() {
    switch (this->state) {
    case JUDGMENT_ITEM_WINDOW_BUILD_ITEM_LIST:
        close();
        build_item_list();
        return;
    case JUDGMENT_ITEM_WINDOW_SELECT_ITEM:
        handle_input();
        return;
    case JUDGMENT_ITEM_WINDOW_FEE_CONFIRM:
        handle_judge_confirm();
        return;
    case JUDGMENT_ITEM_WINDOW_EXAMINING:
        create_result_windows();
        return;
    case JUDGMENT_ITEM_WINDOW_ACCEPT_RESULT_CHOICE:
        update_judge_confirm();
        return;
    case JUDGMENT_ITEM_WINDOW_PAID_ANYWAY_ACK:
        update();
        return;
    case JUDGMENT_ITEM_WINDOW_PAY_ANYWAY_CHOICE:
        handle_pay_confirm();
        return;
    case JUDGMENT_ITEM_WINDOW_EQUIP_NOW_CHOICE:
        handle_equip_prompt();
        return;
    case JUDGMENT_ITEM_WINDOW_CANCELLED:
        invoke_on_cancel_and_destroy();
        return;
    case JUDGMENT_ITEM_WINDOW_CALLBACK_16C_UNUSED:
        invoke_callback_16C_and_destroy();
        return;
    case JUDGMENT_ITEM_WINDOW_CLOSED:
        invoke_on_close_and_destroy();
    default:
        return;
    }
}

void TShopJudgmentItemWindow::close() {
    if (this->result_item != NULL) {
        this->result_item->queue_destruction();
        this->result_item = NULL;
    }
}

void TShopJudgmentItemWindow::build_item_list() {
    TItem *items[32];
    s32 n;
    s32 i;
    TItem *it;
    s32 j;
    s32 k;
    memset(entries, 0, sizeof(entries));
    n = player->inventory_objects->apply_shop_judgment(items);
    item_count = 0;
    for (i = 0; i < n; i++) {
        it = items[i];
        if (it != NULL && !it->is_identified()) {
            entries[item_count++].set(items[i], i);
        }
    }
    if (item_count != 0) {
        set_state(JUDGMENT_ITEM_WINDOW_SELECT_ITEM);
    } else {
        send_message(TEKKER_TEXT_NO_UNIDENTIFIED_ITEMS, 1);
        set_state(JUDGMENT_ITEM_WINDOW_CLOSED);
        return;
    }
    if (item_list == NULL) {
        item_list = create_item_list_window(get_appraisal_text(TEKKER_TEXT_TITLE), item_count, player->get_entity_id());
        for (j = 0; j < item_count; j++) {
            item_list->add_list_entry(entries[j].item, j);
        }
        item_list->calc_content_extent();
        return;
    }
    item_list->reset_list();
    for (k = 0; k < item_count; k++) {
        item_list->add_list_entry(entries[k].item, k);
    }
    item_list->calc_content_extent();
    item_list->clear_decided();
}

void TShopJudgmentItemWindow::handle_input() {
    if (is_cancel_pressed()) {
        set_state(JUDGMENT_ITEM_WINDOW_CANCELLED);
        play_sound_effect(0x52D01, 0, 0, 0);
        return;
    }
    if (is_decide_pressed()) {
        this->yes_no_menu =
            create_yes_no_window(get_window_layout_position(43), this->player->get_entity_id(), NULL, NULL);
        this->yes_no_menu->set_position_xy(get_scale(), get_scale());
        send_message(TEKKER_TEXT_FEE_CONFIRM, 1);
        set_state(JUDGMENT_ITEM_WINDOW_FEE_CONFIRM);
        play_sound_effect(0x52D01, 0, 0, 0);
    }
}

void TShopJudgmentItemWindow::handle_judge_confirm() {
    s32 selected_menu_value;
    s32 cursor;
    if (is_message_ready()) {
        if ((yes_no_menu != NULL) && yes_no_menu->is_decided()) {
            selected_menu_value = yes_no_menu->get_selected_value();
            if ((selected_menu_value == 0) && (item_list != NULL)) {
                if (this->player->get_actor_meseta() < 100) {
                    yes_no_menu->close();
                    this->yes_no_menu = NULL;
                    send_message(TEKKER_TEXT_NOT_ENOUGH_MESETA, 1);
                    set_state(JUDGMENT_ITEM_WINDOW_CLOSED);
                    return;
                }
                cursor = item_list->get_cursor_value();
                if (entries[cursor].item->copy_to_item_data(&selected_item) != 0) {
                    this->at_tekker = entries[cursor].item->is_at_tekker();
                    judged_item.copy_from(&selected_item);
                    update_item_appraisal(&judged_item);
                    this->timer = 95;
                    if (item_list != NULL) {
                        item_list->close();
                        this->item_list = NULL;
                    }
                    play_cue_stream_file("j_kantei.adx");
                }
                yes_no_menu->close();
                this->yes_no_menu = NULL;
                send_message(TEKKER_TEXT_EXAMINING, 1);
                set_state(JUDGMENT_ITEM_WINDOW_EXAMINING);
                return;
            }
            if (selected_menu_value == 1) {
                yes_no_menu->close();
                this->yes_no_menu = NULL;
                send_message(TEKKER_TEXT_CHANGE_ITEM, 1);
                set_state(JUDGMENT_ITEM_WINDOW_SELECT_ITEM);
                item_list->clear_decided();
                return;
            }
        }
        if ((yes_no_menu != NULL) && yes_no_menu->is_cancelled()) {
            yes_no_menu->close();
            this->yes_no_menu = NULL;
            send_message(TEKKER_TEXT_CHANGE_ITEM, 1);
            set_state(JUDGMENT_ITEM_WINDOW_SELECT_ITEM);
            item_list->clear_decided();
        }
    }
}

void TShopJudgmentItemWindow::create_result_windows() {
    s32 frames = this->timer - 1;
    this->timer = frames;
    if (frames <= 0) {
        if (this->item_list == NULL) {
            switch (current_language) {
            case LANGUAGE_JAPANESE:
                this->item_list =
                    create_item_list_window("\x8A\xD3\x92\xE8\x8C\x8B\x89\xCA", 1, this->player->get_entity_id());
                break;
            case LANGUAGE_ENGLISH:
            case LANGUAGE_GERMAN:
            case LANGUAGE_FRENCH:
            case LANGUAGE_SPANISH:
            default:
                this->item_list = create_item_list_window("Result", 1, this->player->get_entity_id());
                break;
            }
            judged_item.clear_unidentified_flag();
            this->judged_item.id = advance_item_id_counter((u16)local_client_id);
            this->result_item = construct_item(&judged_item);
            this->item_list->add_list_entry(this->result_item, 0);
            this->item_list->set_flag70_bit10();
            this->item_list->disable_input();
            this->item_list->set_close_flag();
            this->item_list->calc_content_extent();
        }
        if (this->texture_window == NULL) {
            this->texture_window =
                TWindowLoadItemTexture::create(get_window_layout_position(48), this->player->get_entity_id());
            this->texture_window->set_mag_slot_state(&judged_item);
        }
        if (this->help_window == NULL) {
            this->help_window = new TWindowHelpItem(get_window_layout_position(39), this->player->get_entity_id());
            if ((this->help_window != NULL) && (get_active_view_count() > 2)) {
                this->help_window->set_scale(0.75f, 0.75f);
            }
            this->help_window->set_displayed_item_colored(&judged_item);
        }
        send_message(TEKKER_TEXT_ACCEPT_RESULT, 1);
        set_state(JUDGMENT_ITEM_WINDOW_ACCEPT_RESULT_CHOICE);
    }
}

void TShopJudgmentItemWindow::update_judge_confirm() {
    s32 selected_menu_value;
    if (is_message_ready()) {
        if (yes_no_menu == NULL) {
            yes_no_menu = create_yes_no_window(get_window_layout_position(43), player->get_entity_id(), NULL, NULL);
            yes_no_menu->set_position_xy(get_scale(), get_scale());
        }
        if ((yes_no_menu != NULL) && yes_no_menu->is_decided()) {
            selected_menu_value = yes_no_menu->get_selected_value();
            if (selected_menu_value == 0) {
                if (texture_window != NULL) {
                    texture_window->close();
                    texture_window = NULL;
                }
                if (item_list != NULL) {
                    item_list->close();
                    item_list = NULL;
                }
                if (help_window != NULL) {
                    help_window->close();
                    help_window = NULL;
                }
                player->try_spend_actor_meseta(100);
                if (check_equip_requirements(player, &judged_item, NULL) != 0) {
                    send_message(TEKKER_TEXT_EQUIP_NOW, 1);
                    yes_no_menu->close();
                    yes_no_menu = NULL;
                    set_state(JUDGMENT_ITEM_WINDOW_EQUIP_NOW_CHOICE);
                    return;
                }
                delete_item(player, selected_item.id, 1);
                judged_item.id = selected_item.id;
                player->request_inventory_item(&judged_item);
                set_judgment_target_flag(&judged_item);
                send_message(TEKKER_TEXT_ANYTHING_ELSE, 1);
                yes_no_menu->close();
                yes_no_menu = NULL;
                if (get_shop_value() > 0) {
                    play_cue_stream_file("miniclear.adx");
                }
                set_state(JUDGMENT_ITEM_WINDOW_BUILD_ITEM_LIST);
                return;
            }
            if (selected_menu_value == 1) {
                yes_no_menu->close();
                yes_no_menu = NULL;
                send_message(TEKKER_TEXT_PAY_ANYWAY, 1);
                set_state(JUDGMENT_ITEM_WINDOW_PAY_ANYWAY_CHOICE);
                return;
            }
        }
        if ((yes_no_menu != NULL) && yes_no_menu->is_cancelled()) {
            yes_no_menu->close();
            yes_no_menu = NULL;
            send_message(TEKKER_TEXT_PAY_ANYWAY, 1);
            set_state(JUDGMENT_ITEM_WINDOW_PAY_ANYWAY_CHOICE);
        }
    }
}

void TShopJudgmentItemWindow::handle_equip_prompt() {
    f32 y;
    s32 sel;
    s32 id;
    TItem *item;
    TItem *equipped;

    if (this->is_message_ready()) {
        if (yes_no_menu == NULL) {
            id = player->get_entity_id();
            yes_no_menu = create_yes_no_window(get_window_layout_position(43), id, NULL, NULL);
            yes_no_menu->set_selected_index(0);
            y = get_scale();
            yes_no_menu->set_position_xy(get_scale(), y);
        }
        if (yes_no_menu != NULL && yes_no_menu->is_decided()) {
            sel = yes_no_menu->get_selected_value();
            if (sel == 0) {
                if (texture_window != NULL) {
                    texture_window->close();
                    texture_window = NULL;
                }
                if (item_list != NULL) {
                    item_list->close();
                    item_list = NULL;
                }
                if (help_window != NULL) {
                    help_window->close();
                    help_window = NULL;
                }
                yes_no_menu->close();
                yes_no_menu = NULL;
                delete_item(player, selected_item.id, 1);
                judged_item.id = selected_item.id;
                player->request_inventory_item(&judged_item);
                set_judgment_target_flag(&judged_item);
                item = find_item_by_id(judged_item.id);
                if (item != NULL && (equipped = player->get_equipped_item(item->get_attach_slot())) != NULL) {
                    player->send_6x26_unequip_item(equipped->get_item_id());
                }
                send_6x25_equip_item(player, judged_item.id, 0);
                send_message(TEKKER_TEXT_ANYTHING_ELSE, 1);
                if (get_shop_value() > 0) {
                    play_cue_stream_file("miniclear.adx");
                }
                set_state(JUDGMENT_ITEM_WINDOW_BUILD_ITEM_LIST);
            }
            if (sel == 1) {
                yes_no_menu->close();
                yes_no_menu = NULL;
                delete_item(player, selected_item.id, 1);
                judged_item.id = selected_item.id;
                player->request_inventory_item(&judged_item);
                set_judgment_target_flag(&judged_item);
                send_message(TEKKER_TEXT_ANYTHING_ELSE, 1);
                if (get_shop_value() > 0) {
                    play_cue_stream_file("miniclear.adx");
                }
                set_state(JUDGMENT_ITEM_WINDOW_BUILD_ITEM_LIST);
            }
        }
        if (yes_no_menu != NULL && yes_no_menu->is_cancelled()) {
            yes_no_menu->close();
            yes_no_menu = NULL;
            delete_item(player, selected_item.id, 1);
            judged_item.id = selected_item.id;
            player->request_inventory_item(&judged_item);
            set_judgment_target_flag(&judged_item);
            send_message(TEKKER_TEXT_ANYTHING_ELSE, 1);
            if (get_shop_value() > 0) {
                play_cue_stream_file("miniclear.adx");
            }
            set_state(JUDGMENT_ITEM_WINDOW_BUILD_ITEM_LIST);
        }
    }
}

void TShopJudgmentItemWindow::update() {
    s32 c = this->timer - 1;
    this->timer = c;
    if (c > 0) {
        return;
    }
    if (!is_message_ready()) {
        return;
    }
    if (!is_decide_pressed() && !is_cancel_pressed()) {
        return;
    }
    send_message(TEKKER_TEXT_ANYTHING_ELSE, 1);
    set_state(JUDGMENT_ITEM_WINDOW_BUILD_ITEM_LIST);
}

void TShopJudgmentItemWindow::handle_pay_confirm() {
    s32 selected_menu_value;

    if (this->is_message_ready()) {
        if (this->yes_no_menu == NULL) {
            this->yes_no_menu =
                create_yes_no_window(get_window_layout_position(43), this->player->get_entity_id(), NULL, NULL);
            this->yes_no_menu->set_selected_index(0);
            this->yes_no_menu->set_position_xy(get_scale(), get_scale());
        }
        if ((this->yes_no_menu != NULL) && this->yes_no_menu->is_decided()) {
            selected_menu_value = this->yes_no_menu->get_selected_value();
            if (selected_menu_value == 0) {
                if (this->texture_window != NULL) {
                    this->texture_window->close();
                    this->texture_window = NULL;
                }
                if (this->item_list != NULL) {
                    this->item_list->close();
                    this->item_list = NULL;
                }
                if (this->help_window != NULL) {
                    this->help_window->close();
                    this->help_window = NULL;
                }
                if (this->result_item != NULL) {
                    this->result_item->queue_destruction();
                    this->result_item = NULL;
                }
                this->timer = 3;
                this->yes_no_menu->close();
                this->yes_no_menu = NULL;
                reinterpret_cast<TObjAction *>(this->player)->try_spend_actor_meseta(100);
                send_message(TEKKER_TEXT_PAID_ANYWAY, 1);
                this->set_state(JUDGMENT_ITEM_WINDOW_PAID_ANYWAY_ACK);
                return;
            }
            if (selected_menu_value == 1) {
                this->yes_no_menu->close();
                this->yes_no_menu = NULL;
                send_message(TEKKER_TEXT_ACCEPT_RESULT, 1);
                this->set_state(JUDGMENT_ITEM_WINDOW_ACCEPT_RESULT_CHOICE);
                return;
            }
        }
        if ((this->yes_no_menu != NULL) && this->yes_no_menu->is_cancelled()) {
            this->yes_no_menu->close();
            this->yes_no_menu = NULL;
            send_message(TEKKER_TEXT_ACCEPT_RESULT, 1);
            this->set_state(JUDGMENT_ITEM_WINDOW_ACCEPT_RESULT_CHOICE);
        }
    }
}

void TShopJudgmentItemWindow::invoke_on_cancel_and_destroy() {
    void (*callback)(TShopWindowBase *);

    callback = this->on_cancel;
    if (callback != NULL) {
        callback(this->sequence);
        queue_destruction();
    }
}

void TShopJudgmentItemWindow::invoke_callback_16C_and_destroy() {
    void (*callback)(TShopWindowBase *);

    callback = this->m_16c;
    if (callback != NULL) {
        callback(this->sequence);
        queue_destruction();
    }
}

void TShopJudgmentItemWindow::invoke_on_close_and_destroy() {
    void (*callback)(TShopWindowBase *);

    callback = this->on_close;
    if (callback != NULL) {
        callback(this->sequence);
        queue_destruction();
    }
}

void TShopJudgmentItemWindow::send_message(s32 id, s32 flags) {
    TShopWindowBase *sequence;

    sequence = this->sequence;
    if (sequence != NULL) {
        sequence->send_message(id, flags);
    }
}

void TShopJudgmentItemWindow::display_message(const char *text, s32 flags) {
    TShopWindowBase *sequence;

    sequence = this->sequence;
    if (sequence != NULL) {
        sequence->display_message(text, flags);
    }
}

void TShopJudgmentItemWindow::set_judgment_target_flag(TItemData *item) {
    TItem *found;
    if (is_split_screen_active() != 1) {
        return;
    }
    found = find_item_by_id(item->id);
    if (found == NULL) {
        return;
    }
    if (at_tekker == 0) {
        return;
    }
    found->add_item_flags(ITEM_FLAG_AT_TEKKER);
}
