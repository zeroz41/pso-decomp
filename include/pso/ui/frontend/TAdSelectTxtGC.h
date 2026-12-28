#ifndef PSO_UI_FRONTEND_TADSELECTTXTGC_H
#define PSO_UI_FRONTEND_TADSELECTTXTGC_H

#include "pso/system/task/TObject.h"
#include "types.h"
#include "pso/system/NinjaTypes.h"

class TAdSelectTxtSubGC;

// Where a select screen's text goes: its text id and screen position.
struct TAdSelectTxtLayout {
    s32 text_id;
    NJS_POINT2 position;
};

// One line of a select text: the value it shows, its line number, position and text id.
struct TAdSelectTxtEntry {
    s32 value;
    s32 index;
    NJS_POINT2 position;
    s32 text_id;
};

class TAdSelectTxtGC : public TObject {
public:
    static const char *class_name;
    TAdSelectTxtGC(TObject *parent, TAdSelectTxtLayout *layout, s32 value);
    virtual ~TAdSelectTxtGC();
    void init_slot_entries(TAdSelectTxtLayout *layout, s32 value);
    virtual void run_task();
    virtual void render();

public:
    void reset_slots(TAdSelectTxtLayout *layout, s32 value);

    TAdSelectTxtEntry entries[8];
    s32 spawn_count;
    TAdSelectTxtSubGC *lines[8];
};

extern NJS_TEXLIST *ad_select_text_texture_handle;

void load_select_gamen_texture();
void free_select_gamen_texture();

#endif
