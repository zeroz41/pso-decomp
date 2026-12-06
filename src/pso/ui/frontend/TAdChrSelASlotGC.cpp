#include "types.h"
#include "pso/ui/window/TWindowBase.h"
#include "pso/ui/frontend/TAdDrawLineCtrl.h"
#include "pso/ui/frontend/TAdPlayerLoadGC.h"
#include "pso/ui/frontend/TAdSubPlyItemGC.h"
#include "pso/ui/keyboard/KeyBoardMenu.h"
#include "pso/ui/frontend/TAdSinglePlyChrSelectGC_CardSequence.h"
#include "pso/ui/frontend/TAdChrSelASlotGC.h"
#include "pso/ui/frontend/TAdChrSelMovePlateGC.h"
#include "pso/ui/frontend/TAdPlyChrSelPlateGC.h"
#include "pso/system/task/TMainTask.h"
#include "pso/ui/window/TWindowSubComCard.h"
#include "pso/ui/chat/TWindowSubSymbolChatPartsSet.h"
#include "pso/ui/frontend/TAdChrSelSlotGC.h"
#include "pso/ui/frontend/TAdMcSelectGC.h"
#include "pso/ui/frontend/TAdMultiPlyChrSelectGC.h"
#include "pso/quest/TQuestThread.h"
#include "pso/system/task/TObject.h"
#include <stdio.h>
#include <string.h>
#include "pso/ui/window/TWindowMessageYesNo.h"
#include "pso/system/vector.h"
#include "pso/system/SoundEffect.h"
#include "pso/object/warp/TObjCityMainWarp.h"
#include "pso/ui/window/TWindowMenu.h"
#include "pso/ui/frontend/TAdSinglePlyChrSelectGC.h"
#include "pso/ui/frontend/CardLoadSequenceState.h"
#include "ArrayCount.h"
#include "pso/system/TextGroup.h"

static const ChrSelPlateLayout chr_sel_a_slot_plate_layout = { 180.0f, 38.0f, { 0xDD, 0x90, 0x48, 0x00 }, 0 };
// Plate positions of the four entries (CHR_SEL_A_SLOT_MODE_PLATE_A)
static const CharacterSlotPosition chr_sel_a_slot_plate_positions[4] = {
    { 131.0f, 182.0f },
    { 131.0f, 225.0f },
    { 131.0f, 268.0f },
    { 131.0f, 311.0f },
};
static const CharacterSlotPosition chr_sel_a_slot_label_pos = { 126.0f, 156.0f };
static const CharacterSlotPosition chr_sel_a_slot_header_pos = { 134.0f, 118.0f };
static const ChrSelPlateLayout chr_sel_a_slot_plate_layout_b = { 180.0f, 38.0f, { 0x36, 0xBC, 0x30, 0x01 }, 0 };
static const CharacterSlotPosition chr_sel_a_slot_left_plate_positions[4] = {
    { 28.0f, 182.0f },
    { 28.0f, 225.0f },
    { 28.0f, 268.0f },
    { 28.0f, 311.0f },
};
static const CharacterSlotPosition chr_sel_a_slot_right_plate_positions[3] = {
    { 234.0f, 182.0f },
    { 234.0f, 225.0f },
    { 234.0f, 268.0f },
};
static const CharacterSlotPosition chr_sel_a_slot_left_label_pos = { 23.0f, 156.0f };
static const CharacterSlotPosition chr_sel_a_slot_right_label_pos = { 228.0f, 154.0f };
static const CharacterSlotPosition chr_sel_a_slot_left_header_pos = { 35.0f, 118.0f };
// Message window positions passed to copy_vec2
static const CharacterSlotPosition chr_sel_a_slot_message_pos = { 128.0f, 182.0f };
static const CharacterSlotPosition chr_sel_a_slot_left_message_pos = { 24.0f, 182.0f };
static const CharacterSlotPosition chr_sel_b_slot_message_pos = { 431.0f, 182.0f };
const char *TAdChrSelASlotGC::name = "TAdChrSelASlotGC";

TAdChrSelASlotGC *chr_sel_a_slot_instance;
extern PlayerSlotLabel chr_select_a_slot_entry;
extern char char_select_format_message_buffer[256];

card_check_state TAdPlayerLoadGC::get_card_check_state() {
    return this->state;
}

TAdChrSelASlotGC *TAdMultiPlyChrSelectGC::get_or_create_slot_window(TObject *parent, TAdChrSelASlotGC_mode mode) {
    if (chr_sel_a_slot_instance != NULL) {
        return chr_sel_a_slot_instance;
    }
    TAdChrSelASlotGC *slot = new TAdChrSelASlotGC(parent, mode);
    chr_sel_a_slot_instance = slot;
    return slot;
}

TAdChrSelASlotGC::TAdChrSelASlotGC(TObject *parent, TAdChrSelASlotGC_mode mode) : TObject(parent) {
    m_name = name;
    init(mode);
    create_children(mode);
}

TAdChrSelASlotGC::~TAdChrSelASlotGC() {
    if (this->wait_message[0] != NULL) {
        this->wait_message[0]->queue_destruction();
        this->wait_message[0] = NULL;
    }
    if (this->wait_message[1] != NULL) {
        this->wait_message[1]->queue_destruction();
        this->wait_message[1] = NULL;
    }
    if (this->wait_message[2] != NULL) {
        this->wait_message[2]->queue_destruction();
        this->wait_message[2] = NULL;
    }
    if (this->wait_message[3] != NULL) {
        this->wait_message[3]->queue_destruction();
        this->wait_message[3] = NULL;
    }
    if (this->wait_message[4] != NULL) {
        this->wait_message[4]->queue_destruction();
        this->wait_message[4] = NULL;
    }
    if (this->wait_message[5] != NULL) {
        this->wait_message[5]->queue_destruction();
        this->wait_message[5] = NULL;
    }
    if (this->wait_message[6] != NULL) {
        this->wait_message[6]->queue_destruction();
        this->wait_message[6] = NULL;
    }
    if (this->wait_message[7] != NULL) {
        this->wait_message[7]->queue_destruction();
        this->wait_message[7] = NULL;
    }
    if (this->wait_message[8] != NULL) {
        this->wait_message[8]->queue_destruction();
        this->wait_message[8] = NULL;
    }
    if (this->wait_message[9] != NULL) {
        this->wait_message[9]->queue_destruction();
        this->wait_message[9] = NULL;
    }
    if (this->wait_message[10] != NULL) {
        this->wait_message[10]->queue_destruction();
        this->wait_message[10] = NULL;
    }
    if (chr_sel_a_slot_instance != NULL) {
        chr_sel_a_slot_instance = NULL;
    }
}

void TAdChrSelASlotGC::init(TAdChrSelASlotGC_mode new_mode) {
    this->state = STATE_CLOSED;
    this->prev_state = STATE_CLOSED;
    this->mode = new_mode;
    this->state_frames = -1;
    slot_gc = NULL;
    this->player_load = NULL;
    this->plate_a = NULL;
    this->plate_b = NULL;
    this->player_items = NULL;
    this->player_items_b = NULL;
    this->move_plate = NULL;
    this->draw_line[0] = NULL;
    this->draw_line[1] = NULL;
    this->draw_line[2] = NULL;
    this->wait_message[0] = NULL;
    this->wait_message[1] = NULL;
    this->wait_message[2] = NULL;
    this->wait_message[3] = NULL;
    this->wait_message[4] = NULL;
    this->wait_message[5] = NULL;
    this->wait_message[6] = NULL;
    this->wait_message[7] = NULL;
    this->wait_message[8] = NULL;
    this->wait_message[9] = NULL;
    this->wait_message[10] = NULL;
}

void TAdChrSelASlotGC::create_children(TAdChrSelASlotGC_mode new_mode) {
    slot_gc = new TAdChrSelSlotGC(this);
    switch (new_mode) {
    case CHR_SEL_A_SLOT_MODE_PLATE_A:
        this->player_load = new TAdPlayerLoadGC(this, TAdPlayerLoadGC::MODE_SLOT_A);
        plate_a = new TAdPlyChrSelPlateGC(this, const_cast<ChrSelPlateLayout *>(&chr_sel_a_slot_plate_layout));
        this->player_items = new TAdSubPlyItemGC(this);
        this->move_plate = new TAdChrSelMovePlateGC(this);
        return;
    case CHR_SEL_A_SLOT_MODE_PLATES_A_AND_B:
        this->player_load = new TAdPlayerLoadGC(this, TAdPlayerLoadGC::MODE_SLOTS_A_AND_B);
        plate_a = new TAdPlyChrSelPlateGC(this, const_cast<ChrSelPlateLayout *>(&chr_sel_a_slot_plate_layout));
        plate_b = new TAdPlyChrSelPlateGC(this, const_cast<ChrSelPlateLayout *>(&chr_sel_a_slot_plate_layout_b));
        this->player_items = new TAdSubPlyItemGC(this);
        this->player_items_b = new TAdSubPlyItemGC(this);
        this->move_plate = new TAdChrSelMovePlateGC(this);
        return;
    case CHR_SEL_A_SLOT_MODE_PLATE_B:
        this->player_load = new TAdPlayerLoadGC(this, TAdPlayerLoadGC::MODE_SLOTS_A_AND_B);
        plate_b = new TAdPlyChrSelPlateGC(this, const_cast<ChrSelPlateLayout *>(&chr_sel_a_slot_plate_layout_b));
        this->player_items_b = new TAdSubPlyItemGC(this);
        return;
    }
}

void TAdChrSelASlotGC::run_task() {
    if (this->state < 0 || this->state >= STATE_COUNT) {
        this->state = STATE_NO_CARD;
    }
    this->prev_state = this->state;
    if (this->player_load->get_card_check_state() == CARD_CHECK_STATE_A_NO_CARD && this->state > STATE_NO_CARD) {
        this->state = STATE_NO_CARD;
    }
    static void (TAdChrSelASlotGC::*handlers[STATE_COUNT])() = {
        &TAdChrSelASlotGC::close_windows,
        &TAdChrSelASlotGC::show_no_card_message,
        &TAdChrSelASlotGC::update_unsupported_device,
        &TAdChrSelASlotGC::update_incompatible,
        &TAdChrSelASlotGC::update_damaged,
        &TAdChrSelASlotGC::update_corrupt,
        &TAdChrSelASlotGC::update_character_file_corrupt,
        &TAdChrSelASlotGC::update_no_character_file,
        &TAdChrSelASlotGC::update_system_file_corrupt,
        &TAdChrSelASlotGC::update_no_system_file,
        &TAdChrSelASlotGC::update_character_data_corrupt,
        &TAdChrSelASlotGC::update_pso12_character_file,
        &TAdChrSelASlotGC::push_plate_positions,
        &TAdChrSelASlotGC::populate_slot_entries,
        &TAdChrSelASlotGC::update_ready,
        &TAdChrSelASlotGC::start_save,
        &TAdChrSelASlotGC::update_wait_save,
        &TAdChrSelASlotGC::start_checked_save,
        &TAdChrSelASlotGC::update_wait_checked_save,
        &TAdChrSelASlotGC::update_save_failed,
        &TAdChrSelASlotGC::update_save_done,
    };
    (this->*handlers[this->state])();
    if (this->state != this->prev_state) {
        this->state_frames = 0;
    }
    this->state_frames++;
}

void TAdChrSelASlotGC::close_windows() {
    slot_gc->reset_all_slots();
    if (this->draw_line[0] != NULL) {
        this->draw_line[0]->queue_destruction();
        this->draw_line[0] = NULL;
    }
    if (this->draw_line[1] != NULL) {
        this->draw_line[1]->queue_destruction();
        this->draw_line[1] = NULL;
    }
    if (this->draw_line[2] != NULL) {
        this->draw_line[2]->queue_destruction();
        this->draw_line[2] = NULL;
    }
    if (this->wait_message[0] != NULL) {
        this->wait_message[0]->close();
        this->wait_message[0] = NULL;
    }
    if (this->wait_message[1] != NULL) {
        this->wait_message[1]->close();
        this->wait_message[1] = NULL;
    }
    if (this->wait_message[2] != NULL) {
        this->wait_message[2]->close();
        this->wait_message[2] = NULL;
    }
    if (this->wait_message[3] != NULL) {
        this->wait_message[3]->close();
        this->wait_message[3] = NULL;
    }
    if (this->wait_message[4] != NULL) {
        this->wait_message[4]->close();
        this->wait_message[4] = NULL;
    }
    if (this->wait_message[5] != NULL) {
        this->wait_message[5]->close();
        this->wait_message[5] = NULL;
    }
    if (this->wait_message[6] != NULL) {
        this->wait_message[6]->close();
        this->wait_message[6] = NULL;
    }
    if (this->wait_message[7] != NULL) {
        this->wait_message[7]->close();
        this->wait_message[7] = NULL;
    }
    if (this->wait_message[8] != NULL) {
        this->wait_message[8]->close();
        this->wait_message[8] = NULL;
    }
    if (this->wait_message[9] != NULL) {
        this->wait_message[9]->close();
        this->wait_message[9] = NULL;
    }
    if (this->wait_message[10] != NULL) {
        this->wait_message[10]->close();
        this->wait_message[10] = NULL;
    }
    switch (this->mode) {
    case CHR_SEL_A_SLOT_MODE_PLATE_A:
        this->plate_a->reset_selection_slots();
        this->player_items->hide_all_entries();
        break;
    case CHR_SEL_A_SLOT_MODE_PLATES_A_AND_B:
        this->plate_a->reset_selection_slots();
        this->plate_b->reset_selection_slots();
        this->player_items->hide_all_entries();
        this->player_items_b->hide_all_entries();
        break;
    case CHR_SEL_A_SLOT_MODE_PLATE_B:
        this->plate_b->reset_selection_slots();
        this->player_items_b->hide_all_entries();
        break;
    }
    switch (this->mode) {
    case CHR_SEL_A_SLOT_MODE_PLATE_A:
        this->draw_line[1] = create_draw_line_ctrl(this, 12, 0.0f);
        slot_gc->init_slot(0, &chr_sel_a_slot_header_pos);
        this->draw_line[0] = create_draw_line_ctrl(this, 11, 0.0f);
        break;
    case CHR_SEL_A_SLOT_MODE_PLATES_A_AND_B:
        slot_gc->init_slot(0, &chr_sel_a_slot_header_pos);
        this->draw_line[0] = create_draw_line_ctrl(this, 11, 0.0f);
        break;
    case CHR_SEL_A_SLOT_MODE_PLATE_B:
        slot_gc->init_slot(0, &chr_sel_a_slot_left_header_pos);
        this->draw_line[0] = create_draw_line_ctrl(this, 13, 0.0f);
        this->draw_line[1] = create_draw_line_ctrl(this, 20, 0.0f);
        break;
    }
    this->state = STATE_NO_CARD;
}

void TAdChrSelASlotGC::show_no_card_message() {
    if (this->wait_message[1] != NULL) {
        this->wait_message[1]->close();
        this->wait_message[1] = NULL;
    }
    if (this->wait_message[2] != NULL) {
        this->wait_message[2]->close();
        this->wait_message[2] = NULL;
    }
    if (this->wait_message[3] != NULL) {
        this->wait_message[3]->close();
        this->wait_message[3] = NULL;
    }
    if (this->wait_message[4] != NULL) {
        this->wait_message[4]->close();
        this->wait_message[4] = NULL;
    }
    if (this->wait_message[5] != NULL) {
        this->wait_message[5]->close();
        this->wait_message[5] = NULL;
    }
    if (this->wait_message[6] != NULL) {
        this->wait_message[6]->close();
        this->wait_message[6] = NULL;
    }
    if (this->wait_message[7] != NULL) {
        this->wait_message[7]->close();
        this->wait_message[7] = NULL;
    }
    if (this->wait_message[8] != NULL) {
        this->wait_message[8]->close();
        this->wait_message[8] = NULL;
    }
    if (this->wait_message[9] != NULL) {
        this->wait_message[9]->close();
        this->wait_message[9] = NULL;
    }
    if (this->wait_message[10] != NULL) {
        this->wait_message[10]->close();
        this->wait_message[10] = NULL;
    }
    switch (this->mode) {
    case CHR_SEL_A_SLOT_MODE_PLATE_A:
        this->plate_a->reset_selection_slots();
        this->player_items->hide_all_entries();
        this->move_plate->clear_entries();
        break;
    case CHR_SEL_A_SLOT_MODE_PLATES_A_AND_B:
        this->plate_a->reset_selection_slots();
        this->plate_b->reset_selection_slots();
        this->player_items->hide_all_entries();
        this->player_items_b->hide_all_entries();
        this->move_plate->clear_entries();
        if (this->draw_line[1] != NULL) {
            this->draw_line[1]->queue_destruction();
            this->draw_line[1] = NULL;
        }
        if (this->draw_line[2] != NULL) {
            this->draw_line[2]->queue_destruction();
            this->draw_line[2] = NULL;
        }
        break;
    case CHR_SEL_A_SLOT_MODE_PLATE_B:
        this->plate_b->reset_selection_slots();
        this->player_items_b->hide_all_entries();
        break;
    }
    slot_gc->hide_slot_entry(0);
    slot_gc->hide_slot_entry(1);
    slot_gc->hide_slot_entry(2);
    if (this->player_load->get_card_check_state() > CARD_CHECK_STATE_A_NO_CARD) {
        if (this->wait_message[0] != NULL) {
            this->wait_message[0]->close();
            this->wait_message[0] = NULL;
        }
        this->state = STATE_UNSUPPORTED_DEVICE;
        return;
    }
    if ((this->state_frames > 10) && (this->wait_message[0] == NULL)) {
        this->wait_message[0] = create_slot_message_window(0, TEXT_CHARACTER_CARD_ERRORS_NO_CARD_SLOT_A);
    }
}

void TAdChrSelASlotGC::update_unsupported_device() {
    if (this->player_load->get_card_check_state() > CARD_CHECK_STATE_A_UNSUPPORTED_DEVICE) {
        if (this->wait_message[1] != NULL) {
            this->wait_message[1]->close();
            this->wait_message[1] = NULL;
        }
        this->state = STATE_INCOMPATIBLE;
        return;
    }
    if ((this->state_frames > 10) && (this->wait_message[1] == NULL)) {
        this->wait_message[1] = create_slot_message_window(0, TEXT_CHARACTER_CARD_ERRORS_DEVICE_NOT_SUPPORTED_SLOT_A);
    }
}

void TAdChrSelASlotGC::update_incompatible() {
    if (this->player_load->get_card_check_state() > CARD_CHECK_STATE_A_INCOMPATIBLE) {
        if (this->wait_message[2] != NULL) {
            this->wait_message[2]->close();
            this->wait_message[2] = NULL;
        }
        this->state = STATE_DAMAGED;
        return;
    }
    if ((this->state_frames > 10) && (this->wait_message[2] == NULL)) {
        this->wait_message[2] = create_slot_message_window(0, TEXT_CHARACTER_CARD_ERRORS_CARD_NOT_COMPATIBLE_SLOT_A);
    }
}

void TAdChrSelASlotGC::update_damaged() {
    if (this->player_load->get_card_check_state() > CARD_CHECK_STATE_A_DAMAGED) {
        if (this->wait_message[3] != NULL) {
            this->wait_message[3]->close();
            this->wait_message[3] = NULL;
        }
        this->state = STATE_CORRUPT;
        return;
    }
    if ((this->state_frames > 10) && (this->wait_message[3] == NULL)) {
        this->wait_message[3] = create_slot_message_window(0, TEXT_CHARACTER_CARD_ERRORS_CARD_DAMAGED_SLOT_A);
    }
}

void TAdChrSelASlotGC::update_corrupt() {
    if (this->player_load->get_card_check_state() > CARD_CHECK_STATE_A_CORRUPT) {
        if (this->wait_message[4] != NULL) {
            this->wait_message[4]->close();
            this->wait_message[4] = NULL;
        }
        this->state = STATE_CHARACTER_FILE_CORRUPT;
        return;
    }
    if ((this->state_frames > 10) && (this->wait_message[4] == NULL)) {
        this->wait_message[4] = create_slot_message_window(0, TEXT_CHARACTER_CARD_ERRORS_CARD_CORRUPT_SLOT_A);
    }
}

void TAdChrSelASlotGC::update_character_file_corrupt() {
    if (this->player_load->get_card_check_state() > CARD_CHECK_STATE_A_CHARACTER_FILE_CORRUPT) {
        if (this->wait_message[5] != NULL) {
            this->wait_message[5]->close();
            this->wait_message[5] = NULL;
        }
        this->state = STATE_NO_CHARACTER_FILE;
        return;
    }
    if ((this->state_frames > 10) && (this->wait_message[5] == NULL)) {
        this->wait_message[5] = create_slot_message_window(0, TEXT_CHARACTER_CARD_ERRORS_CHARACTER_FILE_CORRUPT_SLOT_A);
    }
}

void TAdChrSelASlotGC::update_no_character_file() {
    if (this->player_load->get_card_check_state() > CARD_CHECK_STATE_A_NO_CHARACTER_FILE) {
        if (this->wait_message[6] != NULL) {
            this->wait_message[6]->close();
            this->wait_message[6] = NULL;
        }
        this->state = STATE_SYSTEM_FILE_CORRUPT;
        return;
    }
    if ((this->state_frames > 10) && (this->wait_message[6] == NULL)) {
        this->wait_message[6] = create_slot_message_window(0, TEXT_CHARACTER_CARD_ERRORS_NO_CHARACTER_DATA_SLOT_A);
    }
}

void TAdChrSelASlotGC::update_system_file_corrupt() {
    if (this->player_load->get_card_check_state() > CARD_CHECK_STATE_A_SYSTEM_FILE_CORRUPT) {
        if (this->wait_message[7] != NULL) {
            this->wait_message[7]->close();
            this->wait_message[7] = NULL;
        }
        this->state = STATE_NO_SYSTEM_FILE;
        return;
    }
    if ((this->state_frames > 10) && (this->wait_message[7] == NULL)) {
        this->wait_message[7] = create_slot_message_window(0, TEXT_CHARACTER_CARD_ERRORS_SYSTEM_FILE_CORRUPT_SLOT_A);
    }
}

void TAdChrSelASlotGC::update_no_system_file() {
    if (this->player_load->get_card_check_state() > CARD_CHECK_STATE_A_NO_SYSTEM_FILE) {
        if (this->wait_message[8] != NULL) {
            this->wait_message[8]->close();
            this->wait_message[8] = NULL;
        }
        this->state = STATE_CHARACTER_DATA_CORRUPT;
        return;
    }
    if ((this->state_frames > 10) && (this->wait_message[8] == NULL)) {
        this->wait_message[8] = create_slot_message_window(0, TEXT_CHARACTER_CARD_ERRORS_NO_SYSTEM_FILE_SLOT_A);
    }
}

void TAdChrSelASlotGC::update_character_data_corrupt() {
    if (this->player_load->get_card_check_state() > CARD_CHECK_STATE_A_CHARACTER_DATA_CORRUPT) {
        if (this->wait_message[10] != NULL) {
            this->wait_message[10]->close();
            this->wait_message[10] = NULL;
        }
        this->state = STATE_PSO12_CHARACTER_FILE;
        return;
    }
    if ((this->state_frames > 15) && (this->wait_message[10] == NULL)) {
        this->wait_message[10] =
            create_slot_message_window(0, TEXT_CHARACTER_CARD_ERRORS_CHARACTER_FILE_CORRUPT_2_SLOT_A);
    }
}

void TAdChrSelASlotGC::update_pso12_character_file() {
    if (this->player_load->get_card_check_state() > CARD_CHECK_STATE_A_PSO12_CHARACTER_FILE) {
        if (this->wait_message[9] != NULL) {
            this->wait_message[9]->close();
            this->wait_message[9] = NULL;
        }
        this->state = STATE_WAIT_CARD_READY;
        return;
    }
    if ((this->state_frames > 10) && (this->wait_message[9] == NULL)) {
        this->wait_message[9] =
            create_slot_message_window(0, TEXT_CHARACTER_CARD_ERRORS_CHARACTER_FILE_INCOMPATIBLE_SLOT_A);
    }
}

#pragma push
#pragma pool_data off

void TAdChrSelASlotGC::push_plate_positions() {
    if (this->player_load->get_card_check_state() >= CARD_CHECK_STATE_A_READY) {
        switch (this->mode) {
        case CHR_SEL_A_SLOT_MODE_PLATE_A:
            this->plate_a->push_plate_position(&chr_sel_a_slot_plate_positions[0]);
            this->plate_a->push_plate_position(&chr_sel_a_slot_plate_positions[1]);
            this->plate_a->push_plate_position(&chr_sel_a_slot_plate_positions[2]);
            this->plate_a->push_plate_position(&chr_sel_a_slot_plate_positions[3]);
            break;
        case CHR_SEL_A_SLOT_MODE_PLATES_A_AND_B:
            this->plate_a->push_plate_position(&chr_sel_a_slot_left_plate_positions[0]);
            this->plate_a->push_plate_position(&chr_sel_a_slot_left_plate_positions[1]);
            this->plate_a->push_plate_position(&chr_sel_a_slot_left_plate_positions[2]);
            this->plate_a->push_plate_position(&chr_sel_a_slot_left_plate_positions[3]);
            this->plate_b->push_plate_position(&chr_sel_a_slot_right_plate_positions[0]);
            this->plate_b->push_plate_position(&chr_sel_a_slot_right_plate_positions[1]);
            this->plate_b->push_plate_position(&chr_sel_a_slot_right_plate_positions[2]);
            this->draw_line[1] = create_draw_line_ctrl(this, 18, 0.0f);
            this->draw_line[2] = create_draw_line_ctrl(this, 19, 0.0f);
            break;
        case CHR_SEL_A_SLOT_MODE_PLATE_B:
            this->plate_b->push_plate_position(&chr_sel_a_slot_left_plate_positions[0]);
            this->plate_b->push_plate_position(&chr_sel_a_slot_left_plate_positions[1]);
            this->plate_b->push_plate_position(&chr_sel_a_slot_left_plate_positions[2]);
            break;
        }
        this->state = STATE_FILL_SLOT_ENTRIES;
    }
}

void TAdChrSelASlotGC::populate_slot_entries() {
    u32 i;
    u32 j;

    if (this->get_plate_value_for_slot(this->mode) != 0) {
        switch (this->mode) {
        case CHR_SEL_A_SLOT_MODE_PLATE_A:
            slot_gc->init_slot_entry(0, &chr_sel_a_slot_label_pos);
            for (i = 0; i < ARRAY_COUNT(chr_sel_a_slot_plate_positions); i++) {
                this->player_items->set_entry_text(build_slot_entry(i, i, &chr_sel_a_slot_plate_positions[i]));
                if (is_character_transferred(i)) {
                    this->move_plate->add_plate_rect(
                        const_cast<CharacterSlotPosition *>(&chr_sel_a_slot_plate_positions[i]));
                }
            }
            break;
        case CHR_SEL_A_SLOT_MODE_PLATES_A_AND_B:
            slot_gc->init_slot_entry(0, &chr_sel_a_slot_left_label_pos);
            slot_gc->init_slot_entry(1, &chr_sel_a_slot_right_label_pos);
            for (i = 0; i < ARRAY_COUNT(chr_sel_a_slot_left_plate_positions); i++) {
                this->player_items->set_entry_text(build_slot_entry(i, i, &chr_sel_a_slot_left_plate_positions[i]));
                if (is_character_transferred(i)) {
                    this->move_plate->add_plate_rect(
                        const_cast<CharacterSlotPosition *>(&chr_sel_a_slot_left_plate_positions[i]));
                }
            }
            for (j = 0; j < ARRAY_COUNT(chr_sel_a_slot_right_plate_positions); j++) {
                this->player_items_b->set_entry_text(
                    build_slot_entry(j, j + 4, &chr_sel_a_slot_right_plate_positions[j]));
            }
            break;
        case CHR_SEL_A_SLOT_MODE_PLATE_B:
            slot_gc->init_slot_entry(1, &chr_sel_a_slot_left_label_pos);
            for (j = 0; j < 3; j++) {
                this->player_items_b->set_entry_text(
                    build_slot_entry(j, j + 4, &chr_sel_a_slot_left_plate_positions[j]));
            }
            break;
        }
        this->state = STATE_READY;
    }
}

#pragma pop

void TAdChrSelASlotGC::update_ready() {}

void TAdChrSelASlotGC::start_save() {
    TAdSinglePlyChrSelectGC::write_encrypted_save();
    begin_character_card_save();
    this->state = STATE_WAIT_SAVE;
}

void TAdChrSelASlotGC::update_wait_save() {
    if (get_card_load_sequence_state() == CARD_LOAD_SEQUENCE_IDLE) {
        this->state = STATE_NO_CARD;
    }
}

void TAdChrSelASlotGC::start_checked_save() {
    TAdSinglePlyChrSelectGC::write_encrypted_save();
    begin_character_card_save();
    this->state = STATE_WAIT_CHECKED_SAVE;
}

void TAdChrSelASlotGC::update_wait_checked_save() {
    if (get_card_load_sequence_state() == CARD_LOAD_SEQUENCE_IDLE) {
        if ((u32)(TAdPlayerLoadGC::get_load_result(0) + 0x10000) == (MEMCARD_RESULT_DAMAGED + 0x10000)) {
            this->state = STATE_SAVE_FAILED;
            return;
        }
        this->state = STATE_SAVE_DONE;
    }
}

void TAdChrSelASlotGC::update_save_failed() {}

void TAdChrSelASlotGC::update_save_done() {}

#pragma push
#pragma pool_data off

TWindowBase *TAdChrSelASlotGC::create_slot_message_window(s32 kind, s32 text) {
    NJS_POINT2 pos;
    TWindowMenu *w;
    switch (kind) {
    case 0:
        copy_vec2(&pos, const_cast<CharacterSlotPosition *>(this->mode == CHR_SEL_A_SLOT_MODE_PLATE_B
                                                                ? &chr_sel_a_slot_left_message_pos
                                                                : &chr_sel_a_slot_message_pos));
        break;
    case 1:
        copy_vec2(&pos, const_cast<CharacterSlotPosition *>(&chr_sel_b_slot_message_pos));
        break;
    }
    w = create_window_menu_default(&pos, 1);
    w->add_text_entry(get_localized_text_entry(TEXT_GROUP_CHARACTER_CARD_ERRORS, text), 0x21, 0);
    w->disable_input();
    w->set_status_flag_80();
    w->calc_layout_height(190.0f);
    return w;
}

TWindowMessageYesNo *TAdChrSelASlotGC::open_create_character_prompt(const NJS_POINT2 *pos) {
    TWindowMessageYesNo *w = TWindowMessageYesNo::create(this, TAdMultiPlyChrSelectGC::get_clamped_cursor(), 0, 0);
    w->open_yes_no_prompt_with_text(get_localized_text_entry(TEXT_GROUP_CHARACTER_CARD_ERRORS,
                                                             TEXT_CHARACTER_CARD_ERRORS_CREATE_NEW_CHARACTER_PROMPT),
                                    pos, 196.0f);
    w->set_menu_selected_index(1);
    w->reparent_to_main_ctrl();
    return w;
}

TWindowMessageYesNo *TAdChrSelASlotGC::open_yes_no_window(const NJS_POINT2 *pos, s32 client_id) {
    TWindowMessageYesNo *window;

    play_sound_effect(0x53F06, 0, 0, 0);
    window = TWindowMessageYesNo::create(this, client_id, 0, 0);
    window->open_yes_no_prompt_with_text(
        get_localized_text_entry(TEXT_GROUP_CHARACTER_CARD_ERRORS,
                                 TEXT_CHARACTER_CARD_ERRORS_TRANSFERRED_CHARACTER_WARNING),
        pos, 458.0f);
    window->set_menu_selected_index(1);
    window->reparent_to_main_ctrl();
    return window;
}

TWindowMessageYesNo *TAdChrSelASlotGC::open_replace_character_prompt(const NJS_POINT2 *pos, s32 client_id) {
    TWindowMessageYesNo *w = TWindowMessageYesNo::create(this, client_id, 0, 0);
    w->open_yes_no_prompt_with_text(
        get_localized_text_entry(TEXT_GROUP_CHARACTER_CARD_ERRORS, TEXT_CHARACTER_CARD_ERRORS_DELETE_AND_CREATE_PROMPT),
        pos, 193.0f);
    w->set_menu_selected_index(1);
    return w;
}

TWindowMessageYesNo *TAdChrSelASlotGC::create_format_message_window(const NJS_POINT2 *pos, s32 client_id) {
    TWindowMessageYesNo *w = TWindowMessageYesNo::create(this, client_id, 0, 0);
    memset(char_select_format_message_buffer, 0, sizeof(char_select_format_message_buffer));
    sprintf(char_select_format_message_buffer,
            get_localized_text_entry(TEXT_GROUP_CHARACTER_CARD_ERRORS, TEXT_CHARACTER_CARD_ERRORS_MESETA_NEEDED_PROMPT),
            10000);
    w->open_yes_no_prompt_with_text(char_select_format_message_buffer, pos, 193.0f);
    w->set_menu_selected_index(1);
    return w;
}

TWindowMessageYesNo *TAdChrSelASlotGC::create_message_window(s32 kind, s32 client_id) {
    NJS_POINT2 pos;
    TWindowMessageYesNo *w = TWindowMessageYesNo::create(this, client_id, 0, 0);
    switch (kind) {
    case 0:
        copy_vec2(&pos, const_cast<CharacterSlotPosition *>(this->mode == CHR_SEL_A_SLOT_MODE_PLATE_B
                                                                ? &chr_sel_a_slot_left_message_pos
                                                                : &chr_sel_a_slot_message_pos));
        break;
    case 1:
        copy_vec2(&pos, const_cast<CharacterSlotPosition *>(&chr_sel_b_slot_message_pos));
        break;
    }
    w->open_yes_no_prompt_with_text(get_localized_text_entry(TEXT_GROUP_CHARACTER_CARD_ERRORS,
                                                             kind + TEXT_CHARACTER_CARD_ERRORS_FORMAT_PROMPT_SLOT_A),
                                    &pos, 190.0f);
    w->set_menu_selected_index(1);
    return w;
}

TWindowMessageYesNo *TAdChrSelASlotGC::open_confirm_message(s32 kind, s32 client_id) {
    NJS_POINT2 pos;
    TWindowMessageYesNo *w = TWindowMessageYesNo::create(this, client_id, 0, 0);
    switch (kind) {
    case 0:
        copy_vec2(&pos, const_cast<CharacterSlotPosition *>(this->mode == CHR_SEL_A_SLOT_MODE_PLATE_B
                                                                ? &chr_sel_a_slot_left_message_pos
                                                                : &chr_sel_a_slot_message_pos));
        break;
    case 1:
        copy_vec2(&pos, const_cast<CharacterSlotPosition *>(&chr_sel_b_slot_message_pos));
        break;
    }
    w->open_yes_no_prompt_with_text(get_localized_text_entry(TEXT_GROUP_CHARACTER_CARD_ERRORS,
                                                             kind + TEXT_CHARACTER_CARD_ERRORS_FORMAT_WARNING_SLOT_A),
                                    &pos, 190.0f);
    w->set_menu_selected_index(1);
    return w;
}

TWindowBase *TAdChrSelASlotGC::create_formatted_window(s32 kind) {
    NJS_POINT2 pos;
    TWindowMenu *w;
    switch (kind) {
    case 0:
        copy_vec2(&pos, const_cast<CharacterSlotPosition *>(this->mode == CHR_SEL_A_SLOT_MODE_PLATE_B
                                                                ? &chr_sel_a_slot_left_message_pos
                                                                : &chr_sel_a_slot_message_pos));
        break;
    case 1:
        copy_vec2(&pos, const_cast<CharacterSlotPosition *>(&chr_sel_b_slot_message_pos));
        break;
    }
    w = create_window_menu_default(&pos, 1);
    w->add_text_entry(
        get_localized_text_entry(TEXT_GROUP_CHARACTER_CARD_ERRORS, kind + TEXT_CHARACTER_CARD_ERRORS_FORMATTED_SLOT_A),
        0x20, 0);
    w->disable_input();
    w->set_status_flag_80();
    w->calc_layout_height(190.0f);
    return w;
}

TWindowBase *TAdChrSelASlotGC::create_not_formatted_window(s32 kind) {
    NJS_POINT2 pos;
    TWindowMenu *w;
    switch (kind) {
    case 0:
        copy_vec2(&pos, const_cast<CharacterSlotPosition *>(this->mode == CHR_SEL_A_SLOT_MODE_PLATE_B
                                                                ? &chr_sel_a_slot_left_message_pos
                                                                : &chr_sel_a_slot_message_pos));
        break;
    case 1:
        copy_vec2(&pos, const_cast<CharacterSlotPosition *>(&chr_sel_b_slot_message_pos));
        break;
    }
    w = create_window_menu_default(&pos, 1);
    w->add_text_entry(get_localized_text_entry(TEXT_GROUP_CHARACTER_CARD_ERRORS,
                                               kind + TEXT_CHARACTER_CARD_ERRORS_NOT_FORMATTED_SLOT_A),
                      0x20, 0);
    w->disable_input();
    w->set_status_flag_80();
    w->calc_layout_height(190.0f);
    return w;
}

TWindowBase *TAdChrSelASlotGC::create_format_failed_window(s32 kind) {
    NJS_POINT2 pos;
    TWindowMenu *w;
    switch (kind) {
    case 0:
        copy_vec2(&pos, const_cast<CharacterSlotPosition *>(this->mode == CHR_SEL_A_SLOT_MODE_PLATE_B
                                                                ? &chr_sel_a_slot_left_message_pos
                                                                : &chr_sel_a_slot_message_pos));
        break;
    case 1:
        copy_vec2(&pos, const_cast<CharacterSlotPosition *>(&chr_sel_b_slot_message_pos));
        break;
    }
    w = create_window_menu_default(&pos, 1);
    w->add_text_entry(get_localized_text_entry(TEXT_GROUP_CHARACTER_CARD_ERRORS,
                                               kind + TEXT_CHARACTER_CARD_ERRORS_INITIALIZE_FAILED_SLOT_A),
                      0x20, 0);
    w->disable_input();
    w->set_status_flag_80();
    w->calc_layout_height(190.0f);
    return w;
}

#pragma pop

PlayerSlotLabel *TAdChrSelASlotGC::build_slot_entry(s32 index, s32 slot, const CharacterSlotPosition *pos) {
    CardSlotSummary *e = get_card_slot_summary(slot);
    chr_select_a_slot_entry.slot = index;
    chr_select_a_slot_entry.name =
        e != NULL ? e->name
                  : get_localized_text_entry(TEXT_GROUP_CHARACTER_CARD_ERRORS, TEXT_CHARACTER_CARD_ERRORS_NO_DATA);
    chr_select_a_slot_entry.level = e != NULL ? e->level + 1 : 0;
    copy_vec2(&chr_select_a_slot_entry.position, const_cast<CharacterSlotPosition *>(pos));
    return &chr_select_a_slot_entry;
}

s32 TAdChrSelASlotGC::get_plate_value_for_slot(TAdChrSelASlotGC_mode mode) {
    switch (mode) {
    case CHR_SEL_A_SLOT_MODE_PLATE_A:
    case CHR_SEL_A_SLOT_MODE_PLATES_A_AND_B:
        return this->plate_a->is_slot_value_ready(2);
    case CHR_SEL_A_SLOT_MODE_PLATE_B:
        return this->plate_b->is_slot_value_ready(2);
    }
    return 0;
}

s32 TAdChrSelASlotGC::is_character_transferred(u32 i) {
    CardSlotSummary *e = get_card_slot_summary(i);
    if (e == 0) {
        return 0;
    }
    return e->copied == 1 ? 1 : 0;
}

void TAdChrSelASlotGC::render() {
    if (TMainTask::get_render_pass() == 1) {
        return;
    }
}

char char_select_format_message_buffer[256];
PlayerSlotLabel chr_select_a_slot_entry;
