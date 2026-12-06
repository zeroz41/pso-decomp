#ifndef PSO_UI_WINDOW_TWINDOWSUBSHORTCUTLIST_H
#define PSO_UI_WINDOW_TWINDOWSUBSHORTCUTLIST_H

#include "types.h"
#include "pso/ui/window/TWindowMenuIconLine.h"

struct PageIndicator;
struct NJS_POINT2;

struct TWindowSubShortCutList : public TWindowMenuIconLine {
    TWindowSubShortCutList(const NJS_POINT2 *position, s32 index);
    virtual ~TWindowSubShortCutList();
    static const char *class_name;
    virtual void render();
    PageIndicator *storage;
    void refresh_entries();
    static TWindowSubShortCutList *create(const NJS_POINT2 *position, s32 index);
    virtual void run_task();
    void add_shortcut_entry(s32 index, s32 kind_icon, const char *src, s32 item);
};

LAYOUT_ASSERT(TWindowSubShortCutList_size, sizeof(TWindowSubShortCutList) == 0x8C);
#endif
