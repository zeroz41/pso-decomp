#ifndef PSO_NETWORK_TLOBBYAUTOREPLY_H
#define PSO_NETWORK_TLOBBYAUTOREPLY_H

#include "types.h"

void sync_auto_reply_state();
const char *get_card_window_area();
void set_short_mail_text(char *text);
int is_auto_reply_enabled();
s32 set_auto_reply_enabled(s32 enabled);
s32 is_active();
void clear_auto_reply_flags();

void reset_auto_reply_flags();
void reset_auto_reply_flags_callback();

#endif
