#ifndef PSO_UI_CHARCREATE_TOBJCMAUTOMKDATA_H
#define PSO_UI_CHARCREATE_TOBJCMAUTOMKDATA_H
#include "pso/system/task/TObject.h"
#include "pso/ui/charcreate/CharacterAppearance.h"

// TObjCMAutoMkData::state.
enum cm_auto_mk_state_id {
    CM_AUTO_MK_START = 0,
    CM_AUTO_MK_INPUT = 1,    // A rolls a random appearance, B closes
    CM_AUTO_MK_CLOSING = 2,  // fades out, then destroys itself
    CM_AUTO_MK_BLENDING = 3, // moves colour and proportions to the rolled values
};

class TObjCMAutoMkData : public TObject {
public:
    static const char *name;
    CharacterAppearanceFields *appearance;
    cm_auto_mk_state_id state;
    s32 ticks;
    s16 red, green, blue, padding;
    f32 width, height, fade;
    TObjCMAutoMkData(TObject *parent);
    virtual ~TObjCMAutoMkData();
    virtual void run_task();
    virtual void render();
    static TObjCMAutoMkData *create(TObject *parent);
};
#endif
