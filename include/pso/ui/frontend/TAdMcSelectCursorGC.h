#ifndef PSO_UI_FRONTEND_TADMCSELECTCURSORGC_H
#define PSO_UI_FRONTEND_TADMCSELECTCURSORGC_H

#include "types.h"
#include <stddef.h>
#include "pso/ui/frontend/TAdMcSelectMcGC.h"

struct TAdMcCheckGC;
#include "pso/system/task/TObject.h"

struct TAdMcSelectCursorGC : public TObject {
    static NJS_TEXLIST *texture_entry;
    static const char *class_name;
    static TAdMcSelectCursorGC *instance;
    TAdMcSelectCursorGC(TObject *parent);
    virtual ~TAdMcSelectCursorGC();
    s32 selection_locked;
    s32 selected_slot;
    s32 previous_slot;
    McSelectMcQuad quads[8];
    u32 cursor_alpha;
    u32 m_12c;
    u8 _pad130[0x4];
    u32 m_134;
    u32 m_138;
    u32 render_direct;
    void render_cursor();
    s32 get_slot_index();
    void set_render_direct(s32 mode);
    virtual void render();
    virtual void run_task();
    static TAdMcSelectCursorGC *get_instance(TObject *parent);
    static void release_cursor_entry();
    static void init_resource();
    static TAdMcCheckGC *get_cursor_type(int slot);
    void unlock_selection(); // clears selection_locked; defined in TAdMcSelectGC.cpp
    void lock_selection();   // sets selection_locked to 1; defined in TAdMcSelectGC.cpp
    // returns selected_slot, the selected slot; defined in TAdMcSelectMcGC.cpp, its only caller
    s32 get_selected_slot();
};

LAYOUT_ASSERT(TAdMcSelectCursorGC_quads_offset, offsetof(TAdMcSelectCursorGC, quads) == 0x28);
LAYOUT_ASSERT(TAdMcSelectCursorGC_cursor_alpha_offset, offsetof(TAdMcSelectCursorGC, cursor_alpha) == 0x128);
LAYOUT_ASSERT(TAdMcSelectCursorGC_mode_offset, offsetof(TAdMcSelectCursorGC, render_direct) == 0x13C);
LAYOUT_ASSERT(TAdMcSelectCursorGC_size, sizeof(TAdMcSelectCursorGC) == 0x140);

#endif
