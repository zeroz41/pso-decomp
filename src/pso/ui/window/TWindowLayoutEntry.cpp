#include "types.h"
#include "pso/ui/window/TWindowLayoutEntry.h"

void TWindowLayoutEntry::render(WindowDrawContext *) {}

void TWindowLayoutEntry::update() {}

TWindowLayoutEntry::TWindowLayoutEntry(s32 client) {
    this->flags = 0;
    this->client = client;
}

TWindowLayoutEntry::~TWindowLayoutEntry() {}
