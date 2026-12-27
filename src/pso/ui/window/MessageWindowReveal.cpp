#include "types.h"
#include "pso/ui/window/TWindowMessagePage.h"
#include "pso/ui/window/TWindowItemString.h"
#include "pso/ui/window/TWindowBase.h"

s32 TWindowMessagePage::is_message_window_ready() {
    TWindowItemString *e;
    u32 i;
    if (!is_window_reveal_complete()) {
        return 0;
    }
    if (scroll_offset[1] != target_scroll_y) {
        return 0;
    }
    for (i = 0; i < line_count; i++) {
        e = (TWindowItemString *)get_array_entry(i);
        if (e->get_text() != NULL && !(e->flags & 0x10)) {
            return 0;
        }
    }
    return 1;
}
