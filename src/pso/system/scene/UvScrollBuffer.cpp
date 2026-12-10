#include "types.h"
#include <dolphin/os/OSCache.h>
#include <ginja/GinjaModel.h>
#include "pso/render/GinjaUvScroll.h"
#include "pso/system/NinjaTypes.h"
#include "pso/system/memory.h"
#include "pso/system/scene/UvScrollBuffer.h"

UvScrollEntry *scroll_uv_entry_write_cursor;
s16 *scroll_uv_coordinate_write_cursor;

UvScrollBuffer::UvScrollBuffer(NJS_OBJECT *root, s32 texture_id) {
    this->totals.count = 0;
    this->totals.sum = 0;
    visit_model_tree_recursive(&this->totals, root, texture_id);
    this->entries = NULL;
    this->source_uvs = NULL;
    if (this->totals.count > 0) {
        this->entries = new UvScrollEntry[this->totals.count];
        this->source_uvs = new s16[this->totals.sum * 2];
        scroll_uv_entry_write_cursor = this->entries;
        scroll_uv_coordinate_write_cursor = this->source_uvs;
        visit_matching_models(this, root, texture_id);
    }
    this->u = 0;
    this->v = 0;
}

UvScrollBuffer::~UvScrollBuffer() {
    if (this->source_uvs != NULL) {
        delete[] this->source_uvs;
        this->source_uvs = NULL;
    }
    if (this->entries != NULL) {
        delete[] this->entries;
        this->entries = NULL;
    }
}

void UvScrollBuffer::apply_uv_offset(s16 du, s16 dv) {
    s16 dx = du % 256;
    s16 dy = dv % 256;
    s32 i;
    for (i = 0; i < this->totals.count; i++) {
        GinjaVertexArray *array = this->entries[i].array;
        s16 *src = this->entries[i].source;
        s16 *dst = static_cast<s16 *>(array->data);
        s32 j;
        for (j = 0; j < array->count; j++) {
            dst[0] = src[0] + dx;
            dst[1] = src[1] + dy;
            src += 2;
            dst += 2;
        }
        DCFlushRangeNoSync(array->data, array->count * 4);
    }
}

void UvScrollBuffer::offset_position(s32 du, s32 dv) {
    this->u += du;
    this->v += dv;
    apply_uv_offset(this->u, this->v);
}

void count_scrolled_texture_strips(ScrolledStripTotals *acc, GinjaModel *model, s32 id) {
    s32 hit = 0;
    GinjaVertexArray *p;
    if (model->primary != 0 && has_texture_scroll_entry(model->primary, id) == 1) {
        hit = 1;
    }
    if (model->secondary != 0 && has_texture_scroll_entry(model->secondary, id) == 1) {
        hit = 1;
    }
    if (hit != 0) {
        for (p = model->vertices; p != 0 && p->attribute != 0xFF; p++) {
            if (p->attribute == 5 || p->attribute == 6) {
                u16 v = p->count;
                acc->count++;
                acc->sum += v;
            }
        }
    }
}

void visit_model_tree_recursive(ScrolledStripTotals *acc, NJS_OBJECT *node, s32 id) {
    do {
        if (node->model != NULL) {
            count_scrolled_texture_strips(acc, node->ginja_model, id);
        }
        if (node->child != NULL) {
            visit_model_tree_recursive(acc, node->child, id);
        }
        node = node->sibling;
    } while (node != NULL);
}

void collect_scroll_uv_entries(UvScrollBuffer *, GinjaModel *model, s32 id) {
    s32 hit = 0;
    GinjaVertexArray *e;
    s16 *q;
    s32 i;
    u16 n;
    if (model->primary != 0 && has_texture_scroll_entry(model->primary, (u16)id) == 1) {
        set_ginja_texture_wrap_repeat(model->primary);
        hit = 1;
    }
    if (model->secondary != 0 && has_texture_scroll_entry(model->secondary, (u16)id) == 1) {
        set_ginja_texture_wrap_repeat(model->secondary);
        hit = 1;
    }
    if (hit != 0) {
        for (e = model->vertices; e != 0 && e->attribute != 0xFF; e++) {
            if (e->attribute == 5 || e->attribute == 6) {
                scroll_uv_entry_write_cursor->array = e;
                scroll_uv_entry_write_cursor->source = scroll_uv_coordinate_write_cursor;
                scroll_uv_entry_write_cursor++;
                n = e->count;
                q = static_cast<s16 *>(e->data);
                for (i = 0; i < n; i++) {
                    *scroll_uv_coordinate_write_cursor++ = q[0];
                    *scroll_uv_coordinate_write_cursor++ = q[1];
                    q += 2;
                }
            }
        }
    }
}

void visit_matching_models(UvScrollBuffer *buffer, NJS_OBJECT *node, s32 texture_id) {
    u32 id;
    do {
        id = texture_id;
        if (node->model != NULL) {
            collect_scroll_uv_entries(buffer, node->ginja_model, id);
        }
        if (node->child != NULL) {
            visit_matching_models(buffer, node->child, id);
        }
        node = node->sibling;
    } while (node != NULL);
}
