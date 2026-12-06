#ifndef PSO_UI_CHARCREATE_TCHCREFFTAG_H
#define PSO_UI_CHARCREATE_TCHCREFFTAG_H

#include "pso/system/task/TObject.h"
#include "types.h"

class TChCrEffTagStr;

// The heading the character creation tag shows (TChCrEffTag::selected_heading): the index of heading_sprite_ids.
// Each screen sets its own.
enum TChCrEffTag_heading {
    CHCR_HEADING_NONE = -1,            // no heading: the constructor's value
    CHCR_HEADING_CHARACTER_SELECT = 0, // TChCrCharSelect
    CHCR_HEADING_MAIN_MENU = 1,        // TObjCMMainMenu
    CHCR_HEADING_DRESSING_ROOM = 2,    // TObjCMMainMenu in the dressing room
    CHCR_HEADING_HEAD = 3,             // TObjCMAssignMenu, CM_APPEARANCE_KIND_HEAD
    CHCR_HEADING_FACE = 4,             // TObjCMAssignMenu, CM_APPEARANCE_KIND_FACE
    CHCR_HEADING_HAIR = 5,             // TObjCMHairMenu
    CHCR_HEADING_COSTUME = 6,          // TObjCMAssignMenu, CM_APPEARANCE_KIND_COSTUME
    CHCR_HEADING_SKIN = 7,             // TObjCMAssignMenu, CM_APPEARANCE_KIND_SKIN
    CHCR_HEADING_ANDROID_SKIN = 8,     // the same for an android
    CHCR_HEADING_PROPORTION = 9,       // TObjCMProportion
    CHCR_HEADING_NAME = 10,            // TObjCMName
    CHCR_HEADING_AUTO = 11,            // TObjCMAutoMkData
    CHCR_HEADING_COUNT,
};

class TChCrEffTag : public TObject {
public:
    static const char *name;
    static TChCrEffTag_heading selected_heading;
    TChCrEffTag(TObject *parent);
    virtual void run_task();
    TChCrEffTag_heading heading;
    f32 width, targetWidth;
    TChCrEffTagStr *label;
    virtual ~TChCrEffTag();
    void draw_chcr_tag_frame();
    void draw_chcr_tag_heading_frame();
    virtual void render();

public:
    void refresh_label();
    static void set_eff_tag(TChCrEffTag_heading heading);
};

LAYOUT_ASSERT(TChCrEffTag_size, sizeof(TChCrEffTag) == 0x2C);

TChCrEffTag *create_TChCrEffTag(TObject *parent);

#endif
