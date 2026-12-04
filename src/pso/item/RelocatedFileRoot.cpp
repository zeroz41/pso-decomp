#include "types.h"
#include "pso/item/TItemLoad.h"

#pragma inline_depth(1)
#pragma dont_inline off

struct DrawLineEnd {
    s32 w[4];
};

struct DrawLineRecord {
    s32 key;
    DrawLineEnd start;
    DrawLineEnd end;
    f32 speed;
    f32 width;
};

extern "C" {
void copy_draw_line_record(DrawLineRecord *d, DrawLineRecord *s);
}

void copy_draw_line_record(DrawLineRecord *d, DrawLineRecord *s) {
    d->key = s->key;
    d->start = s->start;
    d->end = s->end;
    d->speed = s->speed;
    d->width = s->width;
}

void *RelocatedFile::get_root() {
    return root;
}
