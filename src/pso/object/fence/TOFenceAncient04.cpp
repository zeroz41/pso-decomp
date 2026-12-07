#pragma defer_codegen off
#include "types.h"
#include "pso/object/fence/TOFenceAncient04.h"
#include "pso/system/task/TMainTask.h"
#include "pso/render/psoLoadTexture.h"
#include "pso/boss/darkfalz/TOBoss4Rock.h"
#include "pso/player/TObjPlayer.h"
#include "pso/object/base/ActorCollision.h"
#include "pso/system/BmlResource.h"
#include "pso/system/BmlResourceDescriptor.h"

const char *bm_fd_obj_n_saku_6x4_model_names[2] = { "fd_obj_n_saku_6x4.gj", NULL };
const char *bm_fd_obj_n_saku_6x4_motion_names[2] = { "fd_obj_n_saku_6x4.njm", NULL };
BmlResourceDescriptor bm_fd_obj_n_saku_6x4_resource_descriptor = { "bm_fd_obj_n_saku_6x4.bml",
                                                                   bm_fd_obj_n_saku_6x4_model_names,
                                                                   bm_fd_obj_n_saku_6x4_motion_names, 1, 1 };
// The fence's four 60-long walls and the four corner posts.
// clang-format off
CollisionBody fence_ancient04_collision_bodies[8] = {
    { { 0.0f, 0.0f, 30.0f }, 3.0f, 30.0f, COLLISION_SHAPE_BOX, COLLISION_BODY_ENABLED | COLLISION_BODY_LOW | COLLISION_BODY_OBJECT, { 0.0f, 0.0f, 0.0f }, 0.0f },
    { { 0.0f, 0.0f, -30.0f }, 3.0f, 30.0f, COLLISION_SHAPE_BOX, COLLISION_BODY_ENABLED | COLLISION_BODY_LOW | COLLISION_BODY_OBJECT, { 0.0f, 0.0f, 0.0f }, 0.0f },
    { { 30.0f, 0.0f, 0.0f }, 30.0f, 3.0f, COLLISION_SHAPE_BOX, COLLISION_BODY_ENABLED | COLLISION_BODY_LOW | COLLISION_BODY_OBJECT, { 0.0f, 0.0f, 0.0f }, 0.0f },
    { { -30.0f, 0.0f, 0.0f }, 30.0f, 3.0f, COLLISION_SHAPE_BOX, COLLISION_BODY_ENABLED | COLLISION_BODY_LOW | COLLISION_BODY_OBJECT, { 0.0f, 0.0f, 0.0f }, 0.0f },
    { { -30.0f, 0.0f, -30.0f }, 3.0f, 0.0f, COLLISION_SHAPE_SPHERE, COLLISION_BODY_ENABLED | COLLISION_BODY_LOW | COLLISION_BODY_OBJECT, { 0.0f, 0.0f, 0.0f }, 0.0f },
    { { 30.0f, 0.0f, -30.0f }, 3.0f, 0.0f, COLLISION_SHAPE_SPHERE, COLLISION_BODY_ENABLED | COLLISION_BODY_LOW | COLLISION_BODY_OBJECT, { 0.0f, 0.0f, 0.0f }, 0.0f },
    { { -30.0f, 0.0f, 30.0f }, 3.0f, 0.0f, COLLISION_SHAPE_SPHERE, COLLISION_BODY_ENABLED | COLLISION_BODY_LOW | COLLISION_BODY_OBJECT, { 0.0f, 0.0f, 0.0f }, 0.0f },
    { { 30.0f, 0.0f, 30.0f }, 3.0f, 0.0f, COLLISION_SHAPE_SPHERE, COLLISION_BODY_ENABLED | COLLISION_BODY_LOW | COLLISION_BODY_OBJECT, { 0.0f, 0.0f, 0.0f }, 0.0f },
};
// clang-format on
const char *TOFenceAncient04::class_name = "TOFenceAncient04";
BmlResource *TOFenceAncient04::model_resource;
NJS_TEXLIST **TOFenceAncient04::texlists;

void TOFenceAncient04::update_demo() {}

void TOFenceAncient04::close() {
    s32 i;
    object_state = STATE_CLOSED;
    is_open = 0;
    for (i = 0; i < 4; i++) {
        clear_player_status_flag(i, COLLISION_BODY_IGNORE_PLAYER);
    }
}

void TOFenceAncient04::open() {
    s32 i;
    object_state = STATE_OPEN;
    is_open = 1;
    for (i = 0; i < 4; i++) {
        set_indexed_flags(i, COLLISION_BODY_IGNORE_PLAYER);
    }
}

TObjBase *TOFenceAncient04::create(ObjectSetData *set_data) {
    return new TOFenceAncient04(tl_05, set_data);
}

void TOFenceAncient04::unload_resources() {
    if (texlists != NULL) {
        free_if_valid(texlists[1]);
        free_if_valid(texlists[2]);
        free_if_valid(texlists[3]);
        if (texlists != NULL) {
            delete[] texlists;
            texlists = NULL;
        }
    }
    if (model_resource != NULL) {
        delete (BmlResource *)model_resource;
        model_resource = NULL;
    }
}

void TOFenceAncient04::load_resources() {
    BmlResource *resource = new BmlResource(1, &bm_fd_obj_n_saku_6x4_resource_descriptor, 0, 0, NULL);
    model_resource = resource;
    NJS_TEXLIST **lists = new NJS_TEXLIST *[4];
    texlists = lists;
    lists[0] = model_resource->models[0].texlist;
    texlists[1] = LoadPvmFileTls(texture_file_b);
    texlists[2] = LoadPvmFileTls(texture_file_g);
    texlists[3] = LoadPvmFileTls(texture_file_p);
}

// Defined after load_resources, which addresses each by its own symbol.
__declspec(section ".rodata") const char TOFenceAncient04::texture_file_b[] = "o_fence_ancient_b.gvm";
__declspec(section ".rodata") const char TOFenceAncient04::texture_file_g[] = "o_fence_ancient_g.gvm";
__declspec(section ".rodata") const char TOFenceAncient04::texture_file_p[] = "o_fence_ancient_p.gvm";

TOFenceAncient04::~TOFenceAncient04() {
    unregister_object_by_id();
    free_collision_body_parts(this);
}

TOFenceAncient04::TOFenceAncient04(TObject *parent, ObjectSetData *set_data) : TOFenceBase(parent) {
    m_name = class_name;
    apply_object_set_data(set_data);
    model = model_resource->models[0].model;
    texlist = texlists[read_texture_variant()];
    motion = model_resource->motions[0].motion;
    animation_end_frame = (f32)motion->nbFrame - 1.0f;
    init_collision_body_parts(this, fence_ancient04_collision_bodies, 8);
    refresh_collision_body_centers();
    register_object_by_id();
    read_trigger_params();
    view_range = 400.0f;
    model_radius = 50.0f;
}
