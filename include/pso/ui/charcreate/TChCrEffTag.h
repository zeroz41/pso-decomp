#ifndef PSO_UI_CHARCREATE_TCHCREFFTAG_H
#define PSO_UI_CHARCREATE_TCHCREFFTAG_H

#include "pso/system/task/TObject.h"
#include "types.h"

class TChCrEffTagStr;

class TChCrEffTag : public TObject {
public:
    // The heading the character creation tag shows (selected_heading): the index of heading_sprite_ids.
    // Each screen sets its own.
    enum heading_id {
        HEADING_NONE = -1,            // no heading: the constructor's value
        HEADING_CHARACTER_SELECT = 0, // TChCrCharSelect
        HEADING_MAIN_MENU = 1,        // TObjCMMainMenu
        HEADING_DRESSING_ROOM = 2,    // TObjCMMainMenu in the dressing room
        HEADING_HEAD = 3,             // TObjCMAssignMenu, CM_APPEARANCE_KIND_HEAD
        HEADING_FACE = 4,             // TObjCMAssignMenu, CM_APPEARANCE_KIND_FACE
        HEADING_HAIR = 5,             // TObjCMHairMenu
        HEADING_COSTUME = 6,          // TObjCMAssignMenu, CM_APPEARANCE_KIND_COSTUME
        HEADING_SKIN = 7,             // TObjCMAssignMenu, CM_APPEARANCE_KIND_SKIN
        HEADING_ANDROID_SKIN = 8,     // the same for an android
        HEADING_PROPORTION = 9,       // TObjCMProportion
        HEADING_NAME = 10,            // TObjCMName
        HEADING_AUTO = 11,            // TObjCMAutoMkData
        HEADING_COUNT,
    };

    static const char *name;
    static heading_id selected_heading;
    TChCrEffTag(TObject *parent);
    virtual void run_task();
    heading_id heading;
    f32 width, targetWidth;
    TChCrEffTagStr *label;
    virtual ~TChCrEffTag();
    void draw_chcr_tag_frame();
    void draw_chcr_tag_heading_frame();
    virtual void render();

public:
    void refresh_label();
    static void set_eff_tag(heading_id heading);
};

LAYOUT_ASSERT(TChCrEffTag_size, sizeof(TChCrEffTag) == 0x2C);

TChCrEffTag *create_TChCrEffTag(TObject *parent);

#endif
