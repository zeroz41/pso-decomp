#include "types.h"
#include "pso/ui/window/TWindowLayoutEntry.h"

void TWindowItem::render(WindowDrawContext *) {}

void TWindowItem::update() {}

TWindowItem::TWindowItem(s32 client) {
    this->flags = 0;
    this->client = client;
}

TWindowItem::~TWindowItem() {}
