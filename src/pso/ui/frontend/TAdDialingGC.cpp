#include "types.h"
#include "pso/ui/frontend/TAdTitleGC.h"
#include "pso/ui/frontend/TAdDialingGC.h"
#include "pso/network/TLobby.h"
#include "pso/ui/frontend/TAdTitleTexGC.h"
#include "pso/system/task/TMainTask.h"
#include "pso/ui/frontend/TAdGuideButtonGC.h"
#include "pso/render/Draw2D.h"
#include "pso/system/ControllerInputState.h"
#include "pso/ui/frontend/TAdDrawLineCtrl.h"
#include "pso/ui/keyboard/KeyBoardMenu.h"
#include <avetcp/PppApi.h>
#include "pso/ui/frontend/TAdSinglePlyChrSelectGC.h"
#include "pso/ui/font/MenuFontGlyphs.h"
#include "pso/system/task/TObject.h"
#include "pso/ui/charcreate/TObjCMHairMenu.h"
#include "pso/system/NinjaTypes.h"
#include "pso/system/ControllerInput.h"
#include <stdio.h>
#include "pso/network/NetworkConnect.h"
#include "pso/network/NetworkSettings.h"
#include "pso/system/TextGroup.h"

void TAdDialingGC::open() {
    TAdDialingGC::instance = NULL;
    load_title_midashi_texture();
    load_player_tex_texture();
}

void TAdDialingGC::close() {
    free_player_tex_texture();
    free_title_midashi_texture();
    TAdDialingGC::instance = NULL;
}

void TAdDialingGC::create() {
    if (TAdDialingGC::instance == NULL) {
        new TAdDialingGC(tl_window);
    }
}

TAdDialingGC *TAdDialingGC::instance;

const char *TAdDialingGC::name = "TAdDialingGC";

TAdDialingGC::TAdDialingGC(TObject *parent) : TObject(parent) {
    m_name = TAdDialingGC::name;
    TAdDialingGC::instance = this;
    if (is_pppoe_selected()) {
        this->dial_mode = DIAL_MODE_PPPOE;
    } else if (has_broadband_adapter() == 1) {
        this->dial_mode = DIAL_MODE_BROADBAND;
    } else {
        this->dial_mode = DIAL_MODE_MODEM;
    }
    this->dial_step = DIAL_STEP_START;
    this->frame = 0;
    this->m_28 = 0;
    this->selection = 0;
    this->prev_selection = 0;
    this->wait_frames = 0;
    this->dial_flags = 0;
}

TAdDialingGC::~TAdDialingGC() {
    TAdDialingGC::instance = 0;
}

void TAdDialingGC::run_task() {
    switch (this->dial_mode) {
    case DIAL_MODE_MODEM:
        update_idle_dial_state();
        break;
    case DIAL_MODE_PPPOE:
        update_state();
        break;
    case DIAL_MODE_BROADBAND:
        update_dial_state();
        break;
    }
    update_selection();
    this->frame = (this->frame + 1);
}

void TAdDialingGC::render() {
    dialing_render_stub(this);
    render_if_flag_set();
    draw_if_flag_set();
    update();
}

__declspec(section ".rodata") extern const NJS_POINT2 dialing_top_rect_position[] = { 0, 28.0f };
__declspec(section ".rodata") extern const NJS_POINT2 dialing_top_rect_size[] = { 640.0f, 84.0f };
__declspec(section ".rodata") extern const NJS_POINT2 dialing_bottom_rect_position[] = { 0, 310.0f };
__declspec(section ".rodata") extern const NJS_POINT2 dialing_bottom_rect_size[] = { 640.0f, 136.0f };
extern const char dialing_message_format[5] = "%s%s";

void TAdDialingGC::render_if_flag_set() {
    if ((this->dial_flags & 1) && ((s32)this->dial_mode == DIAL_MODE_MODEM)) {
        draw_dialing_rectangle(dialing_top_rect_position, dialing_top_rect_size);
    }
}

void TAdDialingGC::draw_if_flag_set() {
    if (this->dial_flags & 1) {
        draw_dialing_rectangle(dialing_bottom_rect_position, dialing_bottom_rect_size);
    }
}

// Draws a flat dark-blue quad of `size` (w, h) at `origin` (x, y) (one 2D polygon, four points).
void draw_dialing_rectangle(const NJS_POINT2 *origin, const NJS_POINT2 *size) {
    NJS_POINT2 pos[4];
    NJS_POINT2COL poly;
    NJS_COLOR col[4];
    poly.p = pos;
    poly.col = col;
    poly.tex = NULL;
    poly.num = 4;
    poly.p[0].x = origin->x;
    poly.p[0].y = origin->y;
    poly.col[0].color = 0x8F;
    poly.p[1].x = origin->x;
    poly.p[1].y = origin->y + size->y;
    poly.col[1].color = 0x8F;
    poly.p[2].x = origin->x + size->x;
    poly.p[2].y = origin->y + size->y;
    poly.col[2].color = 0x8F;
    poly.p[3].x = origin->x + size->x;
    poly.p[3].y = origin->y;
    poly.col[3].color = 0x8F;
    draw_polygon_2d(&poly, 4, 7, -120.0f);
}

void dialing_render_stub(TAdDialingGC *) {}

void TAdDialingGC::draw_dialing_status() {
    char a[32];
    char c[256];
    char b[256];
    if (read_dial_prefix(a) == 0) {
        a[0] = 0;
    }
    sprintf(b, dialing_message_format, a, get_dialing_phone_number());
    sprintf(c, get_connection_message_text(TEXT_CONNECTION_MESSAGES_DIALLING), b);
    draw_menu_font_string_white(c, 23.0f, 351.0f);
}

void TAdDialingGC::init_dialog() {
    draw_menu_font_string_white(get_connection_message_text(TEXT_CONNECTION_MESSAGES_CONNECTING_TO_PROVIDER), 23.0f,
                                331.0f);
}

void TAdDialingGC::refresh_display() {
    update_dialing_display(TEXT_CONNECTION_MESSAGES_CHECK_WEB_MODE_SETTING);
}

void TAdDialingGC::update_status_display() {
    switch (this->status_code) {
    case CONNECT_RESULT_NO_MODEM_SETTINGS:
        refresh_display();
        return;
    case CONNECT_RESULT_PPP_INIT_FAILED:
        TAdDialingGC::update_dialing_display(TEXT_CONNECTION_MESSAGES_PPP_OPEN_ERROR);
        return;
    case CONNECT_RESULT_NO_PHONE_NUMBER:
        TAdDialingGC::update_dialing_display(TEXT_CONNECTION_MESSAGES_NO_CARRIER);
        return;
    case CONNECT_RESULT_PPP_FAILED:
        TAdDialingGC::update_dialing_display(TEXT_CONNECTION_MESSAGES_SERVER_CONNECT_FAILED);
        return;
    case CONNECT_RESULT_NO_LINE:
        TAdDialingGC::update_dialing_display(TEXT_CONNECTION_MESSAGES_CHECK_PHONE_LINE);
        return;
    case CONNECT_RESULT_NO_MODEM_ADAPTER:
        TAdDialingGC::update_dialing_display(TEXT_CONNECTION_MESSAGES_CHECK_MODEM_ADAPTER);
        return;
    case CONNECT_RESULT_LINE_BUSY:
        TAdDialingGC::update_dialing_display(TEXT_CONNECTION_MESSAGES_LINE_BUSY);
        return;
    case CONNECT_RESULT_CANCELLED:
        TAdDialingGC::update_dialing_display(TEXT_CONNECTION_MESSAGES_DISCONNECT);
        return;
    case CONNECT_RESULT_LOGIN_REJECTED:
        TAdDialingGC::update_dialing_display(TEXT_CONNECTION_MESSAGES_WRONG_ISP_LOGIN);
        return;
    case CONNECT_RESULT_DEVICE_ERROR:
        TAdDialingGC::update_dialing_display(TEXT_CONNECTION_MESSAGES_CHECK_CONNECTIONS);
        return;
    case CONNECT_RESULT_DEVICE_ERROR_UNUSED:
        TAdDialingGC::update_dialing_display(TEXT_CONNECTION_MESSAGES_CHECK_CONNECTIONS);
        return;
    case CONNECT_RESULT_OK:
    case CONNECT_RESULT_DNS_FAILED:
    case CONNECT_RESULT_DHCP_FAILED:
    case CONNECT_RESULT_BAD_IP_ADDRESS:
    case CONNECT_RESULT_NO_BROADBAND_SETTINGS:
    case CONNECT_RESULT_LINK_TIMEOUT:
    case CONNECT_RESULT_RESET:
        return;
    }
}

void TAdDialingGC::handle_state() {
    switch (this->status_code) {
    case CONNECT_RESULT_DNS_FAILED:
        TAdDialingGC::update_dialing_display(TEXT_CONNECTION_MESSAGES_DNS_FAILED);
        return;
    case CONNECT_RESULT_DHCP_FAILED:
        TAdDialingGC::update_dialing_display(TEXT_CONNECTION_MESSAGES_DHCP_FAILED);
        return;
    case CONNECT_RESULT_BAD_IP_ADDRESS:
        TAdDialingGC::update_dialing_display(TEXT_CONNECTION_MESSAGES_BAD_IP_ADDRESS);
        return;
    case CONNECT_RESULT_NO_BROADBAND_SETTINGS:
        refresh_display();
        return;
    case CONNECT_RESULT_LINK_TIMEOUT:
        TAdDialingGC::update_dialing_display(TEXT_CONNECTION_MESSAGES_CHECK_NETWORK_CABLE);
        return;
    default:
        TAdDialingGC::update_dialing_display(TEXT_CONNECTION_MESSAGES_CHECK_CONNECTIONS);
        return;
    }
}

void TAdDialingGC::update_status_message() {
    switch (this->status_code) {
    case CONNECT_RESULT_DNS_FAILED:
        TAdDialingGC::update_dialing_display(TEXT_CONNECTION_MESSAGES_DNS_FAILED);
        return;
    case CONNECT_RESULT_DHCP_FAILED:
        TAdDialingGC::update_dialing_display(TEXT_CONNECTION_MESSAGES_DHCP_FAILED);
        return;
    case CONNECT_RESULT_BAD_IP_ADDRESS:
        TAdDialingGC::update_dialing_display(TEXT_CONNECTION_MESSAGES_BAD_IP_ADDRESS);
        return;
    case CONNECT_RESULT_NO_BROADBAND_SETTINGS:
        refresh_display();
        return;
    case CONNECT_RESULT_LOGIN_REJECTED:
        TAdDialingGC::update_dialing_display(TEXT_CONNECTION_MESSAGES_WRONG_ISP_LOGIN);
        return;
    case CONNECT_RESULT_LINK_TIMEOUT:
        TAdDialingGC::update_dialing_display(TEXT_CONNECTION_MESSAGES_CHECK_NETWORK_CABLE);
        return;
    default:
        TAdDialingGC::update_dialing_display(TEXT_CONNECTION_MESSAGES_CHECK_CONNECTIONS);
        return;
    }
}

void TAdDialingGC::update_dialing_display(int id) {
    draw_menu_font_string_white(get_connection_message_text(id), 23.0f, 331.0f);
}

void TAdDialingGC::update() {
    switch (this->dial_mode) {
    case DIAL_MODE_MODEM:
        if ((s32)this->dial_step != DIAL_STEP_START) {
            update_state_display();
        }
        break;
    case DIAL_MODE_PPPOE:
        if ((s32)this->dial_step == DIAL_STEP_RESULT) {
            update_status_message();
            return;
        }
        break;
    case DIAL_MODE_BROADBAND:
        if ((s32)this->dial_step == DIAL_STEP_RESULT) {
            handle_state();
        }
        break;
    }
}

void TAdDialingGC::set_dial_result(s32 status) {
    if (TAdDialingGC::instance != 0) {
        TAdDialingGC::instance->status_code = status;
        TAdDialingGC::instance->dial_step = DIAL_STEP_RESULT;
        switch (TAdDialingGC::instance->dial_mode) {
        case DIAL_MODE_MODEM:
            TAdDialingGC::instance->spawn_title_screen();
            TAdDialingGC::instance->show_guide_button();
            break;
        case DIAL_MODE_PPPOE:
        case DIAL_MODE_BROADBAND:
            switch (status) {
            case CONNECT_RESULT_OK:
            case CONNECT_RESULT_CANCELLED:
            case CONNECT_RESULT_RESET:
                return;
            }
            TAdDialingGC::instance->spawn_title_screen();
            TAdDialingGC::instance->show_guide_button();
            break;
        }
    }
}

void TAdDialingGC::show_guide_button() {
    if (!(this->dial_flags & 2)) {
        GuideButtonSpec spec;
        spec.kind = 1;
        spec.label = get_localized_text_entry(TEXT_GROUP_OPTIONS, TEXT_OPTIONS_CANCEL);
        spec.from.x = 485.0f;
        spec.to.x = 485.0f;
        spec.from.y = 421.0f;
        spec.to.y = 421.0f;
        create_guide_button(this, &spec);
        this->dial_flags = (s32)(this->dial_flags | 2);
    }
}

void TAdDialingGC::update_state_display() {
    if (this->dial_step == DIAL_STEP_RESULT) {
        switch (this->selection) {
        case 0:
            this->update_status_display();
            break;
        case 4:
            TAdDialingGC::update_dialing_display(TEXT_CONNECTION_MESSAGES_WELCOME);
            break;
        case 6:
            TAdDialingGC::update_dialing_display(TEXT_CONNECTION_MESSAGES_ATTEMPT_FAILED);
            break;
        case 8:
            this->update_status_display();
            break;
        case 1:
        case 2:
        case 3:
        case 5:
        case 7:
            break;
        }
    }
    if (this->dial_step == DIAL_STEP_CONNECTING) {
        switch (this->selection) {
        case 0:
            TAdDialingGC::update_dialing_display(TEXT_CONNECTION_MESSAGES_DISCONNECTING_PHONE);
            break;
        case 2:
            init_dialog();
            draw_dialing_status();
            break;
        case 3:
            TAdDialingGC::update_dialing_display(TEXT_CONNECTION_MESSAGES_SENDING_USER_NAME);
            break;
        case 4:
            TAdDialingGC::update_dialing_display(TEXT_CONNECTION_MESSAGES_WELCOME);
            break;
        case 6:
        case 8:
            TAdDialingGC::update_dialing_display(TEXT_CONNECTION_MESSAGES_DISCONNECTING_PHONE);
            break;
        case 1:
        case 5:
        case 7:
            break;
        }
    }
}

void TAdDialingGC::update_selection() {
    this->prev_selection = this->selection;
    if ((s32)net_session_mode != NET_SESSION_MODEM) {
        this->selection = 0;
        return;
    }
    ppp_stat((NetLinkStatus *)&this->_pad2C);
    if ((s16)this->prev_selection != this->selection) {
        this->frame = 0;
    }
}

s32 TAdDialingGC::is_dial_cancel_pressed() {
    if (test_pressed_buttons_packed(&controller_input_state.controllers[0],
                                    BUTTON_B | BUTTON_A | BUTTON_Z | BUTTON_Y | BUTTON_X) ||
        test_controller_flag_4c_color(&controller_input_state.keyboard, BUTTON_B | BUTTON_A | BUTTON_Y | BUTTON_X)) {
        return 1;
    }
    return 0;
}

void TAdDialingGC::spawn_title_screen() {
    if (!(this->dial_flags & 1)) {
        if ((s32)this->dial_mode == DIAL_MODE_MODEM) {
            new TAdTitleGC(this, 5);
        }
        create_draw_line_ctrl(this, 17, 0.0f);
        this->dial_flags = (s32)(this->dial_flags | 1);
    }
}

void TAdDialingGC::update_idle_dial_state() {
    switch (this->dial_step) {
    case DIAL_STEP_START:
        this->wait_frames++;
        if ((s32)this->wait_frames > 90) {
            spawn_title_screen();
            show_guide_button();
            this->wait_frames = 0;
            this->dial_step = DIAL_STEP_CONNECTING;
        }
        return;
    case DIAL_STEP_RESULT:
        if (static_cast<s8>(poll_reset_request()) != 0) {
            this->dial_step = DIAL_STEP_CLOSE;
            return;
        }
        this->wait_frames = (this->wait_frames + 1);
        switch (this->status_code) {
        case CONNECT_RESULT_CANCELLED:
        case CONNECT_RESULT_OK:
            if ((s32)this->wait_frames > 90) {
                this->dial_step = DIAL_STEP_CLOSE;
                return;
            }
            break;
        case CONNECT_RESULT_RESET:
            this->dial_step = DIAL_STEP_CLOSE;
            return;
        default:
            show_guide_button();
            if (this->is_dial_cancel_pressed()) {
                this->dial_step = DIAL_STEP_CLOSE;
                return;
            }
            break;
        }
        break;
    case DIAL_STEP_CLOSE:
        queue_destruction();
        break;
    }
}

void TAdDialingGC::update_state() {
    s32 status;

    switch (this->dial_step) {
    case DIAL_STEP_START:
        this->dial_step = DIAL_STEP_CONNECTING;
        return;
    case DIAL_STEP_RESULT:
        status = this->status_code;
        switch (status) {
        case CONNECT_RESULT_OK:
        case CONNECT_RESULT_CANCELLED:
        case CONNECT_RESULT_RESET:
            this->dial_step = DIAL_STEP_CLOSE;
            return;
        }
        if (this->is_dial_cancel_pressed()) {
            this->dial_step = DIAL_STEP_CLOSE;
        }
        break;
    case DIAL_STEP_CLOSE:
        queue_destruction();
        break;
    }
}

void TAdDialingGC::update_dial_state() {
    s32 status;

    switch (this->dial_step) {
    case DIAL_STEP_START:
        this->dial_step = DIAL_STEP_CONNECTING;
        return;
    case DIAL_STEP_RESULT:
        status = this->status_code;
        switch (status) {
        case CONNECT_RESULT_OK:
        case CONNECT_RESULT_CANCELLED:
        case CONNECT_RESULT_RESET:
            this->dial_step = DIAL_STEP_CLOSE;
            return;
        }
        if (this->is_dial_cancel_pressed()) {
            this->dial_step = DIAL_STEP_CLOSE;
        }
        break;
    case DIAL_STEP_CLOSE:
        queue_destruction();
        break;
    }
}
