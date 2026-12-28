#ifndef PSO_UI_WINDOW_MESSAGETEXTWIDTH_H
#define PSO_UI_WINDOW_MESSAGETEXTWIDTH_H
#include "types.h"
#include "pso/ui/window/TWindowItemString.h"

// Measures a text entry on one line: no wrap width.
SHARED_INLINE void measure_message_text_width_default(TWindowItemString *entry) {
    entry->measure_text(1000000.0f);
}

#endif
