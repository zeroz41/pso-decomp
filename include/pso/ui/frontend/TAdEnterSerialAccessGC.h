#ifndef PSO_UI_FRONTEND_TADENTERSERIALACCESSGC_H
#define PSO_UI_FRONTEND_TADENTERSERIALACCESSGC_H

#include "pso/ui/window/WindowCallback.h"
#include "types.h"
#include "pso/system/NinjaTypes.h"
#include "pso/ui/frontend/TAdEnterBaseGC.h"

class TAdSelectCurGC;
class TKeyBoardControl;
class TWindowBase;
struct TWindowCallBack;
struct WindowDrawContext;

// The run_task states (input_state).
enum TAdEnterSerialAccessGC_input_state {
    SERIAL_ACCESS_INPUT_STATE_INIT = 0,
    SERIAL_ACCESS_INPUT_STATE_OPEN_SERIAL_NUMBER = 1,  // title, prompt and keyboard for the serial number
    SERIAL_ACCESS_INPUT_STATE_ENTER_SERIAL_NUMBER = 2, // update_serial_input
    SERIAL_ACCESS_INPUT_STATE_OPEN_ACCESS_KEY = 3,     // title, prompt and keyboard for the access key
    SERIAL_ACCESS_INPUT_STATE_ENTER_ACCESS_KEY = 4,    // update_access_key_input
    SERIAL_ACCESS_INPUT_STATE_CLOSE_DELAY = 5,         // waits for the closed windows, then moves to next_state
    SERIAL_ACCESS_INPUT_STATE_TO_LIC_AGREEMENT = 6,    // B on the serial number: back to the licence agreement
    SERIAL_ACCESS_INPUT_STATE_TO_ENTER_PASSWORD = 7,   // access key entered: on to the password screen
};

struct TAdEnterSerialAccessGC : public TAdEnterBaseGC {
    static const char *name;
    TAdEnterSerialAccessGC(TObject *parent);
    virtual ~TAdEnterSerialAccessGC();
    virtual void render();
    virtual void run_task();
    TAdEnterSerialAccessGC_input_state prev_state;
    TAdEnterSerialAccessGC_input_state next_state;
    s32 state_timer;
    s32 serial_length;
    TObject *title;
    TAdSelectCurGC *cursor;
    TWindowBase *message_window;
    TWindowBase *draw_window;
    s32 serial_valid;
    s32 prev_serial_valid;
    // The word at +0x118 of the system save payload (of the second card's for get_serial_result); get_serial_seed seeds the character select serial RNG.
    static s32 get_serial_seed();
    static s32 get_serial_result();
    static void draw_screen(void *window, void *context);
    static void draw_serial_chars(WindowDrawContext *context);
    static void draw_serial_separators();
    static void draw_serial_plates();
    static void format_dashed_serial(char *dst, const char *src, u32 count, const u32 *lengths);
    static char *get_formatted_serial();
    static s32 parse_serial_value();
    static void initialize_serial_input(const char *serial);
    static void set_access_key(const char *key);
    static void set_raw_serial(const char *serial);
    static char *convert_serial_hex_to_decimal(const char *serial);
    static char *hex_to_decimal_string(const char *serial);
    TWindowCallBack *create_draw_callback();
    TWindowBase *open_message_window(s32 text_index);
    void update_text_input(serial_entry_field field);
    void update_access_key_input();
    void update_serial_input();
    static void set_entered_value(u32 value, serial_entry_field field);
    static TWindowCallBack *create_callback(const NJS_POINT2 *position, const NJS_POINT2 *scale,
                                            WindowCallback callback);
    static char *serial_to_hex_string(const char *serial);
    static int forward_input(void *screen, serial_entry_field field, const char *text);
    // 1 when text is a valid entry for `field`: the serial number and access key take digits, the password letters and
    // digits.
    static int validate_input(void *window, serial_entry_field field, const char *text);
    // 1 when get_serial_text has a value for `field` to prefill the keyboard with.
    static s32 has_serial_input(TObject *parent, serial_entry_field field);
    // The saved (or entered) text of `field`: serial, access key or password; "" for the rest.
    static u8 *get_serial_text(TObject *owner, serial_entry_field field);
    static TKeyBoardControl *create_keyboard_control(TObject *parent, serial_entry_field field);

    static const NJS_POINT2 selection_positions[2];
    static char raw_serial_buffer[12];
    static char access_key_input_buffer[16];
    static TKeyBoardControl *keyboard_control;
    static TAdEnterSerialAccessGC_input_state input_state;
};

LAYOUT_ASSERT(TAdEnterSerialAccessGC_size, sizeof(TAdEnterSerialAccessGC) == 0x68);

char *format_saved_serial(void);
char *format_entered_access_key(void);
char *format_entered_serial(void);
TWindowCallBack *create_callback_at_zero_vec2(WindowCallback callback);
void clear_serial_buffer();
void store_serial_access_key(const char *serial, const char *access_key, const char *password);

#endif
