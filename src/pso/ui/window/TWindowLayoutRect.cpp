#include "types.h"
#include "pso/ui/window/TWindowLayoutRect.h"

TWindowLayoutRect::TWindowLayoutRect(WindowLayoutRectRecord *rec, s32 client) : TWindowLayoutEntry(client) {
    this->x = rec->x;
    this->y = rec->y;
    this->width = rec->width;
    this->height = rec->height;
}

TWindowLayoutRect::TWindowLayoutRect(s32 client) : TWindowLayoutEntry(client) {
    this->x = 0.0f;
    this->y = 0.0f;
    this->width = 0.0f;
    this->height = 0.0f;
}

TWindowLayoutRect::~TWindowLayoutRect() {}

void TWindowLayoutRect::update() {}

void TWindowLayoutRect::render(WindowDrawContext *) {}
