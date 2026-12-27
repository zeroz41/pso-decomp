#ifndef PSO_UI_WINDOW_HELPWINDOWTOGGLE_H
#define PSO_UI_WINDOW_HELPWINDOWTOGGLE_H

#include "types.h"

class TWindowBase;

void call_if_split_screen(TWindowBase *window, s32 client_id);
void toggle_help_window_on_button(TWindowBase *window, s32 client_index);

#endif
