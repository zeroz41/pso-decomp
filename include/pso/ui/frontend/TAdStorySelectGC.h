#ifndef PSO_UI_FRONTEND_TADSTORYSELECTGC_H
#define PSO_UI_FRONTEND_TADSTORYSELECTGC_H

#include "pso/system/task/TObject.h"
#include "types.h"

class TAdSelectCurGC;
class TAdGuideTxtGC;

class TAdStorySelectGC : public TObject {
public:
    static const char *class_name;
    TAdStorySelectGC(TObject *parent);
    virtual ~TAdStorySelectGC();
    virtual void run_task();
    virtual void render();
public:
    // The story list's cursor row (story_select_cursor): EPISODE_1 or EPISODE_2;
    // when the player takes the ending warp, dispatch_select_phase switches on it to pick the ending phase.
    static int get_story_select();

    TAdSelectCurGC *cursor;  // 0x1C: the story list's cursor
    TAdGuideTxtGC *guide;    // 0x20: the guide text; line 1 follows the cursor
};

LAYOUT_ASSERT(TAdStorySelectGC_size, sizeof(TAdStorySelectGC) == 0x24);

// Cursor of the story list: cleared by the constructor, run_task stores the list's cursor every
// frame (name inferred from that).
extern s32 story_select_cursor;

#endif
