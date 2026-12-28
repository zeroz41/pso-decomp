#ifndef PSO_UI_FRONTEND_TADCHRSELSLOTGC_H
#define PSO_UI_FRONTEND_TADCHRSELSLOTGC_H
#include "types.h"
#include "pso/system/task/TObject.h"
#include <stddef.h>

struct CharacterSlotQuad {
    f32 left, top, right, bottom, u0, v0, u1, v1;
};

struct CharacterSlotPosition {
    f32 x, y;
};
struct NJS_TEXLIST;

// The slot texture's file name and texture list, one entry per language.
struct ChrSelSlotNames {
    const char *v[5];
};

struct ChrSelSlotTexlists {
    NJS_TEXLIST *v[5];
};

class TAdChrSelSlotGC : public TObject {
public:
    static const char *name;
    TAdChrSelSlotGC(TObject *_w1);
    virtual ~TAdChrSelSlotGC();
    virtual void run_task();
    virtual void render();
    s32 frame;
    CharacterSlotQuad quads[5];
    CharacterSlotPosition positions[5];
    u32 alpha[5];
    u32 colors[5];
    s32 visible[5];
    s32 enabled;

public:
    void draw_slot_icons();
    void reset_all_slots();
    void init_slot_entry(s32 slot, const CharacterSlotPosition *position);
    void init_slot(s32 slot, const CharacterSlotPosition *position);
    void hide_slot_entry(s32 i); // hides slot entry i (visible[i + 2])
    void hide_slot(s32 i);       // hides slot i (visible[i])

    void set_select_index(s32 v) {
        enabled = v;
    }
};

LAYOUT_ASSERT(SlotQuadsOffset, offsetof(TAdChrSelSlotGC, quads) == 0x20);
LAYOUT_ASSERT(SlotPositionsOffset, offsetof(TAdChrSelSlotGC, positions) == 0xC0);
LAYOUT_ASSERT(SlotAlphaOffset, offsetof(TAdChrSelSlotGC, alpha) == 0xE8);
LAYOUT_ASSERT(SlotColorsOffset, offsetof(TAdChrSelSlotGC, colors) == 0xFC);
LAYOUT_ASSERT(SlotVisibleOffset, offsetof(TAdChrSelSlotGC, visible) == 0x110);
LAYOUT_ASSERT(SlotObjectSize, sizeof(TAdChrSelSlotGC) == 0x128);

void load_chr_sel_slot_texture();
void free_chr_sel_slot_texture();

#endif
