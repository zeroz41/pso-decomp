#include "types.h"
#include "pso/ui/charcreate/TChCrTagInformationStr.h"
#include "pso/ui/charcreate/CharCreationTagSelect.h"

void clear_char_creation_tag_selection_2(void) {
    char_creation_tag_info_selected_index = -1;
}

void clear_char_creation_tag_selection(void) {
    char_creation_tag_info_selected_index = -1;
}

void select_char_creation_tag_info(TObject *o, s32 index) {
    if (index == char_creation_tag_info_selected_index || index < -1 || index >= 15) {
        return;
    }
    char_creation_tag_info_selected_index = index;
    if (index != -1) {
        TChCrTagInformationStr::create(o, index);
    }
}
