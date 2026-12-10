#include "types.h"
#include "pso/item/TItemLoad.h"
#include "pso/ui/frontend/TAdDrawLineTask.h"

void copy_draw_line_record(DrawLineRecord *d, DrawLineRecord *s) {
    *d = *s;
}

void *RelocatedFile::get_root() {
    return root;
}
