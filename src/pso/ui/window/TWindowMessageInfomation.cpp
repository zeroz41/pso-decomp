#include "types.h"
#include "pso/ui/window/WindowLayoutEntries.h"
#include "pso/ui/window/TWindowMessageInfomation.h"
#include "pso/ui/window/MessageWindowSettingsAbi.h"

const char *TWindowMessageInfomation::class_name = "TWindowMessageInfomation";

TWindowMessageInfomation::TWindowMessageInfomation(const NJS_POINT2 *position, s32 client)
    : TWindowMessage(position, 16U, client) {
    this->m_name = class_name;
}

TWindowMessageInfomation::~TWindowMessageInfomation() {}

void TWindowMessageInfomation::render() {
    WindowDrawContext *context = get_draw_context();
    draw_visible_window_entries(this, &entry_list, context);
}

TWindowMessageInfomation *create_message_information_window(const NJS_POINT2 *position, const NJS_POINT2 *extent,
                                                            s32 client) {
    WindowDescriptor *settings = get_message_window_settings();
    TWindowMessageInfomation *window;
    settings->flags |= 0x20;
    set_message_window_size(extent, 16);
    window = new TWindowMessageInfomation(position, client);
    settings->flags &= ~0x20;
    return window;
}
