#include "pso/ui/window/WindowDrawContext.h"
#include "pso/ui/window/TWindowBase.h"
#include "pso/ui/window/TWindowAddition.h"

const char *TWindowAddition::class_name = "TWindowAddition";

TWindowAddition::TWindowAddition(WindowDescriptor *descriptor, s16 client, const NJS_POINT2 *position)
    : TWindowBase(descriptor, client, position) {
    init_addition(descriptor);
}

TWindowAddition::~TWindowAddition() {}

void TWindowAddition::init_addition(WindowDescriptor *) {
    m_name = class_name;
    scroll_offset[0] = 0.0f;
    scroll_offset[1] = 0.0f;
    set_position_xy(1.0f, 1.0f);
}

WindowDrawContext *TWindowAddition::get_draw_context() {
    WindowDrawContext *context = setup_window_draw_context(content_scale);
    context->inner_position.x -= scroll_offset[0];
    context->inner_position.y -= scroll_offset[1];
    return context;
}

void TWindowAddition::step_window_tween() {
    f32 d;
    u32 n = tween_ticks;
    if (n == 0) {
        d = target_size.x - frame_size.x;
        save_position();
    } else {
        d = (target_size.y - frame_size.y) / n;
        frame_position.x += (target_position.x - frame_position.x) / n;
        frame_position.y += (target_position.y - frame_position.y) / tween_ticks;
        frame_size.x += (target_size.x - frame_size.x) / tween_ticks;
        frame_size.y += d;
        tween_ticks--;
    }
    scroll_offset[1] = __fnmsubs(0.5f, d, scroll_offset[1]);
}

void TWindowAddition::set_position_xy(f32 a, f32 b) {
    this->content_scale[0] = a;
    this->content_scale[1] = b;
}
