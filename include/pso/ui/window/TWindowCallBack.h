#ifndef PSO_UI_WINDOW_TWINDOWCALLBACK_H
#define PSO_UI_WINDOW_TWINDOWCALLBACK_H

#include "types.h"
#include "pso/ui/window/TWindowBase.h"
#include "pso/ui/window/WindowCallback.h"

struct TWindowCallBack : public TWindowBase {
    static const char *class_name;
    TWindowCallBack(const NJS_POINT2 *position, const NJS_POINT2 *scale, WindowCallback callback_function);
    virtual ~TWindowCallBack();
    static TWindowCallBack *create(const NJS_POINT2 *position, const NJS_POINT2 *scale, WindowCallback callback);
    void render();
    void run_task();
    void set_callback(WindowCallback callback_function);
    WindowCallback callback;
};

// TWindowCallBack::create at the zero point with a zero size.
TWindowCallBack *create_callback_at_zero_vec2(WindowCallback callback);

LAYOUT_ASSERT(TWindowCallBack_size, sizeof(TWindowCallBack) == 0x64);
LAYOUT_ASSERT(TWindowCallBack_callback_offset, offsetof(TWindowCallBack, callback) == 0x60);

#endif
