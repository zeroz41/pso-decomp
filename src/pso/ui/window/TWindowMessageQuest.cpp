#include "pso/ui/window/MessageWindowSettingsAbi.h"
#include "types.h"
#include "pso/ui/window/TWindowMessage.h"
#include "pso/ui/window/TWindowMessageQuest.h"
#include "pso/ui/window/TWindowMessageScroll.h"
#include "pso/ui/window/WindowLayoutEntries.h"
#include "pso/ui/window/TWindowBase.h"
#include "pso/ui/window/WindowDrawContext.h"
#include "pso/network/client_id.h"
#include "pso/system/NinjaTypes.h"
#include "pso/ui/window/WindowLayout.h"

const char *TWindowMessageQuest::class_name = "TWindowMessageQuest";

static const DefaultQuestMessageExtent default_quest_message_extent = { { 384.0f, 80.0f }, 0.0f };

TWindowMessageQuest::TWindowMessageQuest(const NJS_POINT2 *position) : TWindowMessage(position, 1, local_client_id) {
    this->m_name = TWindowMessageQuest::class_name;
    frame_mode = QUEST_MESSAGE_FRAME_QUEST;
}

TWindowMessageQuest::~TWindowMessageQuest() {}

void TWindowMessageQuest::render() {
    WindowDrawContext *c;
    c = get_draw_context();
    switch (frame_mode) {
    case QUEST_MESSAGE_FRAME_QUEST:
        if (c->open_tick < 0) {
            c->scale[0] = (f32)open_tick / 7.5f;
            c->scale[1] = c->scale[0];
        }
        this->draw_quest_message_frame(c);
        break;
    case QUEST_MESSAGE_FRAME_WINDOW:
        draw_window_frame(c);
        break;
    case QUEST_MESSAGE_FRAME_NONE:
        break;
    }
    draw_visible_window_entries(this, &entry_list, c);
}

TWindowMessageQuest *create_quest_message_window() {
    return create_quest_message_window_at(reinterpret_cast<const NJS_POINT2 *>(get_window_layout_position(173)),
                                          &default_quest_message_extent.size);
}

TWindowMessageQuest *create_quest_message_window_at(const NJS_POINT2 *position, const NJS_POINT2 *extent) {
    set_message_window_size(extent, 1);
    return new TWindowMessageQuest(position);
}

int dispatch_message_window_text(TWindowMessageQuest *window, const char *text, s32 flags) {
    switch (window->frame_mode) {
    case QUEST_MESSAGE_FRAME_QUEST:
        return window->append_line_colored(text, flags, 0xFF000000);
    case QUEST_MESSAGE_FRAME_WINDOW:
    case QUEST_MESSAGE_FRAME_NONE:
        return window->append_line(text, flags);
    default:
        return 0;
    }
}

extern "C" {

void TWindowMessageQuest::set_frame_mode(s32 mode) {
    frame_mode = mode;
}
}
