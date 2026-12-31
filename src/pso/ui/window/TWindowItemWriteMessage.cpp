#include "types.h"
#include "pso/ui/window/TWindowItemCursor.h"
#include "pso/ui/window/WindowTextDraw.h"
#include "pso/ui/window/TWindowItemWriteMessage.h"
#include "pso/ui/font/MenuFontGlyphs.h"
#include "pso/ui/window/WindowDrawContext.h"
#include "pso/system/memory.h"
#include "pso/ui/window/TWindowSubStatusDisp.h"
#include "pso/boss/darkfalz/TOBoss4Rock.h"
#include "pso/system/NinjaTypes.h"
#include <string.h>
#include "fused.h"

int TWindowItemWriteMessage::has_content() {
    return flags & 4;
}

TWindowItemWriteMessage::TWindowItemWriteMessage(TypeLayoutRecord *rec, s32 client) : TWindowItemCursor(client) {
    height = 18.0f;
    color = -1;
    label = NULL;
    value = NULL;
    id = 0;
}

TWindowItemWriteMessage::~TWindowItemWriteMessage() {
    delete[] value;
    delete[] label;
}

void TWindowItemWriteMessage::update() {
    if (has_content())
        return;
}

void TWindowItemWriteMessage::render(WindowDrawContext *context) {
    NJS_POINT2 pos;
    if (has_content() && context->open_tick >= 0) {
        pos.x = context->inner_position.x + x;
        pos.y = context->inner_position.y + y;
        set_text_draw_params(context, 1, 1, -1.0f / (0.0897f + context->depth), 100000.0f);
        draw_window_text(&pos.x, label, color, 1, 100000.0f);
        if (!(flags & 0x10)) {
            pos.x += 154.0f;
            draw_window_text(&pos.x, ":", color, 0, 100000.0f);
        }
        pos.x += 12.0f;
        draw_window_text(&pos.x, value, color, 1, 100000.0f);
    }
}

#pragma push
#pragma fp_contract on

void TWindowItemWriteMessage::set_text(const char *label_text, s32 id) {
    s32 len;

    delete[] label;
    label = NULL;
    if (label_text != NULL) {
        len = measure_string_len(label_text);
        label = new char[len + 1];
        strncpy(label, label_text, (u32)len + 1);
    }
    this->id = id;
    flags |= 0x15;
    x = FUSED_SUB_MUL(208.5f, 0.5f, (f32)calc_text_width(label_text));
}

#pragma pop

void TWindowItemWriteMessage::set_text(const char *label_text, const char *string, s32 id) {
    s32 len;

    delete[] label;
    label = NULL;
    if (label_text != NULL) {
        len = measure_string_len(label_text);
        label = new char[len + 1];
        strncpy(label, label_text, (u32)len + 1);
    }
    this->id = id;
    x = 0.0f;
    flags |= 5;
    set_string(string);
}

void TWindowItemWriteMessage::set_string(const char *string) {
    s32 len;

    delete[] value;
    value = NULL;
    if (string != NULL) {
        x = 0.0f;
        len = measure_string_len(string);
        value = new char[len + 1];
        strncpy(value, string, (u32)len + 1);
    }
}
