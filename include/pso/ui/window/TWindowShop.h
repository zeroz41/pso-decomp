#ifndef PSO_UI_WINDOW_TWINDOWSHOP_H
#define PSO_UI_WINDOW_TWINDOWSHOP_H
#include "types.h"
#include "pso/ui/window/TWindowMenuIconLine.h"

class TWindowShop : public TWindowMenuIconLine {
public:
    TWindowShop(const NJS_POINT2 *position, const char *title, u32 count, WindowDescriptor *descriptor);
    TWindowShop(const char *title, u32 count, s32 client);
    virtual ~TWindowShop();
    static const char *class_name;
    void init_list_window(const char *title);
    virtual void render();
    virtual void run_task();
    void set_capacity(s32 capacity);
    s32 capacity; // drawn as the list's capacity when > 0 (the bank's 200 rows)
};

LAYOUT_ASSERT(TWindowShop_size, sizeof(TWindowShop) == 0x8C);

// Opens the shop item list (title text, row capacity) placed for the current camera layout.
TWindowShop *create_item_list_window(const char *title, s32 count, s32 client);
TWindowShop *open_default(const char *title);

#endif
