#include "types.h"
#include "pso/ui/window/TWindowBase.h"
#include "pso/ui/window/TWindowCallBack.h"
#include "pso/ui/window/TWindowDD.h"
#include "pso/ui/window/TWindowSubComCard.h"
#include "pso/ui/chat/TWindowSubSymbolChatPartsSet.h"
#include "pso/ui/window/WindowLayoutRecord.h"
#include "pso/system/vector.h"
#include "pso/math/Vec2Constants.h"

TWindowCallBack *create_callback_at_zero_vec2(WindowCallback callback) {
    const NJS_POINT2 *zero_vec2;

    zero_vec2 = get_zero_vec2();
    return TWindowCallBack::create(get_zero_vec2(), zero_vec2, callback);
}

TWindowCallBack *TWindowCallBack::create(const NJS_POINT2 *position, const NJS_POINT2 *scale, WindowCallback callback) {
    return new TWindowCallBack(position, scale, callback);
}

WindowDescriptor window_callback_base_params = {
    { 0.0f, 0.0f },
    50045.0f,
    NULL,
    0x23,
};

const char *TWindowCallBack::class_name = "TWindowCallBack";

TWindowCallBack::TWindowCallBack(const NJS_POINT2 *position, const NJS_POINT2 *scale, WindowCallback callback_function)
    : TWindowBase(&window_callback_base_params, 4, position) {
    m_name = class_name;
    copy_vec2(target_size, const_cast<NJS_POINT2 *>(scale));
    save_position();
    set_callback(callback_function);
}

TWindowCallBack::~TWindowCallBack() {}

void TWindowCallBack::run_task() {
    update_window();
    update_fade();
}

void TWindowCallBack::render() {
    WindowDrawContext *context = draw_default_entry();
    if (callback != NULL) {
        callback(this, context);
    }
}

void TWindowCallBack::set_callback(WindowCallback callback_function) {
    callback = callback_function;
}
