#ifndef PSO_UI_WINDOW_TEXTBUILDER_H
#define PSO_UI_WINDOW_TEXTBUILDER_H

#include "types.h"

extern char text_builder_buffer[256];

inline char *get_shared_text_buffer(void) {
    return text_builder_buffer;
}

// Shared text builder: appends into text_builder_buffer at text_builder_write_cursor.
void append_padded_number(s32 v, u8 n);
void append_text_space(void);

char *format_int_decimal(s32 v, char *out);

void text_builder_append_int(s32 value);
void text_builder_append(const char *str);
void text_builder_reset(void);

void append_comma();

s8 *copy_message_page_text(const s8 *text);

void append_play_time(u32 time);

#endif
