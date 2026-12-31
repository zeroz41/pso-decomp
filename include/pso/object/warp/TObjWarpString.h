#ifndef PSO_OBJECT_WARP_TOBJWARPSTRING_H
#define PSO_OBJECT_WARP_TOBJWARPSTRING_H
#include "pso/system/task/TObject.h"
#include "types.h"
#include "pso/object/warp/ForestWarpResources.h"

// The warp id text ("%xF") a forced map warp shows: fades in, holds, fades out.
class TObjWarpString : public TObject {
public:
    // state values, named after the function run_task calls in each.
    enum state_id {
        STATE_DELAY_BEFORE_FADE_IN = 0,
        STATE_FADE_IN = 1,
        STATE_DELAY_BEFORE_FADE_OUT = 2,
        STATE_FADE_AND_DESTROY = 3,
    };

    static const char *class_name;
    TObjWarpString(TObject *parent, char *text, u16 client_id);
    virtual ~TObjWarpString();
    void delay_before_fade_in();
    void update_fade_in();
    void delay_before_fade_out();
    void fade_and_destroy();
    virtual void run_task();
    virtual void render();
    // Position of the text on the split-screen view showing client_id.
    WarpStringScreenPosition get_screen_position(u16 client_id);

    char text[32];
    s32 pad_3C; // set to -1 by the ctor
    s32 timer;
    f32 alpha;
    u16 client_id;
    s32 state; // a state_id
};

LAYOUT_ASSERT(TObjWarpStringSize, sizeof(TObjWarpString) == 0x50);

TObjWarpString *create_TObjWarpString(char *text, u16 client_id);

#endif
