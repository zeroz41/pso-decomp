#include "pso/system/task/TMainTask.h"
#include "pso/ui/frontend/TAdPlyChrSelPlateGC.h"
#include "pso/ui/frontend/TAdSelectCurGC.h"

#include "types.h"
#include "pso/ui/frontend/TAdEndText.h"
#include "pso/ui/window/TWindowBase.h"
#include <stdio.h>
#include <string.h>
#include "pso/ui/frontend/TAdBackTxtGC.h"
#include "pso/ui/frontend/TAdBackGC.h"

#include "pso/ui/keyboard/TKeyBoardControl.h"
#include "pso/system/task/TObject.h"

#include "pso/ui/frontend/TAdEnterBaseGC.h"

#include "pso/ui/frontend/TAdPsoPassSaveGC.h"

#include "pso/ui/frontend/TAdEnterSerialAccessGC.h"

#include "pso/ui/frontend/TAdSinglePlyChrSelectGC.h"
#include "pso/system/save/CharacterFile.h"

#include "pso/ui/frontend/TAdSubPlyItemGC.h"

#include "pso/ui/window/TWindowMakeTeam.h"

#include "pso/ui/window/TWindowMessage.h"
#include "pso/ui/window/TWindowCallBack.h"

#include "pso/ui/window/TWindowMenu.h"

#include "pso/ui/font/MenuFontGlyphs.h"

#include "pso/network/TLobby.h"

#include "pso/ui/keyboard/KeyBoardMenu.h"

#include "pso/system/NinjaTypes.h"
#include "pso/boss/darkfalz/TOBoss4Rock.h"
#include "pso/network/client_id.h"
#include "pso/ui/window/TWindowKeyBoardBase.h"
#include "pso/ui/MenuText.h"
#include "ArrayCount.h"
#include "pso/system/TextGroup.h"

// show_message_window: position and size of the message window it opens.
const f32 enter_base_message_window_position[2] = { 46.0f, 110.0f };

const f32 enter_base_message_window_size[2] = { 548.0f, 120.0f };

// create_default_callback: the two rects passed to TAdEnterSerialAccessGC::create_callback.
const NJS_POINT2 enter_base_callback_position = { 73.0f, 220.0f };

const NJS_POINT2 enter_base_callback_size = { 494.0f, 60.0f };

// create_parts: TAdSelectCurGC rects; SERIAL_ENTRY_FIELD_PROVIDER_PASSWORD starts at the third position and the
// second size.
const TAdEnterBaseGC::Position enter_base_cursor_positions[4] = {
    { 155.0f, 231.0f }, { 155.0f, 251.0f }, { 87.0f, 231.0f }, { 87.0f, 251.0f }
};

const TAdEnterBaseGC::Position enter_base_cursor_sizes[2] = { { 330.0f, 20.0f }, { 466.0f, 18.0f } };

const s32 serial_keyboard_field_width_table[4] = { 10, 12, 8, 31 };

// The anchor of the centred prompt text.
const f32 enter_base_text_anchor[2] = { 320.0f, 250.0f };

const f32 serial_keyboard_position_table[4][2] = {
    { 234.0f, 500.0f }, { 234.0f, 500.0f }, { 256.0f, 230.0f }, { 87.0f, 500.0f }
};

// inferred: names follow the users. The entry field and the password field each draw a box
// (position, 4-byte vertex color) on a TAdPlyChrSelPlateGC of the given size.
const NJS_POINT2 entry_field_box_pos = { 256.0f, 230.0f };

const f32 entry_field_box_size[2] = { 120.0f, 18.0f };

const NJS_POINT2 password_field_box_pos = { 87.0f, 230.0f };

const f32 password_field_box_size[2] = { 466.0f, 18.0f };

const f32 password_field_text_pos[2] = { 87.0f, 230.0f };

const NJS_COLOR entry_field_box_color = { 0xFF };

const NJS_COLOR password_field_box_color = { 0xFF };

// inferred: per-field mode passed to the TKeyBoardControl ctor by create_keyboard_control.
const KeyboardModes serial_keyboard_mode_table = { 3, 3, 2, 0 };

const char *TAdEnterBaseGC::class_name = "TAdEnterBaseGC";

TAdEnterBaseGC::Position password_screen_status_line_position[1] = { 0.0f, 0.0f };

u32 serial_access_entered_value_table[4] = { 0 };

// The TU's .sbss, in this order; TAdEnterPasswordGC and TAdEnterPPPPassGC share the first two.
TKeyBoardControl *password_entry_keyboard_control;

password_entry_state password_entry_dispatch_state;

serial_entry_field TAdEnterBaseGC::entry_mode;

char serial_access_hex_string_buf[64];

s32 is_pso_pass_save_accepted(void) {
    return pso_pass_save_accepted;
}

TAdEnterBaseGC::TAdEnterBaseGC(TObject *parent) : TObject(parent) {
    m_name = TAdEnterBaseGC::class_name;
    reset(SERIAL_ENTRY_FIELD_SERIAL_NUMBER);
}

TAdEnterBaseGC::~TAdEnterBaseGC() {
    if (this->select_cursor != NULL) {
        ((TObject *)this->select_cursor)->queue_destruction();
        this->select_cursor = NULL;
    }
    if (prompt_window != NULL) {
        prompt_window->queue_destruction();
        prompt_window = NULL;
    }
    if (callback_window != NULL) {
        callback_window->queue_destruction();
        callback_window = NULL;
    }
}

void TAdEnterBaseGC::reset(serial_entry_field field) {
    this->close_delay_ticks = 0;
    this->pending_dispatch_state = PASSWORD_ENTRY_STATE_OPEN_KEYBOARD;
    TAdEnterBaseGC::entry_mode = field;
    input_valid = 0;
    prev_input_valid = 0;
    this->m_28 = 0;
    this->select_cursor = NULL;
    prompt_window = NULL;
    callback_window = NULL;
    password_entry_keyboard_control = 0;
}

void TAdEnterBaseGC::create_parts() {
    new TAdBackGC(this);
    new TAdBackTxtGC(this);
    if (TAdEnterBaseGC::entry_mode == SERIAL_ENTRY_FIELD_PROVIDER_PASSWORD) {
        this->select_cursor =
            new TAdSelectCurGC(tl_clipout, reinterpret_cast<const NJS_POINT2 *>(&enter_base_cursor_positions[2]),
                               reinterpret_cast<const NJS_POINT2 *>(&enter_base_cursor_sizes[1]));
        return;
    }
    this->select_cursor =
        new TAdSelectCurGC(tl_clipout, reinterpret_cast<const NJS_POINT2 *>(enter_base_cursor_positions),
                           reinterpret_cast<const NJS_POINT2 *>(enter_base_cursor_sizes));
}

void TAdEnterBaseGC::run_task() {}

void TAdEnterBaseGC::get_title_position(Position *position) {
    u32 half_width =
        calc_text_width(get_localized_text_entry(TEXT_GROUP_SERIAL_ENTRY, TEXT_SERIAL_ENTRY_REGISTER)) >> 1;
    f32 offset = half_width;
    f32 x = enter_base_text_anchor[0];
    offset = x - offset;
    position->x = offset;
    position->y = enter_base_text_anchor[1];
}

int TAdEnterSerialAccessGC::forward_input(void *window, serial_entry_field field, const char *buf) {
    return validate_input(window, field, buf);
}

int TAdEnterSerialAccessGC::validate_input(void *window, serial_entry_field field, const char *text) {
    s32 i;
    s32 n;

    LengthLimits max = { 10, 12, 8, 31 };
    max.n[2] = strlen(text);
    max.n[3] = strlen(text);
    LengthLimits min = { 10, 12, 1, 0 };
    if (strlen(text) < min.n[field]) {
        return 0;
    }
    switch (field) {
    case SERIAL_ENTRY_FIELD_SERIAL_NUMBER:
    case SERIAL_ENTRY_FIELD_ACCESS_KEY:
        n = max.n[field];
        for (i = 0; i < n; i++, text++) {
            if (!is_digit(*text)) {
                return 0;
            }
        }
        break;
    case SERIAL_ENTRY_FIELD_PASSWORD:
        n = max.n[field];
        for (i = 0; i < n; i++, text++) {
            if (!is_alnum(*text)) {
                return 0;
            }
        }
        break;
    case SERIAL_ENTRY_FIELD_PROVIDER_PASSWORD:
        break;
    }
    return 1;
}

char *TAdEnterSerialAccessGC::serial_to_hex_string(const char *serial) {
    unsigned int v = 0;
    sscanf(serial, "%08X", &v);
    memset(serial_access_hex_string_buf, 0, sizeof(serial_access_hex_string_buf));
    if (v != 0) {
        sprintf(serial_access_hex_string_buf, "%010lu", (unsigned long)v);
    }
    return serial_access_hex_string_buf;
}

void store_serial_access_key(const char *serial, const char *access_key, const char *password) {
    CharacterFile *instance;

    instance = TAdSinglePlyChrSelectGC::get_instance();
    if (instance != 0) {
        strncpy(instance->serial_number, serial, sizeof(instance->serial_number) - 1);
        strncpy(instance->access_key, access_key, sizeof(instance->access_key) - 1);
        if (is_pso_pass_save_accepted()) {
            strncpy(instance->password, password, sizeof(instance->password) - 1);
        }
    }
}

void clear_state(void) {
    CharacterFile *instance;

    instance = TAdSinglePlyChrSelectGC::get_instance();
    if (instance != NULL) {
        memset(instance->serial_number, 0, sizeof(instance->serial_number));
        memset(instance->access_key, 0, sizeof(instance->access_key));
        memset(instance->password, 0, sizeof(instance->password));
    }
}

void clear_serial_buffer() {
    CharacterFile *instance;

    instance = TAdSinglePlyChrSelectGC::get_instance();
    if (instance != NULL) {
        memset(instance->password, 0, sizeof(instance->password));
    }
}

s32 TAdEnterSerialAccessGC::has_serial_input(TObject *parent, serial_entry_field field) {
    return (s8)*get_serial_text(parent, field) ? 1 : 0;
}

u8 *TAdEnterSerialAccessGC::get_serial_text(TObject *owner, serial_entry_field field) {
    if (field == SERIAL_ENTRY_FIELD_PROVIDER_PASSWORD) {
        return (u8 *)"";
    }
    if (field == SERIAL_ENTRY_FIELD_PASSWORD && !is_pso_pass_save_accepted()) {
        return (u8 *)"";
    }
    if (TAdSinglePlyChrSelectGC::get_instance()->serial_number[0] != 0) {
        switch (field) {
        case SERIAL_ENTRY_FIELD_SERIAL_NUMBER:
            return (u8 *)TAdEnterSerialAccessGC::serial_to_hex_string(
                TAdSinglePlyChrSelectGC::get_instance()->serial_number);
        case SERIAL_ENTRY_FIELD_ACCESS_KEY:
            return (u8 *)TAdSinglePlyChrSelectGC::get_instance()->access_key;
        case SERIAL_ENTRY_FIELD_PASSWORD:
            return (u8 *)TAdSinglePlyChrSelectGC::get_instance()->password;
        }
    } else if (serial_access_entered_value_table[field] == TAdEnterSerialAccessGC::get_serial_seed()) {
        switch (field) {
        case SERIAL_ENTRY_FIELD_SERIAL_NUMBER:
            return get_raw_serial_input_buffer();
        case SERIAL_ENTRY_FIELD_ACCESS_KEY:
            return get_access_key_input_buffer();
        case SERIAL_ENTRY_FIELD_PASSWORD:
            return get_password_input_buffer();
        }
    }
    return (u8 *)"";
}

TWindowBase *show_message_window(void *owner, s32 message_index) {
    TWindowMessage *window = create_message_window_for_size((NJS_POINT2 *)enter_base_message_window_position,
                                                            (NJS_POINT2 *)enter_base_message_window_size);
    window->append_line(get_localized_text_entry(TEXT_GROUP_SERIAL_ENTRY, message_index), 1);
    return window;
}

TWindowCallBack *TAdEnterBaseGC::create_default_callback() {
    return TAdEnterSerialAccessGC::create_callback(&enter_base_callback_position, &enter_base_callback_size,
                                                   render_entry_window);
}

TKeyBoardControl *TAdEnterSerialAccessGC::create_keyboard_control(TObject *parent, serial_entry_field field) {
    TKeyBoardControl *kb;
    if (field < 0 || field >= ARRAY_COUNT(serial_keyboard_field_width_table)) {
        return NULL;
    }
    KeyboardModes modes = serial_keyboard_mode_table;
    kb = new TKeyBoardControl(parent, serial_keyboard_field_width_table[field], 0, modes.b[field], local_client_id);
    if (kb == NULL) {
        return NULL;
    }
    kb->set_sub_position((u8 *)serial_keyboard_position_table[field]);
    if (has_serial_input(parent, field) != 0) {
        kb->set_text((char *)get_serial_text(parent, field));
    }
    if (field != SERIAL_ENTRY_FIELD_PROVIDER_PASSWORD) {
        kb->set_composer_flag62_bit4();
    }
    return kb;
}

void render_entry_window(void *window, void *context) {
    WindowDrawContext *draw_context = (WindowDrawContext *)context;
    ((TWindowBase *)window)->draw_window_frame(draw_context);
    draw_menu_text_scaled(password_screen_status_line_position[0].x, password_screen_status_line_position[0].y, 0.8f,
                          get_localized_text_entry(TEXT_GROUP_SERIAL_ENTRY, TEXT_SERIAL_ENTRY_REGISTER), -1);
    switch (TAdEnterBaseGC::entry_mode) {
    case SERIAL_ENTRY_FIELD_SERIAL_NUMBER:
    case SERIAL_ENTRY_FIELD_ACCESS_KEY:
        entry_window_render_stub();
        return;
    case SERIAL_ENTRY_FIELD_PASSWORD:
        draw_entry_field_box();
        return;
    case SERIAL_ENTRY_FIELD_PROVIDER_PASSWORD:
        draw_masked_password_field(draw_context);
        return;
    }
}

void TAdEnterBaseGC::render() {}

void entry_window_render_stub(void) {}

void draw_entry_field_box(void) {
    ChrSelPlateLayout layout;
    const f32 *src = entry_field_box_size;
    layout.width = src[0];
    layout.height = src[1];
    TAdPlyChrSelPlateGC plate(tl_clipout, &layout);
    NJS_COLOR w = entry_field_box_color;
    draw_selection_plate(&plate, const_cast<NJS_POINT2 *>(&entry_field_box_pos), w, 0);
}

void draw_masked_password_field(WindowDrawContext *context) {
    char buf[128];
    char *str;
    s32 len;
    s32 i;
    char *q;
    if (password_entry_keyboard_control != 0) {
        ChrSelPlateLayout layout;
        layout.width = password_field_box_size[0];
        layout.height = password_field_box_size[1];
        TAdPlyChrSelPlateGC plate(tl_clipout, &layout);
        NJS_COLOR w = password_field_box_color;
        draw_selection_plate(&plate, const_cast<NJS_POINT2 *>(&password_field_box_pos), w, 0);
        str = password_entry_keyboard_control->realloc_buffer();
        len = strlen(str);
        delete[] str;
        memset(buf, 0, sizeof(buf));
        q = buf;
        for (i = 0; i < len; i++) {
            *q++ = '*';
        }
        buf[len] = 0;
        len = calc_text_width("*");
        draw_menu_font_string_white(buf, password_field_text_pos[0], password_field_text_pos[1]);
        NJS_POINT2 p2;
        p2.x = password_field_text_pos[0] + (f32)(len * password_entry_keyboard_control->get_cursor_position());
        p2.y = password_field_text_pos[1];
        draw_text_cursor(context, &p2);
    }
}
