#ifndef PSO_UI_CHARCREATE_TCHCRTAG_H
#define PSO_UI_CHARCREATE_TCHCRTAG_H
#include "pso/system/task/TObject.h"
#include "types.h"

enum TChCrTag_fade_state {
    CHCR_TAG_FADE_IN = 0,  // m_fade rises to 1 and stays until the character select applies its selection
    CHCR_TAG_FADE_OUT = 1, // m_fade falls to 0, then the tag destroys itself
};

// Base of the character-creation screen's tags: fades in on creation, fades
// its highlight while is_selected() holds and fades out once
// TChCrCharSelect::input_mode reaches CHAR_SELECT_INPUT_APPLY_SELECTION.
class TChCrTag : public TObject {
public:
    TChCrTag(TObject *parent, s32 index);
    virtual ~TChCrTag();
    virtual void run_task();
    virtual void render();
    virtual s32 is_selected();

    TChCrTag_fade_state m_fade_state;
    s32 m_index;
    f32 m_fade;
    f32 m_fade_in_step;
    f32 m_fade_out_step;
    f32 m_highlight;
    f32 m_highlight_in_step;
    f32 m_highlight_out_step;
};

LAYOUT_ASSERT(TChCrTag_size, sizeof(TChCrTag) == 0x3C);

#endif
