#ifndef PSO_UI_FRONTEND_TADMCSELECTGC_H
#define PSO_UI_FRONTEND_TADMCSELECTGC_H

#include "types.h"
#include "pso/system/task/TObject.h"

struct TAdMcSelectCursorGC;
class TAdChrSelSlotGC;

struct TAdMcSelectGC : public TObject {
    static const char *class_name;
    static TAdMcSelectGC * instance;
    TAdMcSelectGC(TObject *parent);
    virtual ~TAdMcSelectGC();
    virtual void render();
    u32 state;  // 0 on the first frame, then 1
    u8 _pad20[0x4];
    // m_24, m_28 and m_2c are zeroed by the ctor and never read.
    u32 m_24;
    u32 m_28;
    u32 m_2c;
    TAdChrSelSlotGC *slot_gc; // 0x30
    static void render(void *self);
    static void update_state();
    static s32 get_selected_slot_index();
    static void select_if_mc_present();
    virtual void run_task();
    static TAdMcSelectGC *create(TObject *parent);
    static void open();
    static void close();
    static TAdMcSelectCursorGC *get_mc_count();
};

LAYOUT_ASSERT(TAdMcSelectGC_size, sizeof(TAdMcSelectGC) == 0x34);

#endif
