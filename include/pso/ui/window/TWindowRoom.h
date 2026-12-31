#ifndef PSO_UI_WINDOW_TWINDOWROOM_H
#define PSO_UI_WINDOW_TWINDOWROOM_H

#include "types.h"
#include "pso/system/task/TObject.h"
#include "pso/ui/window/TWindowBase.h"
#include <stddef.h>
#include "pso/ui/window/WindowLayoutRecord.h"

class TWindowItemString;

struct TWindowRoom : public TWindowBase {
    f32 tabParameter;

    TWindowRoom(char *title);
    virtual ~TWindowRoom();
    static const char *class_name;
    TWindowItemString *get_title_entry();
    void set_entry_display_value(const char *str);
    void draw_tab(WindowDrawContext *context);
    virtual void run_task();
    virtual void render();
};

LAYOUT_ASSERT(TWindowRoomSize, sizeof(TWindowRoom) == 0x64);
LAYOUT_ASSERT(RoomTabParameterOffset, offsetof(TWindowRoom, tabParameter) == 0x60);

// room_window_layout_entries, the layout table room_window_base_parameters points at.
struct RoomWindowLayout {
    u32 cols;
    u32 rows;
    TextLayoutRecord rec_0;
};

#endif
