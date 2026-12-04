#include "pso/system/BmlResource.h"
#include "pso/boss/goldragon/TObjBoss8DemoRoom.h"
#include "pso/render/GinjaUvScroll.h"
#include <ginja/MatrixStack.h>
#include <ginja/ProjectedStripDraw.h>
#include "types.h"
#include <ginja/TextureState.h>
#include "pso/player/TObjPlayer.h"
#include "pso/render/render_util.h"
#include "pso/network/protocol/subcommand_validation.h"
#include "pso/ui/frontend/TAdSinglePlyChrSelectGC.h"
#include <ginja/MatrixStack.h>
#include "pso/system/BmlResourceDescriptor.h"
#include "pso/system/task/TObject.h"
#include "pso/boss/goldragon/TBoss8Dragon.h"

__declspec(section ".data") const char *bm_obj_boss8_demoroom_model_names[2] = { "fe_obj_cyl_soto.nj", NULL };
const char *bm_obj_boss8_demoroom_motion_names[1] = { NULL };
BmlResourceDescriptor TObjBoss8DemoRoom::resource_desc = { "bm_obj_boss8_demoroom.bml",
                                                           bm_obj_boss8_demoroom_model_names,
                                                           bm_obj_boss8_demoroom_motion_names, 1, 0 };
const char *TObjBoss8DemoRoom::name = "TObjBoss8DemoRoom";

BmlResource *TObjBoss8DemoRoom::shared_resource_object;

s32 validate_6x0E_clear_negative_status_effects(G_ClientIDHeader *packet) {
    return validate_subcommand_client(packet) ? 1 : 0;
}

void TObjBoss8DemoRoom::load_resource() {
    TObjBoss8DemoRoom::shared_resource_object = new BmlResource(1, &TObjBoss8DemoRoom::resource_desc, 0, 0, NULL);
}

void TObjBoss8DemoRoom::free_static_instance() {
    if (TObjBoss8DemoRoom::shared_resource_object != 0) {
        delete TObjBoss8DemoRoom::shared_resource_object;
        TObjBoss8DemoRoom::shared_resource_object = 0;
    }
}

TObjBoss8DemoRoom::TObjBoss8DemoRoom(TObject *parent) : TObject(parent) {
    m_name = TObjBoss8DemoRoom::name;
}

TObjBoss8DemoRoom::~TObjBoss8DemoRoom() {}

// Scrolls the UVs of the room model's first two child meshes.
void TObjBoss8DemoRoom::run_task() {
    scroll_chunk_plist_uvs(TObjBoss8DemoRoom::shared_resource_object->models[0].model->child->chunk_model->polygon_list,
                           0, 1, 3);
    scroll_chunk_plist_uvs(
        TObjBoss8DemoRoom::shared_resource_object->models[0].model->child->sibling->chunk_model->polygon_list, 0, 20,
        1);
    TBoss8Dragon *leader = get_boss8_dragon_part(0);
    if ((leader != NULL) && leader->has_appeared()) {
        this->queue_destruction();
    }
}

void TObjBoss8DemoRoom::render() {
    set_texture_list(TObjBoss8DemoRoom::shared_resource_object->models[0].texlist);
    push_matrix();
    draw_chunk_object(TObjBoss8DemoRoom::shared_resource_object->models[0].model);
    set_default_alpha_blend();
    pop_matrix();
}
