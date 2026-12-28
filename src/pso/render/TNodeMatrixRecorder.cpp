#include "types.h"
#include "pso/render/TNodeMatrixRecorder.h"
#include "pso/boss/darkfalz/TOBoss4Rock.h"
#include "pso/boss/derolle/TObjBoss2Tunnel.h"
#include "pso/system/GameUtil.h"
#include <ginja/ChunkModelDraw.h>
#include <ginja/MatrixStack.h>
#include "pso/system/NinjaTypes.h"
#include "pso/render/ScreenSpriteDraw.h"
#include <ginja/DebugFont.h>

s32 recorded_node_index;
s32 recorded_node_count;
GC_Mtx *recorded_node_matrices;
ChunkModelNodeCallback recorded_node_callback;

TNodeMatrixRecorder::TNodeMatrixRecorder(TObject *parent, NJS_OBJECT *model) : TObject(parent) {
    this->model = model;
    motion = NULL;
    frame = 0.0f;
    draw_cursor = 0;
    node_count = count_tree_nodes(model);
    node_matrices = new GC_Mtx[node_count];
    draw_callback = NULL;
    node_callback = 0;
}

TNodeMatrixRecorder::~TNodeMatrixRecorder() {
    delete[] node_matrices;
}

void record_node_matrix(NJS_OBJECT *node);

void TNodeMatrixRecorder::record_pose(NJS_MOTION *new_motion, f32 new_frame) {
    motion = new_motion;
    frame = new_frame;
    recorded_node_index = 0;
    recorded_node_count = node_count;
    recorded_node_matrices = node_matrices;
    recorded_node_callback = node_callback;
    set_chunk_model_node_callback(record_node_matrix);
    draw_motion(model, new_motion, new_frame);
    set_chunk_model_node_callback(NULL);
}

void TNodeMatrixRecorder::draw_recorded_pose() {
    if (motion != NULL) {
        draw_cursor = 0;
        draw_node_tree(model);
    }
}

void TNodeMatrixRecorder::draw_node_tree(NJS_OBJECT *node) {
    u32 flags;
    do {
        flags = node->evalflags;
        push_matrix();
        concat_matrix(NULL, recorded_node_matrices[draw_cursor]);
        draw_cursor++;
        if (draw_callback != NULL) {
            draw_callback(node);
        }
        if (!(flags & NJD_EVAL_HIDE)) {
            draw_chunk_model(node->model);
        }
        pop_matrix();
        if (!(flags & NJD_EVAL_BREAK)) {
            draw_node_tree(node->child);
        }
        node = node->sibling;
    } while (node != NULL);
}

void record_node_matrix(NJS_OBJECT *node) {
    if (recorded_node_index < recorded_node_count) {
        get_current_matrix(&recorded_node_matrices[recorded_node_index]);
    }
    if (recorded_node_callback != NULL) {
        recorded_node_callback(node);
    }
    recorded_node_index += 1;
}

void TNodeMatrixRecorder::set_node_callback(ChunkModelNodeCallback callback) {
    node_callback = callback;
}
