#include "types.h"
#include "pso/ui/window/TWindowLayoutRect.h"

TWindowItemCursor::TWindowItemCursor(WindowLayoutRectRecord *rec, s32 client) : TWindowItem(client) {
    this->x = rec->x;
    this->y = rec->y;
    this->width = rec->width;
    this->height = rec->height;
}

TWindowItemCursor::TWindowItemCursor(s32 client) : TWindowItem(client) {
    this->x = 0.0f;
    this->y = 0.0f;
    this->width = 0.0f;
    this->height = 0.0f;
}

TWindowItemCursor::~TWindowItemCursor() {}

void TWindowItemCursor::update() {}

void TWindowItemCursor::render(WindowDrawContext *) {}
