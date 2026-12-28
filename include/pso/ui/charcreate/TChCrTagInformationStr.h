#ifndef PSO_UI_CHARCREATE_TCHCRTAGINFORMATIONSTR_H
#define PSO_UI_CHARCREATE_TCHCRTAGINFORMATIONSTR_H

#include "pso/system/task/TObject.h"
#include "types.h"

extern s32 char_creation_tag_info_selected_index;

// TChCrTagInformationStr::state.
enum tag_information_str_state_id {
    TAG_INFORMATION_STR_DELAY = 0, // counts delay down
    TAG_INFORMATION_STR_FADE_IN = 1,
    TAG_INFORMATION_STR_FADE_OUT = 2, // another tag was selected; destroys itself at alpha 0
};

class TChCrTagInformationStr : public TObject {
public:
    static const char *class_name;
    TChCrTagInformationStr(TObject *parent, s32 tag_index);
    virtual ~TChCrTagInformationStr();
    virtual void render();
    virtual void run_task();
    static TChCrTagInformationStr *create(TObject *parent, s32 index);

    tag_information_str_state_id state;
    // Compared with char_creation_tag_info_selected_index; picks the text block.
    s32 tag_index;
    s32 text_group;
    s32 first_text_entry;
    s32 delay;
    f32 alpha;
    s32 frame;
};

class TObject;

void clear_char_creation_tag_selection(void);
void clear_char_creation_tag_selection_2(void);
void select_char_creation_tag_info(TObject *object, s32 index);

#endif
