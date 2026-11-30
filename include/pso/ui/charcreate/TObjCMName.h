#ifndef PSO_UI_CHARCREATE_TOBJCMNAME_H
#define PSO_UI_CHARCREATE_TOBJCMNAME_H
#include "pso/system/task/TObject.h"
#include "pso/ui/charcreate/CharacterAppearance.h"
#include "types.h"
#include "pso/math/TMath.h"
#include "pso/render/RgbaColor.h"

extern "C" vec2f creation_name_panel_position[];

struct CharacterAppearanceFields;

struct TKeyBoardControl;

class TObjCMName : public TObject {
public:
    CharacterAppearanceFields *appearance;
    s32 initialized;
    TKeyBoardControl *keyboard;
    s32 ticks;
    s32 active;
    f32 fade;
    TObjCMName(TObject *parent);
    virtual ~TObjCMName();
    virtual void run_task();
    virtual void render();
    static TObjCMName *create(TObject *parent);
    // A non-zero result rejects the entered name: run_task keeps the old one and plays 0x52608.
    s32 is_name_rejected(char *name);

    static const char *class_name;
};

LAYOUT_ASSERT(TObjCMNameSize, sizeof(TObjCMName) == 0x34);
LAYOUT_ASSERT(TObjCMNameFadeOffset, offsetof(TObjCMName, fade) == 0x30);

struct CreationMenuModeList {
    s32 count;
    s32 *entries;
};

// RGBA colour of the hair colour bars (inferred: the alpha byte is set from the fade).
union HairBarColor {
    u32 rgba;
    RgbaBytes c;
};

#endif
